.. _Chap:MemoryModel:

Memory model
============

Every structure that keeps data of variable size (the half-edge meshes and mesh distance functions, the BVHs,
the point and sphere clouds, the BVH unions, the tapes, the domains and the tables of a model) sits on one small,
self-contained memory foundation: a placement policy
(`MemoryResource <doxygen/html/classEBGeometry_1_1MemoryResource.html>`__), a bump-allocating
arena over it (`Pool <doxygen/html/classEBGeometry_1_1Pool.html>`__), and a placement-independent
array descriptor stored inside it
(`PODVector <doxygen/html/structEBGeometry_1_1PODVector.html>`__/
`PODSpan <doxygen/html/structEBGeometry_1_1PODSpan.html>`__). None of this is a general-purpose
allocator: it exists to solve one specific problem, described below, and its API is shaped
entirely around that problem. Most programs only ever touch a ``Pool`` at the call site (construct one,
pass it to whatever they build in it, keep it alive) without needing the rest of this page -- it is aimed at
readers who want to understand *why* the API looks the way it does, who are storing their own data in a
pool, or who are debugging a use-after-move/
use-after-grow style failure.

.. contents:: On this page
   :local:
   :depth: 1

Why a custom memory model?
---------------------------

EBGeometry is header-only with no external dependencies, and one of its design goals (see
:ref:`Chap:RunningOnGPU`) is that the exact same data -- a mesh's vertices, half-edges and faces, a BVH's nodes, a
tape's arrays, a cloud's points -- can be built once on the host and then queried either on the host or on a
CUDA/HIP device, without maintaining two separate representations. A ``std::vector``, or any
container that stores an absolute pointer to its own data, cannot do this: a pointer that is valid
in host address space is meaningless (or outright invalid) once the same bytes are copied into
device memory. Every structure built on this memory model instead stores a **byte offset relative
to a base address that is supplied separately**, so the identical bit pattern resolves correctly
against a host base *and* against a device base after a byte-for-byte mirror -- with no pointer
patching pass required.

.. important::

   The recurring idea across every class on this page is: **store an offset, not a pointer; the
   base is supplied by the caller.** Everything else -- ``Pool``'s control block, ``PODVector``'s
   two access styles, ``mirror()`` -- follows from that one decision.

``MemoryResource``: where bytes live
--------------------------------------

`MemoryResource <doxygen/html/classEBGeometry_1_1MemoryResource.html>`__ is an abstract,
runtime-virtual placement policy: it decides *where* a block of bytes physically lives, without
its caller needing to know which. The concrete resources are below; the four backed by the GPU
runtime exist only in a CUDA or HIP build:

.. list-table::
   :header-rows: 1
   :widths: 30 20 20 30

   * - Resource
     - Host-accessible
     - Device-accessible
     - Notes
   * - `HostMemoryResource <doxygen/html/classEBGeometry_1_1HostMemoryResource.html>`__
     - Yes
     - No
     - Always compiled; plain aligned host allocation. Obtain the process-wide default via
       ``EBGeometry::hostMemoryResource()``.
   * - `EmulatedDeviceMemoryResource <doxygen/html/classEBGeometry_1_1EmulatedDeviceMemoryResource.html>`__
     - Yes
     - Reports yes
     - Always compiled; host memory that stands in for device memory, so code that mirrors a pool
       and takes a ``rebasedView()`` runs unchanged in a plain C++ build. Reach it through
       ``GPU::memoryResource()`` (:ref:`Chap:RunningOnGPU`), never hand it to a real kernel.
   * - `DeviceMemoryResource <doxygen/html/classEBGeometry_1_1DeviceMemoryResource.html>`__
     - No
     - Yes
     - CUDA/HIP builds only. A host pointer dereference of a returned block is undefined
       behavior.
   * - `ManagedMemoryResource <doxygen/html/classEBGeometry_1_1ManagedMemoryResource.html>`__
     - Yes
     - Yes
     - CUDA/HIP builds only. One allocation reachable from both host and device, at the cost of
       driver-managed page migration.
   * - `PinnedMemoryResource <doxygen/html/classEBGeometry_1_1PinnedMemoryResource.html>`__
     - Yes
     - No
     - CUDA/HIP builds only. Page-locked host memory; faster/asynchronous transfers to a device
       than ordinary pageable memory.
   * - `MappedMemoryResource <doxygen/html/classEBGeometry_1_1MappedMemoryResource.html>`__
     - Yes
     - Yes
     - CUDA/HIP builds only. Page-locked *and* mapped into the device address space -- no
       migration, the device reads host RAM in place over the interconnect.

Allocation and deallocation are always host-only operations (memory is never obtained from device
code, even for a device-resident resource), and every pool block is aligned to
``EBGeometry::PoolBaseAlign`` (256 bytes), which is at least as strict as everything the library
ever stores in a pool, including SIMD-width SoA blocks.

The process-wide resources (``hostMemoryResource()``, ``deviceMemoryResource()`` and the others)
are created on first use and never destroyed, so a ``Pool`` with static storage can still free its
block when the program exits. On a GPU build that free may come after the GPU runtime has shut
down; the error the runtime then returns is ignored, since the memory went with it.

.. note::

   An object built directly in a ``Managed`` or ``Mapped`` pool resolves through the pool's host
   control block (see below), which a kernel cannot follow. To hand it to a kernel without a mirror,
   freeze the pool and call ``rebasedView()`` onto the pool itself: the view holds the pool's base
   address, which both sides can use. A view rebased onto a ``Managed`` or ``Mapped`` mirror can
   likewise be used on the host; a view of a ``Device`` pool cannot. :ref:`Chap:ExampleCustomShape`
   builds a tape this way, and :ref:`Chap:ExamplePointClouds` mirrors a point cloud to device
   memory instead.

.. note::

   A ``MemoryResource`` is non-copyable: its identity is meaningful (two ``Pool``\ s built over the
   *same* resource share a placement), and copying an allocator has no meaning. Pass it by
   reference, and it must outlive every ``Pool`` built over it.

``Pool``: the arena
------------------------------------------

A `Pool <doxygen/html/classEBGeometry_1_1Pool.html>`__ is a single contiguous byte block obtained
from a ``MemoryResource``.
`reserve(count, elemSize, alignment) <doxygen/html/classEBGeometry_1_1Pool.html#ae44e7faa7b42c125927dceab1e8daa89>`__
bump-allocates a sub-region and returns its byte offset from
`base() <doxygen/html/classEBGeometry_1_1Pool.html#a14cf86c799ccb7bce96b9abb4fa7555d>`__. Nothing is
ever individually freed. If the block is too small, ``reserve`` transparently grows it: it allocates
a new, larger block, ``memcpy``\ s every byte currently in use into it, and
**frees the old block** -- so ``base()`` can change on any ``reserve()`` call. A block holds at most
the largest multiple of the 256-byte base alignment that a ``size_t`` holds. An initial size passed
to the constructor, or a request that with the bytes already reserved would need more, aborts in
every build (see :ref:`Sec:AlwaysOnChecks`) rather than wrapping around to a smaller size.

Building and querying are not separate phases. A pool-resident object is usable from the moment its
storage is reserved, including while the same pool keeps being built into, because it does not
remember an address: it holds a pointer to the pool's *control block*
(`PoolControl <doxygen/html/structEBGeometry_1_1PoolControl.html>`__), a small heap-resident record
holding the current base, and re-reads the base through it on every access. A pool that grows
publishes its new base there, so a block move is invisible to every object resolving through it.

.. code-block:: c++

   EBGeometry::Pool pool(EBGeometry::hostMemoryResource());

   auto first  = EBGeometry::Parser::readIntoFlatMeshSDF<T>("a.stl", pool);
   const T d   = first.signedDistance(x);       // queryable immediately

   auto second = EBGeometry::Parser::readIntoFlatMeshSDF<T>("b.stl", pool);   // may grow and move the block

   const T same = first.signedDistance(x);      // ... which changes nothing here

The control block is also why a ``Pool`` can be moved freely -- into a container, into a class
member, out of a factory -- without disturbing anything built into it. A move transfers ownership of
the control block, whose address does not change. What a pool-resident object cannot survive is the
pool being *destroyed*: the block dies with it, so the pool must outlive everything reserved from
it.

``freeze()``: the mirror precondition
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

`freeze() <doxygen/html/classEBGeometry_1_1Pool.html#ae4636f50be640e46bb2a81e769ae1e5f>`__ seals a
pool: ``reserve()`` is forbidden afterwards (it aborts in every build, see :ref:`Sec:AlwaysOnChecks`)
and ``base()`` can no longer move. It is the precondition for
`mirror() <doxygen/html/classEBGeometry_1_1Pool.html#a1f1922525a40246fb93932f086e2756f>`__, since
you cannot take a byte-for-byte copy of a block that might still be reallocated, and for handing a
pool built in managed or mapped memory to a device (a ``rebasedView()`` onto it, or
``GPU::transform`` over it), since a kernel holds the base by value. Freezing is *not* required to
query anything on the host.

``mirror(src, dstResource)`` copies a frozen source pool's entire block, byte-for-byte, into a fresh
block from ``dstResource`` (a plain ``memcpy`` for a host-to-host copy, or a ``GPU::memcpy`` for a
host/device transfer), and returns the result already frozen. Because every offset stored inside the
block is relative rather than absolute, the copy is immediately usable against its own (possibly
device-resident) ``base()`` -- this is the host-to-device upload, and, used host-to-host, an exact
independent copy. A mirror records the identity of the pool it ultimately came from
(``mirrorOf()``), which is what lets an object built in the original pool verify that it is being
rebased onto a faithful copy of its own storage; mirroring through intermediate pools (host to
pinned staging to device) preserves that identity across every hop.

.. warning::

   ``freeze()`` has no inverse. Once a pool is frozen it can never be reserved into again. Since
   freezing is only needed to mirror a pool or hand it to a device, the practical rule is simply to
   do it last.

A pool in device memory
^^^^^^^^^^^^^^^^^^^^^^^

Most structures are built on the host, which writes their arrays, so their pool must be memory the host can write;
the device gets them as a mirror. A structure built *on the device* can instead go straight into a pool in device
memory (``Pool pool(GPU::memoryResource())``): ``PointCloudHashGrid::build()`` and ``PointCloudBVH::build()`` write
their arrays with kernels, so the points never pass through the host. Reserving from such a pool works as for any
other (growing it copies the block on the device), and arrays of your own in it are for your kernels to fill. Any structure built on the host refuses
such a pool when it is built, with a message saying so. Freeze the pool before handing a view of it to a kernel, as
for any pool. A frozen pool in device memory can be mirrored to the host (``Pool::mirror(pool, hostMemoryResource())``)
like any other, and a ``rebasedView()`` onto the copy is the same structure on the host, as it was at the copy.
:ref:`Chap:ExampleParticleNeighbors` keeps both its particles and its grid in device memory.

.. _Sec:PoolImage:

A pool from its image
^^^^^^^^^^^^^^^^^^^^^

A pool's *image* is its block's first ``usedBytes()`` bytes, from ``base()``. Every structure in it is offsets
into the block, so the image holds them wherever it is copied: into another process, to a file and back, or into
memory several processes share. ``Pool::mirror()`` copies a pool this process holds; an image that comes from
elsewhere goes into a pool made with ``Pool::forImage(resource, bytes)``, a block of exactly ``bytes`` for the
caller to fill, which is then frozen. Each structure is rebuilt from its ``layout()`` and ``pool.location()``, with
its constructor that takes a layout and a location:

.. code-block:: c++

   // Where it was built: a frozen pool, and the layout of the structure to send.
   send(built.base(), built.usedBytes());
   send(tape.layout());

   // Where it arrives: no file is read and nothing is compiled.
   Pool pool = Pool::forImage(hostMemoryResource(), bytes);
   receiveInto(pool.base(), bytes);
   pool.freeze();
   const Tape<T> copy(layout, pool.location());

This builds a large geometry once and copies it to every process of a parallel run, keeps one copy per node in
shared memory, or caches a build in a file for the next run. Nothing checks that the bytes are an image, or that a
layout belongs to it: keep the two together. The program must be the same build, with the same precision and
template parameters, as the one that wrote the image. The new pool is a root of its own, so it is mirrored to a
device and its structures rebased onto the mirror as for any pool. :ref:`Chap:Integrations` shows it under MPI.

.. _Sec:ResolvedAddresses:

Resolved addresses do not survive a ``reserve``
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The control block protects anything that *re-resolves*. It cannot protect an address that has
already been resolved, and a ``reserve`` that grows the pool deallocates the block such an address
points into:

.. code-block:: c++

   auto& e = mesh.getEdge(3);       // a raw address, resolved right now
   mesh.reserveFaces(pool, n);      // may grow -- the old block is freed
   e.setFace(7);                    // undefined behavior: write into freed memory

The hazard is intermittent (a grow only happens when a request exceeds the current capacity) and its
quiet form is worse than a crash: if the freed block is still mapped, the write lands in the
abandoned copy and is silently lost, while the object itself now reads from the new block.

.. important::

   **Resolve, use, discard.** A pointer, reference or ``PODSpan`` obtained from pool storage must
   not outlive the next ``reserve()`` on that pool. To carry data across a ``reserve``, carry it by
   *value* and write it back through a fresh resolution:

   .. code-block:: c++

      Edge e = mesh.getEdge(3);       // snapshot, independent of any base
      mesh.reserveFaces(pool, n);     // may grow
      e.setFace(7);
      mesh.getEdge(3) = e;            // fresh resolution against the current base

   Everything that returns *by value* -- ``signedDistance()``, ``getAllVertexCoordinates()``, and so
   on -- is unaffected, which is the overwhelming majority of the query surface.

.. note::

   For the same reason, querying an object while another thread reserves from the same pool is a
   data race: the reader may observe a base being republished, or have the block reallocated
   underneath it. Pools are not internally synchronized. Finish building before sharing a pool
   across threads, or serialize the reserves. :ref:`Chap:ThreadSafety` says what else is and is not safe
   from several threads.

.. note::

   ``Pool`` is move-only, RAII, and deliberately *not* trivially copyable -- it owns a block, a
   control block and a ``MemoryResource*`` with real lifetime semantics. This is by design: it is
   one of only two non-trivial types anywhere in this memory model (``MemoryResource`` is the
   other). Everything *stored inside* a ``Pool`` -- every ``PODVector``, and every structure built
   entirely from ``PODVector``\ s and plain values -- is trivially copyable POD; the ``Pool`` itself
   never is, and is never mirrored to a device or passed to device code directly.

``PODVector`` and ``PODSpan``: placement-independent storage
------------------------------------------------------------------

A `PODVector\<T\> <doxygen/html/structEBGeometry_1_1PODVector.html>`__ is a trivially copyable
descriptor (an offset, a size and a capacity, no pointer) of a contiguous array of ``T`` living inside a
``Pool``. ``T`` itself must be trivially
copyable, since it is device-visible storage.

.. code-block:: c++

   EBGeometry::PODVector<MyPodType> vec;

   vec.reserveFrom(pool, 128);              // must not be frozen
   vec.push_back(pool.base(), someValue);   // never reallocates -- capacity is fixed at reserveFrom()

Two access styles are provided, and choosing between them is the main day-to-day decision this
memory model asks of a caller:

.. list-table::
   :header-rows: 1
   :widths: 25 35 40

   * - Style
     - Methods
     - When to use it
   * - Resolve every call
     - ``at(base, i)``, ``data(base)``
     - The default. Resolves ``base + offset`` fresh on every call, so it is correct while the pool
       is still being built into, after ``freeze()``, and against any base you have in hand -- host
       or (mirrored) device. Costs one extra addition per access.
   * - Bind once
     - ``bind(base) -> PODSpan<T>``
     - A raw ``pointer + size`` pair for a genuinely hot inner loop (SIMD traversal, a tight BVH
       query), where re-deriving the pointer every iteration is measurable overhead. Safe only for
       as long as no further ``reserve()`` happens on the pool.

.. important::

   ``PODSpan<T>`` (returned by ``bind()``) captures a raw pointer, so it is exactly the
   resolved-address hazard of :ref:`Sec:ResolvedAddresses` in container form: it must not outlive
   the next ``reserve()``. Taking one against a frozen (or already-mirrored) pool removes the
   question entirely, since such a pool can never be reserved into again. Prefer ``at()``/``data()``
   unless you have measured that the resolve-every-call cost actually matters.

.. code-block:: c++

   pool.freeze();

   const auto span = vec.bind(pool.base());   // safe: pool is frozen, base is stable

   for (const auto& v : span) { ... }          // hot loop, no per-element re-resolution

.. tip::

   If a type you are adding needs to be part of this memory model (stored inside a ``Pool``,
   mirrored to a device), give it only ``PODVector`` members and other plain, trivially-copyable
   values -- never a raw pointer or a container that owns its own allocation. A
   ``static_assert(std::is_trivially_copyable_v<...>)`` at the bottom of the class, matching the one
   on every class described here, is cheap insurance that a later change does not silently break
   the contract.

These classes adopt this model:

* meshes: ``DCEL::MeshT`` and the mesh distance functions ``FlatMeshSDF``, ``MeshSDF`` and ``TriMeshSDF``;
* acceleration: ``BVH::PackedBVH``, ``PointCloudBVH``, ``SphereCloudBVH`` and ``PointCloudHashGrid``;
* composition: the BVH unions ``BVHUnion`` and ``BVHSmoothUnion``, ``Tape``, and a fused composition
  (``Fused::``) with an operand that lives in a pool;
* regions and domains: ``Domain``, ``Subdomains``, ``SurfaceGroups`` and ``FaceMask``;
* models: ``Language::Table``, the properties of a model read from a ``.ebg`` file.

Each is split into two parts:

* a **layout**: its ``PODVector`` descriptors and plain values, that is offsets and sizes only, as
  the nested type ``Layout``;
* a **handle**: that layout plus one location, which says where the pool is. Every one of these
  classes is a handle: it derives from
  `PoolHandle <doxygen/html/classEBGeometry_1_1PoolHandle.html>`__, which owns the single
  `PoolLocation <doxygen/html/structEBGeometry_1_1PoolLocation.html>`__ (a ``PoolControl*`` for host
  resolution, a raw base for a device view, and whether that base is host-accessible) and the
  operations on it. Nothing else in the library holds a location.

All of them offer ``rebasedView()`` as their single crossing point, ``deepCopy()`` for genuinely
independent storage, ``layout()``, and a constructor taking a layout and a location. A composite
handle holds the layouts of its parts and one location for all of them: ``MeshSDF`` holds a mesh
layout and a BVH layout, a BVH union holds the layouts of its two BVHs, and each rebuilds a
temporary inner handle when it needs one.

The split exists for one case ``rebasedView()`` cannot handle by itself: a pool-resident object stored
*inside* another object's pool, such as a ``TriMeshSDF`` held in the primitive array of a BVH union
(:ref:`Sec:BVHUnions`). Mirroring the pool copies whatever is stored there byte for byte, and a
stored location would be wrong in the mirror -- on a device mirror it could not even be rewritten.
So nested storage holds the **layout**, never the handle: a BVH union of ``TriMeshSDF`` stores
``TriMeshSDF::Layout``, and as it evaluates each primitive it rebuilds a ``TriMeshSDF`` from the
stored layout and the union's own location. That is sound because both were reserved from the same
pool, which the union checks when it is built, and it holds in every mirror, since a layout contains
no address. A container can tell the two apart at compile time with ``isPoolHandle<P>``, so a
handle stored where a layout belongs is a compile error rather than a wrong answer on a device.

One consequence worth stating plainly, because it changes what familiar code means: **copying a
pool-resident object copies descriptors, not data.** The copy resolves against the same pool memory
as the original, so writing through one is visible through the other. That is exactly what makes the
type trivially copyable, and therefore what lets a rebased view be byte-copied into a device address
space -- but it means a copy constructor is not a deep copy. Use ``deepCopy(Pool&)`` when
independent storage is what you want.

Each class's own page says what its layout holds and any pitfall specific to it: for example
:ref:`Chap:ImplemDCEL` for ``DCEL::MeshT``, :ref:`Chap:ImplemBVH` for ``BVH::PackedBVH``,
:ref:`Chap:ImplemPointCloud` for the clouds, :ref:`Sec:Tape` for the tape and :ref:`Chap:ImplemRegions` for the
domains.

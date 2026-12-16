.. _Chap:TestingLocally:

Running the unit tests locally
================================

EBGeometry ships a `Catch2 <https://github.com/catchorg/Catch2>`_ v3 unit
test suite under ``Tests/``.  Catch2 is fetched automatically at CMake configure
time via ``FetchContent`` — no manual installation is needed.

.. contents:: On this page
   :local:
   :depth: 2

Quick start with CMake presets
--------------------------------

The repository ships ``CMakePresets.json`` (requires CMake 3.22+) with
pre-configured debug and release profiles.  The **debug preset** is the
recommended starting point: it enables assertions, disables SIMD (cleaner
debugger output), and turns on both the test suite and the examples.

.. code-block:: bash

   # 1. Configure (Catch2 is fetched automatically on the first run)
   cmake --preset debug

   # 2. Build
   cmake --build --preset debug --parallel $(nproc)

   # 3a. Run unit tests only  (about 15 s)
   ctest --preset debug

   # 3b. Run example programs (allow several minutes in Debug mode)
   ctest --preset examples

A successful unit-test run ends with::

   100% tests passed, 0 tests failed out of <N>

On Windows the same commands work from Visual Studio's developer shell, given ``-G Ninja
-DCMAKE_CXX_COMPILER=cl`` when configuring, and from MSYS2's UCRT64 shell for MinGW-w64, given ``-G Ninja``;
``--parallel`` without a number uses every core. :ref:`Sec:BuildingWindows` sets up either compiler.

Most test files are written with Catch2's ``TEMPLATE_TEST_CASE`` so they can run under both
``float`` and ``double``, but locally, by default, only ``double`` runs (fast iteration,
matching whatever the CMake preset otherwise builds). CI additionally configures with
``-DEBGEOMETRY_TEST_BOTH_PRECISIONS=ON`` to run the full suite under both precisions. To do the same
locally:

.. code-block:: bash

   cmake --preset debug -DEBGEOMETRY_TEST_BOTH_PRECISIONS=ON
   cmake --build --preset debug --parallel $(nproc)
   ctest --preset debug

Running with sanitizers (AddressSanitizer + UBSan)
-----------------------------------------------------

.. code-block:: bash

   cmake --preset debug-san
   cmake --build --preset debug-san --parallel $(nproc)
   ctest --preset debug-san

Preset reference
------------------

.. list-table::
   :header-rows: 1
   :widths: 22 12 14 12 40

   * - Preset
     - Build type
     - Assertions
     - SIMD
     - Tests / Examples
   * - ``debug``
     - ``Debug``
     - ON
     - none
     - Unit tests + examples (labeled separately)
   * - ``debug-san``
     - ``Debug``
     - ON
     - none
     - Unit tests + examples with ASan/UBSan
   * - ``release``
     - ``Release``
     - OFF
     - avx (neon on aarch64)
     - OFF (library only)
   * - ``release-test``
     - ``Release``
     - OFF
     - avx (neon on aarch64)
     - Unit tests + examples
   * - ``perf``
     - ``Release``
     - OFF
     - avx (neon on aarch64), ``-march=native``
     - The performance probes under ``Performance/`` only (see :ref:`Chap:PerformanceTesting`)
   * - ``perf-cuda``
     - ``Release``
     - OFF
     - none
     - The performance probes compiled for CUDA
   * - ``cuda`` / ``hip``
     - ``Release``
     - OFF
     - none
     - Unit tests compiled for CUDA or HIP (examples off)

Manual CMake options (without presets)
-----------------------------------------

If you cannot use presets (CMake < 3.22 or an IDE that does not support
them), pass the variables directly:

.. code-block:: bash

   cmake -B build \
         -DCMAKE_BUILD_TYPE=Debug \
         -DEBGEOMETRY_BUILD_TESTS=ON \
         -DEBGEOMETRY_ENABLE_ASSERTIONS=ON \
         -DEBGEOMETRY_SIMD=none
   cmake --build build --parallel $(nproc)
   cd build && ctest -L unit --output-on-failure

CMake options
---------------

.. list-table::
   :header-rows: 1
   :widths: 40 15 45

   * - Option
     - Default
     - Effect
   * - ``EBGEOMETRY_BUILD_TESTS``
     - ``OFF``
     - Fetch Catch2 and build the ``Tests/`` suite.
   * - ``EBGEOMETRY_BUILD_EXAMPLES``
     - ``OFF``
     - Build the standalone examples under ``Examples/``.
   * - ``EBGEOMETRY_BUILD_PERFORMANCE``
     - ``OFF``
     - Build the performance probes under ``Performance/`` (see :ref:`Chap:PerformanceTesting`).
   * - ``EBGEOMETRY_TEST_BOTH_PRECISIONS``
     - ``OFF``
     - Run every ``TEMPLATE_TEST_CASE`` under ``float`` as well as ``double``.
   * - ``EBGEOMETRY_ENABLE_ASSERTIONS``
     - ``OFF``
     - Compile with ``EBGEOMETRY_EXPECT()`` guards active. Strongly recommended
       when running tests so that precondition violations abort with a clear
       message rather than silently producing wrong results.
   * - ``EBGEOMETRY_ENABLE_SANITIZERS``
     - ``OFF``
     - Add ``-fsanitize=address,undefined`` to tests and examples. Under GCC this also adds
       ``--param=asan-use-after-return=0``: GCC places use-after-return-checked stack frames in
       32-byte-aligned slots while still emitting 64-byte-aligned AVX-512 spills, which faults on an
       AVX-512 host in correct code. Clang keeps the use-after-return check.
   * - ``EBGEOMETRY_SIMD``
     - ``avx`` on x86-64, ``neon`` on aarch64 (``none`` when another project includes EBGeometry)
     - ``avx512`` enables ``-mavx512f -mavx2 -mavx -mfma -msse4.1``; ``avx``
       enables ``-mavx -mfma -msse4.1``; ``sse41`` enables ``-msse4.1``
       (x86-64 only); ``neon`` (aarch64 only) adds no flag;
       ``none`` uses the scalar fallback on x86-64, and the NEON paths on aarch64, whose compilers always
       enable NEON.
   * - ``EBGEOMETRY_HOST_TUNED_DEFAULTS``
     - ``ON`` (``OFF`` with a GPU backend, or when another project includes EBGeometry)
     - The default triangle-group width ``TriangleSoA::DefaultWidth<T>()`` becomes the host-tuned
       width for these SIMD flags (8 for ``float`` with ``avx``). Cannot be combined with
       ``EBGEOMETRY_ENABLE_CUDA`` or ``EBGEOMETRY_ENABLE_HIP``. See :ref:`Sec:DefaultKW`.
   * - ``EBGEOMETRY_ENABLE_CUDA``, ``EBGEOMETRY_ENABLE_HIP``
     - ``OFF``
     - Compile the ``[gpu]`` tests and the examples for a device, with CUDA or HIP (see
       :ref:`Sec:BuildingGPU`).
   * - ``EBGEOMETRY_VIEWER``
     - ``OFF``
     - ``SDL2`` compiles the interactive window of ``Render::view()`` (see :ref:`Sec:ConfigViewer`).
   * - ``EBGEOMETRY_BUILD_STUDIO``
     - ``ON`` with the tests, ``OFF`` otherwise
     - Build ``ebgstudio`` (see :ref:`Chap:Studio`).
   * - ``EBGEOMETRY_INSTALL``
     - ``ON`` (``OFF`` when another project includes EBGeometry)
     - Generate the install target (``cmake --install``).
   * - ``EBGEOMETRY_PERF_ARCH_FLAGS``
     - ``-march=native`` for a standalone host build of the probes
     - Architecture flags for the performance probes (see :ref:`Chap:PerformanceTesting`).

Selecting individual tests
-----------------------------

Catch2 test cases are registered with CTest so you can filter by name or tag:

.. code-block:: bash

   # Run only the Vec tests
   ctest --output-on-failure -R "Vec3T"

   # Run only the SFC tests
   ctest --output-on-failure -R "SFC"

   # Run a single test binary directly (all Catch2 options available).
   # Each preset gets its own build directory (build/<preset-name>/...); adjust
   # the path if you configured with a preset instead of the manual example above.
   ./Tests/TestVec --list-tests
   ./Tests/TestAnalyticSDF "[SphereSDF]"

   # Run only the device tests
   ./Tests/TestBVHDevice "[gpu]"

Device tests
---------------

Every class that is callable on a GPU has a test case tagged ``[gpu]`` that evaluates its queries as
a kernel would, over many query points, and compares each result with the host; where several answers
are equally right (a closest face where faces tie), the device may give any of them. In an ordinary host
build these tests run in emulation, on host memory that reports itself device-accessible, so they
run in every preset. Under a GPU backend the same tests launch real kernels, and they skip when no
GPU is visible. See :ref:`Chap:ContributionGuidelines` for how to write one.

A GPU build compiles the files that hold device tests with the device compiler, which takes much longer than the
host compiler. So a test file with many host tests keeps its device tests in a file of their own, named after it
(``TestBVHDevice`` beside ``TestBVH``), with the helpers both use in a header, and the GPU build's device test
target (``EBGeometry_GPUDeviceTests``) compiles only those. A host test whose code runs or compiles kernels in a GPU
build (a build through ``GPU::parallelFor()``, which a cloud's constructor instantiates) belongs with the device tests
too.

Test coverage
---------------

.. list-table::
   :header-rows: 1
   :widths: 24 76

   * - Test binary
     - What is covered
   * - ``TestVec``
     - ``Vec2T`` and ``Vec3T``: component access through ``operator[]`` only,
       construction (a trivial default constructor, and value initialization giving zero),
       arithmetic, division by a scalar matching each component's own quotient, dot/cross products,
       length, component-wise min/max (a NaN component handled as ``Math::min``/``max`` handle it),
       ``clamp`` against expected values (below, inside, on and above the bounds, infinite and NaN
       components), ``minDir``/``maxDir``, lexicographic ordering, scalar-left
       ``operator*``/``operator/`` with any arithmetic scalar (and no other left operand).
   * - ``TestMath``
     - ``Math::min``/``max``/``clamp`` and ``Math::Limits`` against their ``std`` counterparts
       (including NaN arguments and constant evaluation), and ``Array<T, N>``: aggregate
       initialization, trivial copyability, iteration, sorting, ``fill``, comparison.
   * - ``TestMemoryResource``
     - ``HostMemoryResource``: aligned, writeable allocations, round-trip deallocation, the
       accessibility flags, rejection of a non-power-of-two alignment, the process-wide
       ``hostMemoryResource()`` instance, and a ``Pool`` with static storage freeing its block at
       program exit.
   * - ``TestGPUTransform``
     - ``GPU::parallelFor`` and ``GPU::transform``: every index run exactly once at several block
       sizes and counts (including a partial last block) and the abort beyond a grid's capacity; the
       span and pool overloads over inputs and results in a mirrored pool; the vector overload at
       different block sizes, and with no and with a large minimum of resident threads, into a reused output; a pool built in place in managed memory, with
       results written over the inputs; the aborts on mismatched sizes, on partly overlapping inputs
       and results, and on a pool that is not frozen, not device-accessible, or that the arrays do
       not fit in; ``GPU::bitonicSort`` in both orders over counts from 0 to 1024 and its abort on a
       count that is not a power of two; ``GPU::exclusiveScan`` against a host prefix sum across chunk
       boundaries, and for no values; ``GPU::boundingBox`` against a host loop across chunk
       boundaries, and for no points; and
       ``GPU::memoryResource()``/``EmulatedDeviceMemoryResource``.
   * - ``TestPool``
     - ``Pool``: growth preserving earlier contents and every type's alignment, the requests too
       large for a block, which abort, ``freeze`` and the reservations it then rejects, moves
       (including the control block surviving a vector reallocation), mirroring onto a non-host
       resource, pool identities, and a mirrored ``PODVector`` read back on the device.
   * - ``TestPODVector``
     - ``PODVector``/``PODSpan``: the 16-byte trivially copyable layout, ``reserveFrom``/
       ``push_back``/``assign``/``bind`` round trips, element alignment, and the aborts on writing
       past capacity or reading out of range.
   * - ``TestPoolRebase``
     - ``Pool::mirror`` and ``PoolLocation``: offsets resolving identically against a mirrored block;
       a view onto a managed (host- and device-accessible) mirror answering queries on the host; an
       object built directly in managed memory rebased onto its own frozen pool; a view of a staging
       mirror rebased again onto that mirror's mirror; and the rejected cases (an unfrozen
       device-accessible pool, a device-only view used on the host), with a fake memory resource in
       place of a GPU. ``PoolHandle``: every pool-resident class is a handle and its layout holds no
       location, ``base()`` is ``const void*`` on a const handle and ``void*`` otherwise, a BVH union
       stores a mesh distance field as its layout, a composite handle carries one location, and a
       handle rebuilt from its layout and a location (its own, or a mirror's) answers exactly like
       the original.
   * - ``TestBoundingVolumes``
     - ``AABBT``: construction from corners and point clouds, volume, surface area, point
       distance, intersection predicate, overlapping volume; ``AABBT::merged``, the allocation-free
       union, with the default (empty) box as its identity; and the same queries on a device.
   * - ``TestAnalyticSDF``
     - ``SphereSDF``, ``BoxSDF``, ``PlaneSDF``,
       ``CylinderSDF``, ``TorusSDF``, ``RoundedBoxSDF``,
       ``RoundedCylinderSDF`` distances; the y-axis orientation of the torus and both
       cones, and the rounded box fitting its outer size; the ellipsoid against a sphere and a brute-force
       distance, the capped and round cones against a cylinder, ``ConeSDF`` and a capsule, the square prism
       against a box, and the tube, capped torus, cut spheres and wedge against distances worked by hand; every exact shape (all but
       ``PerlinSDF``) checked as a true signed distance function at random points (unit
       gradient, a step back along the gradient lands on the surface, 1-Lipschitz); every shape's
       ``computeBoundingVolume()`` against its worked-out box, and its surface inside that box at
       random points; the ``distanceQuality`` of every shape, mesh distance field and BVH union;
       the capsule's sphere limit and Perlin's defaults; every analytic shape is a trivially
       copyable, non-polymorphic value type; the device ``signedDistance()`` and
       ``computeBoundingVolume()`` of every shape match the host.
   * - ``TestAnalyticShapeFamilies``, ``TestAnalyticShapeFamiliesDevice``
     - ``ConvexPolyhedronSDF``: the regular solids' counts, inradii and vertices, and the regular solids, a pyramid
       and a solid from planes against the convex hulls of hand-written vertices; ``BoxFrameSDF`` against the union
       of its twelve bars; ``QuadricSDF``, ``SolidAngleSDF`` and ``VesicaSDF`` against finely sampled outlines,
       ``HelixSDF`` against its sampled center line; ``SuperellipsoidSDF`` as a sphere, and a bound against its
       sampled surface; ``LatticeSDF`` on each surface and 1-Lipschitz; ``ProfileSDF`` turned and extruded as a
       cylinder, a sphere, a torus and a box, and a mixed outline against its densely sampled outline, with its
       rays against a bisection of the distance; every exact one a true signed distance
       function; the ray forms' spans against the values along random rays; the constructors' checks; and the
       device distances and crossings against the host.
   * - ``TestDCEL``, ``TestDCELDevice``
     - DCEL topology of a hardcoded tetrahedron (face/vertex/edge counts,
       half-edge pairing, unit normals, ``sanityCheck``); signed-distance
       correctness for ``FlatMeshSDF``; agreement between
       ``FlatMeshSDF`` (brute-force) and ``TriMeshSDF``
       (SIMD BVH); hand-built meshes whose half-edge loop does not close (a cycle that skips the
       first edge, an index past the end) rejected by ``reconcile()`` and reported by
       ``sanityCheck``, and a face with no half-edge or a vertex index past the end rejected by
       ``reconcile()``; ``soupToDCEL`` rejecting a face with fewer than three vertices or an
       out-of-range vertex index, and ``reconcilePairEdgesDCEL`` an out-of-range next edge;
       ``DCEL::FaceT`` point-in-face containment: the winding-number, crossing-number and
       subtended-angle algorithms, and their agreement on convex and concave (notched) polygons and on
       a non-axis-aligned plane; a small face far from the origin keeping its normal in single
       precision; ``DCEL::reconcile()`` after the vertices moved: ``MeshT::reconcile()``'s values byte
       for byte in a host pool on ten test meshes, a stretched cube's areas and normals, the host's
       values to within a margin after a device kernel moved the vertices (``[gpu]``), and the
       schedule's and the reconcile's aborts (frozen or wrong pool, broken topology, another mesh,
       coincident positions). ``TestDCELDevice`` holds the device query surface and ``DCEL::reconcile()``.
   * - ``TestSFC``
     - ``Morton``, ``Nested``, and ``Hilbert`` space-filling curves:
       encode/decode roundtrip across the full valid coordinate range,
       monotonicity along one axis, injectivity, ``ValidSpan`` boundary
       regression, and (for Hilbert) the consecutive-code adjacency property; ``computeBins``
       binning into cubic cells (a flat cloud keeps a thin slab of bins), and coincident points or a
       vanishing extent giving bin 0.
   * - ``TestTriangle``
     - ``Triangle``: face normal from vertex ordering, and
       signed-distance correctness for points closest to the face interior,
       an edge, and a vertex.
   * - ``TestPolygonSoup``
     - ``PolygonSoup``: named vertex and face properties (an unknown name throwing, a
       property of the wrong size rejected); ``clean()`` merging duplicate vertices, removing
       degenerate faces and repairing a T-junction, carrying the properties along (a merged vertex
       keeping the first one's values), and changing nothing when run again; an index out of range or
       a non-finite coordinate throwing ``ParseError``; face ``i`` and vertex ``i`` of a clean soup
       being face ``i`` and vertex ``i`` of its DCEL mesh; ``convertToDCEL`` of an unclean soup
       leaving the soup as it was; and ``convertToTriangles`` tagging each triangle with its face.
   * - ``TestFaceParts``
     - Parts files of faces picked by name: read with single ids, ranges and parts continued on further lines;
       written and read back the same; rejected at their line for a bad header, a bad id or range, a face out of
       range or in two parts, and a mesh whose faces changed (its fingerprint, which follows the face numbering and
       not the precision or the coordinates); and laid over a file's own groups.
   * - ``TestParser``
     - Cross-format parser behavior: binary STL (with per-facet color attributes), PLY and VTK
       fixtures reading the same mesh as their ASCII counterparts; missing, empty, truncated and
       corrupted files throwing ``ParseError`` with the file, line and reason; unused vertices being
       ignored; ``OnDefect::Warn`` loading inconsistently oriented and folded meshes with a warning
       (distances keep their magnitude), while a face that visits a vertex twice still throws; every
       reader returning a clean soup, and ``readIntoPolygonSoup`` choosing the reader by extension;
       PLY and VTK properties staying aligned with the face ids all three mesh SDFs report after a
       degenerate face and a duplicate vertex are removed, and a VTK array that cannot be aligned
       being dropped with a warning; the readers taking ``BVH::ConstructionOptions``
       building what the constructors build; and mesh distance functions and BVH unions refusing to
       build from no faces.
   * - ``TestMeshSDF``
     - The mesh distance functions, on a regular dodecahedron (20 vertices, 36 triangulated faces) read
       from disk in all four supported formats and on meshes built in code: identical topology/geometry
       across formats; ``MeshSDF`` and ``TriMeshSDF`` agreement with ``FlatMeshSDF`` for every
       ``BVH::Construction`` strategy; each method's ``BVH::ConstructionOptions`` leaf-size setting honored
       by both mesh SDFs (the defaults reproducing the constructors without options, and a zero setting
       rejected); signs on two concave meshes (an L-shaped prism and a box with a narrow notch, whose concave
       edges need both adjacent faces' normals) against an analytic inside test; ``getClosestFace`` on all
       three mesh SDFs naming a closest face (also on polygon faces); closest points and gradients against
       the unit cube's closed form and finite differences; a ``MeshSDF`` seeing its mesh flipped, or moved
       and refitted, after the build; the readers' mesh SDFs matching those built directly; moves, views and
       deep copies answering as the original; a BVH union nesting each mesh's BVH; and the constructors
       rejecting a mismatched pool or a zero leaf size.
   * - ``TestBVH``, ``TestBVHDevice``
     - ``BVH::PackedBVH::traverse`` (a nearest-point search with a visit callback and ``FarthestFirst``
       against brute force at K = 2, 4 and 8 and on a device against the host; with no bound every primitive
       once and ``AsStored`` in stored order; every compiled SIMD child-distance path agreeing; a NaN query
       coordinate reaching every primitive in an unbounded search at every ``K``, SIMD path or scalar;
       ``BVH::RayQuery`` entry distances against the unit cube's slab answers, including rays in a face's
       plane, along an edge and with -0 components, single-box and K-wide paths agreeing; rays that meet a
       box only along an edge entering it, on the host and on a device, which they would not without the
       slab test's widening; the nearest box a ray enters against brute force at K = 2, 4 and 8, and on a
       device; a missed box never entered under an infinite bound; the visit orders and both comparator
       forms; a visit callback accounting for whole subtrees and stopping the walk; a user query type with a
       composite key); ``traverse()`` visiting leaves in the order of a recursive depth-first search; a level
       resumed with exact distances never pruning a closer primitive; ``BVH::TreeBVH::traverse`` visiting
       every primitive once and passing an exception from a callback on to the caller; and a
       ``BVH::TreeBVH`` root that no ``shared_ptr`` owns, built both ways and traversed.
       ``TestBVHDevice`` holds the device cases of all the BVH files (closest faces, traversals, rays and
       refits on a device against the host).
   * - ``TestBVHBuild``
     - ``BVH::TreeBVH``/``BVH::PackedBVH`` ``signedDistance`` agreement with a brute-force scan across every
       partitioning strategy (top-down with the default, SAH and midpoint partitioners, bottom-up with
       Morton, Nested, and Hilbert space-filling curves); ``BVH::PackedBVH::build`` building the same tree as
       the named build for every ``BVH::Construction`` value, and rejecting a zero leaf setting; the direct
       builds (``buildBottomUp``, ``buildTopDown``, ``buildClusterSAH``) against brute force and against the
       builds through ``BVH::TreeBVH``, also over a ``uint32_t`` index into a caller's array, on
       degenerate-axis inputs and with every primitive in exactly one leaf; a partitioner that returns an
       empty partition rejected; every builder on a cluster of points with a subnormal extent; the bottom-up
       build at exact powers of ``K``, and its target leaf size choosing the fewest power-of-``K`` leaves;
       every ``BVH::TreeBVH`` node's box exactly the union of what it encloses, after both builds and after
       a refit; a large per-leaf build staying linear; and the default ``K`` and ``W``.
   * - ``TestBVHLayout``
     - Every ``BVH::PackedBVH`` box stored once (a 32-byte node at K = 4; any node's box, found through its
       box slot, equal to the union of its primitives or children; a refit through a copy seen by the
       original; deep and adopted copies keeping every box; the adopting constructor rejecting a box count
       that does not match the nodes); only interior nodes getting a SIMD child-box row; primitives stored
       inline; copies aliasing the pool and ``deepCopy()`` and ``rebasedView()`` making independent ones;
       the build-time checks: an adopted tree too deep for the host or device traversal stack at ``K`` = 2,
       4 and 16, every build of points crowding ever closer together within the device depth, and every kind
       of malformed node array (a leaf with no primitives among them), all rejected; a tree at the host
       depth limit, visited deepest first, filling the traversal stack to its last entry; and an empty BVH,
       whose ``getBoundingVolume()`` aborts.
   * - ``TestBVHRefit``
     - ``BVH::TreeBVH::refit``/``BVH::PackedBVH::refit`` keeping bounding volumes correct after a moving
       geometry (idempotent on an unchanged cloud, queries still matching a brute-force scan after
       displacement); ``BVH::refit`` through a ``BVH::RefitSchedule`` making every box exactly the union of
       what it encloses on a host pool (level by level on a device in ``TestBVHDevice``), and refusing a
       frozen pool, a schedule for another BVH (of the same size in the same pool too) and one from another
       pool.
   * - ``TestCSG``, ``TestCSGDevice``
     - ``SmoothMin``/``SmoothMax``/``ExpMin``/``ExpMax`` blending
       primitives, including far from the blend region;
       sharp and smooth ``Union``/``Intersection``/``Difference`` expressions compiled into a tape,
       against the formulas computed by hand, with both blend kinds; the boxes and distance qualities
       of combined expressions; a union of many objects with and without the tape's BVH, with an
       operand that is not a distance, and with unbounded operands; ``FiniteRepetition`` tiling,
       boundary clamping, and its value being the minimum over all copies, off-center and
       overlapping ones included. The BVH-accelerated
       ``BVHUnion``/``BVHSmoothUnion`` over spheres (against a brute-force scan,
       for every build strategy and blend, and with each method's leaf-size setting) and over
       translated
       ``TriMeshSDF`` objects, including a union of unions; primitives whose values are not
       distances keeping the union's sign; primitives with unbounded boxes (infinite cylinders and
       cones, alone and mixed with spheres) kept out of the BVH and matching brute force for every
       build strategy, through host-mirror, deep and nested copies; host-mirror and deep copies of a
       mesh union evaluated after the source pool is destroyed; device results of the unions
       against the host.
   * - ``TestTransform``
     - The point-map and value transforms of the expression builder (``Complement``, ``Translate``,
       ``Rotate`` about a coordinate axis and about any direction, ``Scale``, ``Offset``,
       ``Annular``, ``Blur``, ``Mollify``, ``Elongate``, ``Reflect``), compiled into a tape: each
       against its formula applied by hand and against an equivalent shape built directly; chains of
       maps folded into one; transformed boxes; and every rejected argument.
   * - ``TestTape``
     - ``Tape`` itself: a trivially copyable pool handle and a shape; every analytic shape
       evaluating exactly as the shape; a mesh distance field (all three kinds) unioned with a sphere
       equal to the smaller distance everywhere; a union of many objects of different types matching
       brute force with and without a BVH; user primitive types, including a BVH union and a tape
       inside a tape; a handle rebuilt from its layout, a view on a mirror and a deep copy; the
       recorded box and distance quality; an empty intersection inside a BVH union; the
       constructor rejecting an unknown primitive type, a mesh from another pool, and expressions
       that nest too deeply; and on a device, every primitive type and every operation, BVH unions
       with and without unbounded operands, calls nested to the limit, full value and point stacks,
       user primitive types and a tape inside a tape, each against the host; a user octahedron's
       exact values kept through rotation, translation and a BVH union; and a tape built directly in
       managed memory evaluated on the device through its own pool.
   * - ``TestThreads``
     - Using the library from several host threads: queries on a shared tape holding a mesh (distance,
       deciding leaf, first hit), on a shared mesh SDF, on shared point clouds and on a tape read from
       the ``.ebg`` language, each thread's answers equal to one thread's; and tapes and mesh SDFs
       built into one pool per thread from a shared expression and polygon soup, equal to a
       single-threaded build. Built by hand with ``-fsanitize=thread`` (no preset does it; run it under
       ``setarch -R`` where the kernel randomizes addresses too widely for ThreadSanitizer), it also checks
       that no query reads state another thread writes.
   * - ``TestTapeClosest``, ``TestTapeClosestDevice``
     - ``closestLeaf()``'s deciding leaf for a difference, a union (through the BVH and operand by
       operand) and an intersection against the brute-force choice, followed through smooth blends,
       blurs, maps and repetitions to the leaf and its local point, each occurrence of a shared shape
       numbered, a mesh leaf returned as a handle, a fused part as one leaf of a scene, and the device
       against the host. Labels: ``ExprIndex``'s node and leaf numbering against a hand-numbered expression,
       inherited and replaced labels, labeled maps kept as nodes, values unchanged by labels, the label of
       the leaf ``closestLeaf()`` and a ray hit report (also after ``deepCopy()``, and on the device),
       and the rejected empty name and numbers out of range.
   * - ``TestTapeSurfaces``, ``TestTapeSurfacesDevice``
     - ``closestSurface()`` against brute force: a sphere cloud's sphere by cloud index, a BVH union's and a
       smooth union's member in the order given (and a reordered storage mapped back), a union of several
       types type by type with an unbounded member, a union of clouds through its first surfaces, a tape
       drilling into a cloud leaf with the surfaces numbered across the scene (and ``ExprIndex`` agreeing,
       and after ``deepCopy()``), a tape without a container where a surface is its leaf, a tape inside a
       tape drilled down to the sphere; numbers out of range rejected; and the device against the host.
   * - ``TestSurfaceParts``, ``TestSurfacePartsDevice``
     - Each built-in shape's parts at points beside each face (a box's six, a cylinder's side and caps, a
       polygon prism's sides in turn around the axis, ...), a mesh's part as the face a point is beside for all
       three mesh distance fields, OBJ groups and every STL solid kept as face groups, ``SurfaceLabel(mesh, groups)``
       numbered by ``ExprIndex`` and reported by a tape's ``closestSurface()`` and ``firstSurface()`` (a face
       in no group keeping the leaf's label; also after ``deepCopy()``), the free ``closestSurface()`` and
       ``firstSurface()`` on a box and a union of boxes, the rejected groups and numbers, and the device
       against the host.
   * - ``TestRegions``, ``TestRegionsDevice``
     - ``Overlay()`` and ``MaterialLabel()``: the regions (the background first, then the operands in priority
       order), their materials and groups in ``ExprIndex`` against a hand-numbered expression, nested
       Overlays flattened with default materials, maps and masks keeping the regions (a mask's leaves in
       none), a tape's value as the whole object, and the rejected placements of a partition or a material.
       A tape's ``region()`` and ``signedDistance(p, region)`` against the regions' solids by hand on a grid
       (exactly one region's function negative, the values the formula's; nested Overlays, maps and masks;
       also after ``deepCopy()``), the leaves numbered as without regions, and an object with no Overlay; no
       sheet of zeros on a mask's face. ``closestSurface(p, region)``'s surface and its two sides (an interface
       from both regions, a triple point, a mask's cut with its label); ``DomainSetup``'s subdomains and the roles for three
       solvers, a subdomain's function and surface, and the rejected subdomains; a ``Domain``'s labels on a grid (the
       region's subdomain or excluded, exactly one function negative, ``signedDistances()`` equal to each label's
       ``signedDistance()``, the excluded regions' the negative of all subdomains'), opposite signs across an
       interface and a boundary with the excluded regions, and the labels at a triple line. ``firstRegionChange()`` along rays and steps at
       the spheres' exact crossings (the regions left and entered, the leaf, the normal, a cut face's label, from
       inside a region), and ``firstSurface()`` into and out of a subdomain of visible regions. The pairs of regions
       each surface may separate (``getSidesOfLeaf()``, ``getInterfaces()``); ``DomainSetup``'s surface groups and
       ``SurfaceSelector`` grouping the cable's surfaces for an electrostatic and a flow solver (pieces, labels,
       interfaces, regions, materials), a ``SurfaceGroups`` built from them answering the same, no limit on groups, and the
       rejected groups; the region queries, and a ``Domain`` (with its tape) taken by a kernel (each
       subdomain's function, surface, role and boundary condition, the label and every label's function), on the
       device against the host; the pieces an
       object has and may have, and surface groups' coverage of them; ``RegionView``'s highlights, hidden surface groups and
       section regions; ``checkLabels()`` proving labels, regions and materials lost (covered, cut away, buried
       under later regions, outside a mask), and leaving unproved what it cannot prove.
   * - ``TestRegionViews``
     - Viewing regions: ``RegionView``'s surfaces along a ray (internal ones and hidden regions included) and its
       whole object; the renderer's cut faces, surfaces seen through and translucent layers of a view of regions,
       and what its region settings show; and ``regionNeighborhood()`` keeping the regions given and those whose
       boxes meet theirs, with their signs, surfaces and setups.
   * - ``TestConnectedComponents``
     - ``connectedComponents()`` against models whose components are known: a hollow shell's cavity (an enclosed
       component of the outside, its volume, box, seed and neighbors, ``componentAt()``, the default box), two
       spheres overlapping and apart (one solid, two regions, the regions grouped), a bar cut into three by a
       difference, a neck below and above the resolution, a domain's subdomains and excluded regions, an unbounded
       object in a box given, and the rejected inputs (a value that is not a distance, a resolution of zero, an
       unbounded box, groups of the wrong count).
   * - ``TestLanguage``, ``TestLanguageDevice``
     - The ``.ebg`` language: every built-in shape and operation against the same expression built in C++ (equal
       distances on a grid), arithmetic, params and overrides, regions, materials, labels and part names in the index,
       domains (subdomains with properties merged from materials, selectors against the C++ selectors, a domain built
       for the tape), couplings, a domain's completeness (and at a resolution, its warnings of a subdomain in two pieces
       and of an enclosed cavity), a setup including its model and a mesh read once, errors at their line and column
       (all reported, none aborting, the library's own value checks included), the printer's canonical form (idempotent,
       the same model) and a table of properties read on a device.
   * - ``TestLanguageEdit``
     - Edits of a model's text: a param, an argument given, left out or of the shape below the call, a named value
       edited where it is defined, a shape added into an overlay, a combination or a plain object, a node wrapped and
       taken out (a combination left with one operand becoming it), names that cannot be new refused, and a region,
       a material and a surface group renamed in their selectors, subdomains, couplings and colors; each result read
       again. The table of built-ins: one entry per name, and the signature the reader quotes from it.
   * - ``TestStudioWriter``
     - ebgstudio's writer of the viewer's edits: a clicked surface named and written by its label, a renamed group
       keeping its comment and properties, a new domain appended (under a name asked for, or given beforehand and kept
       apart from the model's names), undo and redo, and no write over a file changed
       on disk.
   * - ``TestFused``, ``TestFusedDevice``
     - The fused operations (``Fused::``): every one a trivially copyable shape, and a pool handle
       exactly when an operand lives in a pool; each against its formula applied by hand, a blur and
       a mollification leaving a plane as it is; a finite repetition equal to the minimum over all
       its copies, off-center and overlapping ones included; each composition equal to a ``Tape`` of
       the same expression to rounding; boxes equal to the builder's and distance qualities at least as
       cautious; a composition of mesh distance fields through a host mirror, a deep copy and a node
       rebuilt from its layout; a fused shape as a tape primitive and as a BVH union's primitive; on
       a device, an analytic composition and a drilled mesh against the host; and every rejected
       argument, operands from different pools included.
   * - ``TestRayAnalytic``
     - The ray queries of analytic shapes: each analytic ray form against its crossing worked by hand
       and against the march on random rays, a small ball and a thin cylinder far from the ray's start;
       a tube's two spans against its values along the ray; segments (zero length, a crossing at the
       start, the sign shortcut); a march out of steps reported as unresolved; and on a device, the ray
       forms, the march and the crossings without normals against the host.
   * - ``TestRayMesh``, ``TestRayMeshDevice``
     - The ray queries of mesh SDFs: the unit cube as a ``TriMeshSDF``, a ``MeshSDF`` and a
       ``FlatMeshSDF`` against a slab test (axis-aligned and diagonal rays, rays through a face
       diagonal, an edge and a corner, from inside, in a face's plane, misses, an interval stopping
       short, a crossing at ``t = 0`` and stepping off it), with the face and normal, and on 2,000
       random rays (the triangles at two leaf widths); ``intersects()`` agreeing with ``firstHit()`` on
       unbounded rays that enter a tetrahedron's leaf boxes and miss; a sliver face not crossed beyond
       its ends; no ray slipping between the faces of a fine mesh far from the origin, aimed at its
       edges and corners; a segment leaving an open mesh through its hole crossing nothing; and on a
       device, the three mesh SDFs against the host.
   * - ``TestRayCSG``
     - The ray queries of compositions: the ray-form traits; a composition of the shapes with ray forms
       traced exactly, in a tape and fused; a fused and a taped composition traced (and marched on
       request) to crossings worked by hand, with the tape's deciding leaf; a marched ball in
       differences, fused and in a tape, evaluated only where the box leaves the difference open and
       only up to its first crossing; span lists united, intersected and complemented against the sets
       of points they cover; fused compositions and tapes (a BVH union, a difference, a complement,
       affine maps) against their values sampled along rays from outside and inside, through a deep copy
       and a view; smooth unions and intersections; a row of balls with more spans than a list holds,
       from starts along it; sibling BVH unions naming the leaf each ray hits; the three mesh SDFs, a
       shape with only ``firstHit()`` and a marched offset inside differences, and a mesh in a tape;
       ``firstCrossing()`` on every kind of shape; an operand that never decides reported as
       unresolved; a BVH union's hit naming its member; and on a device, a fused composition, two tapes
       (one with a BVH union and a difference), a mesh in a fused difference, a marched shell and a
       smooth union against the host.
   * - ``TestRayOffsets``
     - The ray queries of offsets and shells: of a sphere, box, capsule, plane, infinite cylinder and a
       scaled ball, fused and in a tape, and of the three mesh SDFs (the unit cube grown, shrunk and as
       a wall, from outside, from inside it and toward a corner), against crossings and normals worked
       by hand, and a shell of a shell marched; and on a device, offsets and shells of the meshes and of
       a scaled box, fused and in tapes, against the host.
   * - ``TestIncludeFused``, ``TestIncludeBVHUnion``
     - A file that includes only the shapes and ``EBGeometry_Fused.hpp`` (or ``EBGeometry_BVHUnion.hpp``)
       sees the ray forms of the fused compositions, the BVH unions and the offsets, so ``firstHit()`` traces
       them exactly, as in every other file.
   * - ``TestRender``
     - The renderer: ``Camera::fit`` and ``Camera::lookAt`` placing the eye; a sphere covering the
       pixels whose rays meet it (against the closed form); a hole seen from inside drawn grayer and
       darker and the camera reported inside, an open mesh seen through its opening tinted red, the floor under a
       box given for it; coloring by primitive telling two leaves apart; the section plane
       removing one side and showing the cut face; a ray-traced mesh cube cut by the plane drawn as the
       closed-form box is; a canceled render stopping before any row;
       faces lying on the bounding box seen from outside; an orthographic camera showing a sphere as a disc of its radius; the near clip, and the viewer's steps of it;
       ``Camera::fit`` from named views, straight along the up axis too; ``toCode()`` writing the changed fields; the
       section plane's contour, sheet and lines of equal distance, within the box only; ``writeImage()``
       writing a binary PPM;
       ``view()`` returning at once with ``--no-view``, the pool left unfrozen; and the rejected
       settings and cameras.
   * - ``TestRenderShading``
     - The renderer's shading: a table color replacing the palette's for its primitive only; coloring by
       normal; the light, ambient, highlight and background settings (an unlit surface black, a background of
       the color set); the fill light lighting what the light leaves dark and not the floor; the shoulder
       rolling bright surfaces off towards white; the floor's checkerboard off and resized, a shadow-only
       floor, a grid floor and a mirror floor; a gradient backdrop and a vignette; a larger light softening
       the shadow; every look's name, backdrop and floor, with the section plane's lines of equal distance
       standing out on each; and the section plane's grid lines at whole multiples of their spacing, within the box,
       with the plane's directions (``sectionAxes()``).
   * - ``TestRenderDevice``
     - Device renders of a tape against the host's: shaded, with an orthographic camera, a near clip
       and colors set, in the depth and x-ray views and with a hidden primitive; the cost view; and a
       canceled device render skipping its pixels' work. Of a view of regions: cut, filled and translucent.
   * - ``TestExplodedView``
     - The viewer's exploded view of regions: its value against the closed form of two moved balls, the region
       and the point moved back, a nested region moved out leaving its bore, a hidden region not drawn, the regions'
       boxes from the expression, and a device render against the host's.
   * - ``TestViewerCore``
     - The viewer without a window (``Render::Viewer``), driven by input events: a preview, then the refined frame;
       a drag orbiting the camera (as far on a high-DPI display), a middle drag panning, the wheel zooming; the
       section plane's keys; a click picking, Shift and two clicks measuring, a right click probing; the panel's
       region boxes, a surface group named and a pick added to it; ``replace()`` keeping the camera, the plane and
       the hidden regions; Escape closing.
   * - ``TestFunctionQueries``
     - ``approximateBoundingVolumeOctree`` against an independent recursive subdivision of
       a sphere, a box and a torus, the bound tightening with depth, the maximal-box fallback for an
       empty, inverted or missed initial box, a depth beyond ``MaxOctreeDepth`` rejected, and the
       same box from a shape, a tape and a lambda;
       ``normal`` against a sphere's exact normal; and both on a device.
   * - ``TestTriangleSoA``
     - ``TriangleSoAT``: ``signedDistance`` agreement with the minimum over the individual
       packed ``Triangle`` instances (including padding when fewer than ``W`` triangles are
       packed), per-lane ``signedDistances`` consistency, a zero normal giving a negative distance
       on the SIMD and scalar paths alike at ``W`` = 4, 8 and 16, and bounding-volume construction
       from the packed data; ``TriangleAoSoA``: closest-triangle face-id retrieval
       (``signedDistance(point, uint32_t&)``) and per-lane ``getFaceId`` with padding.
   * - ``TestPointSoA``
     - ``PointSoAT``: minimum and maximum distances and per-lane distances against the
       closest and farthest packed point, unaffected by padding, for ``W`` = 4 and 8; the bounding
       volume of the packed points; the default width; and rejection of a bad count or a null array.
   * - ``TestPointAoSoA``
     - ``PointAoSoA``: distances agreeing exactly with a plain ``PointSoAT``, per-lane
       point ids with padding and the valid-point count, the bounding volume, the default width,
       rejection of bad input, and the device query surface against the host.
   * - ``TestPointCloud``
     - ``PointCloud::Hit`` (a default one is a miss, unlike cloud index 0), ``PointCloud::KBest``
       (order, ties, the excluded point, the pruning bound), and the brute-force references against
       an independent scan, including self-queries, fewer points than requested, and an empty cloud.
   * - ``TestPointCloudBVH``
     - ``PointCloudBVH``: nearest-neighbor, k-nearest-neighbor, all-points and
       closest-point queries against brute force, edge cases (padded lanes reported once even when
       ``k`` exceeds the cloud), ``rebasedView``/``deepCopy``, device queries against the host,
       ``build()`` in device-accessible memory giving the host's tree array for array (over leaf
       sizes, branching factors, widths and skewed clouds), positions read through a source,
       ``rebuild()`` on a frozen pool (the tree of a fresh build, nothing reserved, the least
       balanced cloud included), a device-memory build queried on the device and mirrored back, a
       cloud made against its Morton cuts kept within the device depth and queried against brute
       force, and rejection of a cloud it cannot index, a zero leaf size, a rebuild without room, or a rebase
       onto a pool that is not its own.
       The query functors it shares with ``TestPointCloudHashGrid`` are in
       :file:`Tests/TestPointCloudQueries.hpp`.
   * - ``TestPointCloudHashGrid``
     - ``PointCloudHashGrid``: the same queries against brute force, edge cases (far
       queries, a lattice where many points tie on cell faces, a cloud far from the origin where the
       stopping rule's rounding slack is tightest, extreme cell sizes),
       ``rebasedView``/``deepCopy``, device queries against the host, ``build`` in device-accessible
       memory answering every query exactly like the host's grid (uniform, clustered, flat and coincident
       clouds, zero to three points, several cell sizes) and on a device from device memory, positions read
       through a source (separate arrays in another precision, ``FromArray``), ``rebuild`` matching a fresh
       build on a frozen pool (more, moved, fewer and no points) and coarsening its cells when its box needs
       more than it has, and rejection of a cloud it cannot index, a non-positive target occupancy, a rebuild
       past its room, or a rebase onto an unrelated pool.
   * - ``TestSphereCloudBVH``, ``TestSphereCloudBVHDevice``
     - ``SphereCloudBVH`` and its leaf group ``SphereAoSoA``: the signed distance and the closest sphere
       against brute force (inside and outside the spheres), ties to the lower index, radius-0 spheres against
       ``PointCloudBVH``, an empty cloud, the box, the same tree from centers and radii kept apart, ``rebuild()``
       on a frozen pool (the tree of a fresh build, nothing reserved), ``rebasedView``/``deepCopy``, device
       queries against the host, a device-memory build giving the host's tree, rays (``firstHit()`` and ``spans()``
       against a brute-force union of the spheres' intervals, from outside and inside, one sphere against
       ``SphereSDF``, on device against the host), the layout round trip, a tape holding a cloud, and rejection
       of a negative or non-finite radius, a non-finite center, mismatched centers and radii, and a rebuild
       without room.
   * - ``TestRandom``
     - ``Random::samplePoints``: count, unit-cube range, reproducibility, coordinate draw order, and
       an empty result for a zero count.
   * - ``TestSimpleTimer``
     - ``SimpleTimer``: near-zero elapsed time on construction, measured duration against a
       requested sleep, restart-on-``start()`` semantics, and relative ordering of two
       different sleep durations.

``Tests/InstantiateAll.cpp`` is not itself a test binary and does not appear in the table
above: it is a compile-only target (built by ``cmake --build``, but never run by ``ctest``)
that explicitly instantiates every public class template for both ``float`` and ``double``.
Its purpose is to give ``clang-tidy`` and the project's warning set (in particular
``-Wdouble-promotion``) something to analyze for both precisions, regardless of what the
Catch2 tests above happen to exercise -- ``float`` support would otherwise only be checked
by whichever public classes a test happens to instantiate. See
:ref:`Chap:ContributionGuidelines` for when to add a new class to it.

.. note::

   All of the mesh- and BVH-related tests above rely on the sign convention (negative inside,
   positive outside) and face-normal computation described in :ref:`Chap:GeometryRepresentations`
   and :ref:`Chap:DCEL` -- see those pages rather than this one for the convention itself.

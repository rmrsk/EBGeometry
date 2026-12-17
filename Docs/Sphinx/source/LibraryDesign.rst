.. _Chap:LibraryDesign:

Library design
==============

The ideas in the Geometry part are independent of any code. This page says how EBGeometry implements them: the
handful of decisions that shape every class, one per section, each with the pages that document the calls. Read it
once before the API pages; it explains why the calls look the way they do.

.. contents:: On this page
   :local:
   :depth: 1

Header-only, and templated on the precision
-------------------------------------------

EBGeometry is a set of C++17 headers with no dependencies: ``#include <EBGeometry.hpp>`` gives all of it (the reader of
``.ebg`` models is ``#include <Source/EBGeometry_Language.hpp>``), and there is nothing to build or link. Nearly every
class and function is a template on a floating-point type ``T``, ``float`` or ``double``. Precision is a compile-time
choice: the library has no "current" precision at run time, and nothing dispatches on it. A program picks ``T`` once,
usually from a define its build system sets. See :ref:`Chap:Building` and :ref:`Sec:ChoosingPrecision`.

Shapes are trivially copyable values
------------------------------------

A shape is anything with a signed distance at a point and a bounding box. The analytic shapes, the mesh distance
functions, fused compositions, BVH unions and tapes are all plain, trivially copyable value types with no virtual
functions: copying one copies a few bytes, and the copy can be handed to a GPU kernel by value and evaluated there.
Your own shape joins them by being trivially copyable and having the same two functions. See :ref:`Chap:ImplemCSG` (the analytic shapes and the
shape protocol) and :ref:`Chap:ExampleCustomShape`.

Topology follows the same rule. The half-edges, faces and vertices of a mesh refer to each other by index into the
mesh's own arrays, never by pointer, so they too are trivially copyable, and a call that needs to follow a reference
takes the mesh as an argument (``face.signedDistance(point, mesh)``). See :ref:`Chap:ImplemDCEL`.

Objects own no memory: pools and handles
----------------------------------------

A structure with variable-size data (a mesh, a BVH, a tape, a point cloud) keeps that data in a
`Pool <doxygen/html/classEBGeometry_1_1Pool.html>`__, one block of memory, and the object itself holds only offsets
into it. Such an object is a *handle*: it derives from ``PoolHandle``, which records where the pool is, and copying it
copies the offsets, not the data. Nothing is reference-counted, so **the pool must outlive every object built in it**
and every copy of one. Because the object stores offsets, not pointers, the same bytes are valid wherever the pool
is: a pool copied whole to a GPU (``Pool::mirror()``) is read there through ``rebasedView()``, a view of the same
object onto the copy. ``deepCopy()`` makes an independent copy in another pool. See :ref:`Chap:MemoryModel`.

Composition, two ways
---------------------

A composition of shapes (unions, differences, blends, transforms) is described with an expression builder (``Expr``,
``Union``, ``Translate`` and the rest) and then made into a shape in one of two ways:

* **At run time, as a tape.** ``Tape`` compiles the expression into a program over arrays of primitives, stored in a
  pool, and evaluates it without recursion, function pointers or virtual calls, so it runs on a GPU. A tape can be
  built from anything known only when the program runs: a file, a user's input, a model in the ``.ebg`` language.
* **At compile time, fused.** The ``Fused::`` functions build the same composition as a type whose evaluation the
  compiler inlines, as code written by hand would be. The structure must be known when the program is compiled.

Both take each operation's arithmetic from one place, so a tape and a fused composition of the same expression give
the same values. See :ref:`Chap:Tape`, :ref:`Sec:Tape` and :ref:`Sec:Fused`, and :ref:`Chap:ExampleFusedCSG`.

One acceleration structure, packed
----------------------------------

The closest face of a mesh, the closest object in a union of many, and the closest point of a cloud are the same
question: the closest of :math:`N` things. EBGeometry answers them all with one bounding volume hierarchy, which
replaces a scan of all :math:`N` with a traversal that rules most of them out. The hierarchy is built (by the surface
area heuristic, clustered, or along a Morton or Hilbert curve) into a ``PackedBVH``: a flat array of nodes
in a pool, each with any number of children (the branching factor ``K``), referred to by index rather than by
pointer, so it is a handle like any other and can be refitted in place when its primitives move. See
:ref:`Chap:ImplemBVH` and :ref:`Chap:ImplemBVHTraversal`.

SIMD layouts
------------

Where a query tests many small things at once, the data is stored as a structure of arrays, one array per
coordinate, so that one instruction tests several of them: the triangles at a mesh BVH's leaves and the points at a
cloud's leaves, in groups of a fixed width ``W`` (an array of structures of arrays), and the bounding boxes of a BVH
node's ``K`` children. The instructions are chosen when a file is
compiled, from the compiler's SIMD flags (SSE4.1, AVX and AVX-512 on x86-64, NEON on aarch64), never at run time;
everything else is scalar code. The defaults of ``K`` and ``W`` are the same in every build, so one type means the same
thing on the host and on a device. See :ref:`Chap:SIMDClasses` and :ref:`Sec:DefaultKW`.

One code for the host and the device
------------------------------------

Every query is marked to compile for both the host and a GPU, and a CUDA or HIP compiler builds it for the device
with no flags of its own. A query over many inputs is written once, as a small trivially copyable functor, and run by
``GPU::transform()``: in a kernel in a CUDA or HIP build, in a host loop otherwise. The geometry reaches the device by
mirroring its pool and taking a ``rebasedView()`` onto the mirror. The library's own device-callable basics
(``Math::min``, ``Math::max``, ``Limits``, ``Array``) replace the standard library's where a device cannot call it.
See :ref:`Chap:RunningOnGPU`, :ref:`Sec:WritingDeviceCode` and :ref:`Sec:ExamplesGPU`.

Queries are reentrant, builds are not
-------------------------------------

A query is a ``const`` call that keeps its working state on the calling thread's stack and changes nothing, so any
number of host threads (or GPU threads) may query the same object at once. Building, refitting and anything else that
writes to a pool is not safe to run alongside queries or other writes to the same pool. The rule is: build first,
then query from as many threads as you like. The library starts no threads of its own, except in the renderer and the
viewer. See :ref:`Chap:ThreadSafety`.

Errors
------

Three kinds of check, each for one job:

* ``static_assert`` rejects, when a program is compiled, a template used with parameters it does not support.
* ``EBGEOMETRY_REQUIRE`` is always on and checks what a caller controls, once, when an object is built (its
  arguments, its sizes, its memory resource). A failed check stops the program with a message naming the class.
* ``EBGEOMETRY_EXPECT`` checks the library's internal invariants, including on hot paths. It is off unless the build
  turns it on, which a debug build of a program using EBGeometry should.

The file readers never stop the program: a file that cannot be read, or a mesh that cannot be made into a surface,
throws ``Parser::ParseError`` with the file, the line and the reason, and a model in the ``.ebg`` language with
errors throws ``Language::Error`` with all of them. See :ref:`Chap:ConfigurationOptions`, :ref:`Chap:Parsers` and
:ref:`Chap:ImplemLanguage`.

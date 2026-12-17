.. _Chap:Overview:

Overview
========

EBGeometry answers spatial queries on geometry, on the host and on a device. A mesh, an analytic shape, a
composition of thousands of objects and a cloud of particles are kinds of geometry; how far away, which part is
closest, where a ray meets it and what lies nearest are kinds of queries. The library is the table of which
queries each kind of geometry answers, the acceleration structures that make them fast, and the memory model
that lets the same query run on a GPU.

Geometry and queries
--------------------

.. list-table::
   :header-rows: 1
   :stub-columns: 1
   :widths: 22 22 22 20 14

   * -
     - Distance and inside
     - Closest
     - Rays
     - Neighbors
   * - Analytic shapes
     - signed distance
     - the surface
     - yes
     - --
   * - Meshes
     - signed distance
     - the face
     - yes
     - --
   * - Compositions (CSG, regions)
     - signed distance, plus the region at a point
     - the leaf and the surface, with the regions on its sides
     - yes, plus where the region changes
     - --
   * - Sphere clouds
     - signed distance (a shape)
     - the sphere and its surface
     - yes
     - contacts within a gap
   * - Point clouds
     - unsigned distance to the nearest point
     - the k nearest points to any point
     - --
     - each point's k nearest other points

The rows are described in :ref:`Sec:OverviewGeometry`, the columns in :ref:`Chap:Queries`.

Several cells are the same question asked of different geometry:

* **A nearest neighbor is a closest-point query on a set of points.** A point cloud has no surface and no
  inside, so its distance is unsigned and its closest part is a point, but the query is the one a mesh
  answers with its closest face.
* **A sphere cloud is both a cloud and a shape.** Give each point a radius and the cloud has a surface, an
  inside and a signed distance: it composes, ray traces and renders like any shape, and it still answers the
  cloud's own question, which spheres touch which.
* **Every shape answers every point and ray query.** A composition of meshes, analytic shapes and sphere
  clouds is itself a shape, so a query written for one kind of geometry runs on all of them.

The empty cells are choices, not missing pieces of one design:

* **No rays against a point cloud.** A point has no extent, so a ray almost surely misses every point of a
  cloud. Give the points a radius and trace the sphere cloud instead.
* **No neighbor searches on a mesh or a composition.** Their parts are faces and leaves, found through the
  closest query; neighbor searches are for discrete sets of particles.
* **No search within a radius on a point cloud.** A point cloud answers for the k nearest; a sphere cloud
  finds the spheres within a gap of a sphere.

.. _Sec:OverviewGeometry:

The two parts
-------------

The rest of this guide's account of the library follows the table, in two parts.

* **Geometry**: the ideas, independent of any code. A shape is anything with a signed value at a point and a bounding
  box (:ref:`Chap:GeometryRepresentations`): analytic shapes and your own, meshes (:ref:`Chap:Meshes`), clouds of
  points and spheres (:ref:`Chap:PointCloud`), and compositions of all of them (:ref:`Chap:ConstructiveSolidGeometry`).
  Regions and materials (:ref:`Chap:Regions`) are a layer of meaning on that geometry: what a part of it is, and what a
  solver does with it. Bounding volume hierarchies (:ref:`Chap:BVH`) and uniform grids (:ref:`Chap:CloudSearch`) rule
  out most of the geometry without measuring the distance to it. Then what can be asked of it
  (:ref:`Chap:Queries`), from the value at a point to a ray's first crossing (:ref:`Chap:Rays`) and a picture made of
  many rays (:ref:`Chap:Rendering`).
* **The library**: how EBGeometry implements them. :ref:`Chap:LibraryDesign` first, then the classes and calls of
  each component, and where they run: memory pools copied whole to a GPU (:ref:`Chap:MemoryModel`), and the queries
  run there (:ref:`Chap:RunningOnGPU`).

The :ref:`Chap:Glossary` defines the
words these pages give a meaning of their own.

Finding a call by task
----------------------

``#include <EBGeometry.hpp>`` gives all of the library, in the namespace ``EBGeometry``, except the reader of
``.ebg`` models, which is ``#include <Source/EBGeometry_Language.hpp>``.

.. list-table::
   :header-rows: 1
   :widths: 40 60

   * - To
     - Read
   * - see how the library is built, and why its calls look the way they do
     - :ref:`Chap:LibraryDesign`
   * - keep geometry in memory that can be copied to a GPU
     - :ref:`Chap:MemoryModel`, :ref:`Chap:RunningOnGPU`
   * - work with points and vectors
     - :ref:`Chap:Vector`
   * - read a mesh from a file, and query it
     - :ref:`Chap:Parsers`, :ref:`Chap:ImplemMeshSDF`, :ref:`Chap:ImplemDCEL`
   * - build a BVH over your own primitives, and search it
     - :ref:`Chap:ImplemBVH`, :ref:`Chap:ImplemBVHTraversal`
   * - find nearest neighbors in a cloud of points or spheres
     - :ref:`Chap:ImplemPointCloud`
   * - use analytic shapes, compose them, and compile a composition
     - :ref:`Chap:ImplemCSG`, :ref:`Chap:Tape`
   * - find which part of a composition decides its value, and label surfaces
     - :ref:`Chap:LeavesAndSurfaces`
   * - build objects of several materials, and the domains a solver computes in
     - :ref:`Chap:ImplemRegions`
   * - read models written in the ``.ebg`` language
     - :ref:`Chap:ImplemLanguage`
   * - trace rays and particles' steps through a shape
     - :ref:`Chap:ImplemRays`
   * - render a shape, and look at it in a window
     - :ref:`Chap:ImplemRender`, :ref:`Chap:Viewer`
   * - estimate a bounding box, or a normal, of any function
     - :ref:`Chap:ImplemOctree`
   * - see what runs with SIMD instructions
     - :ref:`Chap:SIMDClasses`
   * - query from several threads
     - :ref:`Chap:ThreadSafety`

The namespaces follow the components: ``DCEL``, ``BVH``, ``Fused``, ``PointCloud``, ``SphereCloud``,
``TapeFeature``, ``GPU``, ``Render``, ``SFC``, ``Parser`` and ``Language``. The Doxygen reference
(`EBGeometry <doxygen/html/namespaceEBGeometry.html>`__) lists every class and function.

Design choices
--------------

How the library implements these ideas (header-only and templated on the precision, shapes as trivially copyable
values, pools and handles, composition at run time or at compile time, one packed acceleration structure, SIMD
layouts, one code for the host and the device, reentrant queries, and its checks) is the subject of
:ref:`Chap:LibraryDesign`, the first page of the library's part.

.. _Sec:HowItCompares:

How it compares
---------------

EBGeometry overlaps with several excellent libraries:
`TriangleMeshDistance <https://github.com/InteractiveComputerGraphics/TriangleMeshDistance>`__ and
`fcpw <https://github.com/rohan-sawhney/fcpw>`__ for mesh distances, `libfive <https://libfive.com>`__ for functional
solid modeling, `nanoflann <https://github.com/jlblancoc/nanoflann>`__ for neighbor search,
`Embree <https://www.embree.org>`__ and `OptiX <https://developer.nvidia.com/rtx/ray-tracing/optix>`__ for ray tracing,
and `CGAL <https://www.cgal.org>`__ for exact computational geometry. What it adds is the combination: every kind of
geometry, composed freely, queried the same way on CPUs and GPUs, from one header.
`EBGeometry-benchmarks <https://github.com/EBGeometry/EBGeometry-benchmarks>`__ measures it beside several of them.

EBGeometry was written for embedded-boundary codes; :ref:`Chap:Integrations` shows how to couple it to one. It is
general-purpose.

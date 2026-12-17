.. _Chap:LeavesAndSurfaces:

Leaves, surfaces and labels
===========================

This page gives the calls that say which part of a composition decides its value at a point: the deciding leaf,
the surface inside a collection, the part of a shape, and their labels. :ref:`Chap:DecidingLeaf` explains the ideas
(why the deciding leaf is not the nearest primitive, and how each operation passes it on); read it first.

Asking for it
-------------

``closestLeaf(p)`` is a member of the
`Tape <doxygen/html/classEBGeometry_1_1Tape.html>`__ and returns a
`LeafRef <doxygen/html/structEBGeometry_1_1LeafRef.html>`__:

* ``m_leaf``: the leaf's number. The leaves are numbered in the order they appear in the expression,
  depth first, counting each occurrence, so a shape used twice is two leaves. In
  ``Difference(Intersection(cube, ball), Union(drills))`` the cube is leaf 0, the ball leaf 1 and the
  three drills leaves 2 to 4. The number is the one to index a table of your own with: materials,
  boundary conditions, colors. It is ``LeafRef::None`` when the query names no leaf, so check it
  before indexing.
* ``m_type`` and ``m_index``: which of the tape's primitive types the leaf is, and which primitive of that
  type. They are what the accessors below use; most programs need not read them directly.
* ``m_localPoint``: the point in the primitive's own frame, after the translations, rotations, scalings,
  reflections, elongations and repetitions above the leaf. This is where the primitive itself can be
  queried.

The tape also returns the primitive the reference names:

* ``isPrimitive<P>(ref)`` says whether the leaf is a ``P``. ``P`` must be one of the tape's primitive
  types; any other type is a compile error.
* ``primitive<P>(ref)`` returns it by value: the shape itself, or for a primitive that lives in a pool (a
  mesh distance field, a BVH union, a nested tape) a handle that resolves against the same pool as the
  tape, or the same mirror of it on a device.
* ``visitPrimitive(ref, f)`` calls ``f`` with the primitive whatever its type, as ``primitive<P>()``
  returns it. In host code a generic lambda will do; in a CUDA or HIP translation unit, pass a functor
  whose call operator is ``EBGEOMETRY_HOST_DEVICE``, since the device compiler treats a lambda's call
  operator as host code there.

A mesh is one leaf. To tell its faces apart, ask the mesh itself for its closest face at the local
point:

.. code-block:: c++

   using Mesh = TriMeshSDF<T, BVH::DefaultBranchingRatio<T>(), TriangleSoA::DefaultWidth<T>()>;

   const LeafRef<T> ref = tape.closestLeaf(p);

   if (ref.m_leaf != LeafRef<T>::None && tape.isPrimitive<Mesh>(ref)) {
     const Mesh     mesh = tape.primitive<Mesh>(ref);
     const uint32_t face = mesh.getClosestFace(ref.m_localPoint).faceId;   // the face's position in the file
   }

The local point matters here: the mesh was translated, rotated or scaled into place in the expression,
and its own BVH knows only the mesh's own coordinates. A nested tape is asked the same way, for its own
deciding leaf at the local point.

.. _Sec:Surfaces:

Surfaces: inside a union or a nested tape
-----------------------------------------

A leaf can hold many things: a ``BVHUnion`` many objects, a tape listed as a primitive its own leaves.
``closestLeaf(p)`` names the leaf; ``closestSurface(p)`` goes on into it and names the member whose surface
decides the value there, at any depth (a member of a union inside a nested tape). It returns a
`SurfaceRef <doxygen/html/structEBGeometry_1_1SurfaceRef.html>`__:

* ``m_surface``: the surface, numbered across the whole scene. Each leaf covers a contiguous range of
  surface numbers, in leaf order: one surface for a leaf that is one shape, and for a collection one per
  member, in the collection's own order (a union's members in the order its constructor was given them).
  ``getFirstSurface(leaf)`` is where a leaf's range starts, so data of your own per member is an array
  indexed by ``m_surface - getFirstSurface(m_leaf)``: no member needs a label.
* ``m_leaf`` and ``m_surfaceLabel``: the leaf, as ``closestLeaf()`` numbers it, and the surface's label (see below).
* ``m_part``: the part of the deepest shape reached, a box's face, a mesh's face or a sphere of a cloud (see
  :ref:`Sec:Parts`).
* ``m_localPoint``: the point in the frame of the deepest shape reached.

.. code-block:: c++

   using Objects = BVHUnion<T, 4, BoxSDF<T>>;

   const Tape<T, Objects> tape(pool, Difference(SurfaceLabel(room, "wall"), SurfaceLabel(objects, "furniture")));

   const SurfaceRef<T> s = tape.closestSurface(p);   // on a device too

   restitution[s.m_surfaceLabel];                          // per-label data
   objectData[s.m_surface - tape.getFirstSurface(s.m_leaf)];   // per-object data, in the union's order

A collection costs one more query of the deciding leaf for each level drilled (a second search of the union,
say), paid only by ``closestSurface()``; for a tape whose leaves are all single shapes, the surface is the
leaf, and the tape stores nothing more. A shape of your own becomes a collection by defining
``getNumSurfaces()`` and ``closestSurface()`` (see `hasSurfaces <doxygen/html/namespaceEBGeometry.html>`__). A
nested tape's labels are its own, and the outer tape does not report them: label within one expression. A mesh
is one surface, its faces its parts; a sphere cloud is one surface, its spheres its parts.

``closestSurface(shape, p)`` is also a free function, for code templated on a shape: a collection answers as
above, and any other shape with surface 0 and its part.

.. _Sec:Parts:

Parts: a face of a shape
------------------------

``SurfaceRef::m_part`` is the part of the deepest shape reached (see :ref:`Chap:DecidingLeaf` for what a part is).
Each shape numbers its parts:

=====================================================  ===========================================================
Shape                                                  Parts
=====================================================  ===========================================================
``BoxSDF``, ``RoundedBoxSDF``                          6: -x, +x, -y, +y, -z, +z
``CylinderSDF``, ``CapsuleSDF``, ``CappedConeSDF``,    3: the side, the end at the first center, the end at the
``RoundConeSDF``, ``RoundedCylinderSDF``               second (-y and +y for the rounded cylinder)
``ConeSDF``                                            2: the side, the base
``TubeSDF``                                            4: the outer wall, the inner wall, the two ends
``PolygonPrismSDF``                                    the sides around the axis from the first vertex, then the
                                                       two caps
``CappedTorusSDF``                                     3: the tube, the two ends
``CutSphereSDF``, ``CutHollowSphereSDF``               2: the sphere and the cut face; the shell and its rim
``WedgeSDF``                                           2: the face on either side of the edge
``ConvexPolyhedronSDF``                                one per face, in the order of its planes, or as each regular
                                                       solid or pyramid documents them (a pyramid's sides, then
                                                       its base)
``BoxFrameSDF``                                        12: the bars, four along x, then along y, then along z
``SolidAngleSDF``                                      2: the spherical cap, the cone's side
the mesh distance fields                               one per face: the face's id, its position in the file
``SphereCloudBVH``                                     one per sphere: its cloud index (as many as the cloud has
                                                       room for, ``maxSpheres()``, so a rebuild keeps them)
any other shape (a sphere, a torus, a fused part)      1: part 0
=====================================================  ===========================================================

A shape of your own gets parts by defining ``getNumParts()`` and ``closestPart(localPoint)`` (see
`hasParts <doxygen/html/namespaceEBGeometry.html>`__). The part is computed only by ``closestSurface()`` and
``firstSurface()``, once, for the deciding leaf; a mesh's costs one more closest-face search of that mesh, and a
cloud's one more search of the cloud, except at a ray's crossing, which names the face or the sphere crossed.
Per-sphere data of your own is an array indexed by ``m_part``, and ``SurfaceLabel(cloud, groups)`` labels spheres
by group as it does a mesh's faces.

Surface labels
--------------

A leaf number depends on the expression's order, and a name does not (see :ref:`Chap:DecidingLeaf`).
``SurfaceLabel(object, "name")`` names the surfaces of an object, and every leaf below it gets the label, unless
a part of it has a label of its own: on a composition (a union, say) the label is a default for its operands.
Labeling an object again, directly or through moves (a move does not make another object), replaces its label. Labels change nothing in how the object is evaluated, and nothing has to be
labeled: an unlabeled leaf has no label (``SurfaceLabelId::none()``). Several objects may share a name, and so
a label.

A label is a
`SurfaceLabelId <doxygen/html/structEBGeometry_1_1LabelId.html>`__, a number typed by what it labels, so it
cannot be mixed up with another kind of number; ``value()`` is the number, for indexing an array of your own.

.. code-block:: c++

   const Expr<T> part = Difference(Intersection(SurfaceLabel(box, "wall"), ball), SurfaceLabel(Union(drills), "bores"));

   const Tape<T>      tape(pool, part);
   const ExprIndex<T> index(part);

   std::vector<Wall> walls(tape.getNumSurfaceLabels());   // per-label data of your own
   walls[index.findSurfaceLabel("wall").value()]  = ...;   // findSurfaceLabel() is none for an unknown name
   walls[index.findSurfaceLabel("bores").value()] = ...;

   const SurfaceLabelId label = tape.getSurfaceLabel(tape.closestLeaf(p));   // or tape.getSurfaceLabel(hit.m_primitive)

**A mesh's named patches.** A mesh file can name groups of its faces: an OBJ file's ``g`` and ``o`` groups,
an ASCII STL file's named solids. The readers keep them as
`FaceGroups <doxygen/html/structEBGeometry_1_1FaceGroups.html>`__ (``PolygonSoup::getFaceGroups()``), and
``SurfaceLabel(mesh, groups)`` labels each face by its group's name. A face's group label wins over every label
above the mesh; a face in no group keeps those. The group names are numbered with the other labels, so
``findSurfaceLabel("inlet")`` works as for any name, and ``SurfaceRef::m_surfaceLabel`` is the face's label:

.. code-block:: c++

   const auto soup = Parser::readIntoPolygonSoup<T>("pump.obj");       // groups inlet, outlet, casing
   const auto pump = Parser::readIntoTriMeshSDF<T>("pump.obj", pool);

   const Expr<T> part = Difference(SurfaceLabel(pump, soup.getFaceGroups()), SurfaceLabel(bore, "bore"));

   const Tape<T>       tape(pool, part);
   const SurfaceRef<T> s = tape.closestSurface(p);   // s.m_surfaceLabel: inlet, outlet, casing or bore

Any shape with parts can be labeled this way, with one group per part. ``SurfaceLabel(object, groups)`` takes one
shape, not a composition: label it before translating or combining it.

**Parts picked by face.** A mesh whose file names no groups (one STL from a CAD export) can be given parts face by
face, in a parts file: ``Parser::readFaceParts(file, soup)`` reads one into ``FaceGroups``, and
``Parser::overlayFaceGroups(fileGroups, picked)`` lays the picked parts over the file's own groups (a picked face takes
its picked part). ebgstudio writes parts files as faces are picked in its window (``Parser::writeFaceParts()``). A
parts file records a fingerprint of the mesh's face numbering (``Parser::meshFingerprint()``), and reading it for a
mesh whose faces changed is an error rather than a wrong labeling (see
`EBGeometry_FaceParts.hpp <doxygen/html/EBGeometry__FaceParts_8hpp.html>`__):

.. code-block:: c++

   const auto       soup   = Parser::readIntoPolygonSoup<T>("pump.stl");
   const FaceGroups picked = Parser::readFaceParts("pump.parts", soup);   // inlet, outlet
   const FaceGroups groups = Parser::overlayFaceGroups(soup.getFaceGroups(), picked);

   const Expr<T> part = SurfaceLabel(Parser::readIntoTriMeshSDF<T>("pump.stl", pool), groups);

The tape reports a leaf's label with ``getSurfaceLabel()``, on the host and inside a GPU kernel, so a kernel
(a particle hitting a wall, say) looks up per-label data in an array of its own. The label is a number;
the names live on the host, in an
`ExprIndex <doxygen/html/classEBGeometry_1_1ExprIndex.html>`__ built from the same expression. Both
number the labels in the order their names first appear in the expression, depth first (a mesh's group names
after its own label), so the same expression gives the same numbers to both. ``getPartSurfaceLabel(leaf, part)`` is
a part's label. A tape whose expression has no label stores none, and one whose shapes' parts are not
labeled stores no table of part labels.

An ``ExprIndex`` also numbers the expression's nodes, depth first like the leaves, and gives each node its
parent, its operation and the leaves below it. The leaves below a node are always a contiguous range of
leaf numbers, and so are the surfaces below it (``m_firstSurface`` and ``m_numSurfaces``), so a group of
surfaces (a whole subexpression) can be handed to a kernel as two numbers. ``getLeafOfSurface(surface)``
finds a surface's leaf, and ``pathOf(leaf)`` lists the nodes from the root down to a leaf: the levels a
surface belongs to. The nodes are
those the expression is built of: ``Difference(a, b)`` is an intersection of ``a`` with the complement of
``b``, and translations, rotations and scalings applied one after another are one transform, unless one of
them is labeled.

A ``FiniteRepetition`` is one surface: all its copies are the leaf they copy, with its label and
parts. Where each copy needs its own identity, place the copies as objects of their own, in a union
(``Union(copies, Accelerate::BVH)`` for many): each is then a leaf, or a member of a BVH union, with a number
and a label of its own.

**Checking the names.** A label can name something that has no surface on the object: a part a union covers
entirely, or a hole that misses the block it was meant to cut; a region can have no volume, buried under later
regions (see :ref:`Chap:Regions`). Nothing fails then: a boundary condition attached to that label is
simply never applied. ``ExprIndex::checkLabels(expr, tape)`` looks for such names (surface labels, regions and
their materials) and returns a warning for each one it finds, without printing anything or changing the object;
making the geometry right is up to you. It evaluates the shapes through the tape compiled from the expression:

.. code-block:: c++

   const Expr<T> object = Union(SurfaceLabel(SphereSDF<T>(center, T(1)), "shell"),
                                SurfaceLabel(SphereSDF<T>(center, T(0.5)), "core"));
   const Tape<T> tape(pool, object);

   for (const std::string& warning : ExprIndex<T>(object).checkLabels(object, tape)) {
     std::cerr << warning << '\n';
   }
   // surface label "core" cannot reach the boundary: leaf 1: it lies inside another operand of the union at node 0

The check is conservative: a name it reports is lost, but it reports only what it can prove from boxes and
shape values, on the host. It says nothing about a name under an operation that changes values rather than
shapes (an offset, a blur, a smooth union), and nothing about surfaces that coincide exactly. It also warns
about a label that every leaf below it overrides with a label of its own. A core inside a shell has no surface
of its own on a union, whatever its label; when the core is to keep its surface, as a second material, the two
are regions (see :ref:`Chap:Regions`), and the core's surface is the interface between them.

Along a ray
-----------

The point queries have ray counterparts (see :ref:`Chap:Rays`), named after what they find: ``closest...``
asks about a point, ``first...`` about a ray.

=========================================  =========================  ===============================
Finds                                      At a point                 Along a ray
=========================================  =========================  ===============================
the value, or the crossing                 ``signedDistance(p)``      ``firstHit(ray)``
the tape's leaf                            ``closestLeaf(p)``         ``firstHit(ray).m_primitive``
the surface, drilled, its part and label   ``closestSurface(p)``      ``firstSurface(ray)``
the region                                 ``region(p)``              ``firstRegionChange(ray)``
=========================================  =========================  ===============================

``firstSurface(ray)`` (a member of ``Tape``, and a free function for any shape, with a segment form like
``firstHit()``'s) returns a
`SurfaceHitT <doxygen/html/structEBGeometry_1_1SurfaceHitT.html>`__: the crossing as ``firstHit()`` reports it
(``m_hit``), and the surface crossed (``m_surface``), drilled into collections down to the member and its part,
with its label. A miss costs what ``firstHit()`` costs; a hit, one more evaluation at the crossing. A kernel
that bounces particles off a geometry reads the surface's label, the mesh face crossed and the sphere of a
cloud from one call.

``HitT::m_primitive`` is the finest thing a shape can name without drilling: for a tape, the leaf crossed,
numbered as ``closestLeaf()`` numbers the leaves; for a mesh distance field, the face (its part); for a BVH
union (not a smooth one), the member crossed (its surface), in the order its constructor was given them; for a
sphere cloud, the sphere; and for any other shape (an analytic shape, a fused composition), 0. The renderer
colors by this number with
``Render::ColorBy::Primitive``, from a table of colors of your own or a built-in palette, and a click in
the viewer picks the part under the cursor by it (see :ref:`Chap:Rendering`).

One result, three names
-----------------------

Each family of queries returns its own plain result type, and several of them name the same idea:

.. list-table::
   :header-rows: 1
   :widths: 24 38 38

   * - Idea
     - Point queries
     - Ray queries
   * - Where, and how far
     - ``PointCloud::Hit``: a squared distance; the point itself is ``position(index)``
     - ``HitT``: the distance ``m_t`` along the ray and the point ``m_point``
   * - Which part
     - ``PointCloud::Hit::index``, the point's cloud index; ``ClosestFace::faceId``, a mesh face; ``LeafRef``,
       a composition's leaf
     - ``HitT::m_primitive``: the face, the sphere, the leaf or the member crossed
   * - Which surface, with its label
     - ``SurfaceRef``, from ``closestSurface()``
     - ``SurfaceHitT``: the ``HitT`` and the ``SurfaceRef`` of the surface crossed, from ``firstSurface()``

Each is an index into something the caller holds (see :ref:`Chap:Queries`).

On the host and on a device
---------------------------

``closestLeaf()``, ``closestSurface()``, ``firstSurface()``, ``getFirstSurface()``, ``isPrimitive()``,
``primitive()`` and ``visitPrimitive()`` can be called on the host and inside a GPU kernel, like
``signedDistance()``. ``closestLeaf()`` evaluates the composition
the way ``signedDistance()`` does, carrying the deciding leaf and its local point along with every
intermediate value, so it costs somewhat more than ``signedDistance()``. The two are compiled
separately: ``signedDistance()`` carries nothing extra, and a program that never asks for the deciding
leaf pays nothing for it.

Only a tape has ``closestLeaf()``. A fused composition is one shape with one surface and names no
parts; to tell parts apart, make them leaves of a tape (each part can be a fused composition itself).

Examples
--------

* :ref:`Chap:ExampleSurfaceLabels` bores a cylinder through a mesh, labels the two parts, names each point's
  part with ``closestLeaf()`` and each ray's with ``HitT::m_primitive``, looks its label up in a table
  of its own, and renders the object colored by part.
* :ref:`Chap:ExampleBasicCSG` prints the deciding leaf at a few points of the classic CSG solid, a cube
  intersected with a ball and drilled along three axes.
* The AMReX ``SurfaceLabels`` integration (see :ref:`Chap:Integrations`) labels every cut cell with its
  deciding leaf and, on the mesh, with the mesh's closest face at the local point, on a GPU when AMReX is
  built for one.

.. _Chap:ImplemCSG:

Geometries
===========

This page covers the concrete classes behind two concept pages: :ref:`Chap:GeometryRepresentations`
(signed distance fields and implicit functions in general) and :ref:`Chap:ConstructiveSolidGeometry`
(transformations and CSG combinators) -- read those first for the conceptual picture, and use this
page for the class/function-level detail and Doxygen links.

Shapes
------

A *shape* is anything EBGeometry can evaluate and compose: a trivially copyable type with a const
``signedDistance(const Vec3T<T>&)`` returning ``T`` -- negative inside the object, positive outside
-- and a const ``computeBoundingVolume()`` returning the ``AABBT<T>`` that encloses the object. The
compile-time trait ``isShape<S>`` checks exactly this, and ``ShapePrecision<S>`` reads ``T`` from the
box type (see `EBGeometry_Expr.hpp <doxygen/html/EBGeometry__Expr_8hpp.html>`__). The analytic shapes
(:ref:`Sec:AnalyticShapes`), the mesh distance fields (:ref:`Chap:ImplemMeshSDF`), the BVH unions
(:ref:`Sec:BVHUnions`) and a compiled ``Tape`` (:ref:`Sec:Tape`) are all shapes, and so is any type
of your own with those two members. None of them has a base class or a virtual function, so each can
be passed to a GPU kernel by value.

A shape may also carry a static member ``distanceQuality`` that says how far its value can be trusted
as a distance (see :ref:`Sec:AnalyticShapes`); a shape without one counts as ``Bound``. The
difference matters because a signed distance promises more than the sign: its *magnitude* is the
distance to the surface (the Eikonal property, :math:`|\nabla S| = 1`; see
:ref:`Chap:GeometryRepresentations`), which BVH pruning, sphere tracing and the octree bounding-volume
search rely on.

Every shape's value goes by the one name ``signedDistance``, whatever its distance quality, so the
name alone does not say how much the value promises; the name and the quality together do. The sign
is what every shape promises: negative inside, positive outside, zero on the surface. The magnitude is
what the distance quality says:

* ``Exact``: the distance to the surface;
* ``Bound``: at most the distance to the surface, so it may underestimate but never overestimates;
* ``NotADistance``: nothing; only the sign is meaningful.

A composed object's quality is worked out when it is built (``Expr::getDistanceQuality()``,
``Tape::getDistanceQuality()``): a smooth union is a bound, for instance, and anything built from
``PerlinSDF`` is not a distance.

A function with no closed-form bounding box gets an estimated one from
``approximateBoundingVolumeOctree()``, and any function a finite-difference normal from ``normal()``
(see :ref:`Chap:ImplemOctree`).

.. _Sec:AnalyticShapes:

Analytic shapes
----------------

:file:`Source/EBGeometry_AnalyticDistanceFunctions.hpp` declares these closed-form shapes:

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Class
     - Shape
   * - ``PlaneSDF``
     - A plane through a point, with a normal
   * - ``SphereSDF``
     - A sphere
   * - ``BoxSDF``
     - An axis-aligned box
   * - ``TorusSDF``
     - A torus whose ring lies in the xz-plane, around the y axis
   * - ``CylinderSDF``, ``InfiniteCylinderSDF``
     - A capped cylinder between two points; an infinite cylinder along a coordinate axis
   * - ``CapsuleSDF``
     - A cylinder with hemispherical end caps
   * - ``ConeSDF``, ``InfiniteConeSDF``
     - A finite and an infinite cone, opening along -y from the tip
   * - ``RoundedBoxSDF``, ``RoundedCylinderSDF``
     - An axis-aligned box and a cylinder along y, with rounded edges
   * - ``PerlinSDF``
     - Perlin noise (not a distance function, only its sign means anything)
   * - ``EllipsoidSDF``
     - An ellipsoid with its semi-axes along x, y and z
   * - ``CappedConeSDF``
     - A cone cut flat at both ends (a frustum) between two points, with a radius at each; one may be 0
   * - ``RoundConeSDF``
     - Two spheres of different radii and the cone tangent to both
   * - ``PolygonPrismSDF``
     - A regular prism of n sides between two points, with one vertex in a given direction
   * - ``TubeSDF``
     - A pipe between two points, with an inner and an outer radius and flat ends
   * - ``CappedTorusSDF``
     - An arc of a torus with flat ends, such as a pipe elbow, symmetric about +x
   * - ``CutSphereSDF``, ``CutHollowSphereSDF``
     - The part of a sphere, or of a spherical shell, above a horizontal cut: a dome
   * - ``WedgeSDF``
     - An infinite wedge along z, pointing toward +y
   * - ``ConvexPolyhedronSDF``
     - A convex polyhedron from its planes, of up to 20 faces and 20 vertices; the regular solids
       (``tetrahedron()``, ``octahedron()``, ``dodecahedron()``, ``icosahedron()``) and right pyramids on a
       regular polygon (``pyramid()``) are its static functions
   * - ``BoxFrameSDF``
     - The frame of an axis-aligned box: its twelve edges as bars of a given thickness
   * - ``QuadricSDF``
     - A hyperboloid of one or two sheets around y, or a paraboloid opening along -y from its tip, made by its
       static functions ``hyperboloid()``, ``hyperboloidTwoSheets()`` and ``paraboloid()``; unbounded
   * - ``SuperellipsoidSDF``
     - Barr's superquadric, from an ellipsoid toward a box or an octahedron, with semi-axes along x, y and z
   * - ``SolidAngleSDF``
     - The part of a ball inside a cone from its center, opening toward +y
   * - ``VesicaSDF``
     - A lens between two tips: a vesica turned around the line through them
   * - ``HelixSDF``
     - A tube along a helix between two points (a spring, a coil, a thread), with rounded ends
   * - ``LatticeSDF``
     - Walls of a given thickness along a triply periodic minimal surface (gyroid, Schwarz P, Schwarz D or
       diamond, Neovius), filling all of space
   * - ``ProfileSDF``
     - A closed outline of straight edges, circular arcs and Bezier curves (a ``Profile``), turned about the y axis
       like a part on a lathe (``revolve()``) or extruded along y (``extrude()``)

Each is a plain, trivially copyable value type with no base class and no virtual functions, in
the same way as the mesh distance fields. Its ``signedDistance()`` and accessors are callable on
the host and on a GPU, so a shape can be passed to a kernel by value and evaluated there; the
constructors run on the host. The :ref:`Chap:ExampleShapes` example constructs every one of them.

Several of the shapes' exact distances follow Quilez :cite:`QuilezDistance`, and ``PerlinSDF`` is Perlin's
improved noise :cite:`Perlin2002`. The shapes share a few conventions:

* **Placement first.** Each constructor takes where the shape is (a center, a corner, a tip or a
  point on it) before its sizes.
* **One axis.** A shape with a built-in axis has it along y: the torus, both cones, the rounded
  cylinder, the capped torus, the cut spheres, the wedge, the quadrics, the solid angle and the profiles, and also the
  default-constructed versions of the others; ``Rotate`` turns them. ``CylinderSDF``, ``CapsuleSDF``,
  ``CappedConeSDF``, ``RoundConeSDF``, ``PolygonPrismSDF``, ``TubeSDF``, ``VesicaSDF``, ``HelixSDF`` and the
  pyramid take two end points and ``InfiniteCylinderSDF`` an axis index, so they can point anywhere. The regular
  solids are in their standard orientations, documented with each function. Angles are in degrees.
* **Outer sizes.** A size is the size of the finished shape, rounding included: ``RoundedBoxSDF``
  takes the box it fits exactly, and its rounding radius must be less than half of every side. The
  other shapes have sharp edges; to round them, take ``Offset`` of a slightly smaller shape (the
  :ref:`Chap:ExampleShapes` example rounds a prism this way).
* **A bounding box.** ``computeBoundingVolume()`` returns the shape's axis-aligned bounding box, on
  the host and on a GPU, ready to pass to a BVH union. Along a direction in which a shape is
  unbounded, the box extends to plus or minus the largest finite value of ``T`` (not infinity, so
  that box arithmetic such as a center stays finite): the infinite cylinder along its axis, the
  infinite cone everywhere but above its tip, the paraboloid everywhere but above its tip, and the plane, the
  hyperboloids, the lattices and the noise in every direction.
* **A distance quality.** A static member ``distanceQuality`` says how far ``signedDistance()``
  can be trusted as a distance, as one of three
  `DistanceQuality <doxygen/html/namespaceEBGeometry.html#aba480dba46b4ac1b2393b5f2872cdad5>`__ levels:
  ``Exact`` (the magnitude is the Euclidean distance to the surface), ``Bound`` (the magnitude
  never exceeds it) or ``NotADistance`` (only the sign means anything). Every shape is ``Exact``
  except ``SuperellipsoidSDF`` and ``LatticeSDF``, which are ``Bound``, and
  ``PerlinSDF``, which is ``NotADistance``. The exact distances of the ellipsoid, the hyperboloids and the helix
  have no closed form and are found by a short iteration :cite:`Eberly`, so they cost more to evaluate than the
  other shapes, as do the polyhedra with many faces. The mesh distance fields are ``Exact``. A BVH
  union is ``Bound``, or ``NotADistance`` if its primitives are. ``distanceQualityOf<P>`` reads the
  member, and treats a type without one as ``Bound``.

Families of shapes
__________________

Shapes that share their code are one type, so that a tape holds few types (each type it can hold makes every
tape's evaluator larger):

* ``ConvexPolyhedronSDF`` holds its faces, edges and vertices in fixed-size arrays inside the shape, so it is
  trivially copyable and needs no pool, but has at most 20 faces and 20 vertices (``MaxFaces``,
  ``MaxVertices``): enough for every regular solid and for pyramids of up to 19 sides. A larger polyhedron is a
  mesh. Its constructor takes the planes, each with its normal pointing out of the solid, and rejects a plane
  that bounds no face of it. Its parts are its faces: in the order of the planes, or as each static function
  documents them. A box and a regular prism are cheaper as ``BoxSDF`` and ``PolygonPrismSDF``.
* ``QuadricSDF`` is the hyperboloids and the paraboloid. A needle with a rounded tip is the paraboloid, or one cup
  of the hyperboloid of two sheets, cut by an ``Intersection``.
* ``LatticeSDF`` is the four surfaces. The walls are as thick as given where the surface's field is steepest, and
  thicker elsewhere; cut the lattice to a part with an ``Intersection``.
* ``ProfileSDF`` is a profile turned or extruded. The profile, a
  `Profile <doxygen/html/classEBGeometry_1_1Profile.html>`__, is drawn on the host from a first point, one edge at
  a time: ``lineTo()``, ``arcTo()`` (an end and a signed radius, positive turning left), ``quadTo()`` (a quadratic
  Bezier curve) and ``cubicTo()`` (a cubic one, drawn as quadratic ones within a tolerance); it closes itself with
  a straight edge back to the start. ``ProfileSDF<T>::revolve(profile)`` turns its points (r, y) about the y axis,
  every r at least 0, and ``ProfileSDF<T>::extrude(profile, height)`` sweeps its points (x, z) from y = 0 to the
  height. Like the polyhedron, the edges are held in the shape itself: at most 96 (``Profile::MaxEdges``), a
  cubic's pieces and the closing edge included. A profile must not cross itself. Its parts are its edges as drawn
  (a cubic one part), and an extrusion's two ends after them. The :ref:`Chap:ExampleLathe` example turns one.

  .. code-block:: c++

     const Profile<T> outline = Profile<T>({0.0, 0.0})
                                  .lineTo({0.8, 0.0})
                                  .arcTo({0.8, 1.0}, 0.5)     // a bulge to r = 1.3
                                  .quadTo({0.3, 1.4}, {0.4, 2.0})
                                  .lineTo({0.0, 2.0});        // closes back down the axis
     const ProfileSDF<T> part = ProfileSDF<T>::revolve(outline);

A chain link is not a type of its own: it is a torus turned into the xy-plane and elongated along y,
``Elongate(Rotate(TorusSDF<T>(...), 90, 0), Vec3T<T>(0, h, 0))``, which gives the exact distance to it.

Every shape can be composed with the expression builder and evaluated through a ``Tape``
(:ref:`Sec:Tape`); many shapes, of one type or several, can also be joined directly by a BVH union
(:ref:`Sec:BVHUnions`).

Composing objects
-----------------

Objects are composed with the expression builder in
`EBGeometry_Expr.hpp <doxygen/html/EBGeometry__Expr_8hpp.html>`__. Every shape converts to an
`Expr <doxygen/html/classEBGeometry_1_1Expr.html>`__, an immutable tree of shapes and operations, and
the free functions take shapes or ``Expr``\ s and return an ``Expr``:

.. code-block:: c++

   const SphereSDF<T> sphere(Vec3::zeros(), T(1));
   const BoxSDF<T>    box(-Vec3::ones(), Vec3::ones());

   const auto shape = SmoothDifference(Union(Translate(sphere, Vec3(T(2), T(0), T(0))), box), mesh, T(0.1));

An ``Expr`` is cheap to copy (copies share the tree) and is never evaluated itself: it is a
description, which a ``Tape`` compiles (:ref:`Sec:Tape`). The precision is deduced from the operands.
A pool-resident shape, such as a mesh distance field, is held by its descriptor, so its pool must be
the one the tape is compiled into and must outlive the tape.

The operations, described mathematically in :ref:`Chap:ConstructiveSolidGeometry`:

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Function
     - Value of the result at :math:`\mathbf{x}`
   * - ``Translate(a, t)``
     - :math:`a(\mathbf{x} - \mathbf{t})`
   * - ``Rotate(a, degrees, axis)``
     - :math:`a(R^{-1}\mathbf{x})`, about a coordinate axis (0, 1, 2) or about any axis direction
   * - ``Scale(a, s)``
     - :math:`|s|\,a(\mathbf{x}/s)`, uniform; a negative factor also reflects through the origin
   * - ``Reflect(a, axis)``
     - :math:`a` at :math:`\mathbf{x}` with one coordinate negated
   * - ``Complement(a)``
     - :math:`-a(\mathbf{x})`
   * - ``Offset(a, r)``
     - :math:`a(\mathbf{x}) - r`: grows the object by :math:`r`, or shrinks it if :math:`r < 0`
   * - ``Annular(a, delta)``
     - :math:`|a(\mathbf{x})| - \delta`: a shell of thickness :math:`2\delta` around the surface
   * - ``Elongate(a, h)``
     - :math:`a(\mathbf{x} - \mathrm{clamp}(\mathbf{x}, -\mathbf{h}, \mathbf{h}))`: inserts a box of
       half-lengths :math:`\mathbf{h}` at the origin
   * - ``Blur(a, d, alpha)``
     - A weighted average of :math:`a` at the 27 points :math:`\mathbf{x} + d(i, j, k)`,
       :math:`i, j, k \in \{-1, 0, 1\}`, with weights :math:`\alpha^{3-m}((1-\alpha)/2)^m` for a
       point :math:`m` steps from the center (``alpha = 1`` is no blur)
   * - ``Mollify(a, r, n)``
     - :math:`\sum_k w_k\,a(\mathbf{x} - \mathbf{o}_k)` over an :math:`n^3` grid of offsets spanning
       :math:`[-r, r]^3`, with the weights of a smooth bump kernel, normalized to sum to one
   * - ``FiniteRepetition(a, c, lo, hi)``
     - :math:`\min_k a(\mathbf{x} - \mathbf{c} \odot \mathbf{k})` over the tiles :math:`\mathbf{k}`,
       :math:`-lo_i \le k_i \le hi_i`: the copy in the tile :math:`\mathbf{x}` folds into
       (:math:`k_i = \mathrm{round}(\mathrm{clamp}(x_i/c_i, -lo_i, hi_i))`) first, then only the copies
       whose box is nearer than the value so far
   * - ``Union(a, b)``, ``Union(list)``
     - :math:`\min_i a_i(\mathbf{x})`
   * - ``Intersection(a, b)``, ``Intersection(list)``
     - :math:`\max_i a_i(\mathbf{x})`
   * - ``Difference(a, b)``, ``Difference(a, list)``
     - :math:`\max(a, -\min_i b_i)`
   * - ``SmoothUnion``, ``SmoothIntersection``, ``SmoothDifference``
     - A smooth minimum or maximum of the two extreme values, with smoothing length :math:`s` and a
       ``BlendKind`` (``Polynomial`` or ``Exponential``); a smooth difference is the smooth
       intersection of :math:`a` with the complement of each :math:`b_i`
   * - ``WeldedUnion(a, b, eps)``, ``WeldedUnion(list, eps)``
     - :math:`\min_i a_i(\mathbf{x})`, lowered where two operands face each other across a gap or a contact
       narrower than :math:`\epsilon`, so that the points between them are inside (see below)
   * - ``SurfaceLabel(a, name)``
     - :math:`a(\mathbf{x})`, unchanged: names the object, and every leaf below it gets the label unless a
       part of it has its own; labeling an object again, through moves too, replaces its label (see
       :ref:`Sec:DecidingLeaf`)
   * - ``Overlay(a, b, ...)``
     - :math:`\min_i a_i(\mathbf{x})`, as a union, but each operand a region, later ones on top (see
       :ref:`Chap:ImplemRegions`)
   * - ``RegionName(a, name)``, ``MaterialLabel(a, name)``
     - :math:`a(\mathbf{x})`, unchanged: name a region of an overlay, and its material

The n-ary smooth operations blend only the two extreme values, which differs from folding a binary
smooth minimum over the list. ``Polynomial`` uses ``SmoothMinOp``/``SmoothMaxOp`` and
``Exponential`` uses ``ExpMinOp``/``ExpMaxOp``, the blend operators in
`EBGeometry_Blend.hpp <doxygen/html/EBGeometry__Blend_8hpp.html>`__: small, trivially copyable
function objects, callable on a GPU, with ready-made instances ``SmoothMin<T>``, ``SmoothMax<T>``,
``ExpMin<T>`` and ``ExpMax<T>``. ``ExpMin`` and ``ExpMax`` are evaluated in a form that cannot
overflow however far the inputs are from zero.

`WeldedUnion() <doxygen/html/namespaceEBGeometry.html#ad1eeb1c5adaa72b41d5f955470713941>`__ (and ``Fused::WeldedUnion()``) welds the parts of one
solid across gaps and contacts narrower than the weld length :math:`\epsilon` (see :ref:`Chap:ConstructiveSolidGeometry`). The value
differs from the plain union's only within :math:`2\epsilon` of two operands' surfaces, by at most
:math:`2\epsilon`; inside a closed gap it is a small negative value, about :math:`-\epsilon`, not the depth. At one
point, at most the eight operands nearest to their surfaces are welded, which covers a corner shared by eight blocks.
The deciding leaf (``closestLeaf()``) is the operand the plain minimum comes from, inside a closed gap too, where its
face is no longer a surface. An
operand that is a plain union built without ``Accelerate::BVH`` counts as its operands, so that the parts of a union
written in pieces are all welded to each other; a ``Fused::WeldedUnion`` welds only its own operands. With
``Accelerate::BVH`` a tape finds the operands near a point through a BVH, as for a plain union; without it, it
evaluates every operand. A tape evaluates each operand as a sub-program, so a welded union takes one level of the
call depth (``Tape::MaxCallDepth``), and a ray marches it, as it does a smooth union.

.. code-block:: c++

   const BoxSDF<T> left(Vec3T<T>(-1, 0, 0), Vec3T<T>(0, 1, 1));
   const BoxSDF<T> right(Vec3T<T>(0, 0, 0), Vec3T<T>(1, 1, 1));   // flush with left

   const Tape<T> tape(pool, WeldedUnion(left, right, T(1e-4)));    // no surface left at x = 0

Each ``Expr`` knows a box that encloses its object (``computeBoundingVolume()``) and its distance
quality (``getDistanceQuality()``), worked out from its operands' when it is made:

* **Boxes.** A point map sends the operand's box through its inverse (exactly for translations,
  scalings, reflections and quarter turns; through the eight corners for other rotations). Offset,
  Annular, Elongate, Blur (by :math:`\sqrt{3}d`) and Mollify (by :math:`\sqrt{3}r`) grow it; a
  repetition sweeps it over the tiles; a union merges the boxes (a smooth union grows the result by
  :math:`s/4`, or :math:`s\ln 2` for the exponential blend, a welded union by :math:`2\epsilon`), an intersection
  intersects them, and a
  difference keeps the first operand's. A complement covers all of space.
* **Distance quality.** Point maps and Complement keep the operand's quality, as do Annular and a
  growing Offset; a shrinking Offset, Elongate, Blur, Mollify and every union, intersection and
  difference give at best ``Bound``, and so does a repetition, whether or not the operand fits inside
  its tile, since it is the minimum over all the copies. Anything containing a ``NotADistance`` operand
  is ``NotADistance``.

.. warning::

   Not every operation preserves the signed distance property; ``getDistanceQuality()`` says what is
   left of it. Rotation, translation, reflection, scaling and the complement keep an exact distance
   exact; the other operations generally do not produce an exact signed distance even when their
   input is one.

.. _Sec:Tape:

The tape
--------

A `Tape <doxygen/html/classEBGeometry_1_1Tape.html>`__ compiles an ``Expr`` into a ``Pool`` and
evaluates it:

.. code-block:: c++

   Pool          pool(hostMemoryResource());
   const Tape<T> tape(pool, shape);           // shape is an Expr<T>, or any shape
   const T       d = tape.signedDistance(p);

What the tape is, how an expression is compiled into it, and the limits on what one tape can hold
are explained in :ref:`Chap:Tape`; this section lists the API. A chain of ``Translate``, ``Rotate``,
``Reflect`` and ``Scale`` is folded into one affine map
(`Affine3T <doxygen/html/structEBGeometry_1_1Affine3T.html>`__) when the ``Expr`` is built.

* **Primitive types.** The analytic shapes above and the three mesh distance fields
  (``FlatMeshSDF``, and ``MeshSDF`` and ``TriMeshSDF`` with the default branching factor and SIMD
  width) are built in. Any other shape type -- a BVH union, a mesh distance field with another
  branching factor, another tape, or a type of your own -- is listed after ``T``:
  ``Tape<T, BVHUnion<T, 4, SphereSDF<T>>, MyShape>``. The constructor rejects a shape whose type is
  not listed, and a pool-resident shape that lives in another pool.
* **Features.** Code that only some tapes need is a *feature* (see :ref:`Sec:TapeFeatures`), compiled
  only into a tape whose type lists it among the arguments after ``T``, before the user types by
  convention: ``Tape<T, TapeFeature::ExactOffsets, MyShape>``. A plain ``Tape<T>`` compiles none.
* **Unions of many objects.** ``Union(list, Accelerate::BVH)`` (and ``SmoothUnion(list, s,
  Accelerate::BVH)``, ``Difference(a, list, Accelerate::BVH)``, whose subtracted objects are one such union)
  is evaluated with a BVH over the operands' boxes, exactly as ``BVHUnion`` and ``BVHSmoothUnion`` evaluate
  their primitives (:ref:`Sec:BVHUnions`), including keeping operands with unbounded boxes out of the tree.
  Without it, a union is evaluated as written, every operand at every point, however many there are. The
  BVH pays from fewer operands on the host than on a device, where the operands' arithmetic is cheap next
  to the traversal; measure your own case (the ``TapeBVHUnion`` probe, :ref:`Chap:PerformanceTesting`).
  The operands can be of any type and composed in any way, such as several translations of one mesh: an
  operand that is a shape, or a shape under maps (``Translate``, ``Rotate``, ``Scale``, ...), is evaluated
  directly at its leaf, any other through a sub-program. With ``Exact`` operands the value is the same as an operand-by-operand minimum. A ``Bound`` operand (a
  blur, an elongation, a shrinking offset) can have a value below its box's distance, so the BVH may
  skip an operand whose value would have been smaller: the result can then be larger than the plain
  minimum, but it keeps the sign and is still a bound on the distance. Through a BVH, a union with an operand
  that is ``NotADistance`` keeps only its sign, as its distance quality says.
  `TapeOptions <doxygen/html/structEBGeometry_1_1TapeOptions.html>`__ chooses the BVH construction
  method, and the size from which a union evaluated as written prints a warning each time a tape is built,
  suggesting ``Accelerate::BVH`` (``m_largeUnionWarning``; 0 silences it).
* **Limits.** Blur, Mollify, FiniteRepetition and the operands of a BVH union are compiled into
  sub-programs, which nest at most ``Tape::MaxCallDepth`` (4) deep, and a sub-program holds at most
  ``Tape::ValueStackSize`` (16) values and ``Tape::PointStackSize`` (8) points at once. The constructor
  rejects an expression that needs more, with a message saying which limit it reached. How the shape
  of an expression uses these limits, and how to stay within them (build unions from a list rather
  than nesting them on the right), is in :ref:`Chap:Tape`.
* **Metadata.** ``computeBoundingVolume()`` and ``getDistanceQuality()`` return the expression's
  box and quality. The quality is a runtime value, so a tape used as another object's primitive
  counts as ``Bound`` there. ``getNumPrograms()``, ``getNumClauses()``, ``getNumBVHUnions()``,
  ``getNumPrimitives()``, ``getLargestPlainUnion()`` (the most objects in one union evaluated as written,
  nested unions counted together) and ``getCallDepth()`` describe what was compiled.
* **A pool handle.** A tape is trivially copyable and holds offsets into its pool and one location
  (see :ref:`Chap:MemoryModel`): ``rebasedView(mirror)`` evaluates it against a mirror of its pool,
  and ``deepCopy(pool)`` copies it, with every pool-resident primitive and BVH it holds, into another
  pool. The pool must outlive the tape and every copy and view of it.
* **On a GPU.** A tape is evaluated in a kernel like any pool-backed type: freeze its pool, mirror
  it into device memory, and pass ``rebasedView(devicePool)`` to the kernel by value. Every
  operation, primitive type and BVH union runs there. A kernel that evaluates a tape reserves stack
  for every call level, whatever the tape needs; a tape listed as another tape's primitive adds its
  own levels on top.

.. _Sec:TapeRays:

A tape also answers ray queries, ``tape.firstHit(...)`` and ``tape.intersects(...)``, the same as the
free functions on any shape (see :ref:`Chap:ImplemRays`). The tape traces exactly, from the spans where
the ray is inside each operand (see :ref:`Sec:RaySpans`), its unions, intersections, complements and
affine maps over the primitives that have ray forms, and, in a tape with ``TapeFeature::ExactOffsets``, its
offsets and shells of primitives whose level sets have a closed form (see :ref:`Sec:OffsetRays`). A BVH
union walks its BVH along the ray, nearest box first. A subtree with any other operation in it, or a
primitive without a ray form, is marched as a whole; so is a subtree that would hold more than
``Tape::RayStackSize`` (4) span lists at once. A hit names the leaf crossed (see :ref:`Sec:DecidingLeaf`),
or for a marched subtree the deciding leaf at the crossing.

The :ref:`Chap:ExampleBasicCSG` example composes analytic shapes through a tape, and
:ref:`Chap:ExampleNestedBVH` unions several placements of one mesh with spheres.

.. _Sec:TapeFeatures:

Tape features
_____________

Some of a tape's code is needed only by some expressions, and is compiled only into a tape whose type asks
for it: a *feature*, listed among the tape's template arguments (`TapeFeature
<doxygen/html/namespaceEBGeometry_1_1TapeFeature.html>`__, whose page also gives the rules for adding one).
A tape without a feature computes the same object, by the general path, and is not slowed by the feature's
code. The features are:

.. list-table::
   :header-rows: 1
   :widths: 25 75

   * - Feature
     - What it compiles
   * - ``ExactOffsets``
     - Ray queries trace ``Offset`` and ``Annular`` of a primitive with closed-form level sets, or of an
       affine map of one, exactly (see :ref:`Sec:OffsetRays`). Without it, they are marched.
   * - ``Weld``
     - Regions closer than the interface tolerance share one interface (see :ref:`Chap:ImplemRegions`). The object
       is the same either way; without it, its regions are exactly their operands' solids.

.. _Sec:Fused:

Fused composition
-----------------

A tape interprets its clauses one after another, where code written out by hand does not. What the
interpretation costs depends on the composition (little where the work of its primitives dominates, as a mesh's
traversal does), on the precision and on the hardware; the Fused probe measures it beside the same solid fused
(see :ref:`Chap:PerformanceTesting`). When the structure of a composition is known when the program is
compiled, the functions in namespace ``Fused`` build it as types instead
(`EBGeometry_Fused.hpp <doxygen/html/EBGeometry__Fused_8hpp.html>`__):

.. code-block:: c++

   const auto solid = Fused::Difference(Fused::Intersection(box, ball), drill0, drill1, drill2);
   const T    d     = solid.signedDistance(p);

Each function returns a `Fused::Node <doxygen/html/classEBGeometry_1_1Fused_1_1Node.html>`__: a
trivially copyable shape (``isShape``) whose type spells out the whole composition, so the compiler
inlines its evaluation as it would code written by hand. The functions are those of the expression
builder, with the same arguments and checks:

* **Names.** Call them qualified, ``Fused::Union``, not ``Union``: the builder's functions of the
  same names take shapes too, so an unqualified call is ambiguous.
* **Lists of operands.** Where the builder takes a ``std::vector``, a fused function takes its
  operands as arguments (``Fused::Union(a, b, c)``, ``Fused::Difference(a, b, c)``), since their
  number is part of the type. The n-ary smooth operations and the welded union, whose length follows the
  operands, take them as ``Fused::operands(a, b, c)``. One operand is returned as it is.
* **The same values.** A fused shape and a tape take each operation's arithmetic from the same
  functions, so a fused composition equals a tape of the same expression to rounding: the same
  operations in the same order, though the compiler may fuse a multiply and an add into one
  instruction in one and not the other, which changes the last bit. A chain of maps folds into one,
  as in the builder.
* **Boxes and quality.** ``computeBoundingVolume()`` follows the builder's rules. The distance
  quality is the static member ``distanceQuality``, so it cannot depend on run-time values and is
  at least as cautious as the builder's: an offset is a ``Bound`` whatever the sign of its distance.
* **Pool-resident operands.** A mesh distance field, a BVH union or a tape can be an operand
  (``Fused::Difference(mesh, drill)``). The fused shape is then a pool handle itself: it stores its
  operands' layouts and one location, offers ``rebasedView()``, ``deepCopy()``, ``layout()`` and a
  ``(Layout, PoolLocation)`` constructor, and requires all its pool-resident operands to share one
  pool, which must outlive it and every copy of it.
* **With the other structures.** A fused shape is a shape like any other: a ``BVHUnion`` of many
  copies of it, or a primitive of a tape (listed after ``T``, as any other type) that combines it
  with what is only known at run time.

A fused composition is fixed when the program is compiled; geometry read from a file or chosen at
run time is composed with the builder and a tape. The :ref:`Chap:ExampleFusedCSG` example builds the
same solid both ways.

.. _Sec:DecidingLeaf:

The deciding leaf
-----------------

A tape's ``closestLeaf(p)`` names the leaf of the composition whose surface its value at ``p``
comes from, which is not always the geometrically nearest primitive; :ref:`Chap:DecidingLeaf`
explains which leaf each operation passes on and what it is for, and :ref:`Chap:LeavesAndSurfaces` gives the calls. It returns a
`LeafRef <doxygen/html/structEBGeometry_1_1LeafRef.html>`__: the leaf's number in expression
order (``m_leaf``, ``LeafRef::None`` for none), the primitive's type and index in the tape
(``m_type``, ``m_index``), and the point in the leaf's own frame (``m_localPoint``). The tape returns
the primitive itself with ``isPrimitive<P>(ref)`` (any ``P`` the tape cannot hold is a compile error),
``primitive<P>(ref)`` (the shape, or a pool-resident one's handle resolving against the tape's pool) and
``visitPrimitive(ref, f)``. All are device-callable, like ``signedDistance()``; in a CUDA or HIP
translation unit, pass ``visitPrimitive()`` a functor whose call operator is ``EBGEOMETRY_HOST_DEVICE``,
since the device compiler treats a lambda's as a host function there. A fused composition is one leaf
and has no ``closestLeaf()``.

.. code-block:: c++

   const LeafRef<T> leaf = tape.closestLeaf(p);

   if (leaf.m_leaf != LeafRef<T>::None && tape.isPrimitive<TriMeshSDF<T, 4, 4>>(leaf)) {
     const auto mesh = tape.primitive<TriMeshSDF<T, 4, 4>>(leaf);   // resolves against the tape's pool
     const auto face = mesh.getClosestFace(leaf.m_localPoint);
   }

A tape also reports a leaf's label, ``getSurfaceLabel(leaf)`` or ``getSurfaceLabel(ref)``, on the host and on a device
(``SurfaceLabelId::none()`` for an unlabeled leaf), and ``getNumSurfaceLabels()``. The names, and the expression's
structure, are on the host in an
`ExprIndex <doxygen/html/classEBGeometry_1_1ExprIndex.html>`__ built from the same expression:
``findSurfaceLabel(name)`` and ``getSurfaceLabelName(label)``; the nodes, numbered depth first, with ``getNode(node)``
(its parent, operation, own label and the contiguous range of leaves below it); ``getLeafNode(leaf)``; and
``pathOf(leaf)``, the nodes from the root down to a leaf. Both number labels in the order their names
first appear, so the same expression gives the same numbers to both.

A tape's ``closestSurface(p)`` drills into a deciding leaf that is a collection (a ``BVHUnion`` or
``BVHSmoothUnion``, a nested tape, or a shape of your own with ``getNumSurfaces()`` and ``closestSurface()``) and
returns a
`SurfaceRef <doxygen/html/structEBGeometry_1_1SurfaceRef.html>`__: the surface, numbered across the scene
(``m_surface``), its leaf and label, and the point in the deepest shape's frame. ``getNumSurfaces()`` and
``getFirstSurface(leaf)`` give the numbering, a contiguous range per leaf; ``ExprIndex`` has the same, and
each node's range (``m_firstSurface``, ``m_numSurfaces``) and ``getLeafOfSurface(surface)``. The
collections answer ``closestSurface()`` themselves, numbering their members: a BVH union in the order its
constructor was given them (``getMemberIndex(place)`` maps its storage order to
that, and ``getFirstSurface(member)`` gives each member's range when the members are collections too). All
are device-callable. :ref:`Sec:Surfaces` explains the numbering.

The surface also carries the part of the deepest shape reached (``m_part``), from the shape's
``closestPart(localPoint)`` (a box's face, a cylinder's cap, a mesh's face id, a ``SphereCloudBVH``'s sphere by
its cloud index; ``getNumParts()`` counts them,
and a shape without them has one part, 0). ``SurfaceLabel(shape, groups)`` labels a shape's parts by
`FaceGroups <doxygen/html/structEBGeometry_1_1FaceGroups.html>`__, a mesh's from its file
(``PolygonSoup::getFaceGroups()``), and ``m_surfaceLabel`` is then the part's label; ``ExprIndex::getPartSurfaceLabel(leaf,
part)`` gives the same on the host. Along a ray, ``firstSurface(ray)`` (and its segment form) returns the
crossing and the drilled surface as a
`SurfaceHitT <doxygen/html/structEBGeometry_1_1SurfaceHitT.html>`__; ``closestSurface(shape, p)`` and
``firstSurface(shape, ...)`` are free functions for any shape. :ref:`Sec:Parts` lists each shape's parts.

.. _Sec:BVHUnions:

BVH-accelerated unions
----------------------

Because a plain CSG union is evaluated as :math:`\min(I_1, \ldots, I_N)`, querying it costs
:math:`\mathcal{O}(N)` per point for :math:`N` objects. ``BVHUnion`` and ``BVHSmoothUnion``
accelerate this by placing the objects' bounding boxes in a ``PackedBVH`` and reducing a
closest-object query to an :math:`\mathcal{O}(\log N)` tree traversal instead of a linear scan --
see :ref:`Chap:ImplemBVH` for how the BVH itself is built and traversed; this section only concerns
how the unions use it. ``BVHSmoothUnion`` blends the two nearest objects with a smooth-minimum
functor, ``SmoothMinOp<T>`` by default. A tape evaluates a union of many operands the same way
(:ref:`Sec:Tape`); the classes here are for many primitives given as arrays, without compiling an
expression. Each is a plain, trivially copyable value type, in the same way as the analytic shapes
and the mesh distance fields, whose ``signedDistance()`` can be called on the host or inside a GPU
kernel:

* **One array per primitive type, the types deduced.** Pass one array per type, and the union takes
  its types, precision and default branching factor from them:

  .. code-block:: c++

     const auto scene = EBGeometry::BVHUnion(pool, spheres, boxes, meshes);
     const auto blob  = EBGeometry::BVHSmoothUnion(pool, 0.1, spheres, boxes);   // smoothing length 0.1

  Each type can be an analytic shape, a mesh distance field, a fused composition, another BVH union or a
  shape type of your own. The full type is ``BVHUnion<T, K, Ps...>`` (and ``BVHSmoothUnion<T, K, Blend,
  Ps...>``), which you only need to write to store the union as a member. With one type, the union holds
  its primitives in the BVH's leaves and evaluates them without any dispatch. With several, each type's
  primitives are one array in the pool, and a leaf tests its primitive's type against the types in the
  order given, so put the most numerous type first. ``BVH::BuildSettings`` chooses the construction method
  and leaf sizes: ``BVHUnion(pool, BVH::BuildSettings{BVH::Construction::BinnedSAH, {}}, spheres, boxes)``.
* **Bounding boxes that enclose their primitives.** The traversal skips a primitive whose bounding
  box is farther away than the best value found so far. If every box encloses its primitive's
  object (where the primitive's value is not positive), a skipped primitive is positive at the query
  point, so skipping it never changes the union's sign, whatever the primitives' values are. The
  value is then as good a distance as the primitives': with ``Exact`` primitives it equals the plain
  minimum, with ``Bound`` primitives it is still a bound, and with ``NotADistance`` primitives only
  its sign means anything, which the union's ``distanceQuality`` reports.
* **Primitives with unbounded boxes.** A primitive whose box reaches plus or minus the largest
  finite value of ``T`` in some direction, such as an infinite cylinder, would make the box of
  every BVH node above it unbounded and give the build heuristics nothing to work with. The union
  keeps such primitives out of the BVH and evaluates them at every query, before the traversal, so
  that their values can prune it: a union of many bounded primitives and a few unbounded ones costs
  the BVH query plus one evaluation per unbounded primitive. ``getBVH()`` holds the bounded
  primitives and ``getUnboundedPrimitives()`` the others, and ``computeBoundingVolume()`` covers
  both.
* **Built in a** ``Pool``. The constructors take the ``Pool`` to reserve the union from first. Each
  primitive's box is its ``computeBoundingVolume()``. A union of one type can be given its own boxes
  instead, tighter ones say, as ``BVHUnion(pool, primitives, boxes)``, with an optional
  ``BVH::Construction`` strategy (SAH by default) and the ``BVH::ConstructionOptions`` that set the chosen
  method's leaf size (see :ref:`Sec:LeafSizes`).
* **Mirrored to a GPU like any pool-backed type.** Freeze the pool, mirror it, and pass
  ``rebasedView(devicePool)`` to a kernel; ``deepCopy(pool)`` duplicates the storage.
* **Primitives that live in a pool.** A mesh distance field, or a nested union, stored as a
  primitive must have been built in the same ``Pool`` as the union; the constructor checks this in
  every build, not only when assertions are enabled. The union stores such a primitive as its
  layout, which holds offsets but no location, and rebuilds it with the union's own location as it
  evaluates it (see :ref:`Chap:MemoryModel` and
  `PoolHandle <doxygen/html/classEBGeometry_1_1PoolHandle.html>`__). That is what makes a union of
  ``TriMeshSDF`` objects -- a BVH whose primitives are themselves BVHs -- evaluable on a mirrored pool
  and on a GPU. ``getBVH().getPrimitives()`` therefore returns the layouts of such primitives.

The :ref:`Chap:ExampleManyObjects` example times BVH unions of spheres, of boxes and of both together
against a plain loop over every object, and :ref:`Chap:ExampleNestedBVH` builds a union of mesh distance
fields.

.. list-table::
   :header-rows: 1
   :widths: 30 30 40

   * - Combinator
     - Class
     - Doxygen
   * - BVH-accelerated union
     - ``BVHUnion``
     - `class <doxygen/html/classEBGeometry_1_1BVHUnion.html>`__
   * - BVH-accelerated smooth union
     - ``BVHSmoothUnion``
     - `class <doxygen/html/classEBGeometry_1_1BVHSmoothUnion.html>`__

For a single-page API listing, see the Doxygen pages for the headers this page covers:
`EBGeometry_Expr.hpp <doxygen/html/EBGeometry__Expr_8hpp.html>`__ (the expression builder),
`EBGeometry_Tape.hpp <doxygen/html/EBGeometry__Tape_8hpp.html>`__ (the tape),
`EBGeometry_Affine.hpp <doxygen/html/EBGeometry__Affine_8hpp.html>`__ (the affine maps),
`EBGeometry_Blend.hpp <doxygen/html/EBGeometry__Blend_8hpp.html>`__ (the blend operators) and
`EBGeometry_BVHUnion.hpp <doxygen/html/EBGeometry__BVHUnion_8hpp.html>`__ (the BVH unions).
`EBGeometry_CSG.hpp <doxygen/html/EBGeometry__CSG_8hpp.html>`__ includes all of them.

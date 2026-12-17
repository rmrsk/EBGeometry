.. _Chap:DecidingLeaf:

Which part decides
==================

A composed object answers one question at a point, its signed distance, but an application often needs a
second: which part of the object is that? A boundary condition depends on whether a wall is the inlet, the outlet
or the casing; a material on whether a surface is the machined bore or the cast body; a picture or a label on which
object a pixel shows. The answer is the part of the composition whose surface the value at the point comes from:
its *deciding leaf*, and inside that leaf, when it holds many things, the member and the piece of surface that
decide. :ref:`Chap:LeavesAndSurfaces` gives the calls.

The deciding leaf, not the nearest one
--------------------------------------

A composition is a tree of operations whose :term:`leaves <leaf>` are its primitives, each occurrence of a
primitive counted once. It takes its value from its operands' values: a union takes the smallest, an intersection
the largest, a difference the largest of the first operand's value and the negated values of the others. Whichever
operand the value is taken from is the one that decides it, and following that choice down the composition ends at
a leaf: the :term:`deciding leaf`.

This is not the same as the primitive whose surface is geometrically nearest to the point. A composition removes
parts of its primitives' surfaces, and the nearest primitive surface may be one of those removed parts, which is no
longer part of the object. :numref:`Fig:ClosestPrimitive` shows a cross-section of the difference of a box and a
ball, a box with a ball carved out of one side. The plane is colored by the leaf that decides the value: the ball
near the cavity, on both sides of its wall, and the box everywhere else.

.. _Fig:ClosestPrimitive:
.. figure:: /_static/ClosestPrimitive.png
   :width: 70%
   :align: center

   The difference of a box and a ball, in a plane through the box's and the ball's centers, colored by the
   deciding leaf (the box is leaf 0, the ball leaf 1). The dashed lines are the parts of the two primitives'
   surfaces that the difference removed. At :math:`p_1`, outside the object beside the ball's removed cap, the
   nearest primitive surface is the ball's, but the value comes from the box, and the box decides. At
   :math:`p_2`, just outside the box's removed face, it is the other way around.

The point :math:`p_1` is the typical case: the cap of the ball that sticks out of the box is not part of the
object, so the object's surface near :math:`p_1` is the box's, and an application tagging that surface wants the
box. The deciding leaf gives it; the nearest primitive would not.

Each operation passes on a leaf as follows:

* A **union** takes the leaf of the operand it takes the value from (the smallest), an **intersection** the leaf of
  the largest. A **difference** is an intersection with the complements of the subtracted objects.
* A **smooth union, intersection or difference** blends the two most extreme operands' values and takes the leaf
  of the more extreme one.
* A **blur** takes the leaf of its center sample, a **mollification** that of its sample with the largest weight.
* A **complement, offset, shell, translation, rotation, scaling, reflection, elongation or repetition** passes on
  its operand's leaf. Every copy of a repeated object is the same leaf; the copy whose value is taken decides where,
  in the leaf's own frame, the point lies.
* A **nested composite is one leaf**: a composition fused into compiled code, which is one shape with one surface
  however it is built, a compiled composition used as a primitive of another, a BVH union of many objects, and a
  sphere cloud. A scene is therefore a composition whose leaves are its parts: it names the part that decides the
  value, and each part can be as large a composition as it likes.

The leaf also carries the point in its own frame, after the moves, turns, scalings and repetitions above it: where
the primitive itself can be asked more, a mesh for its closest face, say.

Surfaces inside a leaf
----------------------

A leaf can hold many things: a BVH union many objects, a nested composition its own leaves. The question then goes
on into the leaf, to the member whose surface decides the value there, at any depth (a member of a union inside a
nested composition). Each of these members is a :term:`surface` of the scene, numbered so that the surfaces of one
leaf are consecutive. A leaf that is one shape is one surface; a mesh is one surface, and so is a sphere cloud.
Each level drilled costs one more search for the deciding member, and only a query that asks for the surface pays
it.

Parts: a piece of a shape's own surface
---------------------------------------

A shape can have :term:`parts <part>`: the pieces of its own surface its formula tells apart, a box's six faces, a
cylinder's side and caps, a mesh's faces, a sphere cloud's spheres. The part at a point is read from the shape's own
formula at the point in its frame: the term that decides the value there. A part belongs to the shape, never to the
composition. There is no boundary representation, so a box face that a difference cuts in two is one part, and two
boxes whose faces line up into one flat face of the result are two surfaces.

Labels
------

A leaf's number depends on the order of the composition: an edit earlier in it renumbers everything after it. A
:term:`surface label`, a name given to a surface, does not. A label on a composition is a default for everything
under it, and a part of it with a label of its own keeps that one. Several objects may share a name, and nothing has
to be labeled. A mesh file can name groups of its faces (an OBJ file's groups, an ASCII STL file's named solids),
and a mesh is labeled face by face from them; any shape with parts can be labeled part by part the same way.

A repetition is one surface: all its copies are the leaf they copy, with its label and parts. Where each copy needs
its own identity, the copies are placed as objects of their own, in a union, each with a number and a label of its
own.

A label can name something that has no surface on the object: a part that a union covers entirely, or a hole that
misses the block it was meant to cut. Nothing fails then; a condition attached to that label is simply never
applied. The library can look for such names, conservatively, from boxes and shape values (see
:ref:`Chap:LeavesAndSurfaces`). When an object inside another is to keep its surface, as a second material, the two
are regions (see :ref:`Chap:Regions`), and its surface is the interface between them.

Along a ray
-----------

Every one of these questions has a counterpart along a ray (see :ref:`Chap:Rays`): the leaf, the surface, the part
and the label where the ray first crosses the surface, and, for an object of regions, where the region first
changes.

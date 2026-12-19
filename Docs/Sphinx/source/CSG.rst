.. _Chap:ConstructiveSolidGeometry:

Constructive solid geometry
=============================

Basic transformations
-----------------------

Implicit functions, and by extension also signed distance fields, can be manipulated using basic transformations (like rotations).
Every such transformation takes an implicit function :math:`I` and produces a new implicit
function :math:`I^\prime`, defined by evaluating :math:`I` at a suitably transformed query point.

The five below (translation, rotation, uniform scaling, complement and reflection) keep an exact signed
distance exact; most others give a bound (see :ref:`Chap:GeometryRepresentations`), and each operation's
quality is listed in :ref:`Chap:ImplemCSG`.

Translation
~~~~~~~~~~~~

Translating by a vector :math:`\mathbf{t}` shifts the query point back by :math:`\mathbf{t}`
before evaluating the original function:

.. math::

   I^\prime(\mathbf{x}) = I\left(\mathbf{x} - \mathbf{t}\right).

Rotation
~~~~~~~~~

Rotating by an angle :math:`\theta` about an axis :math:`a` through the origin (one of the coordinate
axes, or any other direction) applies the inverse rotation to the query point:

.. math::

   I^\prime(\mathbf{x}) = I\left(R_a(-\theta)\,\mathbf{x}\right),

where :math:`R_a(\theta)` is the rotation matrix by angle :math:`\theta` about axis :math:`a`,
counterclockwise seen from the positive end of the axis. Rotating the query point by :math:`-\theta` is what makes the *shape* itself appear
rotated by :math:`+\theta`.

Scaling
~~~~~~~~

Uniform scaling by a non-zero factor :math:`s` shrinks the query point by :math:`s` before
evaluating the original function, and scales the result back up by :math:`|s|`:

.. math::

   I^\prime(\mathbf{x}) = |s| \, I\left(\mathbf{x}/s\right).

Rescaling the value by :math:`|s|` alongside the query point is what preserves the signed
distance property (see :ref:`Chap:GeometryRepresentations`) for a scaled *signed distance*
function -- omitting it would still shrink or grow the shape correctly, but the result would no
longer report true distances. A negative :math:`s` also reflects the shape through the origin;
the absolute value keeps the inside negative.

Complement
~~~~~~~~~~~

The complement simply negates the function value, swapping the roles of "inside" and "outside":

.. math::

   I^\prime(\mathbf{x}) = -I(\mathbf{x}).

Reflection
~~~~~~~~~~~

Reflecting across one of the three coordinate planes (the :math:`yz`-, :math:`xz`-, or
:math:`xy`-plane) flips the sign of the one coordinate normal to that plane (:math:`x`,
:math:`y`, or :math:`z` respectively) before evaluating the original function. Writing
:math:`\mathbf{r}` for the vector that is :math:`+1` in the two unaffected coordinates and
:math:`-1` in the flipped one, and :math:`\odot` for the component-wise product:

.. math::

   I^\prime(\mathbf{x}) = I\left(\mathbf{r} \odot \mathbf{x}\right).

EBGeometry supports several further transformations beyond these five: offsetting (growing or
shrinking an object by a distance), shells (``Annular``: the solid within a given distance of the
surface), elongation (stretching an object by inserting a box at its center), finite repetition
(copies of an object on a grid), and blurring and mollification (smoothing a sharp surface by locally
averaging the function value). They are shown in :ref:`Chap:ExampleTransforms`,
:ref:`Chap:ExampleRepetition` and :ref:`Chap:ExampleValueOperations`.

Combining objects
-------------------

EBGeometry supports the standard operations for combining implicit functions: union,
intersection, and difference. Smooth equivalents of each are also available, which smooth the
transition between the combined objects (controlled by a blending length) instead of leaving a
sharp crease where the objects meet: a polynomial or an exponential smooth minimum :cite:`QuilezSmin`. See :ref:`Chap:ExampleBasicCSG` and :ref:`Chap:ExampleSmoothCSG`.

Parts of one solid that touch, or nearly touch, leave a surface between them in a plain union. Two blocks a hair's
breadth apart keep the walls of the gap between them, and two blocks exactly flush keep a zero of the minimum on
the shared face (:math:`\min(x, -x) = -|x|` is zero there), which ray queries and embedded-boundary codes see as a
surface inside the solid. A *welded union* closes them: where two of its operands face each other across a gap or
a contact narrower than a *weld length*, the points between them are inside, and elsewhere its value is the plain
union's. Only faces that face each other are welded. Faces side by side in one plane, or meeting at a right angle,
are not, so the outer surface keeps its shape. The weld length should be above how flush the parts are and below
what the user's grid or ray tolerance resolves. Where several gaps meet (the line where four blocks meet across two
gaps, say), the opening there is the gaps' diagonal, and it closes only if that is narrower than the weld length.
Welding the parts of one solid differs from welding regions (see :ref:`Chap:Regions`): there the parts stay apart
as regions and share one interface; here they become one solid with no surface between them.

Fast CSG operations are also supported by EBGeometry, e.g. the BVH-accelerated CSG union where one uses the BVH when searching for the relevant geometric primitive(s).
This functionality is motivated by the fact that a CSG union is normally implemented as :math:`\min\left(I_1, I_2, I_3, \ldots,I_N\right)`, which has :math:`\mathcal{O}\left(N\right)` complexity when there are :math:`N` objects.
BVH trees can reduce this to :math:`\mathcal{O}\left(\log N\right)` complexity, using the same
BVH traversal-and-pruning machinery described in :ref:`Chap:BVH` for mesh signed distances. Pruning
skips objects whose bounding boxes are farther away than the best value found so far, which is only
sound when the objects' values are distances or bounds on them, not when only their signs mean
anything. :ref:`Chap:ExampleManyObjects` compares the two. Another way to prune is to shorten the tape itself
per region of space, as libfive does :cite:`libfive,Keeter2020`: an octree over the object stores, for each cell,
the tape with the operands that cannot decide the value anywhere in that cell removed, so a point runs only its
cell's shorter tape.

Describing and evaluating a composed object
--------------------------------------------

A composed object is first *described*: an expression tree whose leaves are the objects and whose
nodes are the transformations and combinations above. The description is then *compiled* into a
flat program -- a tape -- that stores the objects in one array per kind of object and the operations
as a list of instructions referring to them. Evaluating the tape is a single loop over its
instructions, with no virtual dispatch and no pointers, which is what lets the same composed object
be evaluated on a CPU and, copied as a block of memory, on a GPU. While compiling, each node's
bounding box and how far its value can be trusted as a distance are worked out from its children's,
and a union asked to be accelerated gets a BVH over its objects' boxes (see :ref:`Sec:BVHUnions`). :ref:`Chap:Tape`
explains how an expression becomes a tape, which operations compile their operand into a separate
sub-program, and how the shape of an expression (a union nested on the left or on the right, say) uses
the tape's fixed limits.

A composed object whose structure is known when the program is written can instead be compiled
together with the program: each operation becomes a small type, and the composed object's type
spells out the whole tree. The compiler then evaluates it as it would the same object written out
by hand, with no instructions to interpret, which matters most on a GPU. Its values are the
tape's, computed by the same arithmetic. The structure is then fixed when the program is compiled,
so geometry chosen at run time still goes through the tape, which can hold such compiled objects as
its leaves. See :ref:`Chap:ExampleFusedCSG`.

The tape is the scene, and it can also say which of its leaves decides its value at a point: the
primitive whose surface the value comes from there. A union passes on the leaf of the operand it takes
the value from, a difference the leaf of whichever object bounds the result, a blend the more extreme
operand's, a blur the center of its samples'. This is what tagging a boundary or a material needs, and it is not the same as the
geometrically nearest primitive, which may be one the composition cut away. A compiled object is one
shape with one surface, however it is built: in a tape it is one leaf, so a scene of compiled parts
names the part that decides the value. :ref:`Chap:DecidingLeaf` explains it, and
:ref:`Chap:ExampleSurfaceLabels` uses it to look up what a surface is.

Objects of several materials
----------------------------

A union is one solid, with one outer surface. An object of several materials, a copper core in a plastic
jacket, is instead an *overlay*: each operand is a region, the later ones on top where they overlap, and the
surfaces between them are kept. :ref:`Chap:Regions` describes regions, their materials, and the domains a
solver computes in.

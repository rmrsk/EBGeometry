.. _Chap:GeometryComposition:

Composition in code
===================

The classes and calls for composing objects into one, compiling the composition, asking which part of it decides the
value at a point, and objects of several materials. :ref:`Chap:ConstructiveSolidGeometry` and :ref:`Chap:Regions`
explain the ideas.

* :ref:`Chap:Tape`: the program a composition is compiled into, its sub-programs and its limits.
* :ref:`Chap:ImplemCSG`: the analytic shapes, the expression builder, the tape, fused composition and BVH
  unions.
* :ref:`Chap:LeavesAndSurfaces`: which leaf, surface and part of a composition decides the value at a point,
  and labels.
* :ref:`Chap:ImplemRegions`: regions, materials, domains and their checks.

A composition can also be written as text, in the ``.ebg`` language, and read at run time: see
:ref:`Chap:Language`, and :ref:`Chap:ImplemLanguage` for the calls.

.. toctree::
   :hidden:

   Tape.rst
   ImplemCSG.rst
   LeavesAndSurfaces.rst
   ImplemRegions.rst

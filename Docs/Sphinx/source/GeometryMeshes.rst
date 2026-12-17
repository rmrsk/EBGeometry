.. _Chap:GeometryMeshes:

Meshes in code
==============

The classes and calls for surface meshes: reading a mesh from a file, the half-edge mesh, and the three mesh distance
functions. :ref:`Chap:Meshes` explains what a mesh's signed distance is.

* :ref:`Chap:Parsers`: the file readers, polygon soups and their checks.
* :ref:`Chap:ImplemDCEL`: the half-edge mesh, its face ids, and reconciling a moved mesh.
* :ref:`Chap:ImplemMeshSDF`: the three mesh distance functions, choosing between them, and the closest face.

.. toctree::
   :hidden:

   Parsers.rst
   ImplemDCEL.rst
   ImplemMeshSDF.rst

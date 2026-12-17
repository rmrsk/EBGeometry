EBGeometry: performance-portable implicit geometries and geometric queries in C++17
====================================================================================

EBGeometry turns meshes, analytic shapes, point clouds and compositions of them into geometry you can ask questions
(how far away is it, which surface is closest, where does a ray hit it, what lies nearest), and answers them fast on
CPUs and GPUs, from the same code, with no dependencies.

.. figure:: _static/studio_cooling_block.jpg
   :width: 90%
   :align: center
   :alt: ebgstudio's window on a model of a steel block cooled by water

   ``ebgstudio``, EBGeometry's modeler: it writes and checks the ``.ebg`` files that a program reads through the
   library, and shows the model as the library sees it.

.. only:: html

   .. raw:: html

      <div class="ebg-doors">
        <a class="ebg-door" href="TryTheStudio.html">
          <strong>Try it in the studio</strong>
          <span>Download ebgstudio for Linux or Windows and open a model: nothing to compile.</span>
        </a>
        <a class="ebg-door" href="Quickstart.html">
          <strong>Use it in code</strong>
          <span>Include one header, compile with C++17, and ask your geometry anything.</span>
        </a>
      </div>

.. only:: latex

   * **Try it in the studio** (:ref:`Chap:TryTheStudio`): download ``ebgstudio`` for Linux or Windows and open a model,
     with nothing to compile.
   * **Use it in code** (:ref:`Chap:Quickstart`): include one header, compile with C++17, and ask your geometry
     anything.

.. rubric:: What the library does

* **Any geometry.** Triangle meshes read from STL, PLY, OBJ or VTK, analytic shapes and your own, point clouds and
  clouds of spheres, and any composition of them: unions, intersections, differences, smooth blends, offsets,
  repetitions and transforms, and BVH-accelerated unions of thousands of objects.
* **Any query.** Signed distance (negative inside, positive outside), normals and bounding boxes, the surface and the
  primitive that decide the value at a point, ray and segment hits, and the nearest neighbors in a cloud.
* **Any hardware.** The same query runs on the host, with SIMD from SSE to AVX-512 and NEON, and on NVIDIA and AMD GPUs
  (CUDA and HIP), in ``float`` or ``double``.
* **Materials and models.** Objects of several regions, each of a material, the domains a solver computes in with
  their boundary conditions, all of it written as text in the ``.ebg`` language and read at run time.
* **No dependencies.** One header and a C++17 compiler; nothing to build or link. A renderer, with an optional window,
  shows any shape.

.. only:: html

   .. figure:: _static/f18_assembly.gif
      :width: 90%
      :align: center
      :alt: A fighter jet assembled from its parts, then cut open to show its distance field, shown in X-ray, and as
            the ray tracer's cost per pixel

      A 61-part, 310,000-triangle assembly in one BVH-accelerated union. Model adapted from the Boeing EA-18G Growler
      by Leo Zeng, from `GrabCAD <https://grabcad.com/library/boeing-ea-18g-growler-1>`__.

.. rubric:: Where to go next

* **Getting started**: :ref:`Chap:TryTheStudio`, :ref:`Chap:Quickstart`, :ref:`Chap:Building` and
  :ref:`Chap:ConfigurationOptions`.
* **The library**: the :ref:`Chap:Overview` of which queries each kind of geometry answers, then its geometry, queries,
  acceleration and where it runs.
* **Models in .ebg files**: :ref:`Chap:Language`, and :ref:`Chap:ImplemLanguage`.
* **ebgstudio, the modeler**: :ref:`Chap:Studio`, and its tutorial, :ref:`Chap:StudioCoolingBlock`.
* **Examples**: :ref:`Chap:Examples`, short programs that build on each other, each with a page.
* **The API reference**: every class and function, in the
  `Doxygen reference <https://rmrsk.github.io/EBGeometry/doxygen/html/index.html>`__.

.. only:: html

   * **The PDF**: this guide as one file, `ebgeometry.pdf <https://rmrsk.github.io/EBGeometry/ebgeometry.pdf>`__.

The source is on `GitHub <https://github.com/rmrsk/EBGeometry>`__, where issues and discussions are welcome. EBGeometry
is BSD-3-Clause licensed; if you use it in published work, please cite it (GitHub's *Cite this repository*, from
``CITATION.cff``). :ref:`Chap:Contributing` says how to contribute.

.. This is for getting rid of the TOC in html view.
.. raw:: html

   <style>
   section#getting-started,
   section#the-library,
   section#models-in-ebg-files,
   section#ebgstudio-the-modeler,
   section#examples,
   section#contributing-and-testing,
   section#references,
   section#bibliography {
     display:none;
   }
   </style>

.. only:: latex

   .. toctree::
      :caption: Contents

Getting started
***************

.. toctree::
   :maxdepth: 3
   :caption: I. Getting started
   :hidden:

   TryTheStudio.rst
   Quickstart.rst
   Building.rst
   ConfigurationOptions.rst
   Glossary.rst

The library
***********

.. toctree::
   :maxdepth: 3
   :caption: II. The library
   :hidden:

   Overview.rst

.. toctree::
   :maxdepth: 3
   :caption: II. Geometry
   :hidden:

   GeometryRepresentations.rst
   ImplemVec.rst
   GeometryMeshes.rst
   PointCloud.rst
   GeometryComposition.rst
   ImplemOctree.rst

.. toctree::
   :maxdepth: 3
   :caption: II. Queries
   :hidden:

   Queries.rst
   QueriesRays.rst
   ImplemPointCloud.rst

.. toctree::
   :maxdepth: 3
   :caption: II. Acceleration
   :hidden:

   BVH.rst
   CloudSearch.rst
   ImplemBVH.rst
   ImplemBVHTraversal.rst
   SIMDClasses.rst

.. toctree::
   :maxdepth: 3
   :caption: II. Where it runs
   :hidden:

   MemoryModel.rst
   RunningOnGPU.rst
   ThreadSafety.rst

Models in .ebg files
********************

.. toctree::
   :maxdepth: 3
   :caption: III. Models in .ebg files
   :hidden:

   Language.rst
   ImplemLanguage.rst
   LanguageModels.rst
   LanguageDomains.rst
   LanguageShapes.rst
   LanguageOperations.rst
   LanguageReference.rst

ebgstudio, the modeler
**********************

.. toctree::
   :maxdepth: 3
   :caption: IV. ebgstudio, the modeler
   :hidden:

   Studio.rst
   StudioCoolingBlock.rst
   StudioViewer.rst
   StudioCommands.rst

Examples
********

.. toctree::
   :maxdepth: 3
   :caption: V. Examples
   :hidden:

   Examples.rst
   ExamplesStart.rst
   ExamplesComposition.rst
   ExamplesMeshes.rst
   ExamplesMaterials.rst
   ExamplesManyObjects.rst
   ExamplesRays.rst
   ExamplesExtending.rst
   ExamplesTuning.rst
   Integrations.rst

Contributing and testing
************************

.. toctree::
   :maxdepth: 3
   :caption: VI. Contributing and testing
   :hidden:

   Contributing.rst
   ContributionGuidelines.rst
   TestingLocally.rst
   PerformanceTesting.rst
   ContinuousIntegration.rst
   History.rst

.. toctree::
   :maxdepth: 3
   :caption: References
   :hidden:

   ZZReferences.rst

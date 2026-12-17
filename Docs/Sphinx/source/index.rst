EBGeometry: performance-portable implicit geometries and geometric queries in C++17
====================================================================================

EBGeometry turns meshes, analytic shapes, point clouds and compositions of them into geometry you can ask questions
(how far away is it, which surface is closest, where does a ray hit it, what lies nearest), and answers them fast on
CPUs and GPUs, from the same code, with no dependencies.

.. only:: html

   .. raw:: html

      <figure class="ebg-hero">
        <video src="_static/f18_assembly.mp4" autoplay loop muted playsinline preload="auto"
               aria-label="A fighter jet assembled from its parts, then cut open to show its distance field, shown in X-ray, and as the ray tracer's cost per pixel"></video>
        <figcaption>A 61-part, 310,000-triangle assembly in one BVH-accelerated union. Model adapted from the Boeing
        EA-18G Growler by Leo Zeng, from <a href="https://grabcad.com/library/boeing-ea-18g-growler-1">GrabCAD</a>.</figcaption>
      </figure>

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

.. rubric:: Where to go next

* **Getting started**: :ref:`Chap:TryTheStudio`, :ref:`Chap:Quickstart`, :ref:`Chap:Building`,
  :ref:`Chap:ConfigurationOptions`, and the :ref:`Chap:Overview` of which queries each kind of geometry answers.
* **Geometry**: the ideas, from :ref:`Chap:GeometryRepresentations` to meshes, clouds, composition, the part that
  decides, regions, acceleration, queries, rays and rendering.
* **The library**: how EBGeometry implements them, from :ref:`Chap:LibraryDesign` to the classes and calls of each
  component, and running them on a GPU.
* **Models in .ebg files**: :ref:`Chap:Language`, and :ref:`Chap:ImplemLanguage`.
* **ebgstudio, the modeler**: :ref:`Chap:Studio`, and its tutorial, :ref:`Chap:StudioCoolingBlock`.
* **Examples**: :ref:`Chap:Examples`, short programs that build on each other, each with a page.
* **The API reference**: every class and function, in the
  `Doxygen reference <https://ebgeometry.github.io/EBGeometry/doxygen/html/index.html>`__.

.. only:: html

   * **The PDF**: this guide as one file, `ebgeometry.pdf <https://ebgeometry.github.io/EBGeometry/ebgeometry.pdf>`__.

The source is on `GitHub <https://github.com/EBGeometry/EBGeometry>`__, where issues and discussions are welcome. EBGeometry
is BSD-3-Clause licensed; if you use it in published work, please cite it (GitHub's *Cite this repository*, from
``CITATION.cff``). :ref:`Chap:Contributing` says how to contribute.

.. This is for getting rid of the TOC in html view.
.. raw:: html

   <style>
   section#getting-started,
   section#geometry,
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
   :caption: Getting started
   :hidden:

   TryTheStudio.rst
   Quickstart.rst
   Building.rst
   ConfigurationOptions.rst
   Glossary.rst
   Overview.rst

Geometry
********

.. toctree::
   :maxdepth: 3
   :caption: Geometry
   :hidden:

   GeometryRepresentations.rst
   Meshes.rst
   PointCloud.rst
   CSG.rst
   DecidingLeaf.rst
   Regions.rst
   BVH.rst
   CloudSearch.rst
   Queries.rst
   Rays.rst
   RayTracing.rst
   SphereTracing.rst
   Rendering.rst

The library
***********

.. toctree::
   :maxdepth: 3
   :caption: The library
   :hidden:

   LibraryDesign.rst
   ImplemVec.rst
   GeometryMeshes.rst
   GeometryComposition.rst
   ImplemPointCloud.rst
   ImplemBVH.rst
   ImplemBVHTraversal.rst
   SIMDClasses.rst
   ImplemOctree.rst
   QueriesRays.rst
   MemoryModel.rst
   RunningOnGPU.rst
   ThreadSafety.rst

Models in .ebg files
********************

.. toctree::
   :maxdepth: 3
   :caption: Models in .ebg files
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
   :caption: ebgstudio, the modeler
   :hidden:

   Studio.rst
   StudioCoolingBlock.rst
   StudioViewer.rst
   StudioCommands.rst

Examples
********

.. toctree::
   :maxdepth: 3
   :caption: Examples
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
   :caption: Contributing and testing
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

.. _Chap:TryTheStudio:

Try it in the studio
====================

The quickest way to see what EBGeometry does is ``ebgstudio``, its modeler: a program, ready to download, that opens
a model in a window and draws it with the library's renderer. Nothing to compile, and no code to write.

Download and open a model
-------------------------

Download the package for your system from the newest release,
`github.com/EBGeometry/EBGeometry/releases/latest <https://github.com/EBGeometry/EBGeometry/releases/latest>`__, under
*Assets*: ``ebgstudio-<version>-windows-x64.zip`` (Windows, x64) or ``ebgstudio-<version>-linux-x86_64.tar.gz``
(Linux, x86-64). Unpack it and open one of the models it comes with, from the unpacked folder:

.. code-block:: text

   ebgstudio Models/cooling_block/setup.ebg      a steel block cooled by water in a channel through it
   ebgstudio Models/nozzle/flow.ebg              a nozzle turned on a lathe, bolted down, with water flowing through it
   ebgstudio Models/gallery/model.ebg            every shape and operation of the language, once each

On Windows, ``ebgstudio.exe`` started from Explorer opens empty, and File > Open opens a model. The program is not
signed, so SmartScreen may stop it ("Windows protected your PC"): *More info*, then *Run anyway*, starts it (see
:ref:`Sec:StudioDownloading`). The package runs on the CPU; a build for a GPU is made
from source (see :ref:`Sec:StudioBuilding`).

.. figure:: _static/studio_cooling_block.jpg
   :width: 70%
   :align: center

   ``Models/cooling_block/setup.ebg`` as the window opens it: the steel block, and the water where the channel comes
   out of it.

What you see
------------

The frame in the middle is the model, ray traced: drag to orbit the camera, Ctrl + drag to pan, and the wheel to zoom
(see :ref:`Sec:ViewerKeys` for the other keys). Each region is colored by its material. The panes around the frame
show the model's text, its tree of shapes and operations, its regions and materials, and the domains a solver
computes in, with the boundary conditions on their surfaces.

Edit the model's file in any editor and save it: the window reloads it. Or change it in the window, by dragging a
param or picking a surface for a boundary condition, and the window writes the change into the file. The section
plane (in the *Analyze* mode) cuts the model open and shows its distance field. :ref:`Chap:StudioViewer` describes
the window in full.

What the studio is
------------------

A model is a ``.ebg`` file: text that describes the geometry, its regions and materials, and the domains a solver
computes in (see :ref:`Chap:Language`). ``ebgstudio`` is where such a model is written and checked. A program reads
the same file through the library (see :ref:`Chap:ImplemLanguage`) and asks it what it needs: signed distances,
regions, surfaces, ray hits, on the CPU or a GPU. The studio is one such program; everything it shows, a program of
your own can compute.

Where to go next
----------------

* :ref:`Chap:StudioCoolingBlock` builds the cooling block step by step, a few lines at a time, with the window open.
* :ref:`Chap:Quickstart` writes a first program with the library, and reads a first model in it.
* :ref:`Chap:Language` describes the ``.ebg`` language, and :ref:`Chap:Studio` the studio's commands and how to build
  it.

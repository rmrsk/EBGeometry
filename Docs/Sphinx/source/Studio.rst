.. _Chap:Studio:

ebgstudio
=========

``ebgstudio`` is EBGeometry's modeler, a program for working with models written in :ref:`Chap:Language`, with no
code to write: it opens a model in a window that reloads it whenever its files change, checks it, prints it, lists its
params and renders it. In the window, the surface groups of a model's domains are made by clicking on its surfaces, and
written back into its files. A program of your own reads the same files through the library (see
:ref:`Chap:ImplemLanguage`); the studio is where they are written and checked. :ref:`Chap:TryTheStudio` is the short
way in.

.. code-block:: text

   ebgstudio                                                      the window, empty (File > New or Open)
   ebgstudio Models/cooling_block/setup.ebg                       open the model in the window
   ebgstudio check Models/cooling_block/setup.ebg --all-domains   check it, and that its domains are complete

``Studio/`` holds the program (``main.cpp``, ``Writer.hpp``), its build files, and ``Studio/Models``, the models it
comes with: starting points to copy, each checked in every CI run. :ref:`Chap:StudioCoolingBlock` builds a model step
by step, and is the place to start; :ref:`Chap:StudioCommands` describes the commands and :ref:`Chap:StudioViewer` the
window.

Getting it
----------

``ebgstudio`` comes two ways: downloaded, ready to run on the CPU, or built from source, for the CPU or for the GPU in
the machine it runs on. A GPU build renders, and draws its window, on the GPU; a GPU binary is tied to one device
architecture and driver, so it is always built from source.

.. _Sec:StudioDownloading:

Downloading
~~~~~~~~~~~

Pre-built ``ebgstudio`` for Linux (x86-64) and Windows (x64) is attached to each release on GitHub, the newest at
`github.com/EBGeometry/EBGeometry/releases/latest <https://github.com/EBGeometry/EBGeometry/releases/latest>`__: under
*Assets*, ``ebgstudio-<version>-windows-x64.zip`` or ``ebgstudio-<version>-linux-x86_64.tar.gz`` (the *Source code*
archives beside them are the repository). Each is a package to unpack and run, with the models it comes with, and
``SHA256SUMS.txt`` holds their checksums. It runs on the CPU. On Windows, ``ebgstudio.exe`` is self-contained: it needs
nothing installed, and can be copied anywhere (the models are in the package's ``Models`` folder). On Linux, the window
needs a desktop (X11 or Wayland); SDL2 comes with the package.

The program is not signed. On Windows, a downloaded program that is not signed may be stopped by SmartScreen
("Windows protected your PC"): *More info*, then *Run anyway*, starts it; or, before starting it,
``Unblock-File .\ebgstudio.exe`` in PowerShell, in the unpacked folder.

.. _Sec:StudioBuilding:

Building
~~~~~~~~

What a build needs:

- A C++17 compiler (GCC, Clang, or on Windows MSVC or MinGW-w64's GCC), and ``make`` or CMake.
- For the window, SDL2's development package: ``libsdl2-dev`` (Debian, Ubuntu), ``SDL2-devel`` (Fedora),
  ``mingw-w64-ucrt-x86_64-SDL2`` (MSYS2), or for MSVC SDL's development package for Visual C++, from its release,
  with ``-DSDL2_DIR=<package>/cmake``. Without SDL2, ``ebgstudio`` builds without the window, and ``view``
  says so; the other commands work as they do with it.
- For the window, also git and the network the first time it is built: its panes are Dear ImGui's, its fonts Inter
  and JetBrains Mono, and its file dialogs portable-file-dialogs', which the build fetches at fixed versions and checks
  (``make`` on its first build, CMake when it configures).
- For a GPU: the CUDA toolkit (``nvcc``) for an NVIDIA GPU, or ROCm (``hipcc``) for an AMD GPU.

It builds on its own in ``Studio/``, as an example does, or with the library. Each way puts the binary in one place.

.. list-table::
   :header-rows: 1
   :widths: 30 40 30

   * - Built
     - How
     - The binary
   * - On its own, with make
     - ``cd Studio && make``
     - ``Studio/ebgstudio``
   * - On its own, with CMake
     - ``cd Studio && cmake -S . -B build && cmake --build build``
     - ``Studio/ebgstudio``
   * - With the library
     - ``-DEBGEOMETRY_BUILD_STUDIO=ON`` (on whenever the tests are built)
     - ``<build>/Studio/ebgstudio``
   * - Installed
     - the above, then ``cmake --install <build>`` (with the library's headers)
     - ``<prefix>/bin/ebgstudio``

Built on its own, it takes the examples' switches: ``VIEWER=OFF`` builds it without the window, and
``EBGEOMETRY_HOME`` points at the library elsewhere (with CMake, ``-DEBGEOMETRY_VIEWER=OFF``).

**For a GPU**, the build is given the GPU's architecture, and the binary runs on GPUs of that architecture:

.. list-table::
   :header-rows: 1
   :widths: 14 43 43

   * -
     - make
     - CMake
   * - NVIDIA
     - ``make GPU=CUDA``, or ``make GPU=CUDA CUDA_ARCH=sm_89``
     - ``-DEBGEOMETRY_STUDIO_GPU=CUDA``, or with ``-DCMAKE_CUDA_ARCHITECTURES=89``
   * - AMD
     - ``make GPU=HIP HIP_ARCH=gfx1100``
     - ``-DEBGEOMETRY_STUDIO_GPU=HIP -DCMAKE_HIP_ARCHITECTURES=gfx1100``

- **NVIDIA:** without an architecture, the build takes that of the GPU in the machine that builds it (from
  ``nvidia-smi``), so on the machine it will run on, ``make GPU=CUDA`` is all it takes. For another GPU, give its
  compute capability without the dot: ``nvidia-smi --query-gpu=compute_cap --format=csv,noheader`` on that machine
  prints ``8.9`` for ``sm_89``. Without a GPU in the building machine, the build is for ``sm_70``.
- **AMD:** the architecture is not detected: give it. ``rocminfo | grep gfx`` names it (``gfx1100``, ``gfx90a``,
  ``gfx942``). Without one, the build is for ``gfx90a``.
- A GPU build compiles its render kernels in parallel, one file each, and takes much more memory and time than a CPU
  build: ``make`` runs ``JOBS`` compilations at once (``JOBS=3`` for a machine with less memory, ``JOBS=1`` for one at
  a time), and CMake as many as ``cmake --build`` is given with ``-j``.

It builds models in single precision (``float``), the precision of the pre-built packages. ``PRECISION=double``
(CMake: ``-DEBGEOMETRY_STUDIO_PRECISION=double``) builds it in double precision, for a model whose features are too
small for ``float`` at its coordinates (about seven significant digits). Which of the two renders faster depends on the
machine; see :ref:`Sec:ChoosingPrecision`.

**On Windows**, the binary is ``ebgstudio.exe``, built for the CPU: with MSVC through CMake (add ``-G Ninja``), and
with MinGW-w64 through CMake or, in MSYS2's shell, ``make``. :ref:`Sec:BuildingWindows` sets up either compiler and
SDL2, and says what differs from Linux. From the repository's root, optimized, with its window:

.. code-block:: powershell

   cmake -S . -B build\studio -G Ninja -DCMAKE_BUILD_TYPE=Release -DEBGEOMETRY_BUILD_STUDIO=ON -DEBGEOMETRY_VIEWER=SDL2
   cmake --build build\studio --target ebgstudio --parallel
   .\build\studio\Studio\ebgstudio.exe

To start it from Explorer, copy the DLLs it needs beside it: ``SDL2.dll``, and with MinGW-w64 ``libstdc++-6.dll``,
``libgcc_s_seh-1.dll`` and ``libwinpthread-1.dll`` from ``C:\msys64\ucrt64\bin``. CI builds it with both compilers; a
GPU build on Windows is not tested.

**To check a build**, from ``Studio/``:

.. code-block:: text

   ebgstudio check Models/cooling_block/setup.ebg --all-domains     the model builds, and its domains are complete
   ebgstudio render Models/cooling_block/setup.ebg -o frame.ppm     an image of it, on the GPU in a GPU build
   ebgstudio Models/cooling_block/setup.ebg                         the window

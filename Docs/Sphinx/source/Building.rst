.. _Chap:Building:

Building
=========

How you point your own build system at EBGeometry depends on your toolchain. Pick the
section below that matches your workflow: :ref:`Sec:BuildingCMake`, :ref:`Sec:BuildingGNUMake`,
or :ref:`Sec:BuildingDirectCompile`. All three methods expose the same configuration knobs —
described in :ref:`Chap:ConfigurationOptions`. They work on Linux, macOS and Windows; on Windows, start with
:ref:`Sec:BuildingWindows`, which sets up Visual Studio's compiler or MinGW-w64 and builds ``ebgstudio``, the tests
and the examples. To build the ``ebgstudio`` program, for the CPU or a GPU, see :ref:`Sec:StudioBuilding`.

.. contents:: On this page
   :local:
   :depth: 2

.. _Sec:BuildingCMake:

CMake
------

EBGeometry can be consumed in three ways from CMake: by letting CMake fetch it at configure time
with ``FetchContent``, by adding a local clone with ``add_subdirectory``, or by installing it and
using ``find_package``. All three give you the ``INTERFACE`` target ``EBGeometry::EBGeometry``, which
adds EBGeometry's include directory and requires C++17 of the targets that link against it. It adds
no SIMD or other architecture flags unless you ask for them (:ref:`Sec:BuildingCMakeSIMD`).

FetchContent (recommended for quick integration)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Add the following to your ``CMakeLists.txt``:

.. code-block:: cmake

   cmake_minimum_required(VERSION 3.16)
   project(MyProject CXX)

   set(CMAKE_CXX_STANDARD 17)
   set(CMAKE_CXX_STANDARD_REQUIRED ON)

   include(FetchContent)
   FetchContent_Declare(
     EBGeometry
     GIT_REPOSITORY https://github.com/rmrsk/EBGeometry.git
     GIT_TAG        main   # or a commit hash, to pin a version
   )
   FetchContent_MakeAvailable(EBGeometry)

   add_executable(my_program main.cpp)

   # Link against the interface target — this adds the include path automatically
   target_link_libraries(my_program PRIVATE EBGeometry::EBGeometry)

A local clone
~~~~~~~~~~~~~

.. code-block:: cmake

   add_subdirectory(/path/to/EBGeometry EBGeometry_build)
   target_link_libraries(my_program PRIVATE EBGeometry::EBGeometry)

Installing, and ``find_package``
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Installing copies the headers to ``<prefix>/include/EBGeometry`` and a CMake package to
``<prefix>/share/cmake/EBGeometry``:

.. code-block:: bash

   cmake -S /path/to/EBGeometry -B build-ebgeometry -DCMAKE_INSTALL_PREFIX=/opt/ebgeometry
   cmake --install build-ebgeometry

With ``-DEBGEOMETRY_BUILD_STUDIO=ON`` it also installs ``ebgstudio`` to ``<prefix>/bin``, which then builds first
(``cmake --build build-ebgeometry`` before installing; see :ref:`Chap:Studio`).

A project then finds it with ``find_package``, passing ``-DCMAKE_PREFIX_PATH=/opt/ebgeometry`` when
it configures:

.. code-block:: cmake

   find_package(EBGeometry 1.0 REQUIRED)
   target_link_libraries(my_program PRIVATE EBGeometry::EBGeometry)

The installed package carries neither SIMD flags nor ``EBGEOMETRY_ENABLE_ASSERTIONS``, whatever
they were set to when installing: those are for the project that uses it to choose.

.. _Sec:BuildingCMakeSIMD:

Enabling SIMD in CMake
~~~~~~~~~~~~~~~~~~~~~~~~

The ``EBGEOMETRY_SIMD`` cache variable (``avx512``, ``avx``, ``sse41`` or ``none`` on x86-64; ``neon`` or
``none`` on aarch64) makes the ``EBGeometry::EBGeometry`` target add the matching flags to every target in
the same build that links against it; a level the target processor does not have is a configure error. Its
default is ``none`` when another project pulls EBGeometry in, since SIMD flags produce binaries that fail on
processors without those instructions, and the target processor's level when EBGeometry itself is the
project being built (its tests, examples and performance probes): ``avx`` on x86-64, ``neon`` on aarch64,
``none`` elsewhere. ``neon`` adds no flag, since every aarch64 compiler enables NEON, so an aarch64 build
takes the NEON code paths with either level. To opt in from a project
that uses ``FetchContent`` or ``add_subdirectory``, set it first:

.. code-block:: cmake

   set(EBGEOMETRY_SIMD "avx" CACHE STRING "")
   FetchContent_MakeAvailable(EBGeometry)

or pass ``-DEBGEOMETRY_SIMD=avx`` when configuring. The ``EBGEOMETRY_HOST_TUNED_DEFAULTS`` option,
which widens the default triangle groups to these flags' register width, follows the same rule: on
when EBGeometry is the project being built without a GPU backend, off when another project pulls it
in (see :ref:`Sec:DefaultKW`). With an installed EBGeometry, or to choose flags per target, pass
architecture flags via ``target_compile_options``:

.. code-block:: cmake

   # AVX + FMA (recommended for modern x86-64)
   target_compile_options(my_program PRIVATE -mavx -mfma -msse4.1)

   # AVX-512F, if your target machines are guaranteed to support it
   target_compile_options(my_program PRIVATE -mavx512f -mavx2 -mavx -mfma -msse4.1)

   # Or for maximum portability, auto-detect via march=native:
   # target_compile_options(my_program PRIVATE -march=native)

   # MSVC names the instruction set instead: AVX2 with FMA, or AVX-512
   # target_compile_options(my_program PRIVATE /arch:AVX2)

See :ref:`Chap:ConfigurationOptions` for what SIMD acceleration means for EBGeometry.

Enabling assertions in CMake
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

With ``FetchContent`` or ``add_subdirectory``, the ``EBGEOMETRY_ENABLE_ASSERTIONS`` option makes the
``EBGeometry::EBGeometry`` target define ``EBGEOMETRY_ENABLE_ASSERTIONS`` for every target that links
against it. With an installed EBGeometry, define it yourself:

.. code-block:: cmake

   target_compile_definitions(my_program PRIVATE EBGEOMETRY_ENABLE_ASSERTIONS)

Then at configure time:

.. code-block:: bash

   cmake -B build -DEBGEOMETRY_ENABLE_ASSERTIONS=ON -DCMAKE_BUILD_TYPE=Debug
   cmake --build build

See :ref:`Chap:ConfigurationOptions` for assertion semantics and the recommended
build-type/assertion matrix.

.. tip::

   If you are building EBGeometry itself (rather than consuming it from another
   project) — for example to run its unit test suite or the bundled examples — the
   repository ships ready-made CMake presets that set these options for you.
   See :ref:`Chap:TestingLocally`.

.. _Sec:BuildingGNUMake:

GNU make
---------

A minimal ``Makefile``
~~~~~~~~~~~~~~~~~~~~~~~~

A minimal ``Makefile`` that compiles a single ``main.cpp`` against EBGeometry:

.. code-block:: make

   # Path to the root of the EBGeometry source tree
   EBGEOMETRY_DIR := /path/to/EBGeometry

   CXX      := g++
   CXXFLAGS := -std=c++17 -O3 -mavx -mfma -msse4.1
   CXXFLAGS += -I$(EBGEOMETRY_DIR)

   # Uncomment to enable runtime assertions:
   # CXXFLAGS += -DEBGEOMETRY_ENABLE_ASSERTIONS

   TARGET   := my_program
   SRCS     := main.cpp

   $(TARGET): $(SRCS)
   	$(CXX) $(CXXFLAGS) $^ -o $@

   .PHONY: clean
   clean:
   	rm -f $(TARGET)

Because EBGeometry is header-only, there are no object files or static libraries
to build; the ``$(TARGET)`` rule is the only build step required. Every example under
:file:`Examples/<something>` ships a ``GNUmakefile`` built on this pattern, adding the precision, the
assertions, the viewer and the GPU switches (see :ref:`Chap:Examples`). On Windows, GNU make runs in MSYS2 with
MinGW-w64's GCC (:ref:`Sec:BuildingWindows`); with Visual Studio's compiler, use CMake.

Conditional SIMD selection
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

To choose the SIMD level at make-time rather than hard-coding it:

.. code-block:: make

   EBGEOMETRY_DIR := /path/to/EBGeometry

   CXX      := g++
   CXXFLAGS := -std=c++17 -O3 -I$(EBGEOMETRY_DIR)

   # SIMD=avx (default), sse41, or none
   SIMD ?= avx
   ifeq ($(SIMD),avx)
     CXXFLAGS += -mavx -mfma -msse4.1
   else ifeq ($(SIMD),sse41)
     CXXFLAGS += -msse4.1
   endif

   # Assertions: make ASSERTIONS=1 to enable
   ifeq ($(ASSERTIONS),1)
     CXXFLAGS += -DEBGEOMETRY_ENABLE_ASSERTIONS
   endif

   TARGET := my_program
   $(TARGET): main.cpp
   	$(CXX) $(CXXFLAGS) $< -o $@

Invoke with, for example:

.. code-block:: bash

   make SIMD=avx                    # AVX + FMA (default)
   make SIMD=sse41 ASSERTIONS=1     # SSE4.1, assertions on
   make SIMD=none                   # scalar fallback

See :ref:`Chap:ConfigurationOptions` for what SIMD acceleration means for EBGeometry, and for
the semantics of ``EBGEOMETRY_ENABLE_ASSERTIONS``.

.. _Sec:BuildingDirectCompile:

Direct compilation
--------------------

EBGeometry is header-only, so the simplest way to use it is to point your compiler's include
path directly at the repository and compile.  There is no library to build or link against.

Minimal build
~~~~~~~~~~~~~~

The only mandatory flag is an include path:

.. code-block:: bash

   g++ -std=c++17 -O3 -I/path/to/EBGeometry main.cpp -o my_program

Replace ``g++`` with ``clang++``, ``icpx``, or another C++17-capable compiler as needed. With Visual Studio's
compiler, in its developer shell (see :ref:`Sec:BuildingWindows` for the flags a large program needs there):

.. code-block:: powershell

   cl /std:c++17 /O2 /EHsc /permissive- /bigobj /I C:\path\to\EBGeometry main.cpp /Fe:my_program.exe

.. note::

   ``-O3`` is strongly recommended.
   The innermost loops (BVH traversal, SIMD triangle evaluation, and SDF queries)
   contain tight ``if constexpr`` branches and inlined intrinsics that only collapse
   into efficient machine code with full optimization enabled.

Enabling SIMD acceleration
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

EBGeometry detects the available SIMD instruction set at compile time using the
standard pre-defined macros ``__AVX512F__``, ``__AVX__`` and ``__SSE4_1__`` (with MSVC, which defines no
``__SSE4_1__``, its AVX levels stand for SSE4.1).
Pass the corresponding flags to expose the widest register set supported by your CPU:

.. list-table::
   :header-rows: 1
   :widths: 30 45 25

   * - Target ISA
     - GCC / Clang flag(s)
     - MSVC flag
   * - AVX-512F (recent server/HEDT CPUs)
     - ``-mavx512f -mavx2 -mavx -mfma -msse4.1``
     - ``/arch:AVX512``
   * - AVX + FMA (most x86-64 processors)
     - ``-mavx -mfma -msse4.1``
     - ``/arch:AVX2``
   * - SSE 4.1 (older or constrained targets)
     - ``-msse4.1``
     - *(no such level)*
   * - No SIMD (portable fallback)
     - *(none)*
     - *(none)*

A typical production build targeting a modern x86-64 workstation:

.. code-block:: bash

   g++ -std=c++17 -O3 -mavx -mfma -msse4.1 \
       -I/path/to/EBGeometry \
       main.cpp -o my_program

The ``-msse4.1`` flag is subsumed by ``-mavx`` on GCC but is harmless to include.
On Apple Silicon (M-series) no flag is needed — the library automatically uses the
scalar path, which remains correct though not SIMD-vectorized.

.. tip::

   Use ``-march=native`` to let the compiler choose every ISA extension supported by
   the build machine.  This gives the fastest binary but produces a non-portable
   executable:

   .. code-block:: bash

      g++ -std=c++17 -O3 -march=native \
          -I/path/to/EBGeometry \
          main.cpp -o my_program

See :ref:`Chap:ConfigurationOptions` for what SIMD acceleration means for EBGeometry.

Enabling runtime assertions
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

EBGeometry ships an assertion macro ``EBGEOMETRY_EXPECT(cond)`` (defined in
``Source/EBGeometry_Macros.hpp``, included automatically through the library), disabled by
default.  To activate it:

.. code-block:: bash

   g++ -std=c++17 -O0 -g \
       -DEBGEOMETRY_ENABLE_ASSERTIONS \
       -I/path/to/EBGeometry \
       main.cpp -o my_program_debug

Checks on what a caller controls (``EBGEOMETRY_REQUIRE``) are on in every build and need no flag.
See :ref:`Chap:ConfigurationOptions` for assertion semantics, the diagnostic message format, and
the recommended build-type/assertion matrix.

.. _Sec:BuildingWindows:

Windows
-------

EBGeometry builds on Windows with Visual Studio's compiler (MSVC) and with MinGW-w64's GCC, through CMake or by
hand; CI builds and runs the unit tests and builds ``ebgstudio`` with both. Everything else on this page holds on
Windows too; this section says how to set up either compiler, how to build EBGeometry's own programs with it, and
what differs from Linux.

Setting up MSVC
~~~~~~~~~~~~~~~

Install Visual Studio, or only its Build Tools, with the *Desktop development with C++* workload, which brings the
compiler, CMake and Ninja. Build from the *Developer PowerShell for VS* (or the *x64 Native Tools Command Prompt*)
from the Start menu, where ``cl``, ``cmake`` and ``ninja`` are on the path. Give CMake ``-G Ninja``: Visual Studio's
own generator, the default otherwise, puts each build type's programs in a folder of its own.

The window of ``ebgstudio`` and the examples needs SDL2. Download SDL2's development package for Visual C++
(``SDL2-devel-2.x.y-VC.zip`` from `SDL's releases <https://github.com/libsdl-org/SDL/releases>`__), unpack it, and
tell CMake where it is; the programs find ``SDL2.dll`` on the path, or beside them:

.. code-block:: powershell

   $env:SDL2_DIR = "C:\SDL2-2.30.10\cmake"
   $env:PATH = "C:\SDL2-2.30.10\lib\x64;$env:PATH"

Setting up MinGW-w64
~~~~~~~~~~~~~~~~~~~~

MinGW-w64's GCC comes with `MSYS2 <https://www.msys2.org>`__ (``winget install --id MSYS2.MSYS2``). Open its
*UCRT64* shell from the Start menu, update it with ``pacman -Syu`` (again after it restarts), and install the
compiler, CMake, Ninja, GNU make and SDL2:

.. code-block:: bash

   pacman -S --needed git make mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake \
                      mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-SDL2

Build in the UCRT64 shell, where everything on this page works as on Linux, GNU make included. From PowerShell,
put ``C:\msys64\ucrt64\bin`` first on the path; the programs then find SDL2's and GCC's DLLs there.

Building EBGeometry's own programs
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The presets work with either compiler, given ``-G Ninja`` (and ``-DCMAKE_CXX_COMPILER=cl`` for MSVC, so that CMake
does not pick another compiler on the path):

.. code-block:: powershell

   cmake --preset debug -G Ninja -DCMAKE_CXX_COMPILER=cl -DEBGEOMETRY_VIEWER=SDL2
   cmake --build --preset debug --parallel
   ctest --preset debug

``ebgstudio`` alone, optimized, with its window:

.. code-block:: powershell

   cmake -S . -B build\studio -G Ninja -DCMAKE_BUILD_TYPE=Release -DEBGEOMETRY_BUILD_STUDIO=ON -DEBGEOMETRY_VIEWER=SDL2
   cmake --build build\studio --target ebgstudio --parallel
   .\build\studio\Studio\ebgstudio.exe

An example builds on its own in its folder, with CMake (``cmake -S . -B build -G Ninja``, then ``cmake --build
build``) or, in MSYS2, with ``make``; either puts ``<Example>.exe`` in the folder (Windows runs programs only by that
name, where Linux has ``<Example>.ex``). To start ``ebgstudio`` or an example from Explorer, copy the DLLs it needs
beside it: ``SDL2.dll``, and with MinGW-w64 ``libstdc++-6.dll``, ``libgcc_s_seh-1.dll`` and
``libwinpthread-1.dll`` from ``C:\msys64\ucrt64\bin``.

What differs from Linux
~~~~~~~~~~~~~~~~~~~~~~~

- **SIMD.** MSVC names a whole instruction set: ``EBGEOMETRY_SIMD=avx`` gives ``/arch:AVX2`` (the first level with
  FMA) and ``avx512`` gives ``/arch:AVX512``. MSVC has no level that enables only SSE4.1, so ``sse41`` is a configure
  error with MSVC. By hand, pass ``/arch:AVX2`` where Linux takes ``-mavx -mfma``.
- **Large object files.** A program that uses much of the library can exceed the default object format's section
  limit: compile with ``/bigobj`` (MSVC) or ``-Wa,-mbig-obj`` (MinGW-w64). EBGeometry's own tests, examples and
  ``ebgstudio`` are built with them, and with MSVC ``/permissive-``, ``/utf-8`` and ``/Zc:__cplusplus``. A project
  that pulls EBGeometry in through ``add_subdirectory`` or ``FetchContent`` gets none of these from it, and adds what
  its own programs need.
- **The stack.** A Windows program's main thread gets a 1 MB stack (2 MB with MinGW-w64), where Linux and macOS give
  8 MB. The ``.ebg`` language's depth limits are set for 8 MB, so a program that reads deeply nested models should
  ask for it: link with ``/STACK:8388608`` (MSVC) or ``-Wl,--stack,8388608`` (MinGW-w64). EBGeometry's own tests,
  examples and ``ebgstudio`` do.
- **<windows.h>.** It defines ``min``, ``max`` (unless ``NOMINMAX`` is defined) and ``interface`` as macros.
  ``EBGeometry.hpp`` sets them aside while it is read and restores them after, so ``<windows.h>`` may come before or
  after it. A single EBGeometry header included after ``<windows.h>`` stops with an error that says which macro to
  remove; a program's own call of ``SurfaceSelector::interface`` needs ``interface`` undefined where it is written.
- **Paths.** ``ebgstudio`` runs with UTF-8 as its code page, so it opens models and meshes in folders whose names
  are outside the system's code page. A program of your own that takes such paths as ``std::string`` needs the same
  (an application manifest with ``activeCodePage`` set to ``UTF-8``), or ``std::filesystem::u8path``.
- **Line endings.** The repository checks its files out with LF line endings on every system
  (``.gitattributes``), and the files the library writes use LF.

.. _Sec:BuildingGPU:

GPU builds (CUDA and HIP)
-------------------------

A translation unit compiled by nvcc (CUDA) or by hipcc or clang in HIP mode sees EBGeometry's
``EBGEOMETRY_HOST_DEVICE`` functions as ``__host__ __device__``, so every query can be called from a
kernel: the analytic shapes, fused compositions and tapes, the mesh signed distance functions, the BVH
unions, the queries of ``PointCloudBVH`` and ``PointCloudHashGrid``, ray queries, and
``approximateBoundingVolumeOctree`` and ``normal`` (given a device-callable function). The backend is detected from the compiler
(``__CUDACC__`` or ``__HIPCC__``); there is nothing to define. Any other compiler, a SYCL or OpenACC
one included, sees host code only. The only requirement is C++17. No other flag is needed -- in particular not nvcc's
``--expt-relaxed-constexpr``, which the library's device code is written to avoid (see
:ref:`Sec:WritingDeviceCode`). A callable passed to a query (a traversal's callbacks, a visitor, a function to sample) may
be a host lambda when the query runs on the host; one used on a device must be callable there (a
``__host__ __device__`` functor, or a lambda written inside device code): nvcc compiles a call to a
host-only callable from device code to nothing, without an error.

.. code-block:: bash

   nvcc  -std=c++17 -O3 -I/path/to/EBGeometry my_kernels.cu  -o my_program
   hipcc -std=c++17 -O3 -I/path/to/EBGeometry my_kernels.hip -o my_program

In CMake, enable the language and compile the sources that launch kernels as CUDA or HIP:

.. code-block:: cmake

   enable_language(CUDA)   # or HIP
   add_executable(my_program my_kernels.cu main.cpp)
   target_link_libraries(my_program PRIVATE EBGeometry::EBGeometry)

The SIMD flags from :ref:`Sec:BuildingCMakeSIMD` apply to C++ sources only, never to a CUDA or HIP
compile. A HIP compile that is given host SIMD flags anyway (``-mavx`` in ``CMAKE_HIP_FLAGS``) is
fine: the SIMD code paths are compiled for the host pass only.

Objects are built on the host and reach the device by mirroring their ``Pool`` into device memory
and taking a ``rebasedView()`` onto the mirror, which a kernel receives by value, or by being built
in managed memory and rebased onto their own pool; see :ref:`Chap:MemoryModel`. The example
:ref:`Chap:ExampleCustomShape` shows the second, and :ref:`Chap:ExampleMeshSDF` and most other
examples the first (see :ref:`Sec:ExamplesGPU`).

To run a query on many inputs without writing a kernel, write it as a trivially copyable functor
with an ``EBGEOMETRY_HOST_DEVICE`` call operator that holds what it evaluates by value, and call
``GPU::transform(query, inputs, results)``. In a CUDA or HIP translation unit it runs the query in a kernel,
and in a plain C++ build in a host loop, so one source serves both. See :ref:`Chap:RunningOnGPU` for
what each call does, what timing it measures, and the launch settings (:ref:`Sec:LaunchSettings`).

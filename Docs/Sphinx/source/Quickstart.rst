.. _Chap:Quickstart:

.. _Chap:ObtainingEBGeometry:

Use it in code
==============

EBGeometry is a C++17 library: this page gets it, compiles a first program with it, and reads a first model, written
in the ``.ebg`` language, into a program.

.. _Sec:Cloning:

Getting the code
----------------

Clone the repository from `GitHub <https://github.com/EBGeometry/EBGeometry>`_, with its submodule:

.. code-block:: bash

   git clone --recurse-submodules https://github.com/EBGeometry/EBGeometry.git

The library itself is header-only and needs nothing else. The submodule,
`common-3d-test-models <https://github.com/alecjacobson/common-3d-test-models>`_, holds the meshes some
examples read by default (in ``common-3d-test-models/data/``); a clone without it gets it later with
``git submodule update --init``.

A first program
---------------

There is nothing to build or link: include :file:`EBGeometry.hpp`, from the repository root, and compile
with C++17.

.. code-block:: cpp

   #include <iostream>

   #include <EBGeometry.hpp>

   using namespace EBGeometry;
   using T = double;

   int
   main()
   {
     // A box with a ball cut out of one corner.
     const BoxSDF<T>    box(Vec3T<T>(-1, -1, -1), Vec3T<T>(1, 1, 1));
     const SphereSDF<T> ball(Vec3T<T>(1, 1, 1), T(0.8));

     // Compile the composition into a tape, whose memory lives in a pool.
     Pool          pool(hostMemoryResource());
     const Tape<T> object(pool, Difference(box, ball));

     // Negative inside, positive outside.
     for (const Vec3T<T>& p : {Vec3T<T>(0, 0, 0), Vec3T<T>(0.9, 0.9, 0.9), Vec3T<T>(2, 0, 0)}) {
       std::cout << p << ": " << object.signedDistance(p) << '\n';
     }
   }

.. code-block:: bash

   g++ -std=c++17 -O3 -I/path/to/EBGeometry main.cpp -o first.ex && ./first.ex

On Windows, with Visual Studio's compiler in its developer shell (with MinGW-w64, the line above with
``first.exe``):

.. code-block:: powershell

   cl /std:c++17 /O2 /EHsc /permissive- /I C:\path\to\EBGeometry main.cpp /Fe:first.exe; .\first.exe

The origin is inside the box, about 0.93 from the ball's surface; the point near the corner is in the hole
the ball cut; the last is outside, 1 from the box's face. :ref:`Chap:Building` describes adding EBGeometry to
a CMake or make project, and :ref:`Sec:BuildingWindows` setting up either compiler on Windows.

A first model
-------------

The same object can be written as text, in the ``.ebg`` language, and read at run time. In a file ``first.ebg``:

.. code-block:: text

   ebg 1

   param r = 0.8   # the ball's radius

   cube = box((-1, -1, -1), (1, 1, 1))
   ball = sphere((1, 1, 1), radius = r)

   object difference(cube, ball)

The program reads it with ``Language::read()``, from a header of its own, and compiles its object into a tape as the
first program did; from there on, nothing knows the object came from a file:

.. code-block:: cpp

   #include <iostream>

   #include <EBGeometry.hpp>
   #include <Source/EBGeometry_Language.hpp>

   using namespace EBGeometry;
   using T = double;

   int
   main()
   {
     Pool pool(hostMemoryResource());

     // Read the model; a model with errors throws them all, each with its file, line and column.
     const auto    model = Language::read<T>("first.ebg", pool);
     const Tape<T> object(pool, model.object());

     for (const Vec3T<T>& p : {Vec3T<T>(0, 0, 0), Vec3T<T>(0.9, 0.9, 0.9), Vec3T<T>(2, 0, 0)}) {
       std::cout << p << ": " << object.signedDistance(p) << '\n';
     }
   }

It is compiled as the first program was, and prints the same distances. Change ``r`` in the file and run it again:
nothing is compiled. A program can also set a param as it reads the model
(``Language::read<T>("first.ebg", pool, {{"r", "0.5"}})``). ``ebgstudio first.ebg`` opens the model in a window that
reloads it on every save (see :ref:`Chap:TryTheStudio`), which is the easiest way to write one.

Where to go next
----------------

* **The examples** (:ref:`Chap:Examples`) build on each other, from the analytic shapes to meshes, many
  objects, rays and GPUs, each a short program with a page. The first runs without the submodule:

  .. code-block:: bash

     cd Examples/Shapes
     make && ./Shapes.ex

* **The library** starts with the :ref:`Chap:Overview`, which shows which queries each kind of geometry answers and
  lists the classes and calls by task; the sections after it explain each idea, then its classes and calls.
* **Models in .ebg files** start with :ref:`Chap:Language`, which describes a model, its regions, materials and
  domains as text, and :ref:`Chap:ImplemLanguage`, the calls that read one.

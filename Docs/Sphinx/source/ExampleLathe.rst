.. _Chap:ExampleLathe:

Lathe
=====

A profile is a closed outline drawn in a plane, of straight edges, circular arcs and Bezier curves.
`ProfileSDF <doxygen/html/classEBGeometry_1_1ProfileSDF.html>`__ turns it about the y axis, as a lathe turns a
part, or extrudes it along y. The program turns a nozzle, extrudes a plate with a hole bored through it, and asks
the nozzle for its distance, its box, its parts and where a ray meets it. The source is at
:file:`Examples/Lathe/main.cpp`.

.. figure:: /_static/example_Lathe.jpg
   :width: 60%
   :align: center

   The turned nozzle, and the extruded plate with its bore.

Drawing a profile
-----------------

A `Profile <doxygen/html/classEBGeometry_1_1Profile.html>`__ starts at a point and goes one edge at a time, each
from where the last ended, and closes itself with a straight edge back to the start:

.. code-block:: c++

   const Profile<T> nozzle = Profile<T>({0, 0})
                               .lineTo({0.8, 0})
                               .lineTo({0.8, 0.8})
                               .arcTo({0.45, 1.4}, -0.6)                  // negative: turns right
                               .quadTo({0.3, 1.8}, {0.45, 2.2})          // control point, end
                               .cubicTo({0.6, 2.4}, {0.7, 2.6}, {0.6, 2.8}, 1E-4)
                               .lineTo({0, 2.8});
   const ProfileSDF<T> turned = ProfileSDF<T>::revolve(nozzle);

For a turned profile the points are (r, y), r the distance from the axis, and every r must be at least 0; the
outline may run along the axis, as the nozzle's closing edge does. An arc is given by its end and a signed radius:
positive turns left, negative right. A cubic Bezier curve is drawn as quadratic ones that stay within the
tolerance given. ``ProfileSDF<T>::extrude(profile, height)`` takes the points as (x, z) and sweeps them from
y = 0 to the height.

Asking it
---------

The distance is exact, and so is the ray tracing: a ray meets each edge's surface of revolution where a
polynomial has its roots, without marching. The parts are the edges as drawn, a cubic one part and the closing
edge last, and an extruded profile's two ends after them; the program prints the part nearest each of three
points, the surface a boundary condition there would be set on. The plate is an ordinary shape in a
composition: ``Difference`` bores a ``CylinderSDF`` through it.

Looking at it
-------------

The viewer shows the nozzle and the bored plate side by side. The window needs SDL2 and is built with ``make
VIEWER=SDL2`` or ``cmake -DEBGEOMETRY_VIEWER=SDL2`` (see :ref:`Sec:ConfigViewer`); otherwise, and with
``--no-view`` or without a display, ``view()`` prints why and returns. Drag to orbit and scroll to zoom; the
window lists its other keys (see :ref:`Sec:ViewerKeys`).

Building and running
--------------------

See :ref:`Chap:Building` for how to compile it with CMake, GNU Make, or a direct compiler invocation.
Built for a GPU (see :ref:`Sec:ExamplesGPU`), the window renders on the device.

.. code-block:: bash

   cd Examples/Lathe
   ./Lathe.ex

// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Profiles: a closed outline of straight edges, arcs and Bezier curves, drawn in a plane and turned about an axis,
// as a lathe turns a part, or extruded. The program turns a nozzle, extrudes a plate and bores a hole in it, asks
// each for its distance, its box, the part of its surface nearest a point and where a ray first meets it, and shows
// both in the viewer. See README.md.

#include <iomanip>
#include <iostream>

#include <EBGeometry.hpp>

// Floating-point precision. Overridable from CMake (-DEBGEOMETRY_PRECISION=float).
#ifndef EBGEOMETRY_PRECISION
#define EBGEOMETRY_PRECISION double
#endif

using T       = EBGEOMETRY_PRECISION;
using Vec2    = EBGeometry::Vec2T<T>;
using Vec3    = EBGeometry::Vec3T<T>;
using Expr    = EBGeometry::Expr<T>;
using Tape    = EBGeometry::Tape<T>;
using Profile = EBGeometry::Profile<T>;
using Solid   = EBGeometry::ProfileSDF<T>;

int
main(int argc, char* argv[])
{
  // ── Draw the outline ───────────────────────────────────────────────────────────────────────────────
  //
  // A nozzle in (r, y), r the distance from the axis. The outline starts on the axis and goes edge by edge: a
  // straight edge, an arc (an end and a radius; negative turns right, here into a concave throat), a quadratic
  // Bezier curve (a control point and an end), a cubic one (drawn as quadratic ones within a tolerance), and a
  // straight edge back to the axis. It closes itself down the axis, which a turned profile may lie on.
  const Profile nozzle = Profile(Vec2(T(0), T(0)))
                           .lineTo(Vec2(T(0.8), T(0)))
                           .lineTo(Vec2(T(0.8), T(0.8)))
                           .arcTo(Vec2(T(0.45), T(1.4)), T(-0.6))
                           .quadTo(Vec2(T(0.3), T(1.8)), Vec2(T(0.45), T(2.2)))
                           .cubicTo(Vec2(T(0.6), T(2.4)), Vec2(T(0.7), T(2.6)), Vec2(T(0.6), T(2.8)), T(1E-4))
                           .lineTo(Vec2(T(0), T(2.8)));

  // Turned about the y axis: a point (r, y) of the outline sweeps the circle of radius r at height y.
  const Solid turned = Solid::revolve(nozzle);

  // A plate in (x, z): a rectangle with one rounded end, extruded along y by 0.3, with a hole bored through it.
  const Solid plate = Solid::extrude(Profile(Vec2(T(-1), T(-0.7)))
                                       .lineTo(Vec2(T(0.6), T(-0.7)))
                                       .arcTo(Vec2(T(0.6), T(0.7)), T(0.7))
                                       .lineTo(Vec2(T(-1), T(0.7))),
                                     T(0.3));

  const Expr bored = EBGeometry::Difference(
    plate, EBGeometry::CylinderSDF<T>(Vec3(T(0.6), T(-1), T(0)), Vec3(T(0.6), T(1), T(0)), T(0.3)));

  // ── Ask the turned part ────────────────────────────────────────────────────────────────────────────
  //
  // Its distance is exact. Its parts are its edges as drawn (the cubic one part, the closing edge last): the
  // part nearest a point says which surface a boundary condition would go on.
  std::cout << std::fixed << std::setprecision(4) << "The nozzle has " << turned.getNumParts() << " parts, from "
            << turned.getNumEdges() << " edges (the cubic's pieces included); its box is "
            << turned.computeBoundingVolume().getLowCorner() << " to " << turned.computeBoundingVolume().getHighCorner()
            << ".\n";

  for (const Vec3& p : {Vec3(T(0), T(1), T(0)), Vec3(T(0.9), T(0.4), T(0)), Vec3(T(0), T(1.6), T(0.6))}) {
    std::cout << "  at " << p << ": distance " << std::setw(8) << turned.signedDistance(p) << ", nearest part "
              << turned.closestPart(p) << '\n';
  }

  // A profile is traced exactly: a ray finds where it meets each edge's surface of revolution.
  const EBGeometry::RayT<T> ray{Vec3(T(-3), T(1.2), T(0)), Vec3(T(1), T(0), T(0))};
  const EBGeometry::HitT<T> hit = EBGeometry::firstHit(turned, ray, T(0), T(10));

  std::cout << "A ray along x at y = 1.2 meets the nozzle at " << hit.m_point << ", where the throat's radius is "
            << -hit.m_point[0] << ".\n";

  // ── Look at them ───────────────────────────────────────────────────────────────────────────────────
  //
  // The nozzle and the bored plate side by side (built with VIEWER=SDL2; otherwise, with --no-view or without a
  // display, view() prints why and returns). Given the pool, view() renders on the GPU in a GPU build.
  EBGeometry::Pool pool(EBGeometry::hostMemoryResource());

  const Expr scene = EBGeometry::Union(EBGeometry::Translate(Expr(turned), Vec3(T(-1.2), T(0), T(0))),
                                       EBGeometry::Translate(bored, Vec3(T(1.5), T(0), T(0))));

  EBGeometry::Render::view(Tape(pool, scene), pool, argc, argv);

  return 0;
}

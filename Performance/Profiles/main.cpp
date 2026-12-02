// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Performance cases for profiles (ProfileSDF, EBGeometry_Profile.hpp), in float and double: a profile of straight
// edges, arcs and Bezier curves turned about y and extruded, each one's signed distance at random points around it and
// the first crossing of rays through it. A host build runs the host cases; a CUDA or HIP build runs them as host/device
// pairs. The cases are in a probe of their own, not in ShapeFamilies: cases added to a probe's file can move its old
// cases by changing how GCC inlines them. See ../README.md and PerformanceTesting.rst.

#include <cmath>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include <EBGeometry.hpp>

#include "../Common/PerfHarness.hpp"

namespace {

// Queries per case, at full and at smoke size.
constexpr std::size_t HostQueries  = 200000;
constexpr std::size_t PairQueries  = 1048576;
constexpr std::size_t HostRays     = 100000;
constexpr std::size_t PairRays     = 262144;
constexpr std::size_t SmokeQueries = 1000;

// How far each ray is traced.
constexpr double RayLength = 8.0;

// How closely the cubic Bezier curve is drawn as quadratic ones, which sets how many edges the profile has.
constexpr double CubicTolerance = 1E-4;

template <class T>
using Vec3 = EBGeometry::Vec3T<T>;

template <class T>
using AABB = EBGeometry::BoundingVolumes::AABBT<T>;

// A shape's signed distance at a point.
template <class T, class Shape>
struct Distance
{
  Shape m_shape;

  EBGEOMETRY_HOST_DEVICE
  T
  operator()(const Vec3<T>& a_point) const noexcept
  {
    return m_shape.signedDistance(a_point);
  }
};

// What one ray's query gives: the distance to its first crossing, -1 for none.
template <class T, class Shape>
struct FirstHit
{
  Shape m_shape;

  EBGEOMETRY_HOST_DEVICE
  T
  operator()(const EBGeometry::RayT<T>& a_ray) const noexcept
  {
    const EBGeometry::HitT<T> hit = EBGeometry::firstHit(m_shape, a_ray, T(0), T(RayLength));

    return hit.hit() ? hit.m_t : -T(1);
  }
};

// Whether a host and a device crossing agree: both miss, or both cross within Perf::agreementTolerance() of each other.
// A ray that crosses the surface at a grazing angle agrees too when both crossings lie on the surface (within that
// tolerance at the shape's scale) and the ray does not enter the solid between them: there the surface's own rounding,
// divided by the small angle, separates two crossings that are both right (a fused multiply-add on the device, say).
// A crossing on one side and a miss on the other never agree.
template <class T, class Shape>
struct AgreeCrossing
{
  Shape m_shape;

  std::pair<double, bool>
  operator()(T a_host, T a_device, const EBGeometry::RayT<T>& a_ray) const
  {
    const double diff = std::abs(static_cast<double>(a_host) - static_cast<double>(a_device));

    if ((a_host < T(0)) != (a_device < T(0))) {
      return {diff, true};
    }

    if (a_host < T(0) || diff <= Perf::agreementTolerance<T>(std::abs(static_cast<double>(a_host)))) {
      return {diff, false};
    }

    const auto   box   = m_shape.computeBoundingVolume();
    const double scale = static_cast<double>((box.getHighCorner() - box.getLowCorner()).length());
    const double tol   = Perf::agreementTolerance<T>(scale);

    const auto value = [&](T a_t) { return static_cast<double>(m_shape.signedDistance(a_ray.at(a_t))); };

    const bool onSurface = std::abs(value(a_host)) <= tol && std::abs(value(a_device)) <= tol;
    const bool outside   = value(T(0.5) * (a_host + a_device)) >= -tol;

    return {diff, !(onSurface && outside)};
  }
};

// Random points in a box grown by a quarter of its size on every side.
template <class T>
AABB<T>
grown(const AABB<T>& a_box)
{
  const Vec3<T> grow = T(0.25) * (a_box.getHighCorner() - a_box.getLowCorner());

  return AABB<T>(a_box.getLowCorner() - grow, a_box.getHighCorner() + grow);
}

// Rays from random points in a_box, in random directions.
template <class T>
std::vector<EBGeometry::RayT<T>>
rays(const AABB<T>& a_box, const std::size_t a_n)
{
  const auto starts     = Perf::pointsInBox<T>(a_box, a_n, Perf::Seed::RayOrigins);
  const auto directions = Perf::pointsInBox<T>(Perf::cube(T(-1), T(1)), a_n, Perf::Seed::ParticleDirs);

  std::vector<EBGeometry::RayT<T>> result(a_n);

  for (std::size_t i = 0; i < a_n; i++) {
    const T length = directions[i].length();

    result[i] = EBGeometry::RayT<T>{starts[i], (length > T(0)) ? directions[i] / length : Vec3<T>(T(1), T(0), T(0))};
  }

  return result;
}

// The cases for one solid: its signed distance and its rays' first crossings, on the host and as host/device pairs.
template <class T>
void
addSolid(Perf::Suite& a_suite, const std::string& a_input, const EBGeometry::ProfileSDF<T>& a_solid)
{
  using Solid = EBGeometry::ProfileSDF<T>;

  const std::string prec  = Perf::precisionName<T>();
  const AABB<T>     box   = grown(a_solid.computeBoundingVolume());
  const unsigned    edges = a_solid.getNumEdges();

  a_suite.add(Perf::caseName({"Profiles", a_input, "signedDistance", prec, "host"}), [=](Perf::Case& c) {
    const auto     points = Perf::pointsInBox<T>(box, c.size(HostQueries, SmokeQueries), Perf::Seed::TapeQueries);
    std::vector<T> distances;

    c.param("edges", edges);

    Perf::measureHostQuery(c, Distance<T, Solid>{a_solid}, points, distances);

    c.checksum(Perf::checksumOf(distances));
  });

  a_suite.add(Perf::caseName({"Profiles", a_input, "signedDistance", prec, "hostdevice"}), [=](Perf::Case& c) {
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());

    c.param("edges", edges);

    const auto points    = Perf::pointsInBox<T>(box, c.size(PairQueries, SmokeQueries), Perf::Seed::TapeQueries);
    const auto distances = Perf::measureHostAndDevice<T>(
      c, pool, points, [&](const EBGeometry::Pool&) { return Distance<T, Solid>{a_solid}; }, Perf::agreeDistance<T>);

    c.checksum(Perf::checksumOf(distances));
  });

  a_suite.add(Perf::caseName({"Profiles", a_input, "firstHit", prec, "host"}), [=](Perf::Case& c) {
    std::vector<T> results;

    c.param("edges", edges);

    Perf::measureHostQuery(c, FirstHit<T, Solid>{a_solid}, rays<T>(box, c.size(HostRays, SmokeQueries)), results);

    c.checksum(Perf::checksumOf(results));
  });

  a_suite.add(Perf::caseName({"Profiles", a_input, "firstHit", prec, "hostdevice"}), [=](Perf::Case& c) {
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());

    c.param("edges", edges);

    const auto results = Perf::measureHostAndDevice<T>(
      c,
      pool,
      rays<T>(box, c.size(PairRays, SmokeQueries)),
      [&](const EBGeometry::Pool&) { return FirstHit<T, Solid>{a_solid}; },
      AgreeCrossing<T, Solid>{a_solid});

    c.checksum(Perf::checksumOf(results));
  });
}

template <class T>
void
addPrecision(Perf::Suite& a_suite)
{
  using V2 = EBGeometry::Vec2T<T>;

  // A nozzle: straight edges, an arc that turns right into a throat, a quadratic and a cubic Bezier curve, closed
  // down the axis.
  const EBGeometry::Profile<T> outline =
    EBGeometry::Profile<T>(V2(T(0), T(0)))
      .lineTo(V2(T(0.8), T(0)))
      .lineTo(V2(T(0.8), T(0.8)))
      .arcTo(V2(T(0.45), T(1.4)), T(-0.6))
      .quadTo(V2(T(0.3), T(1.8)), V2(T(0.45), T(2.2)))
      .cubicTo(V2(T(0.6), T(2.4)), V2(T(0.7), T(2.6)), V2(T(0.6), T(2.8)), T(CubicTolerance))
      .lineTo(V2(T(0), T(2.8)));

  addSolid<T>(a_suite, "nozzle-turned", EBGeometry::ProfileSDF<T>::revolve(outline));
  addSolid<T>(a_suite, "nozzle-extruded", EBGeometry::ProfileSDF<T>::extrude(outline, T(0.5)));
}

} // namespace

int
main(int argc, char** argv)
{
  Perf::Suite suite(argc, argv, "Profiles");

  addPrecision<float>(suite);
  addPrecision<double>(suite);

  return suite.run();
}

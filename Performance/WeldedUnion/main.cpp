// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Performance cases for welded unions (WeldedUnion(), Fused::WeldedUnion()), in float and double. The input is a stack
// of unit blocks with a gap between neighbors narrower than the weld length, which the weld closes. In a tape, through
// a BVH: signedDistance() at points within a few weld lengths of the gaps, where every query welds (what a weld costs
// where it acts), and at random points of the stack, where almost none does (what it costs where it does nothing);
// firstHit() along rays from inside the stack across its closed gaps (a welded union is marched). In a tape, as
// written (Accelerate::None), and fused: signedDistance() of a small stack near its gaps. A host build runs the host
// cases; a CUDA or HIP build runs them as host/device pairs, which agree when their values do. In a probe of its own,
// so that adding it changes no other probe's translation unit (see Performance/Fused). See ../README.md and
// PerformanceTesting.rst.

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include <EBGeometry.hpp>

#include "../Common/PerfHarness.hpp"

namespace {

// Blocks along each axis of the large and the small stack, and queries per case, at full and at smoke size.
constexpr std::size_t Blocks          = 6;
constexpr std::size_t SmokeBlocks     = 2;
constexpr std::size_t SmallBlocks     = 2;
constexpr std::size_t HostQueries     = 20000;
constexpr std::size_t PairQueries     = 262144;
constexpr std::size_t HostRays        = 2000;
constexpr std::size_t PairRays        = 32768;
constexpr std::size_t SmokeQueries    = 1000;
constexpr std::size_t BranchingFactor = 4;

// The weld length (recorded in millionths of a block), and the gaps between the blocks, a fraction of it.
constexpr std::size_t WeldPpm     = 1000;
constexpr double      Weld        = 1e-6 * double(WeldPpm);
constexpr double      GapFraction = 0.3;

template <class T>
using Vec3 = EBGeometry::Vec3T<T>;

// The pitch of the blocks: a unit block and the gap after it.
template <class T>
T
pitch()
{
  return T(1) + T(GapFraction * Weld);
}

// The blocks of an n x n x n stack.
template <class T>
std::vector<EBGeometry::BoxSDF<T>>
blocks(const std::size_t a_n)
{
  std::vector<EBGeometry::BoxSDF<T>> operands;

  for (std::size_t i = 0; i < a_n; i++) {
    for (std::size_t j = 0; j < a_n; j++) {
      for (std::size_t k = 0; k < a_n; k++) {
        const Vec3<T> lo = pitch<T>() * Vec3<T>(T(i), T(j), T(k));

        operands.emplace_back(lo, lo + Vec3<T>::ones());
      }
    }
  }

  return operands;
}

// The stack welded in a tape.
template <class T>
EBGeometry::Expr<T>
welded(const std::size_t a_n, const EBGeometry::Accelerate a_accelerate)
{
  const auto operands = blocks<T>(a_n);

  return EBGeometry::WeldedUnion(operands, T(Weld), a_accelerate);
}

// Random points of the stack.
template <class T>
std::vector<Vec3<T>>
inStack(const std::size_t a_n, const std::size_t a_points)
{
  return Perf::pointsInBox<T>(Perf::cube(T(0), pitch<T>() * T(a_n)), a_points, Perf::Seed::TapeQueries);
}

// Points within a few weld lengths of the gaps: random points of the stack, each moved across x onto the middle of the
// nearest gap between two blocks, then off it by up to two weld lengths.
template <class T>
std::vector<Vec3<T>>
nearGaps(const std::size_t a_n, const std::size_t a_points)
{
  std::vector<Vec3<T>> points = inStack<T>(a_n, a_points);

  const std::vector<Vec3<T>> offsets = Perf::pointsInBox<T>(Perf::cube(T(-2), T(2)), a_points, Perf::Seed::NearPart);

  for (std::size_t i = 0; i < points.size(); i++) {
    const T gap = EBGeometry::Math::clamp(std::floor(points[i][0] / pitch<T>()), T(1), T(a_n - 1));

    points[i][0] = gap * pitch<T>() - T(0.5 * GapFraction * Weld) + offsets[i][0] * T(Weld);
  }

  return points;
}

// The value of a shape at a point.
template <class T, class S>
struct Distance
{
  S m_shape;

  EBGEOMETRY_HOST_DEVICE
  T
  operator()(const Vec3<T>& a_point) const noexcept
  {
    return m_shape.signedDistance(a_point);
  }
};

// The first crossing along a ray from the point, along x: across the closed gaps after it, to the stack's far face.
template <class T>
struct Crossing
{
  EBGeometry::Tape<T> m_tape;

  EBGEOMETRY_HOST_DEVICE
  T
  operator()(const Vec3<T>& a_point) const noexcept
  {
    const EBGeometry::RayT<T> ray{a_point, Vec3<T>(T(1), T(0), T(0))};

    return m_tape.firstHit(ray, T(0), T(1e3)).m_t;
  }
};

// A host and a device value agree when they are within Perf::agreementTolerance(), or, for a marched crossing, within
// the march's tolerance.
template <class T>
std::pair<double, bool>
agreeValue(const T a_host, const T a_device)
{
  const double diff = std::abs(static_cast<double>(a_host) - static_cast<double>(a_device));

  return {diff, diff > Perf::agreementTolerance<T>(std::abs(static_cast<double>(a_host)))};
}

template <class T>
std::pair<double, bool>
agreeCrossing(const T a_host, const T a_device)
{
  const double diff = std::abs(static_cast<double>(a_host) - static_cast<double>(a_device));

  return {diff, diff > 1e-3 * std::max(1.0, std::abs(static_cast<double>(a_host)))};
}

// A case of values of a shape built by a_build at points from a_inputs, on the host and as a host/device pair.
template <class T, class Build, class Inputs>
void
addDistance(Perf::Suite& a_suite, const std::string& a_input, const Build& a_build, const Inputs& a_inputs)
{
  const std::string prec = Perf::precisionName<T>();

  a_suite.add(Perf::caseName({"WeldedUnion", a_input, "signedDistance", prec, "host"}), [=](Perf::Case& c) {
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());
    const auto       shape  = a_build(pool, c);
    const auto       points = a_inputs(c, c.size(HostQueries, SmokeQueries));

    std::vector<T> values;

    Perf::measureHostQuery(c, Distance<T, std::decay_t<decltype(shape)>>{shape}, points, values);

    c.checksum(Perf::checksumOf(values));
    c.poolBytes(pool.usedBytes());
    c.param("weldPpm", WeldPpm);
    c.param("K", BranchingFactor);
  });

  a_suite.add(Perf::caseName({"WeldedUnion", a_input, "signedDistance", prec, "hostdevice"}), [=](Perf::Case& c) {
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());
    const auto       shape  = a_build(pool, c);
    const auto       points = a_inputs(c, c.size(PairQueries, SmokeQueries));

    using S = std::decay_t<decltype(shape)>;

    const auto values = Perf::measureHostAndDevice<T>(
      c,
      pool,
      points,
      [&](const EBGeometry::Pool& a_pool) {
        if constexpr (EBGeometry::isPoolHandle<S>) {
          return Distance<T, S>{shape.rebasedView(a_pool)};
        }
        else {
          (void)a_pool;

          return Distance<T, S>{shape};
        }
      },
      agreeValue<T>);

    c.checksum(Perf::checksumOf(values));
    c.param("weldPpm", WeldPpm);
    c.param("K", BranchingFactor);
  });
}

template <class T>
void
addPrecision(Perf::Suite& a_suite)
{
  using Accelerate = EBGeometry::Accelerate;

  const auto bvhTape = [](EBGeometry::Pool& a_pool, Perf::Case& a_case) {
    return EBGeometry::Tape<T>(a_pool, welded<T>(a_case.size(Blocks, SmokeBlocks), Accelerate::BVH));
  };

  const auto listTape = [](EBGeometry::Pool& a_pool, Perf::Case&) {
    return EBGeometry::Tape<T>(a_pool, welded<T>(SmallBlocks, Accelerate::None));
  };

  const auto fused = [](EBGeometry::Pool&, Perf::Case&) {
    const auto b = blocks<T>(SmallBlocks);

    return EBGeometry::Fused::WeldedUnion(EBGeometry::Fused::operands(b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7]),
                                          T(Weld));
  };

  const auto large = [](Perf::Case& a_case, const std::size_t a_n) {
    return nearGaps<T>(a_case.size(Blocks, SmokeBlocks), a_n);
  };

  const auto random = [](Perf::Case& a_case, const std::size_t a_n) {
    return inStack<T>(a_case.size(Blocks, SmokeBlocks), a_n);
  };

  const auto small = [](Perf::Case&, const std::size_t a_n) { return nearGaps<T>(SmallBlocks, a_n); };

  addDistance<T>(a_suite, "blocks-bvh-gaps", bvhTape, large);
  addDistance<T>(a_suite, "blocks-bvh-random", bvhTape, random);
  addDistance<T>(a_suite, "blocks-list-gaps", listTape, small);
  addDistance<T>(a_suite, "blocks-fused-gaps", fused, small);

  // Rays from points of the stack along x, across its closed gaps.
  const std::string prec = Perf::precisionName<T>();

  a_suite.add(Perf::caseName({"WeldedUnion", "blocks-bvh", "firstHit", prec, "host"}), [=](Perf::Case& c) {
    EBGeometry::Pool          pool(EBGeometry::hostMemoryResource());
    const EBGeometry::Tape<T> tape   = bvhTape(pool, c);
    const auto                points = random(c, c.size(HostRays, SmokeQueries));

    std::vector<T> values;

    Perf::measureHostQuery(c, Crossing<T>{tape}, points, values);

    c.checksum(Perf::checksumOf(values));
    c.poolBytes(pool.usedBytes());
    c.param("weldPpm", WeldPpm);
    c.param("K", BranchingFactor);
  });

  a_suite.add(Perf::caseName({"WeldedUnion", "blocks-bvh", "firstHit", prec, "hostdevice"}), [=](Perf::Case& c) {
    EBGeometry::Pool          pool(EBGeometry::hostMemoryResource());
    const EBGeometry::Tape<T> tape   = bvhTape(pool, c);
    const auto                points = random(c, c.size(PairRays, SmokeQueries));

    const auto values = Perf::measureHostAndDevice<T>(
      c,
      pool,
      points,
      [&](const EBGeometry::Pool& a_pool) { return Crossing<T>{tape.rebasedView(a_pool)}; },
      agreeCrossing<T>);

    c.checksum(Perf::checksumOf(values));
    c.param("weldPpm", WeldPpm);
    c.param("K", BranchingFactor);
  });
}

} // namespace

int
main(int argc, char** argv)
{
  Perf::Suite suite(argc, argv, "WeldedUnion");

  addPrecision<float>(suite);
  addPrecision<double>(suite);

  return suite.run();
}

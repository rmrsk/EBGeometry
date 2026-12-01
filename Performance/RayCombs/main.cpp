// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Performance cases for intersections and differences whose operands' spans interleave, in float and double: two
// combs of thin slabs, one across x and one across y, with gaps between the slabs, crossed ("crossed": where both
// are) and one cut from the other ("cut"). Along most rays the first slab of one comb misses the other, so the
// first crossing lies past several spans of each operand. Each is traced through a tape, its combs unions through a
// BVH, and fused ("crossed-fused", "cut-fused"), whose cases name the tape's for the ratio of their times. The rays
// start at random points in the combs' box and point in random directions. A host build runs the host cases; a CUDA
// or HIP build runs host/device pairs in Morton and random order of the starts. See ../README.md and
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

// The slabs in each comb, and the number of rays, at full and at smoke size.
constexpr std::size_t Slabs      = 16;
constexpr std::size_t HostRays   = 100000;
constexpr std::size_t PairRays   = 262144;
constexpr std::size_t SmokeRays  = 500;
constexpr double      RayLength  = 4.0;
constexpr double      SlabPitch  = 0.125;
constexpr double      SlabWidthX = 0.04;
constexpr double      SlabWidthY = 0.04;
constexpr double      SlabShiftY = 0.03;

template <class T>
using Vec3 = EBGeometry::Vec3T<T>;

template <class T>
using Box = EBGeometry::BoxSDF<T>;

// The combs in [-1, 1]^3: slab i across x at x in [a_i, a_i + SlabWidthX], and across y at y in [a_i + SlabShiftY,
// a_i + SlabShiftY + SlabWidthY], with a_i = -1 + i SlabPitch.
template <class T>
std::pair<std::vector<Box<T>>, std::vector<Box<T>>>
combs()
{
  std::vector<Box<T>> across;
  std::vector<Box<T>> along;

  for (std::size_t i = 0; i < Slabs; i++) {
    const T a = T(-1) + T(SlabPitch) * T(i);

    across.emplace_back(Vec3<T>(a, T(-1), T(-1)), Vec3<T>(a + T(SlabWidthX), T(1), T(1)));
    along.emplace_back(Vec3<T>(T(-1), a + T(SlabShiftY), T(-1)), Vec3<T>(T(1), a + T(SlabShiftY + SlabWidthY), T(1)));
  }

  return {across, along};
}

// A comb as a union through a BVH, for a tape.
template <class T>
EBGeometry::Expr<T>
combExpr(const std::vector<Box<T>>& a_slabs)
{
  return EBGeometry::Union(std::vector<EBGeometry::Expr<T>>(a_slabs.begin(), a_slabs.end()),
                           EBGeometry::Accelerate::BVH);
}

// A comb fused.
template <class T, std::size_t... Is>
auto
combFused(const std::vector<Box<T>>& a_slabs, std::index_sequence<Is...>)
{
  return EBGeometry::Fused::Union(a_slabs[Is]...);
}

// The rays: starts uniform in [-1, 1]^3 (Morton or random order), each with a random unit direction.
template <class T>
std::vector<EBGeometry::RayT<T>>
rays(const std::size_t a_n, const Perf::Order a_order)
{
  const auto starts =
    Perf::inOrder(a_order, Perf::pointsInBox<T>(Perf::cube(T(-1), T(1)), a_n, Perf::Seed::RayOrigins));
  const auto directions = Perf::pointsInBox<T>(Perf::cube(T(-1), T(1)), a_n, Perf::Seed::ParticleDirs);

  std::vector<EBGeometry::RayT<T>> result(a_n);

  for (std::size_t i = 0; i < a_n; i++) {
    const T length = directions[i].length();

    result[i] = EBGeometry::RayT<T>{starts[i], (length > T(0)) ? directions[i] / length : Vec3<T>(T(1), T(0), T(0))};
  }

  return result;
}

// What one ray's query gives: the distance to its first crossing (-1 for none).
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

// Whether a host and a device crossing agree: both miss, or both cross within agreementTolerance(). The crossings
// are exact, so a ray grazing a slab's edge is the only way the sides can differ.
template <class T>
std::pair<double, bool>
agreeCrossing(const T& a_host, const T& a_device)
{
  const double diff = std::abs(static_cast<double>(a_host) - static_cast<double>(a_device));

  return {diff, (a_host < T(0)) != (a_device < T(0)) || diff > Perf::agreementTolerance<T>(1.0)};
}

// One input, in one precision: the host case, and host/device pairs in each order. A_build(pool) builds the shape
// the rays query. A case names the same case of a_tape, if given, for the ratio of their times (the tape's over
// this one's).
template <class T, class Build>
void
addInput(Perf::Suite& a_suite, const std::string& a_input, Build a_build, const std::string& a_tape = "")
{
  const std::string prefix = "RayCombs/" + a_input;
  const std::string prec   = Perf::precisionName<T>();

  a_suite.add(Perf::caseName({prefix, "firstHit", prec, "host"}), [=](Perf::Case& c) {
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());
    const auto       shape = a_build(pool);
    std::vector<T>   results;

    using S = std::decay_t<decltype(shape)>;

    c.param("slabs", Slabs);

    Perf::measureHostQuery(
      c, FirstHit<T, S>{shape}, rays<T>(c.size(HostRays, SmokeRays), Perf::Order::Random), results);
    c.poolBytes(pool.usedBytes());
    c.checksum(Perf::checksumOf(results));

    if (!a_tape.empty()) {
      c.relativeTo(Perf::caseName({"RayCombs/" + a_tape, "firstHit", prec, "host"}), "tape/fused");
    }
  });

  for (const Perf::Order order : Perf::Orders) {
    a_suite.add(Perf::caseName({prefix, std::string("firstHit-") + Perf::orderName(order), prec, "hostdevice"}),
                [=](Perf::Case& c) {
                  EBGeometry::Pool pool(EBGeometry::hostMemoryResource());
                  const auto       shape = a_build(pool);

                  using S = std::decay_t<decltype(shape)>;

                  c.param("slabs", Slabs);
                  c.poolBytes(pool.usedBytes());

                  const auto results = Perf::measureHostAndDevice<T>(
                    c,
                    pool,
                    rays<T>(c.size(PairRays, SmokeRays), order),
                    [&](const EBGeometry::Pool& a_pool) { return FirstHit<T, S>{shape.rebasedView(a_pool)}; },
                    agreeCrossing<T>);

                  c.checksum(Perf::checksumOf(results));

                  if (!a_tape.empty()) {
                    c.relativeTo(
                      Perf::caseName(
                        {"RayCombs/" + a_tape, std::string("firstHit-") + Perf::orderName(order), prec, "hostdevice"}),
                      "tape/fused");
                  }
                });
  }
}

template <class T>
void
addCases(Perf::Suite& a_suite)
{
  const auto slabs = combs<T>();
  const auto x     = slabs.first;
  const auto y     = slabs.second;

  addInput<T>(a_suite, "crossed", [x, y](EBGeometry::Pool& a_pool) {
    return EBGeometry::Tape<T>(a_pool, EBGeometry::Intersection(combExpr(x), combExpr(y)));
  });

  addInput<T>(a_suite, "cut", [x, y](EBGeometry::Pool& a_pool) {
    return EBGeometry::Tape<T>(a_pool, EBGeometry::Difference(combExpr(x), combExpr(y)));
  });

  addInput<T>(
    a_suite,
    "crossed-fused",
    [x, y](EBGeometry::Pool&) {
      return EBGeometry::Fused::Intersection(combFused(x, std::make_index_sequence<Slabs>{}),
                                             combFused(y, std::make_index_sequence<Slabs>{}));
    },
    "crossed");

  addInput<T>(
    a_suite,
    "cut-fused",
    [x, y](EBGeometry::Pool&) {
      return EBGeometry::Fused::Difference(combFused(x, std::make_index_sequence<Slabs>{}),
                                           combFused(y, std::make_index_sequence<Slabs>{}));
    },
    "cut");
}

} // namespace

int
main(int argc, char** argv)
{
  Perf::Suite suite(argc, argv, "RayCombs");

  addCases<float>(suite);
  addCases<double>(suite);

  return suite.run();
}

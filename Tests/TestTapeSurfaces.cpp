// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
// SPDX-License-Identifier: BSD-3-Clause

// Test suite for the surfaces of a shape (EBGeometry_SurfaceRef.hpp): the parts of a sphere cloud, closestSurface() of
// BVH unions of one type, of several, of containers and of clouds, and of a tape, drilling into its container leaves,
// into a cloud's parts and into a nested tape; the members of a BVH union numbered in the order given; a tape's first
// surfaces and ExprIndex's surface ranges, the levels a surface belongs to and the selectors of a range; and copies.
// Device evaluation is in TestTapeSurfacesDevice.cpp.

#include "EBGeometry.hpp"
#include "TestDeath.hpp"
#include "TestFloatingPointUtils.hpp"
#include "TestTapeSurfacesHelpers.hpp"
#include "TestUtilities.hpp"

#include <algorithm>
#include <cstdint>
#include <vector>

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

using namespace EBGeometry;
using namespace EBGeometryTestSurfaces;

namespace {

// The same spheres as analytic shapes, for the BVH unions.
template <class T>
std::vector<SphereSDF<T>>
asShapes(const std::vector<SphereCloud::Sphere<T>>& a_spheres)
{
  std::vector<SphereSDF<T>> shapes;

  for (const auto& sphere : a_spheres) {
    shapes.emplace_back(sphere.m_center, sphere.m_radius);
  }

  return shapes;
}

// A shape of the test's own holding two balls as two surfaces: a container (see hasSurfaces), for the unions.
template <class T>
struct TwoBalls
{
  SphereSDF<T> m_first;
  SphereSDF<T> m_second;

  EBGEOMETRY_HOST_DEVICE
  T
  signedDistance(const Vec3T<T>& a_point) const noexcept
  {
    return Math::min(m_first.signedDistance(a_point), m_second.signedDistance(a_point));
  }

  EBGEOMETRY_HOST_DEVICE
  BoundingVolumes::AABBT<T>
  computeBoundingVolume() const noexcept
  {
    const BoundingVolumes::AABBT<T> a = m_first.computeBoundingVolume();
    const BoundingVolumes::AABBT<T> b = m_second.computeBoundingVolume();

    return BoundingVolumes::AABBT<T>(min(a.getLowCorner(), b.getLowCorner()),
                                     max(a.getHighCorner(), b.getHighCorner()));
  }

  uint32_t
  getNumSurfaces() const noexcept
  {
    return 2U;
  }

  EBGEOMETRY_HOST_DEVICE
  SurfaceRef<T>
  closestSurface(const Vec3T<T>& a_point) const noexcept
  {
    SurfaceRef<T> surface;

    surface.m_surface    = (m_second.signedDistance(a_point) < m_first.signedDistance(a_point)) ? 1U : 0U;
    surface.m_localPoint = a_point;

    return surface;
  }
};

} // namespace

TEMPLATE_TEST_CASE("SphereCloudBVH: is one surface whose parts are its spheres, closestPart naming the sphere that "
                   "decides by its cloud index",
                   "[SurfaceRef][SphereCloudBVH]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const auto spheres = randomSpheres<T>(200, 1U);

  Pool pool(hostMemoryResource());

  const auto cloud = SphereCloudBVH<T>::build(pool, spheres, 4);
  const auto roomy = SphereCloudBVH<T>::build(pool, spheres, 4, 300);

  static_assert(hasParts<SphereCloudBVH<T>, T>);
  static_assert(!hasSurfaces<SphereCloudBVH<T>, T>);
  static_assert(RayDetail::HitNamesPart<SphereCloudBVH<T>>::value);

  // One part per cloud index the cloud can hold, so that a rebuild keeps a tape's table of part labels valid.
  CHECK(cloud.getNumParts() == 200U);
  CHECK(roomy.getNumParts() == 300U);

  for (const auto& p : spreadPoints<T>(500)) {
    const uint32_t      part    = cloud.closestPart(p);
    const SurfaceRef<T> surface = closestSurface<T>(cloud, p);

    REQUIRE(part < spheres.size());
    CHECK_THAT(sphereDistance(spheres[part], p), withinAbsT(bruteForceDistance(spheres, p), tightMargin<T>()));
    CHECK(part == cloud.closestSphere(p).index);
    CHECK(surface.m_surface == 0U);
    CHECK(surface.m_part == part);
    CHECK(surface.m_localPoint == p);
  }
}

TEMPLATE_TEST_CASE("SphereCloudBVH: a rebuild keeps the number of parts, and the parts follow the new spheres",
                   "[SurfaceRef][SphereCloudBVH]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const auto first  = randomSpheres<T>(200, 6U);
  const auto second = randomSpheres<T>(250, 7U);

  Pool pool(hostMemoryResource());

  auto cloud = SphereCloudBVH<T>::build(pool, first, 4, 300);

  cloud.rebuild(SphereCloud::FromArray<T>{second.data()}, uint32_t(second.size()));

  CHECK(cloud.numSpheres() == 250U);
  CHECK(cloud.getNumParts() == 300U);

  for (const auto& p : spreadPoints<T>(300)) {
    const uint32_t part = cloud.closestPart(p);

    REQUIRE(part < second.size());
    CHECK_THAT(sphereDistance(second[part], p), withinAbsT(bruteForceDistance(second, p), tightMargin<T>()));
  }
}
TEMPLATE_TEST_CASE("BVHUnion: members are numbered in the order given, and closestSurface names the smallest",
                   "[SurfaceRef][BVHUnion]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const auto spheres = randomSpheres<T>(100, 2U);
  const auto shapes  = asShapes(spheres);

  Pool pool(hostMemoryResource());

  const BVHUnion<T, 4, SphereSDF<T>>                       sharp(pool, shapes);
  const BVHSmoothUnion<T, 4, SmoothMinOp<T>, SphereSDF<T>> smooth(pool, T(0.1), shapes);

  // The storage order is the BVH's, and every place maps to a different member.
  std::vector<uint32_t> members;
  bool                  reordered = false;

  for (uint32_t place = 0; place < sharp.getNumMembers(); place++) {
    members.push_back(sharp.getMemberIndex(place));

    reordered = reordered || (members.back() != place);
  }

  std::sort(members.begin(), members.end());

  CHECK(reordered);
  CHECK(std::unique(members.begin(), members.end()) == members.end());
  CHECK(members.back() == shapes.size() - 1);
  CHECK(sharp.getNumSurfaces() == shapes.size());
  CHECK(smooth.getNumSurfaces() == shapes.size());
  CHECK(sharp.getFirstSurface(7) == 7U);

  for (const auto& p : spreadPoints<T>(500)) {
    const T best = bruteForceDistance(spheres, p);

    for (const SurfaceRef<T>& surface : {sharp.closestSurface(p), smooth.closestSurface(p)}) {
      REQUIRE(surface.m_surface < shapes.size());
      CHECK_THAT(shapes[surface.m_surface].signedDistance(p), withinAbsT(best, tightMargin<T>()));
    }
  }
}

TEMPLATE_TEST_CASE("BVHUnion: a union of several types numbers its members type by type, unbounded ones included",
                   "[SurfaceRef][BVHUnion]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const std::vector<SphereSDF<T>>           balls{SphereSDF<T>(Vec3(T(6), T(0), T(0)), T(1)),
                                        SphereSDF<T>(Vec3(T(0), T(0), T(0)), T(1))};
  const std::vector<BoxSDF<T>>              boxes{BoxSDF<T>(Vec3(T(2), T(-1), T(-1)), Vec3(T(4), T(1), T(1)))};
  const std::vector<InfiniteCylinderSDF<T>> rods{
    InfiniteCylinderSDF<T>(Vec3(T(0), T(20), T(0)), T(1), 2)}; // along z, far above

  Pool pool(hostMemoryResource());

  const BVHUnion<T, 4, SphereSDF<T>, BoxSDF<T>, InfiniteCylinderSDF<T>> scene(pool, balls, boxes, rods);

  CHECK(scene.getNumSurfaces() == 4U);

  // Balls 0 and 1, the box 2, the rod (stored first, as an unbounded member) 3.
  CHECK(scene.closestSurface(Vec3(T(6), T(0), T(1.5))).m_surface == 0U);
  CHECK(scene.closestSurface(Vec3(T(0), T(0), T(1.5))).m_surface == 1U);
  CHECK(scene.closestSurface(Vec3(T(3), T(0), T(1.5))).m_surface == 2U);
  CHECK(scene.closestSurface(Vec3(T(0), T(19.5), T(0))).m_surface == 3U);
  CHECK(scene.getMemberIndex(0) == 3U);
}

TEMPLATE_TEST_CASE("BVHUnion: a union of containers numbers each one's surfaces after those before it",
                   "[SurfaceRef][BVHUnion]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const auto spheres = randomSpheres<T>(40, 12U);

  // Member k holds spheres 2k and 2k + 1, its surfaces 0 and 1, so surface s of the union is sphere s.
  std::vector<TwoBalls<T>> pairs;

  for (size_t k = 0; k < spheres.size(); k += 2) {
    pairs.push_back(TwoBalls<T>{SphereSDF<T>(spheres[k].m_center, spheres[k].m_radius),
                                SphereSDF<T>(spheres[k + 1].m_center, spheres[k + 1].m_radius)});
  }

  Pool pool(hostMemoryResource());

  const BVHUnion<T, 4, TwoBalls<T>> scene(pool, pairs);

  static_assert(hasSurfaces<TwoBalls<T>, T>);
  static_assert(decltype(scene)::HasContainers);

  CHECK(scene.getFirstSurface(0) == 0U);
  CHECK(scene.getFirstSurface(1) == 2U);
  CHECK(scene.getFirstSurface(19) == 38U);
  CHECK(scene.getNumSurfaces() == 40U);

  for (const auto& p : spreadPoints<T>(400)) {
    const SurfaceRef<T> surface = scene.closestSurface(p);

    REQUIRE(surface.m_surface < spheres.size());
    CHECK_THAT(sphereDistance(spheres[surface.m_surface], p),
               withinAbsT(bruteForceDistance(spheres, p), tightMargin<T>()));
  }
}

TEMPLATE_TEST_CASE("BVHUnion: a union of sphere clouds is a surface per cloud, and names the sphere as its part",
                   "[SurfaceRef][BVHUnion][SphereCloudBVH]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  std::vector<std::vector<SphereCloud::Sphere<T>>> parts;
  std::vector<SphereCloudBVH<T>>                   clouds;

  for (uint64_t c = 0; c < 3; c++) {
    parts.push_back(randomSpheres<T>(20 + 10 * c, 10U + c));
    clouds.push_back(SphereCloudBVH<T>::build(pool, parts.back(), 4));
  }

  const BVHUnion<T, 4, SphereCloudBVH<T>> scene(pool, clouds);

  static_assert(!decltype(scene)::HasContainers);
  static_assert(decltype(scene)::HasParts);

  CHECK(scene.getFirstSurface(1) == 1U);
  CHECK(scene.getNumSurfaces() == 3U);

  // All the spheres, for the brute force.
  std::vector<SphereCloud::Sphere<T>> all;

  for (const auto& part : parts) {
    all.insert(all.end(), part.begin(), part.end());
  }

  for (const auto& p : spreadPoints<T>(400)) {
    const SurfaceRef<T> surface = scene.closestSurface(p);

    REQUIRE(surface.m_surface < parts.size());
    REQUIRE(surface.m_part < parts[surface.m_surface].size());
    CHECK_THAT(sphereDistance(parts[surface.m_surface][surface.m_part], p),
               withinAbsT(bruteForceDistance(all, p), tightMargin<T>()));
  }
}
TEMPLATE_TEST_CASE("Tape: closestSurface drills into a container leaf, numbering surfaces across the scene",
                   "[SurfaceRef][Tape]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const auto spheres = randomSpheres<T>(60, 3U);

  Pool pool(hostMemoryResource());

  using Pebbles = BVHUnion<T, 4, SphereSDF<T>>;

  const Pebbles pebbles(pool, asShapes(spheres));
  const auto    box = BoxSDF<T>(Vec3(T(-1), T(-1), T(-1)), Vec3(T(9), T(9), T(9)));
  const auto    lid = SphereSDF<T>(Vec3(T(4), T(4), T(12)), T(2));

  // Leaves: the box 0, the union 1 (its spheres cut out of the box), the lid 2.
  const Expr<T> expr =
    Union(Difference(SurfaceLabel(box, "wall"), SurfaceLabel(pebbles, "particles")), SurfaceLabel(lid, "lid"));

  const Tape<T, Pebbles> tape(pool, expr);
  const ExprIndex<T>     index(expr);

  CHECK(tape.getNumSurfaces() == 62U);
  CHECK(tape.getFirstSurface(0) == 0U);
  CHECK(tape.getFirstSurface(1) == 1U);
  CHECK(tape.getFirstSurface(2) == 61U);
  CHECK(tape.getFirstSurface(3) == 62U);
  CHECK(tape.getFirstSurface(4) == SurfaceRef<T>::None);

  // The index numbers them the same, every node a contiguous range.
  CHECK(index.getNumSurfaces() == 62U);
  CHECK(index.getNode(0).m_firstSurface == 0U);
  CHECK(index.getNode(0).m_numSurfaces == 62U);

  for (uint32_t surface = 0; surface < index.getNumSurfaces(); surface++) {
    const uint32_t leaf = index.getLeafOfSurface(surface);

    CHECK(index.getFirstSurface(leaf) <= surface);
    CHECK(surface < index.getFirstSurface(leaf + 1));
  }

  size_t onUnion = 0;

  for (const auto& p : spreadPoints<T>(600)) {
    const LeafRef<T>    leaf    = tape.closestLeaf(p);
    const SurfaceRef<T> surface = tape.closestSurface(p);

    REQUIRE(surface.m_leaf == leaf.m_leaf);
    CHECK(surface.m_surfaceLabel == tape.getSurfaceLabel(leaf));
    CHECK(index.getLeafOfSurface(surface.m_surface) == leaf.m_leaf);

    if (leaf.m_leaf == 1U) {
      const uint32_t sphere = surface.m_surface - tape.getFirstSurface(1);

      REQUIRE(sphere < spheres.size());
      CHECK_THAT(sphereDistance(spheres[sphere], p), withinAbsT(bruteForceDistance(spheres, p), tightMargin<T>()));

      onUnion++;
    }
    else {
      CHECK(surface.m_surface == tape.getFirstSurface(leaf.m_leaf));
    }
  }

  CHECK(onUnion > 50U);

  // A copy numbers them the same.
  Pool       other(hostMemoryResource());
  const auto copy = tape.deepCopy(other);

  for (const auto& p : spreadPoints<T>(100)) {
    CHECK(copy.closestSurface(p).m_surface == tape.closestSurface(p).m_surface);
  }
}

TEMPLATE_TEST_CASE("Tape: a cloud leaf is one surface, its sphere the part, labeled by face groups when given",
                   "[SurfaceRef][Tape][SphereCloudBVH]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const auto spheres = randomSpheres<T>(60, 3U);

  Pool pool(hostMemoryResource());

  const auto cloud = SphereCloudBVH<T>::build(pool, spheres, 4);
  const auto box   = BoxSDF<T>(Vec3(T(-1), T(-1), T(-1)), Vec3(T(9), T(9), T(9)));

  // Sphere 7 is a group of its own, "marked"; the others are in no group.
  FaceGroups groups;

  groups.m_names = {"marked"};
  groups.m_group.assign(spheres.size(), FaceGroups::None);
  groups.m_group[7] = 0U;

  // Leaves: the box 0, the cloud 1 (its spheres cut out of the box).
  const Expr<T> expr = Difference(SurfaceLabel(box, "wall"), SurfaceLabel(SurfaceLabel(cloud, groups), "particles"));

  const Tape<T, SphereCloudBVH<T>> tape(pool, expr);
  const ExprIndex<T>               index(expr);

  CHECK(tape.getNumSurfaces() == 2U);
  CHECK(index.getNumSurfaces() == 2U);
  CHECK(index.getNumPartsOfLeaf(1) == spheres.size());

  const SurfaceLabelId particles = index.findSurfaceLabel("particles");
  const SurfaceLabelId marked    = index.findSurfaceLabel("marked");

  REQUIRE_FALSE(marked.isNone());

  size_t onCloud = 0;

  for (const auto& p : spreadPoints<T>(600)) {
    const SurfaceRef<T> surface = tape.closestSurface(p);

    if (surface.m_leaf != 1U) {
      continue;
    }

    REQUIRE(surface.m_surface == 1U);
    REQUIRE(surface.m_part < spheres.size());
    CHECK_THAT(sphereDistance(spheres[surface.m_part], p),
               withinAbsT(bruteForceDistance(spheres, p), tightMargin<T>()));
    CHECK(surface.m_surfaceLabel == (surface.m_part == 7U ? marked : particles));

    onCloud++;
  }

  CHECK(onCloud > 50U);

  // The sphere's own surface, from just outside it: labeled by its group.
  const Vec3 outside = spheres[7].m_center + Vec3(T(0), T(0), spheres[7].m_radius + T(0.01));

  if (tape.closestSurface(outside).m_leaf == 1U) {
    CHECK(tape.closestSurface(outside).m_part == 7U);
    CHECK(tape.closestSurface(outside).m_surfaceLabel == marked);
  }
}

TEMPLATE_TEST_CASE("Tape: without a container leaf, a surface is its leaf and nothing more is stored",
                   "[SurfaceRef][Tape]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  Pool pool(hostMemoryResource());

  const auto expr =
    Difference(BoxSDF<T>(Vec3(T(-1), T(-1), T(-1)), Vec3(T(1), T(1), T(1))),
               Union(SphereSDF<T>(Vec3(T(1), T(0), T(0)), T(0.5)), SphereSDF<T>(Vec3(T(-1), T(0), T(0)), T(0.5))));

  const Tape<T> tape(pool, expr);

  CHECK(tape.layout().m_surfaces.size() == 0U);
  CHECK(tape.getNumSurfaces() == 3U);
  CHECK(ExprIndex<T>(expr).getNumSurfaces() == 3U);

  for (const auto& p : spreadPoints<T>(200)) {
    CHECK(tape.closestSurface(p).m_surface == tape.closestLeaf(p).m_leaf);
  }
}

TEMPLATE_TEST_CASE("Tape: closestSurface drills through a tape listed as a primitive into its cloud",
                   "[SurfaceRef][Tape]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;
  using Ball = SphereCloudBVH<T>;

  const auto spheres = randomSpheres<T>(40, 4U);

  Pool pool(hostMemoryResource());

  const auto cloud = Ball::build(pool, spheres, 4);

  // The inner tape: a ball (surface 0) and the cloud (surface 1, a sphere its part). The outer: a far box, then the
  // inner.
  const Tape<T, Ball>          inner(pool, Union(SphereSDF<T>(Vec3(T(-5), T(4), T(4)), T(1)), toExpr(cloud)));
  const Tape<T, Tape<T, Ball>> outer(
    pool, Union(BoxSDF<T>(Vec3(T(20), T(20), T(20)), Vec3(T(21), T(21), T(21))), toExpr(inner)));

  static_assert(hasSurfaces<Tape<T, Ball>, T>);

  CHECK(inner.getNumSurfaces() == 2U);
  CHECK(outer.getNumSurfaces() == 3U);

  size_t onCloud = 0;

  for (const auto& p : spreadPoints<T>(300)) {
    const SurfaceRef<T> surface = outer.closestSurface(p);

    REQUIRE(surface.m_surface != SurfaceRef<T>::None);

    if (surface.m_surface == 2U) {
      REQUIRE(surface.m_part < spheres.size());
      CHECK_THAT(sphereDistance(spheres[surface.m_part], p),
                 withinAbsT(bruteForceDistance(spheres, p), tightMargin<T>()));

      onCloud++;
    }
  }

  CHECK(onCloud > 50U);
}

TEMPLATE_TEST_CASE("Tape: an empty cloud is one surface, part 0", "[SurfaceRef][Tape]", EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const auto empty = SphereCloudBVH<T>::build(pool, std::vector<SphereCloud::Sphere<T>>{}, 4);

  const Tape<T, SphereCloudBVH<T>> tape(pool, toExpr(empty));

  CHECK(empty.getNumParts() == 0U);
  CHECK(empty.closestPart(Vec3T<T>::zeros()) == 0U);
  CHECK(tape.getNumSurfaces() == 1U);
  CHECK(tape.closestSurface(Vec3T<T>::zeros()).m_surface == 0U);
  CHECK(tape.closestSurface(Vec3T<T>::zeros()).m_part == 0U);
}

TEMPLATE_TEST_CASE("ExprIndex: rejects a surface or a leaf out of range", "[ExprIndex]", EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  REQUIRE(abortsWith(
    [] {
      const ExprIndex<T> index(toExpr(SphereSDF<T>(Vec3T<T>::zeros(), T(1))));

      (void)index.getLeafOfSurface(1);
    },
    "ExprIndex: surface 1 of 1"));
  REQUIRE(abortsWith(
    [] {
      const ExprIndex<T> index(toExpr(SphereSDF<T>(Vec3T<T>::zeros(), T(1))));

      (void)index.getFirstSurface(2);
    },
    "ExprIndex: leaf 2 of 1"));
}

TEMPLATE_TEST_CASE("SurfaceSelector and SurfaceInventory: every level of a surface is a range of surfaces, a node and "
                   "all below it",
                   "[SurfaceSelector][SurfaceInventory]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const auto spheres = randomSpheres<T>(60, 5U);

  Pool pool(hostMemoryResource());

  const BVHUnion<T, 4, SphereSDF<T>> pebbles(pool, asShapes(spheres));

  const auto box = BoxSDF<T>(Vec3(T(-1), T(-1), T(-1)), Vec3(T(9), T(9), T(9)));
  const auto lid = SphereSDF<T>(Vec3(T(4), T(4), T(12)), T(2));

  // Nodes: 0 the union, 1 the labeled translation, 2 the union below it, 3 the box, 4 the BVH union of spheres, 5 the
  // lid. Surfaces: the box 0, the spheres 1 to 60, the lid 61.
  const Expr<T> expr = Union(SurfaceLabel(Translate(Union(box, pebbles), Vec3(T(1), T(0), T(0))), "assembly"), lid);

  const ExprIndex<T>     index(expr);
  const SurfaceInventory inventory(index);

  REQUIRE(index.getNumNodes() == 6U);
  REQUIRE(inventory.getNumSurfaces() == 62U);

  const SurfaceLabelId assembly = index.findSurfaceLabel("assembly");

  // A sphere: itself (a member of the BVH union), the BVH union, the translated union (one level, the outermost node's, with
  // its label), the whole object.
  const std::vector<SurfaceLevel> sphere = inventory.levelsOf(5);

  REQUIRE(sphere.size() == 4U);
  CHECK(sphere[0].m_node == SurfaceLevel::None);
  CHECK(sphere[0].m_firstSurface == 5U);
  CHECK(sphere[0].m_numSurfaces == 1U);
  CHECK(sphere[0].m_operation == "Member");
  CHECK(sphere[1].m_node == 4U);
  CHECK(sphere[1].m_firstSurface == 1U);
  CHECK(sphere[1].m_numSurfaces == 60U);
  CHECK(sphere[2].m_node == 1U);
  CHECK(sphere[2].m_firstSurface == 0U);
  CHECK(sphere[2].m_numSurfaces == 61U);
  CHECK(sphere[2].m_label == assembly);
  CHECK(sphere[2].m_operation == "Transform");
  CHECK(sphere[3].m_node == 0U);
  CHECK(sphere[3].m_numSurfaces == 62U);
  CHECK(sphere[3].m_label.isNone());

  // The box: its shape, then the same levels above; the lid: its shape and the object.
  const std::vector<SurfaceLevel> wall = inventory.levelsOf(0);

  REQUIRE(wall.size() == 3U);
  CHECK(wall[0].m_node == 3U);
  CHECK(wall[0].m_numSurfaces == 1U);
  CHECK(wall[0].m_operation == "Primitive");
  CHECK(wall[1].m_node == 1U);
  CHECK(wall[2].m_node == 0U);

  const std::vector<SurfaceLevel> top = inventory.levelsOf(61);

  REQUIRE(top.size() == 2U);
  CHECK(top[0].m_node == 5U);
  CHECK(top[0].m_firstSurface == 61U);
  CHECK(top[1].m_node == 0U);

  CHECK(SurfaceInventory().levelsOf(0).empty());

  // Each node's selector holds exactly the surfaces whose leaf is the node or below it, as the parents say.
  const auto below = [&](const uint32_t a_surface, const uint32_t a_node) {
    for (uint32_t n = index.getLeafNode(index.getLeafOfSurface(a_surface)); n != ExprIndex<T>::None;
         n          = index.getNode(n).m_parent) {
      if (n == a_node) {
        return true;
      }
    }

    return false;
  };

  for (uint32_t node = 0; node < index.getNumNodes(); node++) {
    const auto&           n        = index.getNode(node);
    const SurfaceSelector selector = SurfaceSelector::surfaces(n.m_firstSurface, n.m_numSurfaces);

    for (uint32_t surface = 0; surface < index.getNumSurfaces(); surface++) {
      SurfaceRef<T> ref;

      ref.m_surface = surface;
      ref.m_part    = 3;

      CAPTURE(node, surface);
      CHECK(selector.matches(ref) == below(surface, node));
    }
  }

  // A range narrowed like a single surface: by part and by the regions on its sides; one surface by default.
  SurfaceRef<T> ref;

  ref.m_surface        = 7;
  ref.m_part           = 0;
  ref.m_ownerRegion    = 1;
  ref.m_neighborRegion = 0;

  CHECK(SurfaceSelector::surfaces(1, 60).withPart(0).matches(ref));
  CHECK_FALSE(SurfaceSelector::surfaces(1, 60).withPart(1).matches(ref));
  CHECK(SurfaceSelector::surfaces(7, 1).matches(ref));
  CHECK_FALSE(SurfaceSelector::surfaces(8, 54).matches(ref));
  CHECK_FALSE(SurfaceSelector::surfaces(1, 0).matches(ref));
  CHECK(SurfaceSelector::surface(7).m_numSurfaces == 1U);
  CHECK_FALSE(SurfaceSelector::surface(6).matches(ref));

  SurfaceSelector between = SurfaceSelector::surfaces(0, 61);

  between.m_regionA = 0;
  between.m_regionB = 1;

  CHECK(between.matches(ref));

  between.m_regionB = 2;

  CHECK_FALSE(between.matches(ref));
}

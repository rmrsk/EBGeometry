// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
// SPDX-License-Identifier: BSD-3-Clause

// Test suite for the .ebg language (EBGeometry_Language.hpp): every shape and operation against the same expression
// built in C++, arithmetic, params and overrides, regions and materials, domains with their subdomains, properties and
// surface groups, couplings, includes and setups, meshes and their face groups, errors at their line and
// column (none aborts), the printer's canonical form and a domain's completeness. Tables read on a device are in
// TestLanguageDevice.cpp.

#include "Source/EBGeometry_Language.hpp"
#include "TestDeath.hpp"
#include "TestFloatingPointUtils.hpp"
#include "TestLocale.hpp"
#include "TestUtilities.hpp"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <random>
#include <regex>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

using namespace EBGeometry;

namespace {

// The first error of a text, or "" when it reads.
template <class T>
Language::Diagnostic
firstError(const std::string& a_text)
{
  Pool pool(hostMemoryResource());

  try {
    (void)Language::parse<T>(a_text, "test.ebg", pool);
  } catch (const Language::Error& e) {
    return e.diagnostics().front();
  }

  return Language::Diagnostic{Language::Diagnostic::Severity::Warning, {}, ""};
}

// Whether two selectors hold the same conditions.
bool
sameSelector(const SurfaceSelector& a_first, const SurfaceSelector& a_second)
{
  return a_first.m_surface == a_second.m_surface && a_first.m_part == a_second.m_part &&
         a_first.m_regionA == a_second.m_regionA && a_first.m_regionB == a_second.m_regionB &&
         a_first.m_label == a_second.m_label && a_first.m_materialA == a_second.m_materialA &&
         a_first.m_materialB == a_second.m_materialB && a_first.m_rest == a_second.m_rest &&
         (a_first.m_surface == SurfaceSelector::Any || a_first.m_numSurfaces == a_second.m_numSurfaces);
}

} // namespace

TEMPLATE_TEST_CASE("Language: every shape and operation gives the expression the C++ builder gives",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;
  using V = Vec3T<T>;

  Pool pool(hostMemoryResource());

  // Each line: the language's text, and the same expression in C++.
  const std::vector<std::pair<std::string, Expr<T>>> cases{
    {"plane((0, 0, 0.1), (0, 0, 1))", PlaneSDF<T>(V(0, 0, T(0.1)), V(0, 0, 1))},
    {"sphere((0.1, 0, 0), 0.7)", SphereSDF<T>(V(T(0.1), 0, 0), T(0.7))},
    {"box((-0.5, -0.4, -0.3), (0.5, 0.4, 0.3))", BoxSDF<T>(V(T(-0.5), T(-0.4), T(-0.3)), V(T(0.5), T(0.4), T(0.3)))},
    {"torus((0, 0, 0), 0.6, 0.2)", TorusSDF<T>(V(0, 0, 0), T(0.6), T(0.2))},
    {"cylinder((0, 0, -0.5), (0, 0, 0.5), 0.4)", CylinderSDF<T>(V(0, 0, T(-0.5)), V(0, 0, T(0.5)), T(0.4))},
    {"infinite_cylinder((0, 0, 0), 0.3, \"y\")", InfiniteCylinderSDF<T>(V(0, 0, 0), T(0.3), 1)},
    {"capsule((0, 0, -0.5), (0, 0, 0.5), 0.3)", CapsuleSDF<T>(V(0, 0, T(-0.5)), V(0, 0, T(0.5)), T(0.3))},
    {"infinite_cone((0, 0, 0.5), 30)", InfiniteConeSDF<T>(V(0, 0, T(0.5)), T(30))},
    {"cone((0, 0, 0.5), 1, 30)", ConeSDF<T>(V(0, 0, T(0.5)), T(1), T(30))},
    {"rounded_box((0, 0, 0), (1, 0.8, 0.6), 0.1)", RoundedBoxSDF<T>(V(0, 0, 0), V(1, T(0.8), T(0.6)), T(0.1))},
    {"perlin(0.5, (1, 1, 1), 0.5, 2)", PerlinSDF<T>(T(0.5), V(1, 1, 1), T(0.5), 2U)},
    {"rounded_cylinder((0, 0, 0), 0.4, 0.1, 1)", RoundedCylinderSDF<T>(V(0, 0, 0), T(0.4), T(0.1), T(1))},
    {"ellipsoid((0, 0, 0), (0.6, 0.4, 0.3))", EllipsoidSDF<T>(V(0, 0, 0), V(T(0.6), T(0.4), T(0.3)))},
    {"capped_cone((0, 0, -0.5), (0, 0, 0.5), 0.5, 0.2)",
     CappedConeSDF<T>(V(0, 0, T(-0.5)), V(0, 0, T(0.5)), T(0.5), T(0.2))},
    {"round_cone((0, 0, -0.5), (0, 0, 0.5), 0.4, 0.2)",
     RoundConeSDF<T>(V(0, 0, T(-0.5)), V(0, 0, T(0.5)), T(0.4), T(0.2))},
    {"polygon_prism((0, 0, -0.5), (0, 0, 0.5), 0.5, 6, (1, 0, 0))",
     PolygonPrismSDF<T>(V(0, 0, T(-0.5)), V(0, 0, T(0.5)), T(0.5), 6U, V(1, 0, 0))},
    {"tube((0, 0, -0.5), (0, 0, 0.5), 0.2, 0.5)", TubeSDF<T>(V(0, 0, T(-0.5)), V(0, 0, T(0.5)), T(0.2), T(0.5))},
    {"capped_torus((0, 0, 0), 0.6, 0.2, 120)", CappedTorusSDF<T>(V(0, 0, 0), T(0.6), T(0.2), T(120))},
    {"cut_sphere((0, 0, 0), 0.6, 0.2)", CutSphereSDF<T>(V(0, 0, 0), T(0.6), T(0.2))},
    {"cut_hollow_sphere((0, 0, 0), 0.6, 0.2, 0.05)", CutHollowSphereSDF<T>(V(0, 0, 0), T(0.6), T(0.2), T(0.05))},
    {"wedge((0, 0, 0), 60)", WedgeSDF<T>(V(0, 0, 0), T(60))},
    {"tetrahedron((0, 0.1, 0), 0.8)", ConvexPolyhedronSDF<T>::tetrahedron(V(0, T(0.1), 0), T(0.8))},
    {"octahedron((0, 0.1, 0), 0.8)", ConvexPolyhedronSDF<T>::octahedron(V(0, T(0.1), 0), T(0.8))},
    {"dodecahedron((0, 0.1, 0), 0.8)", ConvexPolyhedronSDF<T>::dodecahedron(V(0, T(0.1), 0), T(0.8))},
    {"icosahedron((0, 0.1, 0), 0.8)", ConvexPolyhedronSDF<T>::icosahedron(V(0, T(0.1), 0), T(0.8))},
    {"pyramid((0, -0.5, 0), (0, 0.6, 0), 0.7, 4, (1, 0, 0))",
     ConvexPolyhedronSDF<T>::pyramid(V(0, T(-0.5), 0), V(0, T(0.6), 0), T(0.7), 4U, V(1, 0, 0))},
    {"convex_polyhedron(plane((0, 1, 0), (0, 1, 0)), plane((0, 0, 0), (-1, -1, -1)), plane((0.5, 0, 0), (1, 0, 0)), "
     "plane((0, 0, 0.5), (0, 0, 1)))",
     ConvexPolyhedronSDF<T>(std::vector<PlaneSDF<T>>{PlaneSDF<T>(V(0, 1, 0), V(0, 1, 0)),
                                                     PlaneSDF<T>(V(0, 0, 0), V(-1, -1, -1)),
                                                     PlaneSDF<T>(V(T(0.5), 0, 0), V(1, 0, 0)),
                                                     PlaneSDF<T>(V(0, 0, T(0.5)), V(0, 0, 1))})},
    {"box_frame((-0.5, -0.4, -0.3), (0.5, 0.4, 0.3), 0.1)",
     BoxFrameSDF<T>(V(T(-0.5), T(-0.4), T(-0.3)), V(T(0.5), T(0.4), T(0.3)), T(0.1))},
    {"hyperboloid((0, 0, 0), 0.4, 60)", QuadricSDF<T>::hyperboloid(V(0, 0, 0), T(0.4), T(60))},
    {"hyperboloid_two_sheets((0, 0, 0), 0.3, 90)", QuadricSDF<T>::hyperboloidTwoSheets(V(0, 0, 0), T(0.3), T(90))},
    {"paraboloid((0, 0.5, 0), 0.4)", QuadricSDF<T>::paraboloid(V(0, T(0.5), 0), T(0.4))},
    {"superellipsoid((0, 0, 0), (0.8, 0.5, 0.6), 0.3, 1.5)",
     SuperellipsoidSDF<T>(V(0, 0, 0), V(T(0.8), T(0.5), T(0.6)), T(0.3), T(1.5))},
    {"solid_angle((0, 0, 0), 0.8, 100)", SolidAngleSDF<T>(V(0, 0, 0), T(0.8), T(100))},
    {"vesica((0, -0.8, 0), (0, 0.8, 0), 0.3)", VesicaSDF<T>(V(0, T(-0.8), 0), V(0, T(0.8), 0), T(0.3))},
    {"helix((0, -0.8, 0), (0, 0.8, 0), 0.5, 4, 0.08, (1, 0, 0))",
     HelixSDF<T>(V(0, T(-0.8), 0), V(0, T(0.8), 0), T(0.5), T(4), T(0.08), V(1, 0, 0))},
    {"lattice(\"diamond\", (1, 1, 1), 0.1)", LatticeSDF<T>(LatticeSDF<T>::Kind::SchwarzD, V(1, 1, 1), T(0.1))},
    {"revolve(profile((0, 0), (0.5, 0), arc((0.5, 0.6), 0.3), quad((0.2, 0.9), (0, 1))))",
     ProfileSDF<T>::revolve(Profile<T>(Vec2T<T>(0, 0))
                              .lineTo(Vec2T<T>(T(0.5), 0))
                              .arcTo(Vec2T<T>(T(0.5), T(0.6)), T(0.3))
                              .quadTo(Vec2T<T>(T(0.2), T(0.9)), Vec2T<T>(0, 1)))},
    {"extrude(profile((0, 0), (1, 0), cubic((1.3, 0.3), (0.8, 0.6), (1, 1), 0.001), (0, 1)), 0.5)",
     ProfileSDF<T>::extrude(Profile<T>(Vec2T<T>(0, 0))
                              .lineTo(Vec2T<T>(1, 0))
                              .cubicTo(Vec2T<T>(T(1.3), T(0.3)), Vec2T<T>(T(0.8), T(0.6)), Vec2T<T>(1, 1), T(0.001))
                              .lineTo(Vec2T<T>(0, 1)),
                            T(0.5))}};

  const SphereSDF<T> a(V(T(-0.2), 0, 0), T(0.5));
  const BoxSDF<T>    b(V(0, T(-0.3), T(-0.3)), V(T(0.6), T(0.3), T(0.3)));

  const std::string ab = "a = sphere((-0.2, 0, 0), 0.5)\nb = box((0, -0.3, -0.3), (0.6, 0.3, 0.3))\n";

  // Operations on a and b; keyword and positional forms, and the method form, mixed.
  const std::vector<std::pair<std::string, Expr<T>>> operations{
    {"union(a, b)", Union(std::vector<Expr<T>>{a, b})},
    {"bvh_union(a, b)", Union(std::vector<Expr<T>>{a, b}, Accelerate::BVH)},
    {"union(a, b, weld = 0.05)", WeldedUnion(std::vector<Expr<T>>{a, b}, T(0.05))},
    {"a.bvh_union(b, weld = 0.05)", WeldedUnion(std::vector<Expr<T>>{a, b}, T(0.05), Accelerate::BVH)},
    {"smooth_union(a, b, smooth = 0.1)", SmoothUnion(std::vector<Expr<T>>{a, b}, T(0.1))},
    {"a.smooth_union(b, smooth = 0.1, blend = \"exponential\", bvh = true)",
     SmoothUnion(std::vector<Expr<T>>{a, b}, T(0.1), BlendKind::Exponential, Accelerate::BVH)},
    {"intersection(a, b)", Intersection(std::vector<Expr<T>>{a, b})},
    {"smooth_intersection(a, b, smooth = 0.1)", SmoothIntersection(std::vector<Expr<T>>{a, b}, T(0.1))},
    {"difference(a, b)", Difference(toExpr(a), std::vector<Expr<T>>{b})},
    {"bvh_difference(a, b)", Difference(toExpr(a), std::vector<Expr<T>>{b}, Accelerate::BVH)},
    {"smooth_difference(a, b, smooth = 0.1)", SmoothDifference(toExpr(a), std::vector<Expr<T>>{b}, T(0.1))},
    {"complement(a)", Complement(a)},
    {"a.translate((0.1, 0.2, 0.3))", Translate(a, V(T(0.1), T(0.2), T(0.3)))},
    {"rotate(b, 30, \"z\")", Rotate(b, T(30), size_t(2))},
    {"b.rotate(degrees = 30, axis = (1, 1, 0))", Rotate(b, T(30), V(1, 1, 0))},
    {"scale(b, 1.5)", Scale(b, T(1.5))},
    {"reflect(a, \"x\")", Reflect(a, size_t(0))},
    {"offset(b, 0.1)", Offset(b, T(0.1))},
    {"annular(a, 0.05)", Annular(a, T(0.05))},
    {"elongate(a, (0.2, 0, 0))", Elongate(a, V(T(0.2), 0, 0))},
    {"blur(b, 0.1)", Blur(b, T(0.1))},
    {"mollify(b, 0.1, 3)", Mollify(b, T(0.1), 3)},
    {"repeat(a, (2, 2, 2), (1, 1, 1), (1, 1, 1))", FiniteRepetition(a, V(2, 2, 2), V(1, 1, 1), V(1, 1, 1))}};

  const auto points = gridPoints<T>(T(1.2), 7);

  const auto compare = [&](const std::string& a_text, const Expr<T>& a_expected) {
    INFO(a_text);

    const auto model = Language::parse<T>(a_text, "test.ebg", pool);

    const Tape<T> read(pool, model.object());
    const Tape<T> expected(pool, a_expected);

    for (const auto& p : points) {
      CHECK(read.signedDistance(p) == expected.signedDistance(p));
    }
  };

  for (const auto& [text, expected] : cases) {
    compare("ebg 1\nobject " + text + "\n", expected);
  }

  for (const auto& [text, expected] : operations) {
    // a and b are defined only where they are used.
    const bool usesA = std::regex_search(text, std::regex("\\ba\\b"));
    const bool usesB = std::regex_search(text, std::regex("\\bb\\b"));

    const std::string defineA = ab.substr(0, ab.find('\n') + 1);
    const std::string defineB = ab.substr(ab.find('\n') + 1);

    compare("ebg 1\n" + (usesA ? defineA : "") + (usesB ? defineB : "") + "object " + text + "\n", expected);
  }
}

TEMPLATE_TEST_CASE("Language: arithmetic, vectors, params and overrides", "[Language]", EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text = R"(ebg 1
param r = 0.5
param c = (1, 2, 3)
d = 2 * r - -r / 2 + (3 - 1) * 0.25   # 1.75
v = (c + (1, 1, 1)) * 2 / 4 - c * 0    # (1, 1.5, 2)
w = -(1, 2, 3) + 2 * pi * (0, 0, 0)
object sphere(v, d)
)";

  const auto model = Language::parse<T>(text, "test.ebg", pool);

  REQUIRE(model.params().size() == 2U);
  CHECK(model.params()[0].m_name == "r");
  CHECK(model.params()[0].m_value == "0.5");
  CHECK(model.params()[0].m_type == "number");
  CHECK(model.params()[1].m_type == "vector");
  CHECK_FALSE(model.params()[0].m_overridden);

  const Tape<T> tape(pool, model.object());

  CHECK_THAT(tape.signedDistance(Vec3T<T>(1, T(1.5), 2)), withinAbsT<T>(T(-1.75), tightMargin<T>()));

  // An override replaces a param's value, written as in a file.
  const auto overridden = Language::parse<T>(text, "test.ebg", pool, {{"r", "1"}, {"c", "(0, 0, 0)"}});

  CHECK(overridden.params()[0].m_overridden);
  CHECK(overridden.params()[0].m_value == "1");

  const Tape<T> other(pool, overridden.object());

  // d = 2 - -0.5 + 0.5 = 3; v = (0.5, 0.5, 0.5).
  CHECK_THAT(other.signedDistance(Vec3T<T>(T(0.5), T(0.5), T(0.5))), withinAbsT<T>(T(-3), tightMargin<T>()));

  // Overriding a plain value, or a name the model does not have, is an error.
  CHECK_THROWS_WITH(Language::parse<T>(text, "test.ebg", pool, {{"d", "1"}}),
                    Catch::Matchers::ContainsSubstring("'d' is overridden, but it is not a param"));
  CHECK_THROWS_WITH(Language::parse<T>(text, "test.ebg", pool, {{"rr", "1"}}),
                    Catch::Matchers::ContainsSubstring("no param 'rr' (did you mean 'r'?)"));
}

TEMPLATE_TEST_CASE("Language: regions, materials and labels are named in the object's index",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text = R"(ebg 1
air_box = box((-3, -2, -3), (5, 2, 3)).label(xmin = "inlet", xmax = "outlet", ymin = "far", ymax = "far")
cable = overlay {
  region jacket = tube((0, 0, -3), (0, 0, 3), 0.5, 0.8) material PTFE
  region core   = cylinder((0, 0, -3), (0, 0, 3), 0.5) material copper
}
object overlay {
  region air   = air_box material air
  region wires = cable
}
material copper { conductivity = 5.8e7 }
material PTFE { permittivity = 2.1 }
material air { permittivity = 1, density = 1.2, kind = "gas", flowing = true, velocity = (1, 0, 0) }
)";

  const auto model = Language::parse<T>(text, "test.ebg", pool);

  const ExprIndex<T>& index = model.index();

  REQUIRE(index.getNumRegions() == 4U);
  CHECK(index.findRegion("air") == 1U);
  CHECK(index.findRegion("jacket") == 2U);
  CHECK(index.findRegion("core") == 3U);
  CHECK(index.getRegionsOfRegionGroup(1) == std::vector<uint32_t>{2, 3});
  CHECK(index.getRegionGroup(1).m_name == "wires");

  REQUIRE(model.getNumMaterials() == 3U);

  const Language::Properties& air = model.materialProperties(index.getMaterialOf(1).value());

  CHECK(air.number("density") == 1.2);
  CHECK(air.string("kind") == "gas");
  CHECK(air.vector<T>("velocity") == Vec3T<T>(1, 0, 0));
  CHECK(air.flag("flowing"));
  CHECK_FALSE(air.flag("frozen", false));
  CHECK_THROWS_AS(air.flag("density"), Language::Error);
  CHECK_THROWS_AS(air.flag("frozen"), Language::Error);
  CHECK(air.number("viscosity", 1.8e-5) == 1.8e-5);
  CHECK(air.code("kind", {"liquid", "gas"}) == 1U);
  CHECK(air.spanOf("density").m_line == 13U);
  CHECK_THROWS_WITH(air.number("viscosity"),
                    Catch::Matchers::ContainsSubstring("material 'air' has no property 'viscosity'"));
  CHECK_THROWS_WITH(air.number("kind"), Catch::Matchers::ContainsSubstring("'kind' is a string, not a number"));
  CHECK_THROWS_WITH(air.code("kind", {"liquid", "solid"}),
                    Catch::Matchers::ContainsSubstring("\"gas\", which is none of: liquid, solid"));

  CHECK(index.findSurfaceLabel("inlet").value() == 0U);
  CHECK(index.findSurfaceLabel("far").value() == 2U);

  // The box's parts: xmin and xmax named, ymin and ymax both "far", zmin and zmax unnamed.
  REQUIRE(model.shapes().size() == 3U);
  CHECK(model.shapes()[0].m_shape == "box");
  CHECK(model.shapes()[0].m_partLabels == std::vector<std::string>{"inlet", "outlet", "far", "far", "", ""});

  // Each built-in shape's part names are as many as its parts.
  CHECK(Language::partNames("box").size() == BoxSDF<T>(Vec3T<T>::zeros(), Vec3T<T>::ones()).getNumParts());
  CHECK(Language::partNames("tube").size() ==
        TubeSDF<T>(Vec3T<T>::zeros(), Vec3T<T>::ones(), T(0.1), T(0.2)).getNumParts());
  CHECK(Language::partNames("polygon_prism", 5).size() ==
        PolygonPrismSDF<T>(Vec3T<T>::zeros(), Vec3T<T>::ones(), T(1), 5U, Vec3T<T>(1, 0, 0)).getNumParts());
  CHECK(Language::partNames("box_frame").size() ==
        BoxFrameSDF<T>(Vec3T<T>::zeros(), Vec3T<T>::ones(), T(0.1)).getNumParts());
  CHECK(Language::partNames("solid_angle").size() == SolidAngleSDF<T>(Vec3T<T>::zeros(), T(1), T(60)).getNumParts());
  CHECK(
    Language::partNames("pyramid", 5).size() ==
    ConvexPolyhedronSDF<T>::pyramid(Vec3T<T>::zeros(), Vec3T<T>::ones(), T(1), 5U, Vec3T<T>(1, 0, 0)).getNumParts());
  CHECK(Language::partNames("icosahedron", 20).size() ==
        ConvexPolyhedronSDF<T>::icosahedron(Vec3T<T>::zeros(), T(1)).getNumParts());
  CHECK(Language::partNames("revolve", 4).size() == 4U);
  CHECK(Language::partNames("extrude", 4).size() == 6U);
  CHECK(Language::partNames("extrude", 4).back() == "cap2");
  CHECK(Language::partNames("sphere").empty());
}

TEMPLATE_TEST_CASE(
  "Language: a model with no object is empty: its params, materials and view read, its object an error",
  "[Language]",
  EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const auto model = Language::parse<T>(
    "ebg 1\n# A new model.\nparam r = 2\nmaterial steel { density = 7800 }\nview { units = \"mm\" }\n",
    "test.ebg",
    pool);

  CHECK_FALSE(model.hasObject());
  REQUIRE(model.params().size() == 1U);
  CHECK(model.params()[0].m_value == "2");
  CHECK(model.view().string("units", "") == "mm");
  CHECK_THROWS_WITH(model.object(), Catch::Matchers::ContainsSubstring("test.ebg: error: the model has no object"));
  CHECK_THROWS_AS(model.index(), Language::Error);
  CHECK_THROWS_AS(model.names(), Language::Error);

  CHECK(Language::parse<T>("ebg 1\nobject sphere((0, 0, 0), 1)\n", "test.ebg", pool).hasObject());
}

TEMPLATE_TEST_CASE("Language: domains, their subdomains with properties, surface groups and couplings",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text = R"(ebg 1
air_box = box((-3, -2, -3), (5, 2, 3)).label(xmin = "inlet", xmax = "outlet")
object overlay {
  region air    = air_box material air
  region jacket = tube((0, 0, -3), (0, 0, 3), 0.5, 0.8) material PTFE
  region core   = cylinder((0, 0, -3), (0, 0, 3), 0.5) material copper
}
material copper { conductivity = 5.8e7 }
material PTFE { permittivity = 2.1, density = 2200 }
material air { permittivity = 1, density = 1.2 }

domain electrostatics {
  subdomain insulation = jacket
  subdomain gas = air { permittivity = 1.0006 }
  group conductor = interface(core, jacket) { potential = 1000 }
  group dielectric = interface(jacket, air)
  group ground = label("inlet"), label("outlet") { potential = 0 }
  group rest = remaining()
}
domain heat {
  subdomain solid = jacket, core { density = 5000 }
  group outer = materials(air, PTFE), region(outside)
}
domain cfd {
  subdomain fluid = air
  group walls = interface(air, jacket)
  group inflow = label("inlet", between = (air, outside))
}
couple body_force = volume(electrostatics.gas, cfd.fluid)
couple charge = surface(electrostatics.dielectric, cfd.walls) { transfer = "charge" }
)";

  const auto model = Language::parse<T>(text, "test.ebg", pool);

  REQUIRE(model.getNumDomains() == 3U);

  const Language::ModelDomain& es = model.domain("electrostatics");

  REQUIRE(es.getNumSubdomains() == 2U);
  CHECK(es.subdomainName(1) == "gas");
  CHECK(es.findSubdomain("insulation") == 0U);
  CHECK(es.setup().getRegions(0) == std::vector<uint32_t>{2});
  CHECK(es.setup().getRegions(1) == std::vector<uint32_t>{1});

  // A subdomain's properties: its own over its regions' material's.
  CHECK(es.subdomainProperties(1).number("permittivity") == 1.0006);
  CHECK(es.subdomainProperties(1).number("density") == 1.2);
  CHECK(es.subdomainProperties(0).number("density") == 2200);

  // Two materials agreeing on nothing the subdomain sets: the subdomain's own wins, the others merge.
  const Language::ModelDomain& heat = model.domain("heat");

  CHECK(heat.subdomainProperties(0).number("density") == 5000);
  CHECK(heat.subdomainProperties(0).number("conductivity") == 5.8e7);
  CHECK(heat.subdomainProperties(0).number("permittivity") == 2.1);

  // Surface groups: their selectors, in order, against the C++ selectors.
  REQUIRE(es.getNumSurfaceGroups() == 4U);
  CHECK(es.findSurfaceGroup("ground") == 2U);
  CHECK(es.surfaceGroupProperties(0).number("potential") == 1000);
  REQUIRE(es.setup().getNumSelectors() == 5U);
  CHECK(sameSelector(es.setup().getSelector(0), SurfaceSelector::interface(3, 2)));
  CHECK(sameSelector(es.setup().getSelector(1), SurfaceSelector::interface(2, 1)));
  CHECK(sameSelector(es.setup().getSelector(2), SurfaceSelector::label(SurfaceLabelId(0))));
  CHECK(sameSelector(es.setup().getSelector(3), SurfaceSelector::label(SurfaceLabelId(1))));
  CHECK(sameSelector(es.setup().getSelector(4), SurfaceSelector::rest()));
  CHECK(es.setup().getSurfaceGroupOfSelector(3) == 2U);
  CHECK(sameSelector(
    heat.setup().getSelector(0),
    SurfaceSelector::materials(model.index().findMaterialLabel("air"), model.index().findMaterialLabel("PTFE"))));
  CHECK(sameSelector(heat.setup().getSelector(1), SurfaceSelector::region(0)));

  // A label narrowed to the surfaces between two regions.
  SurfaceSelector inflow = SurfaceSelector::label(SurfaceLabelId(0));

  inflow.m_regionA = 1;
  inflow.m_regionB = 0;

  CHECK(sameSelector(model.domain("cfd").setup().getSelector(1), inflow));

  // Each leaf of the object knows the shape call it comes from.
  REQUIRE(model.shapes().size() == 3U);
  CHECK(model.siteOfLeaf(0)->m_shape == "box");
  CHECK(model.siteOfLeaf(1)->m_shape == "tube");
  CHECK(model.siteOfLeaf(2)->m_shape == "cylinder");
  CHECK(model.siteOfLeaf(2)->m_span.m_line == 6U);
  CHECK(model.siteOfLeaf(3) == nullptr);

  REQUIRE(model.couplings().size() == 2U);
  CHECK(model.couplings()[0].m_kind == Language::Coupling::Kind::Volume);
  CHECK(model.couplings()[1].m_partB == "walls");
  CHECK(model.couplings()[1].m_properties.string("transfer") == "charge");

  CHECK_THROWS_WITH(model.domain("flow"), Catch::Matchers::ContainsSubstring("no domain 'flow'"));

  // A domain built from the setup for the model's tape answers as the setup does.
  const Tape<T> tape(pool, model.object());
  const Domain  domain(pool, tape, es.setup());

  CHECK(domain.subdomainAt(Vec3T<T>(T(0.65), 0, 0)) == 0U);
  CHECK(domain.subdomainAt(Vec3T<T>(2, 0, 0)) == 1U);
  CHECK(domain.subdomainAt(Vec3T<T>(0, 0, 0)) == Domain<T>::Excluded);

  // The names a viewer shows.
  const RegionNames names = model.names();

  CHECK(names.getNumDomains() == 3U);
  CHECK(names.domainName(2) == "cfd");
  CHECK(names.surface(0, false) == "box, test.ebg:2");
  CHECK(names.surface(2, false) == "cylinder, test.ebg:6");
}

TEMPLATE_TEST_CASE("Language: what review and fuzzing found reads as it should",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  // An overlay of several regions inside parentheses: its regions are still lines.
  const auto clipped = Language::parse<T>(R"(ebg 1
object intersection(overlay {
  region a = sphere((0, 0, 0), 1)
  region b = sphere((0.5, 0, 0), 0.5)
}, box((-2, -2, -2), (0, 2, 2)))
)",
                                          "test.ebg",
                                          pool);

  CHECK(clipped.index().getNumRegions() == 3U);

  // Spans end at what they hold, not at a line end skipped inside parentheses.
  const auto spans = Language::parse<T>("ebg 1\nr = 1\nobject sphere((0, 0, 0),\n  r\n)\n", "test.ebg", pool);

  const Language::Syntax::Node& radius = spans.sources()[0].m_statements[1].m_expr.m_children[1];

  CHECK(radius.m_span.m_end - radius.m_span.m_begin == 1U);

  // A weld length is positive, and only a union has one.
  CHECK_THAT(firstError<T>("ebg 1\nobject union(sphere((0, 0, 0), 1), sphere((2, 0, 0), 1), weld = 0)\n").m_message,
             Catch::Matchers::ContainsSubstring("union: weld is a length greater than 0"));
  CHECK_THAT(
    firstError<T>("ebg 1\nobject bvh_union(sphere((0, 0, 0), 1), sphere((2, 0, 0), 1), weld = -1)\n").m_message,
    Catch::Matchers::ContainsSubstring("bvh_union: weld is a length greater than 0"));
  CHECK_THAT(
    firstError<T>("ebg 1\nobject intersection(sphere((0, 0, 0), 1), sphere((1, 0, 0), 1), weld = 1)\n").m_message,
    Catch::Matchers::ContainsSubstring("intersection has no argument 'weld'"));

  // Numbers too large to be what they count.
  CHECK_THAT(firstError<T>("ebg 4294967296\n").m_message, Catch::Matchers::ContainsSubstring("is unknown"));
  CHECK_THAT(firstError<T>("ebg 1\nobject polygon_prism((0, 0, 0), (0, 0, 1), 1, 4294967299, (1, 0, 0))\n").m_message,
             Catch::Matchers::ContainsSubstring("a whole number from 0 to 1000000"));
  CHECK_THAT(firstError<T>("ebg 1\nobject sphere((0, 0, 0), 1e300 * 1e300)\n").m_message,
             Catch::Matchers::ContainsSubstring("the result of '*' is too large"));
  CHECK_THAT(firstError<T>("ebg 1\nmaterial m { k = (0, 1e300, 0) * 1e300 }\nobject sphere((0, 0, 0), 1)\n").m_message,
             Catch::Matchers::ContainsSubstring("the result of '*' is too large"));

  for (const char* text : {"ebg 1\nobject sphere((0, 0, 0), 1e39)\n",
                           "ebg 1\nobject sphere((0, 1e39, 0), 1)\n",
                           "ebg 1\nobject rotate(sphere((0, 0, 0), 1), 30, (1e39, 0, 0))\n"}) {
    CAPTURE(text);

    if (std::is_same<T, float>::value) {
      CHECK_THAT(firstError<T>(text).m_message,
                 Catch::Matchers::ContainsSubstring("is too large for a model read in single precision"));
    }
    else {
      CHECK(firstError<T>(text).m_message.empty());
    }
  }

  // Line ends where the reference continues a statement: after '=' and a leading '-', before a method of a label
  // statement, and between a keyword and its '=' inside parentheses.
  const auto continued = Language::parse<T>("ebg 1\nr =\n  -\n  1\nball = sphere((0, 0, 0), -r)\nball\n  "
                                            ".label(\"skin\")\nobject smooth_union(ball, sphere((1, 0, 0), 1), smooth\n"
                                            "  = 0.1)\n",
                                            "test.ebg",
                                            pool);

  CHECK(continued.index().getSurfaceLabelName(continued.index().getSurfaceLabel(0)) == "skin");

  // What the grammar does not allow, and a number no double holds.
  CHECK_THAT(firstError<T>("ebg 1 r = 1\n").m_message, Catch::Matchers::ContainsSubstring("the version only"));
  CHECK_THAT(firstError<T>("ebg 1\nr = 1e999\n").m_message, Catch::Matchers::ContainsSubstring("too large"));
  CHECK_NOTHROW(Language::parse<T>("ebg 1\nr = 1e-400\nobject sphere((0, 0, 0), 1 + r)\n", "test.ebg", pool));
  CHECK_THAT(firstError<T>("ebg 1\nr = --1\n").m_message, Catch::Matchers::ContainsSubstring("two '-' in a row"));
  CHECK_THAT(firstError<T>("ebg 1\nobject sphere((0, 0, 0), 1,)\n").m_message,
             Catch::Matchers::ContainsSubstring("expected an argument after ','"));

  // A byte-order mark is skipped; a byte outside ASCII elsewhere is named by its value.
  CHECK(firstError<T>("\xEF\xBB\xBF"
                      "ebg 1\nobject sphere((0, 0, 0), 1)\n")
          .m_message.empty());
  CHECK_THAT(firstError<T>("ebg 1\nr\xC3\xA9 = 1\n").m_message, Catch::Matchers::ContainsSubstring("byte 0xC3"));
  CHECK_THAT(firstError<T>(std::string("ebg 1\nr = 1\0\n", 13)).m_message,
             Catch::Matchers::ContainsSubstring("control character 0x00"));
  CHECK_THAT(firstError<T>("ebg 1\nr = 1\x01\n").m_message,
             Catch::Matchers::ContainsSubstring("control character 0x01"));

  // Every error is found when the statements are indented, and after an error inside parentheses.
  for (const char* text : {"ebg 1\n  a = 1 1\n  b = 2 2\n  c = 3 3\n", "ebg 1\na = (1,\n2 2)\nb = 2 2\nc = 3 3\n"}) {
    INFO(text);

    size_t errors = 0;

    try {
      (void)Language::parse<T>(text, "test.ebg", pool);
    } catch (const Language::Error& e) {
      errors = e.diagnostics().size();
    }

    CHECK(errors == 3U);
  }

  // A mesh's face groups whose names are not names of the language: its parts are named so that they can be.
  const auto mesh = Language::read<T>(dataPath("language/odd_groups/model.ebg"), pool);

  CHECK(mesh.shapes()[0].m_parts == std::vector<std::string>{"bottom", "_2top", "side_wall"});
  CHECK(mesh.shapes()[0].m_partLabels == std::vector<std::string>{"bottom", "2top", "outer"});

  // Every comment is kept, those inside what is printed on one line after it.
  const std::string commented =
    "ebg 1  # a\ns = sphere((0, 0, 0),  # b\n  1)\nmaterial m {\n  # c\n  d = 1  # e\n}\nobject "
    "overlay {\n  region r = s material m\n}\n# f\n";

  const std::string printed = Language::print(Language::parse<T>(commented, "test.ebg", pool));

  for (const char* comment : {"# a", "# b", "# c", "# e", "# f"}) {
    CHECK_THAT(printed, Catch::Matchers::ContainsSubstring(comment));
  }
}

TEMPLATE_TEST_CASE("Language: the view block warns about a key a viewer passes over",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string model = "ebg 1\nmaterial red\nmaterial blu\nobject overlay {\n  region r1 = sphere((0, 0, 0), 1) "
                            "material red\n  region r2 = sphere((2, 0, 0), 1) material blu\n}\n";

  // Every key a viewer reads, and a color for each kind of name: no warning.
  const auto clean =
    Language::parse<T>(model + "view { camera = (7, 5, 9), target = (1, 0, 0), up = (0, 1, 0), "
                               "field_of_view = 30, orthographic = false, background = (1, 1, 1), "
                               "look = \"studio\", floor = false, units = \"mm\", color.red = (1, 0, 1), "
                               "color.r2 = (0, 0, 1) }\n",
                       "test.ebg",
                       pool);

  CHECK(clean.warnings().empty());

  // Each mistake a warning at its line, pointing to the key meant; the model still reads.
  const auto wrong = Language::parse<T>(model + "view {\n  red.colorr = (1, 0, 1)\n  blue.color = (0, 0, 1)\n"
                                                "  colr.blu = (0, 0, 1)\n  color.green = (0, 1, 0)\n"
                                                "  camra = (7, 5, 9)\n}\n",
                                        "test.ebg",
                                        pool);

  const auto& warnings = wrong.warnings();

  REQUIRE(warnings.size() == 5U);

  CHECK(warnings[0].m_span.m_line == 9U);
  CHECK_THAT(warnings[0].m_message,
             Catch::Matchers::ContainsSubstring("'red.colorr' is no view key (did you mean 'color.red'?)"));
  CHECK_THAT(warnings[0].m_message, !Catch::Matchers::ContainsSubstring("nothing is named"));

  CHECK(warnings[1].m_span.m_line == 10U);
  CHECK_THAT(warnings[1].m_message, Catch::Matchers::ContainsSubstring("did you mean 'color.blue'?"));
  CHECK_THAT(warnings[1].m_message,
             Catch::Matchers::ContainsSubstring("nothing is named 'blue' (did you mean 'blu'?)"));

  CHECK_THAT(warnings[2].m_message,
             Catch::Matchers::ContainsSubstring("'colr.blu' is no view key (did you mean 'color.blu'?)"));

  CHECK_THAT(warnings[3].m_message, Catch::Matchers::ContainsSubstring("'color.green' colors nothing"));

  CHECK_THAT(warnings[4].m_message,
             Catch::Matchers::ContainsSubstring("'camra' is no view key (did you mean 'camera'?)"));
}

TEMPLATE_TEST_CASE("Language: deep models, files read twice, meshes used twice and empty selectors",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  // A shape built deeper through named values than an index or a tape can recurse: an error, not a crash.
  {
    std::string text = "ebg 1\ns0 = sphere((0, 0, 0), 1)\n";

    for (int i = 1; i <= 5000; i++) {
      text += "s" + std::to_string(i) + " = union(s" + std::to_string(i - 1) + ", sphere((0, 0, 0), 1))\n";
    }

    text += "object s5000\n";

    CHECK_THAT(firstError<T>(text).m_message, Catch::Matchers::ContainsSubstring("operations deep"));
  }

  // Calls nested deeper than a tape allows, through named values: reported at the call, when the model is read.
  {
    std::string text = "ebg 1\nb0 = sphere((0, 0, 0), 1)\n";

    for (unsigned i = 1; i <= Tape<T>::MaxCallDepth + 1; i++) {
      text += "b" + std::to_string(i) + " = blur(b" + std::to_string(i - 1) + ", 0.01)\n";
    }

    text += "object b" + std::to_string(Tape<T>::MaxCallDepth + 1) + "\n";

    const Language::Diagnostic d = firstError<T>(text);

    CHECK_THAT(d.m_message, Catch::Matchers::ContainsSubstring("a tape allows at most"));
    CHECK(d.m_span.m_line == Tape<T>::MaxCallDepth + 3U);
  }

  // A label statement's arguments are read where the shape is defined, and its error says so.
  CHECK_THAT(
    firstError<T>("ebg 1\nair = box((0, 0, 0), (1, 1, 1))\nname = \"in\"\nair.label(xmin = name)\nobject air\n")
      .m_message,
    Catch::Matchers::ContainsSubstring("arguments are read where 'air' is defined"));

  // Selectors: an interface of a region with itself selects nothing (a warning); remaining() is one group's.
  const std::string regions = "ebg 1\nobject overlay {\n  region a = box((-1, -1, -1), (1, 1, 1))\n  region b = "
                              "sphere((0, 0, 0), 0.5)\n}\n";

  const auto empty =
    Language::parse<T>(regions + "domain d {\n  subdomain s = a\n  group g = interface(a, a)\n}\n", "test.ebg", pool);

  REQUIRE(empty.warnings().size() == 1U);
  CHECK_THAT(empty.warnings()[0].m_message, Catch::Matchers::ContainsSubstring("selects nothing"));
  CHECK_THAT(
    firstError<T>(regions + "domain d {\n  subdomain s = a\n  group g = remaining()\n  group h = remaining()\n}\n")
      .m_message,
    Catch::Matchers::ContainsSubstring("remaining() is already in a group of domain 'd'"));

  const auto between =
    Language::parse<T>("ebg 1\nobject overlay {\n  region a = box((-1, -1, -1), (1, 1, 1)).label(\"skin\")\n"
                       "  region b = sphere((0, 0, 0), 0.5)\n}\ndomain d {\n  subdomain s = a\n"
                       "  group g = label(\"skin\", between = (a, a))\n}\n",
                       "test.ebg",
                       pool);

  REQUIRE(between.warnings().size() == 1U);
  CHECK_THAT(between.warnings()[0].m_message, Catch::Matchers::ContainsSubstring("selects nothing"));

  // A polygon has at most 4096 sides, each a named part.
  CHECK_THAT(firstError<T>("ebg 1\nobject polygon_prism((0, 0, 0), (0, 0, 1), 1, 4097, (1, 0, 0))\n").m_message,
             Catch::Matchers::ContainsSubstring("from 3 to 4096 sides"));

  // One shape labeled in two values: its site lists the labels it is used with, the same part's two labels
  // included; a labeled value never used labels nothing.
  const auto sites = [&](const std::string& a_values, const std::string& a_object) {
    return Language::parse<T>(
             "ebg 1\na = box((0, 0, 0), (1, 1, 1))\n" + a_values + "object " + a_object + "\n", "test.ebg", pool)
      .shapes();
  };
  const auto partOf = [](const Language::ShapeSite& a_site, const std::string& a_part) {
    return size_t(std::find(a_site.m_parts.begin(), a_site.m_parts.end(), a_part) - a_site.m_parts.begin());
  };

  const auto two = sites("b = a.label(xmin = \"p\")\nc = a.label(xmax = \"q\")\n", "union(b, c)");

  REQUIRE(two.size() == 1U);
  CHECK(two[0].m_partLabeled[partOf(two[0], "xmin")]);
  CHECK(two[0].m_partLabels[partOf(two[0], "xmin")] == "p");
  CHECK(two[0].m_partLabels[partOf(two[0], "xmax")] == "q");

  const auto same = sites("b = a.label(xmin = \"p\")\nc = a.label(xmin = \"q\")\n", "union(b, c)");

  CHECK(same[0].m_partLabels[partOf(same[0], "xmin")] == "p,q");

  const auto unused = sites("b = a.label(\"p\", xmin = \"q\")\n", "a");

  CHECK(unused[0].m_label.empty());
  CHECK(!unused[0].m_partLabeled[partOf(unused[0], "xmin")]);

  // A property too large for the precision it is read in.
  const auto large =
    Language::parse<T>("ebg 1\nmaterial m { v = (0, 1e300, 0) }\nobject overlay {\n  region r = sphere((0, 0, 0), 1) "
                       "material m\n}\n",
                       "test.ebg",
                       pool);

  if (std::is_same<T, float>::value) {
    CHECK_THROWS_AS(large.materialProperties(0).template vector<T>("v"), Language::Error);
  }
  else {
    CHECK(large.materialProperties(0).template vector<T>("v")[1] == T(1e300));
  }

  // Files on disk: a folder of their own.
  namespace fs = std::filesystem;

  const fs::path folder = fs::temp_directory_path() / ("ebgeometry-language-" + std::to_string(sizeof(T)));

  fs::remove_all(folder);
  fs::create_directories(folder / "parts");
  fs::copy_file(dataPath("language/cube_odd_groups.obj"), folder / "parts" / "cube.obj");

  const auto write = [&](const fs::path& a_file, const std::string& a_text) {
    std::ofstream(a_file, std::ios::binary) << a_text;
  };

  // A file is read once, however often and by whatever path it is included: a second include is skipped, not a second
  // (or exponential) read, and its names are defined once.
  write(folder / "values.ebg", "ebg 1\nr = 1\n");
  write(folder / "twice.ebg",
        "ebg 1\ninclude(\"values.ebg\")\ninclude(\"./values.ebg\")\nobject sphere((0, 0, 0), r)\n");

  CHECK_NOTHROW(Language::read<T>((folder / "twice.ebg").string(), pool));

  // Setups sharing one geometry, combined: each includes the geometry and the materials, and a third includes both
  // setups and couples their domains.
  write(folder / "geometry.ebg",
        "ebg 1\nobject overlay {\n  region solid = box((0, 0, 0), (2, 1, 1)) material steel\n  region water = "
        "cylinder((0, 0.5, 0.5), (2, 0.5, 0.5), 0.2) material water\n}\n");
  write(folder / "materials.ebg", "ebg 1\nmaterial steel { density = 7850 }\nmaterial water { density = 1000 }\n");
  write(
    folder / "flow.ebg",
    "ebg 1\ninclude(\"geometry.ebg\")\ninclude(\"materials.ebg\")\ndomain flow {\n  subdomain fluid = water\n  group "
    "wall = interface(water, solid)\n  group ends = remaining()\n}\n");
  write(
    folder / "heat.ebg",
    "ebg 1\ninclude(\"geometry.ebg\")\ninclude(\"materials.ebg\")\ndomain heat {\n  subdomain metal = solid\n  group "
    "cooled = interface(solid, water)\n  group rest = remaining()\n}\n");
  write(folder / "coupled.ebg",
        "ebg 1\ninclude(\"flow.ebg\")\ninclude(\"heat.ebg\")\ncouple wall = surface(heat.cooled, flow.wall)\n");

  const auto coupled = Language::read<T>((folder / "coupled.ebg").string(), pool);

  CHECK(coupled.getNumDomains() == 2U);
  CHECK(coupled.getNumMaterials() == 2U);
  CHECK(coupled.couplings().size() == 1U);
  CHECK(coupled.index().getNumRegions() == 3U);

  // A file including itself, through another, is still an error.
  write(folder / "loop_a.ebg", "ebg 1\ninclude(\"loop_b.ebg\")\nobject sphere((0, 0, 0), 1)\n");
  write(folder / "loop_b.ebg", "ebg 1\ninclude(\"loop_a.ebg\")\n");

  try {
    (void)Language::read<T>((folder / "loop_a.ebg").string(), pool);

    FAIL("an include loop reads");
  } catch (const Language::Error& e) {
    CHECK_THAT(e.diagnostics().front().m_message, Catch::Matchers::ContainsSubstring("includes itself"));
  }

  // A mesh used by two calls: each call is its leaf's site. Flattened, an included file's mesh path still reads.
  write(folder / "parts" / "cubes.ebg",
        "ebg 1\nfirst = mesh(\"cube.obj\", groups = false)\nsecond = mesh(\"./cube.obj\", groups = false)\n");
  write(folder / "main.ebg",
        "ebg 1\ninclude(\"parts/cubes.ebg\")\nobject overlay {\n  region a = first\n  region b = "
        "second.translate((3, 0, 0))\n}\n");

  const auto meshes = Language::read<T>((folder / "main.ebg").string(), pool);

  REQUIRE(meshes.siteOfLeaf(0) != nullptr);
  REQUIRE(meshes.siteOfLeaf(1) != nullptr);
  CHECK(meshes.siteOfLeaf(0)->m_span.m_line == 2U);
  CHECK(meshes.siteOfLeaf(1)->m_span.m_line == 3U);

  const std::string flattened = Language::print(meshes, true);

  CHECK_THAT(flattened, Catch::Matchers::ContainsSubstring("mesh(\"parts/cube.obj\""));
  CHECK(Language::parse<T>(flattened, (folder / "main.ebg").string(), pool).index().getNumRegions() == 3U);

  // A mesh with a topology defect (two tetrahedra sharing an edge: four faces on it) reads with a warning by default,
  // and is an error when the model asks for one.
  write(folder / "bad.obj",
        "v 0 0 0\nv 1 0 0\nv 0 1 0\nv 0 0 1\nv 0 -1 0\nv 0 0 -1\n"
        "f 1 3 2\nf 1 2 4\nf 1 4 3\nf 2 3 4\nf 1 2 5\nf 1 6 2\nf 1 5 6\nf 2 6 5\n");
  write(folder / "defect.ebg", "ebg 1\nobject mesh(\"bad.obj\")\n");
  write(folder / "strict.ebg", "ebg 1\nobject mesh(\"bad.obj\", on_defect = \"throw\")\n");

  CHECK_NOTHROW(Language::read<T>((folder / "defect.ebg").string(), pool));

  try {
    (void)Language::read<T>((folder / "strict.ebg").string(), pool);

    FAIL("a defect is an error with on_defect = \"throw\"");
  } catch (const Language::Error& e) {
    CHECK_THAT(e.diagnostics().front().m_message, Catch::Matchers::ContainsSubstring("more than two faces share"));
  }

  fs::remove_all(folder);
}

TEMPLATE_TEST_CASE("Language: meshes() reads every file a pattern matches as a list, in natural order",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  namespace fs = std::filesystem;

  Pool pool(hostMemoryResource());

  const fs::path folder = fs::temp_directory_path() / ("ebgeometry-language-meshes-" + std::to_string(sizeof(T)));

  fs::remove_all(folder);
  fs::create_directories(folder / "parts");

  // Three copies of one cube, numbered so that text order (1, 10, 2) and natural order (1, 2, 10) differ, and a file
  // the pattern does not match.
  for (const char* name : {"cube-1.obj", "cube-2.obj", "cube-10.obj", "other.obj"}) {
    fs::copy_file(dataPath("language/cube_odd_groups.obj"), folder / "parts" / name);
  }

  const auto write = [&](const fs::path& a_file, const std::string& a_text) {
    std::ofstream(a_file, std::ios::binary) << a_text;
  };

  // A stale link the pattern does not name is no error (where links can be made).
  std::error_code linked;

  fs::create_symlink(folder / "gone.txt", folder / "parts" / "notes.txt", linked);

  // A list in a region line is a group of regions, one per file, named after it, in natural order.
  write(folder / "overlay.ebg",
        "ebg 1\nparts = meshes(\"parts/cube-*.obj\", groups = false)\nobject overlay {\n  region air = "
        "box((-5, -5, -5), (5, 5, 5))\n  region asm = parts material steel\n}\nmaterial steel { density = 7850 }\n");

  const auto  overlay = Language::read<T>((folder / "overlay.ebg").string(), pool);
  const auto& index   = overlay.index();

  REQUIRE(index.getNumRegions() == 5U);
  CHECK(index.getRegion(1).m_name == "air");
  CHECK(index.getRegion(2).m_name == "asm_cube_1");
  CHECK(index.getRegion(3).m_name == "asm_cube_2");
  CHECK(index.getRegion(4).m_name == "asm_cube_10");
  CHECK(index.getRegion(2).m_material == index.getRegion(4).m_material);
  CHECK(index.getRegion(1).m_material != index.getRegion(2).m_material);

  // An operation of several shapes takes a list's elements as operands; one of one shape applies to each element.
  write(folder / "union.ebg",
        "ebg 1\nparts = meshes(\"parts/cube-?.obj\", groups = false).translate((10, 0, 0))\nobject bvh_union(parts, "
        "sphere((0, 0, 0), 1))\n");

  const auto     unioned = Language::read<T>((folder / "union.ebg").string(), pool);
  const auto     box     = unioned.object().computeBoundingVolume();
  const Tape<T>  tape(pool, unioned.object());
  const Vec3T<T> moved(T(10.5), T(0.5), T(0.5));

  CHECK(unioned.index().getNumRegions() == 2U);
  CHECK(box.getHighCorner()[0] > T(10));
  CHECK(tape.signedDistance(moved) < T(0));
  CHECK(tape.signedDistance(Vec3T<T>::zeros()) < T(0));

  // Flattened from a file in another folder, the pattern still names the files.
  fs::create_directories(folder / "sub");
  write(folder / "sub" / "lists.ebg", "ebg 1\nparts = meshes(\"../parts/cube-*.obj\", groups = false)\n");
  write(folder / "flat.ebg", "ebg 1\ninclude(\"sub/lists.ebg\")\nobject bvh_union(parts)\n");

  const std::string flattened = Language::print(Language::read<T>((folder / "flat.ebg").string(), pool), true);

  CHECK_THAT(flattened, Catch::Matchers::ContainsSubstring("meshes(\"parts/cube-*.obj\""));

  // The errors: a pattern matching nothing, a wildcard in the folder, and a list where one shape goes.
  const auto firstError = [&](const std::string& a_text) {
    write(folder / "error.ebg", a_text);

    try {
      (void)Language::read<T>((folder / "error.ebg").string(), pool);
    } catch (const Language::Error& e) {
      return e.diagnostics().front().m_message;
    }

    return std::string("no error");
  };

  CHECK_THAT(firstError("ebg 1\nobject bvh_union(meshes(\"parts/none-*.obj\"))\n"),
             Catch::Matchers::ContainsSubstring("matches"));
  CHECK_THAT(firstError("ebg 1\nobject bvh_union(meshes(\"p*/cube-1.obj\"))\n"),
             Catch::Matchers::ContainsSubstring("only the file name"));
  CHECK_THAT(firstError("ebg 1\nobject meshes(\"parts/cube-*.obj\")\n"),
             Catch::Matchers::ContainsSubstring("not a list"));
  CHECK_THAT(
    firstError("ebg 1\nobject difference(box((0, 0, 0), (1, 1, 1)), sphere(meshes(\"parts/cube-*.obj\"), 1))\n"),
    Catch::Matchers::ContainsSubstring("a vector"));

  // A stale link the pattern names is: a part would be missing.
  if (!linked) {
    fs::create_symlink(folder / "gone.obj", folder / "parts" / "cube-9.obj");

    CHECK_THAT(firstError("ebg 1\nobject bvh_union(meshes(\"parts/cube-*.obj\"))\n"),
               Catch::Matchers::ContainsSubstring("cannot read"));
  }

  fs::remove_all(folder);
}

TEMPLATE_TEST_CASE("Language: a label statement labels a named shape wherever it is written",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  // Labeled before its definition, after it, and in a second statement; the shape used before the last.
  const auto model = Language::parse<T>(R"(ebg 1
air_box.label(xmin = "inlet")
air_box = box((-1, -1, -1), (1, 1, 1))
moved = air_box.translate((0, 0, 0))
air_box.label(xmax = "outlet", ymin = "far")
air_box.label("walls")
object moved
)",
                                        "test.ebg",
                                        pool);

  CHECK(model.shapes()[0].m_partLabels == std::vector<std::string>{"inlet", "outlet", "far", "", "", ""});

  const ExprIndex<T>& index = model.index();

  CHECK(index.getSurfaceLabelName(index.getPartSurfaceLabel(0, 0)) == "inlet");
  CHECK(index.getSurfaceLabelName(index.getPartSurfaceLabel(0, 1)) == "outlet");
  CHECK(index.getSurfaceLabelName(index.getSurfaceLabel(0)) == "walls");

  // It prints as written.
  CHECK_THAT(Language::print(model),
             Catch::Matchers::ContainsSubstring("\nair_box.label(xmax = \"outlet\", ymin = \"far\")\n"));

  // What it cannot label.
  const std::vector<std::pair<std::string, std::string>> errors{
    {"ebg 1\nb = box((0, 0, 0), (1, 1, 1)).label(xmin = \"a\")\nb.label(xmin = \"c\")\nobject b\n",
     "part 'xmin' is already labeled \"a\" at test.ebg:2"},
    {"ebg 1\nb = box((0, 0, 0), (1, 1, 1))\nb.label(\"a\")\nb.label(\"c\")\nobject b\n",
     "the shape is already labeled \"a\" at test.ebg:3"},
    {"ebg 1\nb = box((0, 0, 0), (1, 1, 1)).translate((1, 0, 0))\nb.label(xmin = \"a\")\nobject b\n",
     "'b' is not one shape made by a call, whose parts a label statement can name (it is a composition)"},
    {"ebg 1\nr = 1\nr.label(\"a\")\nobject sphere((0, 0, 0), r)\n", "(it is a number)"},
    {"ebg 1\nobject sphere((0, 0, 0), 1)\nball.label(\"a\")\n", "no value 'ball' to label"},
    {"ebg 1\nb = box((0, 0, 0), (1, 1, 1))\nb.translate((1, 0, 0))\nobject b\n",
     "a statement that starts with a name is 'name = value', or 'name.label(...)'"}};

  for (const auto& [text, message] : errors) {
    INFO(text);

    CHECK_THAT(firstError<T>(text).m_message, Catch::Matchers::ContainsSubstring(message));
  }
}

TEMPLATE_TEST_CASE("Language: completeness at a resolution warns of a subdomain in pieces and of enclosed cavities",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  // A hollow steel shell in a box of gas, its hollow a pocket of gas: the gas subdomain is in two components.
  const auto pocket = Language::parse<T>(R"(ebg 1
object overlay {
  region air    = box((-2, -2, -2), (2, 2, 2)) material gas
  region shell  = difference(sphere((0, 0, 0), 1), sphere((0, 0, 0), 0.5)) material steel
  region inside = sphere((0, 0, 0), 0.5) material gas
}
material gas { density = 1.2 }
material steel { density = 7850 }
domain flow {
  subdomain gas = air, inside
  group walls = remaining()
}
domain solid {
  subdomain steel = shell
  group walls = remaining()
}
)",
                                         "pocket.ebg",
                                         pool);

  const Tape<T> tape(pool, pocket.object());

  const Language::Completeness flow = Language::completeness(pocket, tape, "flow", T(0.05));

  CHECK(flow.m_complete);
  REQUIRE(flow.m_findings.size() == 1U);
  CHECK(flow.m_findings[0].m_severity == Language::Diagnostic::Severity::Warning);
  CHECK_THAT(flow.m_findings[0].m_message,
             Catch::Matchers::ContainsSubstring(
               "subdomain 'gas' of domain 'flow' is in 2 connected components at resolution 0.05: "));
  CHECK_THAT(flow.m_findings[0].m_message, Catch::Matchers::ContainsSubstring("on the object's outer boundary; ("));
  CHECK_THAT(flow.m_findings[0].m_message, Catch::Matchers::ContainsSubstring("(0, 0, 0), volume 0.5"));
  CHECK_THAT(flow.m_findings[0].m_message, Catch::Matchers::EndsWith("enclosed by 'shell'"));
  CHECK(flow.m_findings[0].m_span.m_line == 10U);

  // The shell alone is one component: nothing to warn of; without a resolution, nothing is searched.
  CHECK(Language::completeness(pocket, tape, "solid", T(0.05)).m_findings.empty());
  CHECK(Language::completeness(pocket, tape, "flow").m_findings.empty());

  // Without the pocket region, the hollow is a cavity of the outside, against the shell.
  const auto hollow = Language::parse<T>(R"(ebg 1
object overlay {
  region air   = difference(box((-2, -2, -2), (2, 2, 2)), sphere((0, 0, 0), 1)) material gas
  region shell = difference(sphere((0, 0, 0), 1), sphere((0, 0, 0), 0.5)) material steel
}
material gas { density = 1.2 }
material steel { density = 7850 }
domain solid {
  subdomain steel = shell
  group walls = remaining()
}
domain flow {
  subdomain gas = air
  group walls = remaining()
}
)",
                                         "hollow.ebg",
                                         pool);

  const Tape<T> hollowTape(pool, hollow.object());

  const Language::Completeness solid = Language::completeness(hollow, hollowTape, "solid", T(0.05));

  REQUIRE(solid.m_findings.size() == 1U);
  CHECK_THAT(solid.m_findings[0].m_message,
             Catch::Matchers::ContainsSubstring(
               "an enclosed cavity of the outside at resolution 0.05 touches domain 'solid': at ("));
  CHECK_THAT(solid.m_findings[0].m_message, Catch::Matchers::ContainsSubstring("enclosed by 'shell'"));

  // The gas does not touch the cavity.
  CHECK(Language::completeness(hollow, hollowTape, "flow", T(0.05)).m_findings.empty());

  // An unbounded object is not searched: a warning says so.
  const auto halfSpace = Language::parse<T>(R"(ebg 1
object overlay {
  region ground = plane((0, 0, 0), (0, 1, 0)) material soil
}
material soil { density = 1500 }
domain soil {
  subdomain soil = ground
  group surface = remaining()
}
)",
                                            "half.ebg",
                                            pool);

  const Tape<T> halfTape(pool, halfSpace.object());

  const Language::Completeness half = Language::completeness(halfSpace, halfTape, "soil", T(0.05));

  REQUIRE(half.m_findings.size() == 1U);
  CHECK_THAT(half.m_findings[0].m_message, Catch::Matchers::ContainsSubstring("not checked: the object is unbounded"));

  // An object longer than the search's grid at the resolution is not searched either.
  const Language::Completeness tiny = Language::completeness(pocket, tape, "flow", T(1e-6));

  REQUIRE(tiny.m_findings.size() == 1U);
  CHECK_THAT(tiny.m_findings[0].m_message, Catch::Matchers::ContainsSubstring("not checked: the object is more than"));

  // A search that would keep more cells than the cap is not finished: a warning, not an abort.
  const Language::Completeness capped = Language::completeness(pocket, tape, "flow", T(0.05), 10U);

  REQUIRE(capped.m_findings.size() == 1U);
  CHECK_THAT(
    capped.m_findings[0].m_message,
    Catch::Matchers::ContainsSubstring("not checked: the search at resolution 0.05 reached its cap of 10 cells"));
}

TEMPLATE_TEST_CASE(
  "Language: a domain is complete when every subdomain has properties and every bounding piece a group",
  "[Language]",
  EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string geometry = R"(ebg 1
object overlay {
  region air   = box((-2, -2, -2), (2, 2, 2)).label(xmin = "inlet") material air
  region solid = sphere((0, 0, 0), 1) material steel
}
material air { density = 1.2 }
)";

  // Complete: the fluid's boundary is the box (inlet, the rest of it) and the sphere.
  const auto complete = Language::parse<T>(geometry + R"(
domain cfd {
  subdomain fluid = air
  group inlet = label("inlet")
  group walls = interface(air, solid)
  group far = remaining()
}
)",
                                           "test.ebg",
                                           pool);

  const Tape<T> tape(pool, complete.object());

  const Language::Completeness yes = Language::completeness(complete, tape, "cfd");

  CHECK(yes.m_complete);
  CHECK(yes.m_findings.empty());

  // Incomplete: the box's other faces are in no group, and the solid's subdomain has no properties (steel is not
  // declared).
  const auto incomplete = Language::parse<T>(geometry + R"(
domain heat {
  subdomain fluid = air
  subdomain solid = solid
  group inlet = label("inlet")
}
)",
                                             "test.ebg",
                                             pool);

  const Tape<T> other(pool, incomplete.object());

  const Language::Completeness no = Language::completeness(incomplete, other, "heat");

  CHECK_FALSE(no.m_complete);

  bool properties = false;
  bool box        = false;

  for (const Language::Diagnostic& d : no.m_findings) {
    properties =
      properties || d.m_message.find("subdomain 'solid' of domain 'heat' has no properties") != std::string::npos;
    box = box || (d.m_message.find("the box at test.ebg:3 between 'air' and outside is partly in no surface group") !=
                    std::string::npos &&
                  d.m_severity == Language::Diagnostic::Severity::Error);
  }

  CHECK(properties);
  CHECK(box);

  // Steel was never declared: a warning, the model still reads.
  REQUIRE(incomplete.warnings().size() == 1U);
  CHECK_THAT(incomplete.warnings()[0].m_message,
             Catch::Matchers::ContainsSubstring("material 'steel' is not declared"));
}

TEMPLATE_TEST_CASE("Language: surfaces(name) selects every surface of a named shape wherever the object uses it",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  // Leaves: the plate 0 and the dome 1 (frame), then the bolts twice: 2 and 3, 4 and 5. A bolt is one shape used four
  // times; its value makes four nodes, the bolts' two.
  const std::string text = R"(ebg 1
bolt  = cylinder((0, 0, 0), (0, 0, 1), 0.1)
bolts = union(bolt.translate((1, 0, 0)), bolt.translate((2, 0, 0)))
frame = union(box((-3, -1, -1), (3, 1, 0)).label("plate"), sphere((0, 0, 2), 0.5))
spare = sphere((9, 9, 9), 1)
object overlay {
  region steel = union(frame, bolts, bolts.translate((0, 2, 0))) material steel
}
domain mech {
  group fixed  = surfaces(frame)
  group loaded = surfaces(bolts, between = (steel, outside))
  group heads  = surfaces(bolt)
  group none   = surfaces(spare)
}
)";

  const auto model = Language::parse<T>(text, "test.ebg", pool);

  const DomainSetup& setup = model.domain("mech").setup();

  REQUIRE(setup.getNumSelectors() == 7U);
  CHECK(sameSelector(setup.getSelector(0), SurfaceSelector::surfaces(0, 2)));

  for (uint32_t i = 0; i < 2U; i++) {
    SurfaceSelector loaded = SurfaceSelector::surfaces(2U + 2U * i, 2);

    loaded.m_regionA = 1;
    loaded.m_regionB = 0;

    CHECK(sameSelector(setup.getSelector(1U + i), loaded));
  }

  for (uint32_t i = 0; i < 4U; i++) {
    CHECK(sameSelector(setup.getSelector(3U + i), SurfaceSelector::surface(2U + i)));
    CHECK(setup.getSurfaceGroupOfSelector(3U + i) == 2U);
  }

  // A value the object does not use selects nothing, with a warning.
  const auto unused = std::find_if(model.warnings().begin(), model.warnings().end(), [](const Language::Diagnostic& d) {
    return d.m_message.find("'spare' is not used in the object") != std::string::npos;
  });

  CHECK(unused != model.warnings().end());

  // The values making each node of the object, where their calls are, and how many places use them.
  const ExprIndex<T>& index = model.index();

  for (uint32_t n = 0; n < index.getNumNodes(); n++) {
    const auto&               node = index.getNode(n);
    const Language::NodeSite* site = model.siteOfNode(n);

    CAPTURE(n, node.m_firstLeaf, node.m_numLeaves);

    if (node.m_numLeaves == 2U && node.m_firstLeaf == 0U) {
      REQUIRE(site != nullptr);
      CHECK(site->m_names == std::vector<std::string>{"frame"});
      CHECK(site->m_span.m_line == 4U);
      CHECK(site->m_uses == 1U);
    }
    else if (node.m_numLeaves == 2U) {
      REQUIRE(site != nullptr);
      CHECK(site->m_names == std::vector<std::string>{"bolts"});
      CHECK(site->m_uses == 2U);
    }
    else if (node.m_numLeaves == 1U && node.m_firstLeaf >= 2U) {
      REQUIRE(site != nullptr);
      CHECK(site->m_names == std::vector<std::string>{"bolt"});
      CHECK(site->m_uses == 4U);
    }
    else if (node.m_numLeaves == 1U && node.m_firstLeaf == 0U) {
      // A labeled box written inside the frame's call: no name, its call where it is written.
      REQUIRE(site != nullptr);
      CHECK(site->m_names.empty());
      CHECK(site->m_span.m_line == 4U);
      CHECK(site->m_span.m_column == 15U);
      CHECK(site->m_uses == 1U);
    }
  }

  CHECK(model.siteOfNode(index.getNumNodes()) == nullptr);

  // What is not a shape value of the text.
  const auto group = [](const std::string& a_selector) {
    return "ebg 1\nball = sphere((0, 0, 0), 1)\nn = 3\nobject overlay {\n  region solid = ball\n}\ndomain d {\n  "
           "group g = " +
           a_selector + "\n}\n";
  };

  CHECK_THAT(firstError<T>(group("surfaces(bal)")).m_message,
             Catch::Matchers::ContainsSubstring("no shape value 'bal'") && Catch::Matchers::ContainsSubstring("ball"));
  CHECK_THAT(firstError<T>(group("surfaces(solid)")).m_message,
             Catch::Matchers::ContainsSubstring("region(solid) selects a region's surfaces"));
  CHECK_THAT(firstError<T>(group("surfaces(n)")).m_message, Catch::Matchers::ContainsSubstring("not a shape"));
  CHECK_THAT(firstError<T>(group("surfaces(\"ball\")")).m_message,
             Catch::Matchers::ContainsSubstring("expected a shape value by name"));
  CHECK_THAT(firstError<T>(group("surfaces(ball, solid)")).m_message,
             Catch::Matchers::ContainsSubstring("surfaces(name) or surfaces(name, between"));
  CHECK_THAT(firstError<T>(group("surfaces(ball, between = solid)")).m_message,
             Catch::Matchers::ContainsSubstring("between is a pair of regions"));
  CHECK_THAT(firstError<T>(group("surfaz(ball)")).m_message, Catch::Matchers::ContainsSubstring("surfaces(name)"));
}

TEMPLATE_TEST_CASE("Language: a domain and a coupling judge a shape by the parts of it between the regions",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  // A shape whose parts lie between different regions: a channel bored through a block, flush with its ends, its
  // side against the block and its caps (the inlet and the outlet) against the outside. Each domain covers what the
  // channel touches, and the two agree on its wall: complete, and the coupling holds, though a cap labeled "inlet"
  // could lie against the block and the side against the outside.
  const auto channel = Language::parse<T>(R"(ebg 1
block = box((0, 0, 0), (4, 1, 2))
channel = cylinder((0, 0.5, 1), (4, 0.5, 1), 0.25).label(cap1 = "inlet", cap2 = "outlet", side = "bore")
object overlay {
  region solid = block material steel
  region water = channel material water
}
material steel { conductivity = 45 }
material water { viscosity = 1e-3 }
domain flow {
  subdomain fluid = water
  group inlet = label("inlet")
  group outlet = label("outlet")
  group wall = interface(water, solid)
}
domain heat {
  subdomain metal = solid
  group cooled = interface(solid, water)
  group insulated = remaining()
}
couple wall_heat = surface(heat.cooled, flow.wall)
)",
                                          "test.ebg",
                                          pool);

  const Tape<T> bored(pool, channel.object());

  for (const char* domain : {"flow", "heat"}) {
    const Language::Completeness result = Language::completeness(channel, bored, domain);

    CAPTURE(domain);
    CHECK(result.m_complete);

    for (const Language::Diagnostic& d : result.m_findings) {
      CAPTURE(d.m_message);
      CHECK(false);
    }
  }
}

TEST_CASE("Language: every built-in shape and operation is used in the gallery model and has its line in the docs",
          "[Language]")
{
  namespace fs = std::filesystem;

  // The repository, from the test data in it.
  const fs::path repository = fs::path(EBGEOMETRY_TEST_DATA_DIR) / ".." / "..";

  const auto text = [](const fs::path& a_file) {
    std::ifstream     in(a_file);
    std::stringstream all;

    all << in.rdbuf();

    return all.str();
  };

  const std::string gallery    = text(repository / "Studio" / "Models" / "gallery" / "model.ebg");
  const std::string shapes     = text(repository / "Docs" / "Sphinx" / "source" / "LanguageShapes.rst");
  const std::string operations = text(repository / "Docs" / "Sphinx" / "source" / "LanguageOperations.rst");

  REQUIRE_FALSE(gallery.empty());
  REQUIRE_FALSE(shapes.empty());
  REQUIRE_FALSE(operations.empty());

  for (const std::string& name : Language::LanguageDetail::builtinNames()) {
    CAPTURE(name);

    // Called in the gallery (as name(...), or a.name(...) for a method), and named in a table of the docs.
    const std::regex called("(^|[^A-Za-z0-9_])" + name + "\\(");

    // Except spheres: its cloud is a user primitive of the tape, and the gallery is checked by ebgstudio, whose tape
    // does not list it.
    if (name != "spheres") {
      CHECK(std::regex_search(gallery, called));
    }

    CHECK((shapes.find("``" + name + "``") != std::string::npos ||
           operations.find("``" + name + "``") != std::string::npos));
  }
}

TEMPLATE_TEST_CASE("Language: a setup file including its model and more; a mesh and its face groups",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const auto model = Language::read<T>(dataPath("language/cubes/setup.ebg"), pool, {{"shift", "(0, 4, 0)"}});

  // setup.ebg, the model it includes and the file that includes (every file is read before any is evaluated), and the
  // mesh, once however often it is used.
  REQUIRE(model.files().size() == 4U);
  CHECK_THAT(model.files()[0], Catch::Matchers::EndsWith("setup.ebg"));
  CHECK_THAT(model.files()[1], Catch::Matchers::EndsWith("model.ebg"));
  CHECK_THAT(model.files()[2], Catch::Matchers::EndsWith("shapes.ebg"));
  CHECK_THAT(model.files()[3], Catch::Matchers::EndsWith("cube_groups.obj"));

  // A folder is no model: the file is named.
  try {
    (void)Language::read<T>(dataPath("language/cubes"), pool);

    FAIL("a folder reads");
  } catch (const Language::Error& e) {
    CHECK_THAT(e.diagnostics().front().m_message, Catch::Matchers::ContainsSubstring("is a folder"));
  }

  // The mesh's face groups are labels, one renamed; the second copy is unlabeled.
  const ExprIndex<T>& index = model.index();

  CHECK_FALSE(index.findSurfaceLabel("bottom").isNone());
  CHECK_FALSE(index.findSurfaceLabel("side").isNone());
  CHECK(index.findSurfaceLabel("walls").isNone());

  const Tape<T> tape(pool, model.object());

  // The second cube moved by the override.
  CHECK(tape.region(Vec3T<T>(T(0.5), T(4.5), T(0.5))) == 2U);
  CHECK(tape.region(Vec3T<T>(T(3.5), T(0.5), T(0.5))) == 0U);

  // The view block is the viewer's: colors by name.
  CHECK(model.view().template vector<double>("color.steel") == Vec3T<double>(0.6, 0.6, 0.7));
}

TEMPLATE_TEST_CASE("Language: a mesh's parts picked by face are read from its parts file, on top of its groups",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;
  using V = Vec3T<T>;

  namespace fs = std::filesystem;

  Pool pool(hostMemoryResource());

  const fs::path folder = fs::temp_directory_path() / ("ebgeometry-language-face-parts-" + std::to_string(sizeof(T)));

  fs::remove_all(folder);
  fs::create_directories(folder / "meshes");
  fs::copy_file(dataPath("cube_groups.obj"), folder / "meshes" / "cube.obj");

  const auto write = [&](const fs::path& a_file, const std::string& a_text) {
    std::ofstream(a_file, std::ios::binary) << a_text;
  };

  // cube_groups.obj: face 0 bottom, 1 top, 2-4 walls (y = 0, x = 1, y = 1), 5 (x = 0) in no group. The wall at y = 0
  // and the ungrouped face are picked as "inlet", in a parts file next to the mesh.
  const auto         soup = Parser::readIntoPolygonSoup<T>((folder / "meshes" / "cube.obj").string());
  std::ostringstream fingerprint;

  fingerprint << std::hex << Parser::meshFingerprint(soup);

  write(folder / "meshes" / "cube.parts",
        "ebg-parts 1\nmesh \"cube.obj\" fingerprint " + fingerprint.str() + "\ninlet 2 5\n");

  const std::vector<std::pair<V, std::string>> probes{{V(0.5, 0.5, -0.2), "bottom"},
                                                      {V(0.5, -0.2, 0.5), "inlet"},
                                                      {V(-0.2, 0.5, 0.5), "inlet"},
                                                      {V(1.2, 0.5, 0.5), "walls"}};

  // The parts path is relative to the file the call is in; the parts file is among the model's files.
  write(folder / "model.ebg", "ebg 1\nobject mesh(\"meshes/cube.obj\", parts = \"meshes/cube.parts\")\n");

  {
    const auto model = Language::read<T>((folder / "model.ebg").string(), pool);

    REQUIRE(model.files().size() == 3U);
    CHECK_THAT(model.files()[2], Catch::Matchers::EndsWith("cube.parts"));

    const ExprIndex<T>& index = model.index();
    const Tape<T>       tape(pool, model.object());

    for (const auto& [point, label] : probes) {
      INFO("point " << point);

      CHECK(tape.closestSurface(point).m_surfaceLabel == index.findSurfaceLabel(label));
    }
  }

  // Without the file's groups, the picked part is still labeled by its name; the others are not.
  write(folder / "model.ebg",
        "ebg 1\nobject mesh(\"meshes/cube.obj\", groups = false, parts = \"meshes/cube.parts\").label(\"cube\")\n");

  {
    const auto          model = Language::read<T>((folder / "model.ebg").string(), pool);
    const ExprIndex<T>& index = model.index();
    const Tape<T>       tape(pool, model.object());

    CHECK(index.findSurfaceLabel("walls").isNone());
    CHECK(tape.closestSurface(V(0.5, -0.2, 0.5)).m_surfaceLabel == index.findSurfaceLabel("inlet"));
    CHECK(tape.closestSurface(V(1.2, 0.5, 0.5)).m_surfaceLabel == index.findSurfaceLabel("cube"));
  }

  // A picked part is a part like a group: .label(part = ...) relabels it.
  write(folder / "model.ebg",
        "ebg 1\nobject mesh(\"meshes/cube.obj\", parts = \"meshes/cube.parts\").label(inlet = \"pipe_in\")\n");

  {
    const auto          model = Language::read<T>((folder / "model.ebg").string(), pool);
    const ExprIndex<T>& index = model.index();
    const Tape<T>       tape(pool, model.object());

    CHECK(index.findSurfaceLabel("inlet").isNone());
    CHECK(tape.closestSurface(V(0.5, -0.2, 0.5)).m_surfaceLabel == index.findSurfaceLabel("pipe_in"));
  }

  // The mesh changed since the parts were picked: an error at the call, naming the parts file.
  std::string changed;
  {
    std::ifstream in(folder / "meshes" / "cube.obj");
    std::string   line;

    while (std::getline(in, line)) {
      changed += (line == "f 4 1 5 8" ? std::string("f 4 1 5\nf 4 5 8") : line) + "\n";
    }
  }

  write(folder / "meshes" / "cube.obj", changed);
  write(folder / "model.ebg", "ebg 1\nobject mesh(\"meshes/cube.obj\", parts = \"meshes/cube.parts\")\n");

  try {
    (void)Language::read<T>((folder / "model.ebg").string(), pool);

    FAIL("parts picked on another mesh read");
  } catch (const Language::Error& e) {
    CHECK_THAT(e.diagnostics().front().m_message, Catch::Matchers::ContainsSubstring("cube.parts:2"));
    CHECK_THAT(e.diagnostics().front().m_message, Catch::Matchers::ContainsSubstring("pick them again"));
  }

  // meshes() takes no parts file: one file of picked faces cannot serve every mesh a pattern matches.
  write(folder / "model.ebg", "ebg 1\nobject union(meshes(\"meshes/*.obj\", parts = \"meshes/cube.parts\"))\n");

  CHECK_THROWS_AS(Language::read<T>((folder / "model.ebg").string(), pool), Language::Error);
}

TEMPLATE_TEST_CASE("Language: errors are reported at their line and column, all of them, and none aborts",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  struct Case
  {
    const char* m_text;
    uint32_t    m_line;
    uint32_t    m_column;
    const char* m_message;
  };

  const std::vector<Case> cases{
    {"object sphere((0, 0, 0), 1)\n", 1, 1, "a file starts with its version line"},
    {"ebg 2\n", 1, 5, "version 2 is unknown; this reader knows version 1"},
    {"ebg 1\nx = (1, 2\nobject x\n", 3, 1, "expected ',' between a vector's components"},
    {"ebg 1\nobject sphere((0, 0, 0), 1) $\n", 2, 29, "unexpected character '$'"},
    {"ebg 1\nobject sphre((0, 0, 0), 1)\n", 2, 8, "no shape or operation 'sphre' (did you mean 'sphere'?)"},
    {"ebg 1\nobject sphere((0, 0, 0))\n", 2, 8, "sphere needs 'radius'"},
    {"ebg 1\nobject sphere((0, 0, 0), 1, 2)\n", 2, 29, "too many arguments"},
    {"ebg 1\nobject sphere((0, 0, 0), radius = 1, radius = 2)\n", 2, 47, "'radius' is given twice"},
    {"ebg 1\nobject sphere((0, 0, 0), size = 1)\n", 2, 33, "sphere has no argument 'size'"},
    {"ebg 1\nobject sphere(1, 1)\n", 2, 15, "'center' is a vector"},
    {"ebg 1\nobject sphere((0, 0, 0), 1 / 0)\n", 2, 30, "division by zero"},
    // The library's own checks of a value: an error at the call, not an abort.
    {"ebg 1\nobject sphere((0, 0, 0), -1)\n", 2, 8, "sphere: SphereSDF: the radius must be finite and positive (-1)"},
    {"ebg 1\nobject sphere((0, 0, 0), 1).repeat((1, 1, 1), (-1, 0, 0), (1, 1, 1))\n",
     2,
     8,
     "repeat: FiniteRepetition: the low repetition counts must be finite and not negative"},
    {"ebg 1\nobject sphere((0, 0, 0), \"a\" + 1)\n", 2, 26, "cannot compute a string + a number"},
    {"ebg 1\nobject sphere((0, 0, 0), r)\n", 2, 26, "no value 'r' defined before this line"},
    {"ebg 1\nr = 1\nr = 2\nobject sphere((0, 0, 0), r)\n", 3, 1, "'r' is already defined at test.ebg:2"},
    {"ebg 1\nobject box((0, 0, 0), (1, 1, 1)).label(xmn = \"a\")\n",
     2,
     46,
     "box has no part 'xmn' (did you mean 'xmin'?)"},
    {"ebg 1\nobject translate(box((0, 0, 0), (1, 1, 1)), (1, 0, 0)).label(xmin = \"a\")\n",
     2,
     69,
     "only one shape's own parts can be named"},
    {"ebg 1\no = overlay {\n  region a = sphere((0, 0, 0), 1)\n}\nobject union(o, sphere((3, 0, 0), 1))\n",
     5,
     14,
     "an overlay (regions) cannot be an operand of union"},
    {"ebg 1\nobject overlay {\n  region a = sphere((0, 0, 0), 1)\n  region a = sphere((3, 0, 0), 1)\n}\n",
     4,
     10,
     "region 'a' is already named at test.ebg:3"},
    {"ebg 1\no = overlay {\n  region a = sphere((0, 0, 0), 1)\n}\nobject overlay {\n  region b = o\n  region c = "
     "translate(o, (3, 0, 0))\n}\n",
     7,
     14,
     "region 'a' (named at test.ebg:3) would be in the object twice"},
    {"ebg 1\nx = 1\ndomain d {\n  subdomain s = a\n}\n", 3, 8, "domain 'd': the model has no object"},
    {"ebg 1\nobject sphere((0, 0, 0), 1)\nobject sphere((3, 0, 0), 1)\n", 3, 1, "a model has one object"},
    {"ebg 1\nobject sphere((0, 0, 0), 1)\ninclude(\"missing.ebg\")\n", 3, 9, "cannot open"},
    {"ebg 1\nobject overlay {\n  region a = sphere((0, 0, 0), 1)\n}\ndomain d {\n  subdomain s = b\n}\n",
     6,
     17,
     "no region 'b'"},
    {"ebg 1\nobject overlay {\n  region a = sphere((0, 0, 0), 1)\n}\ndomain d {\n  group g = label(\"x\")\n}\n",
     6,
     19,
     "no surface label \"x\""},
    {"ebg 1\nobject overlay {\n  region a = sphere((0, 0, 0), 1)\n}\ndomain d {\n  subdomain s = a\n  "
     "subdomain t = a\n}\n",
     7,
     17,
     "region 'a' is already in subdomain 's' of domain 'd'"},
    {"ebg 1\nobject overlay {\n  region a = sphere((0, 0, 0), 1)\n}\ndomain d {\n  subdomain s = a\n  group s = "
     "remaining()\n}\n",
     7,
     9,
     "'s' is already a subdomain or group of domain 'd'"},
    {"ebg 1\nobject overlay {\n  region a = sphere((0, 0, 0), 1)\n}\ndomain d {\n  subdomain s = a\n}\ncouple c = "
     "volume(d.s, e.s)\n",
     8,
     24,
     "no domain 'e'"},
    {"ebg 1\nobject sphere((0, 0, 0), 1)\nmaterial m { a = 1, a = 2 }\n", 3, 21, "'a' is given twice"},
    {"ebg 1\nobject sphere((0, 0, 0), (1, 2))\n",
     2,
     26,
     "a pair (a, b) is a point of a profile(...), or a selector's regions"},
    {"ebg 1\nobject revolve(profile((0, 0), (1, 0), (0, 1), (-1, 0.5)))\n",
     2,
     8,
     "revolve: ProfileSDF::revolve: every point of a turned profile must have r >= 0, but it reaches r = -1"},
    {"ebg 1\nobject union(arc((1, 0), 2), sphere((0, 0, 0), 1))\n",
     2,
     14,
     "arc(...) is an edge of a profile, written inside profile(...)"},
    {"ebg 1\nobject revolve(profile((0, 0)))\n", 2, 16, "profile: a start point (r, y) and at least one edge"},
    {"ebg 1\nobject revolve(profile(1, (1, 0), (0, 1)))\n", 2, 24, "profile: the start is a point (r, y)"},
    {"ebg 1\nobject revolve(profile((0, 0), (1, 0), arc((1, 3), 0.5)))\n",
     2,
     16,
     "profile: Profile::arcTo: the radius (0.5) must be finite, and at least half the distance between the ends (1.5)"},
    {"ebg 1\nobject revolve(sphere((0, 0, 0), 1))\n",
     2,
     16,
     "revolve: 'profile' is a profile, profile((r, y), ...), not a shape"},
    {"ebg 1\nobject overlay {\n  region a = sphere((0, 0, 0), 1).label(\"s\")\n}\ndomain d {\n  group g = label(\"s\", "
     "near = (a, outside))\n}\n",
     6,
     31,
     "a selector: label(\"name\") or label(\"name\", between = (region, region))"},
  };

  for (const Case& c : cases) {
    INFO(c.m_text);

    const Language::Diagnostic d = firstError<T>(c.m_text);

    CHECK(d.m_severity == Language::Diagnostic::Severity::Error);
    CHECK_THAT(d.m_message, Catch::Matchers::ContainsSubstring(c.m_message));
    CHECK(d.m_span.m_line == c.m_line);
    CHECK(d.m_span.m_column == c.m_column);
  }

  // A named object is also a value: labeled on a line of its own, used by later lines.
  {
    Pool pool(hostMemoryResource());

    const auto model = Language::parse<T>(
      "ebg 1\nobject ball = sphere((0, 0, 0), 1)\nball.label(\"skin\")\ncopy = ball.translate((3, 0, 0))\n",
      "test.ebg",
      pool);

    CHECK(model.index().getSurfaceLabelName(model.index().getSurfaceLabel(0)) == "skin");
    CHECK_THAT(Language::print(model), Catch::Matchers::ContainsSubstring("object ball = sphere((0, 0, 0), 1)\n"));
    CHECK_THAT(firstError<T>("ebg 1\nball = 1\nobject ball = sphere((0, 0, 0), 1)\n").m_message,
               Catch::Matchers::ContainsSubstring("'ball' is already defined at test.ebg:2"));
  }

  // A shape defined and not used is kept out of the object, not an error.
  {
    Pool pool(hostMemoryResource());

    const auto model =
      Language::parse<T>("ebg 1\ns = sphere((0, 0, 0), 1)\nobject sphere((3, 0, 0), 1)\n", "test.ebg", pool);

    CHECK(model.warnings().empty());
    CHECK(model.index().getNumLeaves() == 1U);
  }

  // Every error is reported, not only the first.
  Pool pool(hostMemoryResource());

  try {
    (void)Language::parse<T>(
      "ebg 1\na = sphre((0, 0, 0), 1)\nb = box((0, 0, 0))\nobject sphere((0, 0, 0), c)\n", "test.ebg", pool);

    FAIL("the model has errors");
  } catch (const Language::Error& e) {
    REQUIRE(e.diagnostics().size() == 3U);
    CHECK(e.diagnostics()[0].m_span.m_line == 2U);
    CHECK(e.diagnostics()[1].m_span.m_line == 3U);
    CHECK(e.diagnostics()[2].m_span.m_line == 4U);
    CHECK_THAT(std::string(e.what()),
               Catch::Matchers::StartsWith("test.ebg:2:5: error: no shape or operation 'sphre'"));
  }
}

TEMPLATE_TEST_CASE("Language: the printer writes the canonical form, which reads as the same model",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text = R"(ebg 1

# A comment of its own.
param   r=0.5      # after code
v = ( 1,2 ,3 )*-(r+1)/2
s = sphere(center=(0,0,0),radius=r).translate(v)
  .label("ball")


b = box((-1, -1, -1), (1, 1, 1)).label(xmin = "a", xmax = "b", ymin = "c", ymax = "d", zmin = "e", zmax = "f")
object overlay {
  # the regions
  region outer = b material air
  region inner = s material "x" + "y"
}
)";

  // The material's name must be a name: the last line is an error; fix it and print.
  const std::string fixed = text.substr(0, text.find("material \"x\"")) + "material steel\n}\n";

  const auto model = Language::parse<T>(fixed, "test.ebg", pool);

  const std::string printed = Language::print(model);

  const std::string expected = R"(ebg 1

# A comment of its own.
param r = 0.5  # after code
v = (1, 2, 3) * -(r + 1) / 2
s = sphere(center = (0, 0, 0), radius = r).translate(v).label("ball")

b = box((-1, -1, -1), (1, 1, 1))
  .label(xmin = "a", xmax = "b", ymin = "c", ymax = "d", zmin = "e", zmax = "f")
object overlay {
  # the regions
  region outer = b material air
  region inner = s material steel
}
)";

  CHECK(printed == expected);

  // Printing is idempotent, and the printed model is the same model.
  const auto again = Language::parse<T>(printed, "test.ebg", pool);

  CHECK(Language::print(again) == printed);

  const Tape<T> a(pool, model.object());
  const Tape<T> b(pool, again.object());

  for (const auto& p : gridPoints<T>(T(1.5), 5)) {
    CHECK(a.signedDistance(p) == b.signedDistance(p));
  }

  // A setup and the model it includes flatten into one text.
  const auto setup     = Language::read<T>(dataPath("language/cubes/setup.ebg"), pool);
  const auto flattened = Language::print(setup, true);

  CHECK_THAT(flattened, Catch::Matchers::ContainsSubstring("cube = mesh("));
  CHECK_THAT(flattened, Catch::Matchers::ContainsSubstring("material steel"));
  CHECK_THAT(flattened, !Catch::Matchers::ContainsSubstring("include("));
  CHECK_THAT(Language::print(setup), Catch::Matchers::ContainsSubstring("include(\"model.ebg\")"));
}

TEMPLATE_TEST_CASE("Language: every model in the repository reads, and its canonical form is itself once printed",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  // The models the tests, the examples and the docs rely on: a change to the language that breaks one shows here.
  const std::string root = std::string(EBGEOMETRY_TEST_DATA_DIR) + "/../..";

  for (const std::string file : {"Tests/data/language/cubes/setup.ebg",
                                 "Tests/data/language/wire/setup.ebg",
                                 "Examples/LanguageDomains/cable/setup.ebg"}) {
    INFO(file);

    Pool pool(hostMemoryResource());

    const auto model = Language::read<T>(root + "/" + file, pool);

    // Printed whole, read again: the same object, and printing it again changes nothing.
    const std::string printed = Language::print(model, true);
    const auto        again   = Language::parse<T>(printed, root + "/" + file, pool);

    CHECK(Language::print(again) == printed);
    CHECK(again.getNumDomains() == model.getNumDomains());
    CHECK(again.index().getNumRegions() == model.index().getNumRegions());

    const Tape<T> a(pool, model.object());
    const Tape<T> b(pool, again.object());

    for (const auto& p : gridPoints<T>(T(3), 6)) {
      CHECK(a.signedDistance(p) == b.signedDistance(p));
    }
  }
}

TEST_CASE("Language: mangled models read or report errors, never crash or abort", "[Language]")
{
  using T = double;

  // The repository's models, mangled at random (a fixed seed): characters deleted, inserted, duplicated and swapped,
  // lines dropped, text cut short. Each must read or throw Language::Error; anything else (another exception, a crash,
  // an abort) fails.
  const std::string root = std::string(EBGEOMETRY_TEST_DATA_DIR) + "/../..";

  std::vector<std::string> texts;

  for (const char* file : {"Tests/data/language/wire/model.ebg",
                           "Tests/data/language/wire/setup.ebg",
                           "Examples/LanguageDomains/cable/model.ebg",
                           "Examples/LanguageDomains/cable/setup.ebg"}) {
    std::ifstream     in(root + "/" + file);
    std::stringstream text;

    text << in.rdbuf();

    texts.push_back(text.str());
  }

  // The whole cable in one file, so that mangling reaches the domains too.
  std::string setup = texts[3].substr(texts[3].find('\n'));

  setup.erase(setup.find("include(\"model.ebg\")"), std::string("include(\"model.ebg\")").size());

  texts.push_back(texts[2] + setup);

  const std::string alphabet = "(){}[],.=+-*/\"#\\\n abcxyz019_eE";

  std::mt19937 random(20261112U);

  const auto pick = [&random](const size_t a_n) { return a_n == 0 ? size_t(0) : size_t(random() % a_n); };

  size_t errors = 0;
  size_t read   = 0;

  for (int round = 0; round < 3000; round++) {
    std::string text = texts[pick(texts.size())];

    const int edits = 1 + int(pick(4));

    for (int e = 0; e < edits && !text.empty(); e++) {
      const size_t at = pick(text.size());

      switch (pick(6)) {
      case 0: {
        text.erase(at, 1 + pick(8));

        break;
      }
      case 1: {
        text.insert(at, 1, alphabet[pick(alphabet.size())]);

        break;
      }
      case 2: {
        text.insert(at, text.substr(at, 1 + pick(12)));

        break;
      }
      case 3: {
        std::swap(text[at], text[pick(text.size())]);

        break;
      }
      case 4: {
        const size_t line = text.find('\n', at);

        text.erase(at, line == std::string::npos ? std::string::npos : line - at);

        break;
      }
      default: {
        text.resize(at);

        break;
      }
      }
    }

    Pool pool(hostMemoryResource());

    try {
      (void)Language::parse<T>(text, root + "/Examples/LanguageDomains/cable/fuzz.ebg", pool);

      read++;
    } catch (const Language::Error& e) {
      errors++;

      // Every diagnostic points into the text (or at no line, for the whole model).
      for (const Language::Diagnostic& d : e.diagnostics()) {
        if (d.m_span.m_file == root + "/Examples/LanguageDomains/cable/fuzz.ebg") {
          CHECK(d.m_span.m_end <= text.size());
          CHECK(d.m_span.m_begin <= d.m_span.m_end);
        }
      }
    } catch (const std::exception& e) {
      INFO(text);
      FAIL("an exception that is not Language::Error: " << e.what());
    }
  }

  CHECK(read + errors == 3000U);
  CHECK(errors > 0U);

  // Deep nesting, long lines, and texts that are almost nothing.
  for (const std::string& text :
       {std::string("ebg 1\nx = ") + std::string(100000, '(') + "1",
        std::string("ebg 1\nx = ") + std::string(100000, '-') + "1\nobject sphere((0, 0, 0), x)\n",
        std::string("ebg 1\nobject ") + std::string(20000, 'a'),
        std::string("ebg"),
        std::string(""),
        std::string("\n\n\n"),
        std::string("ebg 1\n\""),
        std::string("ebg 1\nobject overlay {"),
        std::string("ebg 1\ndomain d {\n  group g = label(\"x\"")}) {
    Pool pool(hostMemoryResource());

    CHECK_THROWS_AS(Language::parse<T>(text, "deep.ebg", pool), Language::Error);
  }
}

TEMPLATE_TEST_CASE("Language: a domain's own object keeps its regions and their neighbors, with its setup and names",
                   "[Language][RegionNeighborhood]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  const std::string root = std::string(EBGEOMETRY_TEST_DATA_DIR) + "/../..";

  Pool pool(hostMemoryResource());

  // The cable: air (1), jacket (2), core (3) and a sensor (4) in the flow, apart from the cable.
  const auto model = Language::read<T>(root + "/Examples/LanguageDomains/cable/setup.ebg", pool);

  const ExprIndex<T>& index = model.index();

  REQUIRE(index.getNumRegions() == 5U);

  // Conduction, in the core and the jacket: the air around them is kept, the sensor dropped.
  const auto conduction = model.domainObject("conduction");

  const RegionNeighborhood<T>& kept = conduction.neighborhood();

  CHECK(kept.getNumRegions() == 4U);
  CHECK(kept.region(index.findRegion("sensor")) == RegionNeighborhood<T>::None);
  CHECK(kept.wholeRegion(kept.region(index.findRegion("air"))) == index.findRegion("air"));

  // The names: the domain alone, its subdomains and groups as the model names them, the surfaces by their shape calls.
  const RegionNames& names = conduction.names();

  CHECK(names.getNumDomains() == 1U);
  CHECK(names.domainName(0) == "conduction");

  const RegionNames whole = model.names();

  for (uint32_t s = 0; s < ExprIndex<T>(conduction.object()).getNumSurfaces(); s++) {
    CHECK(names.surface(s, false) == whole.surface(kept.wholeSurface(s), false));
  }

  // Built for the two tapes, the domains agree on the subdomain at every point and the group of every surface.
  const Tape<T> wholeTape(pool, model.object());
  const Tape<T> ownTape(pool, conduction.object());

  const Domain a(pool, wholeTape, model.domain("conduction").setup());
  const Domain b(pool, ownTape, conduction.setup());

  uint32_t grouped = 0;

  for (const Vec3& p : gridPoints<T>(T(1.2), 9)) {
    const Vec3 q(p[0], p[1], T(2.5) * p[2]);

    CHECK(a.subdomainAt(q) == b.subdomainAt(q));

    const SurfaceRef<T> s = a.closestSurface(q, 0U);
    const SurfaceRef<T> t = b.closestSurface(q, 0U);

    CHECK(kept.wholeSurface(t.m_surface) == s.m_surface);
    CHECK(a.surfaceGroupOf(s) == b.surfaceGroupOf(t));

    grouped += (a.surfaceGroupOf(s) != SurfaceGroups::None) ? 1U : 0U;
  }

  CHECK(grouped > 100U);

  // The flow, in the air, keeps every region: the air's box holds them all.
  CHECK(model.domainObject("cfd").neighborhood().getNumRegions() == 5U);

  CHECK_THROWS_AS(model.domainObject("heat"), Language::Error);
}

TEMPLATE_TEST_CASE("Language: numbers are read with a decimal point under a decimal-comma locale",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const EBGeometryTestLocale::DecimalComma comma;

  if (!comma.active()) {
    SKIP("no decimal-comma locale is installed");
  }

  Pool pool(hostMemoryResource());

  const auto    model = Language::parse<T>("ebg 1\nobject sphere((0, 0, 0), 0.5)\n", "test.ebg", pool);
  const Tape<T> tape(pool, model.object());

  // The sphere has radius 0.5, not 0 as the number would read in the program's locale.
  CHECK_THAT(tape.signedDistance(Vec3T<T>(T(0), T(0), T(0))), withinAbsT<T>(-0.5, tightMargin<T>()));
}

TEMPLATE_TEST_CASE("Language: overlay(weld = ...) sets the interface tolerance, which a domain's own object keeps",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  Pool pool(hostMemoryResource());

  // Two blocks a gap of 1e-4 apart (welded at 1e-3) and a third far away, in a domain of the first only.
  const std::string text = R"(ebg 1
param gap = 1e-4
object overlay(weld = 10 * gap) {
  region left  = box((0, 0, 0), (1, 1, 1)) material steel
  region right = box((1 + gap, 0, 0), (2, 1, 1)) material copper
  region far   = box((8, 0, 0), (9, 1, 1)) material copper
}
material steel { conductivity = 45 }
material copper { conductivity = 5.8e7 }
domain heat {
  subdomain metal = left
  group all = remaining()
}
)";

  const auto model = Language::parse<T>(text, "test.ebg", pool);

  REQUIRE(model.tapeOptions().m_interfaceLength.has_value());
  CHECK_THAT(*model.tapeOptions().m_interfaceLength, Catch::Matchers::WithinAbs(1e-3, 1e-12));

  const Tape<T, TapeFeature::Weld> tape(pool, model.object(), model.tapeOptions());

  CHECK_THAT(tape.getInterfaceTolerance(), withinAbsT<T>(T(1e-3), tightMargin<T>()));
  CHECK(tape.region(Vec3(T(1) + T(0.5e-4), T(0.5), T(0.5))) == 1U);

  // The domain's own object is smaller, and welds within the same length.
  const auto own = model.domainObject("heat");

  CHECK(own.neighborhood().getNumRegions() < tape.getNumRegions());
  REQUIRE(own.tapeOptions().m_interfaceLength.has_value());
  CHECK(*own.tapeOptions().m_interfaceLength == *model.tapeOptions().m_interfaceLength);

  // Printed, the setting stays as written.
  CHECK_THAT(Language::print(model), Catch::Matchers::ContainsSubstring("object overlay(weld = 10 * gap) {\n"));

  // Without the setting: the default fraction for the model, its length for the domain's object.
  const std::string plain = std::string(text).replace(text.find("(weld = 10 * gap)"), 17, "");

  const auto defaults = Language::parse<T>(plain, "test.ebg", pool);

  CHECK(!defaults.tapeOptions().m_interfaceLength.has_value());

  const Tape<T, TapeFeature::Weld> whole(pool, defaults.object(), defaults.tapeOptions());
  const auto                       part = defaults.domainObject("heat");

  REQUIRE(part.tapeOptions().m_interfaceLength.has_value());
  CHECK_THAT(*part.tapeOptions().m_interfaceLength,
             Catch::Matchers::WithinAbs(static_cast<double>(whole.getInterfaceTolerance()), 1e-6 * 1e-5));
  CHECK_THAT((Tape<T, TapeFeature::Weld>(pool, part.object(), part.tapeOptions()).getInterfaceTolerance()),
             withinAbsT<T>(whole.getInterfaceTolerance(), 1e-9));

  // What is refused.
  CHECK_THAT(firstError<T>("ebg 1\nobject overlay(gap = 1) {\n  region a = sphere((0, 0, 0), 1)\n}\n").m_message,
             Catch::Matchers::ContainsSubstring("no setting 'gap'"));
  CHECK_THAT(firstError<T>("ebg 1\nobject overlay(1e-6) {\n  region a = sphere((0, 0, 0), 1)\n}\n").m_message,
             Catch::Matchers::ContainsSubstring("settings are named"));
  CHECK_THAT(firstError<T>("ebg 1\nobject overlay(weld = -1) {\n  region a = sphere((0, 0, 0), 1)\n}\n").m_message,
             Catch::Matchers::ContainsSubstring("at least 0"));
  CHECK_THAT(firstError<T>("ebg 1\ninner = overlay(weld = 1e-6) {\n  region a = sphere((0, 0, 0), 1)\n}\nobject "
                           "overlay(weld = 1e-6) {\n  region b = inner\n}\n")
               .m_message,
             Catch::Matchers::ContainsSubstring("set once"));
}

TEMPLATE_TEST_CASE("Language: overlay(bvh = true) gives the regions of a plain overlay, and only where a BVH over "
                   "its regions could search them",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Vec3 = Vec3T<T>;

  Pool pool(hostMemoryResource());

  // Three overlapping blocks and a group of two spheres, the later region on top where they overlap.
  const std::string text = R"(ebg 1
pair = overlay {
  region ball_a = sphere((0.5, 0.5, 2), 0.4)
  region ball_b = sphere((1.5, 0.5, 2), 0.4)
}
object overlay(bvh = true) {
  region air   = box((-1, -1, -1), (3, 2, 3))
  region left  = box((0, 0, 0), (1.2, 1, 1))
  region right = box((1, 0, 0), (2, 1, 1))
  region balls = pair.translate((0, 0, 0.1))
}
)";

  const auto model = Language::parse<T>(text, "test.ebg", pool);

  const std::string plainText = std::string(text).replace(text.find("(bvh = true)"), 12, "");
  const auto        plain     = Language::parse<T>(plainText, "test.ebg", pool);

  const Tape<T> tape(pool, model.object());
  const Tape<T> reference(pool, plain.object());

  REQUIRE(tape.getNumRegions() == reference.getNumRegions());
  REQUIRE(model.index().getNumRegions() == 6U);

  for (uint32_t i = 1; i < model.index().getNumRegions(); i++) {
    CHECK(model.index().getRegion(i).m_name == plain.index().getRegion(i).m_name);
  }

  for (const Vec3& p : {Vec3(T(0.5), T(0.5), T(0.5)),
                        Vec3(T(1.1), T(0.5), T(0.5)),
                        Vec3(T(1.5), T(0.5), T(0.5)),
                        Vec3(T(0.5), T(0.5), T(2.1)),
                        Vec3(T(2.5), T(1.5), T(2.5)),
                        Vec3(T(9), T(9), T(9))}) {
    CHECK(tape.region(p) == reference.region(p));
    CHECK(tape.signedDistance(p) == reference.signedDistance(p));
  }

  // Printed, the setting stays as written.
  CHECK_THAT(Language::print(model), Catch::Matchers::ContainsSubstring("object overlay(bvh = true) {\n"));

  // Moved, and with bvh = false anything an overlay allows.
  const std::string sphere = "  region a = sphere((0, 0, 0), 1)\n";

  CHECK_NOTHROW(Language::parse<T>(
    "ebg 1\nobject overlay(bvh = true, weld = 1e-6) {\n" + sphere + "}.translate((1, 0, 0))\n", "test.ebg", pool));
  CHECK_NOTHROW(Language::parse<T>("ebg 1\nobject intersection(overlay(bvh = false) {\n" + sphere +
                                     "}, box((0, 0, 0), (1, 1, 1)))\n",
                                   "test.ebg",
                                   pool));

  // What is refused.
  const std::string bvh = "overlay(bvh = true) {\n" + sphere + "}";

  CHECK_THAT(firstError<T>("ebg 1\nobject overlay(bvh = 1) {\n" + sphere + "}\n").m_message,
             Catch::Matchers::ContainsSubstring("bvh is true or false"));
  CHECK_THAT(firstError<T>("ebg 1\nobject overlay(bvh = true, bvh = false) {\n" + sphere + "}\n").m_message,
             Catch::Matchers::ContainsSubstring("bvh is set once"));
  CHECK_THAT(firstError<T>("ebg 1\nobject intersection(" + bvh + ", box((0, 0, 0), (1, 1, 1)))\n").m_message,
             Catch::Matchers::ContainsSubstring("cannot be an operand of intersection"));
  CHECK_THAT(firstError<T>("ebg 1\nobject difference(" + bvh + ", box((0, 0, 0), (1, 1, 1)))\n").m_message,
             Catch::Matchers::ContainsSubstring("cannot be an operand of difference"));
  CHECK_THAT(firstError<T>("ebg 1\nobject " + bvh + ".translate((1, 0, 0)).label(\"a\")\n").m_message,
             Catch::Matchers::ContainsSubstring("cannot be labeled"));
  CHECK_THAT(firstError<T>("ebg 1\ninner = " + bvh + "\nobject overlay {\n  region b = inner\n}\n").m_message,
             Catch::Matchers::ContainsSubstring("cannot be a region of another overlay"));
  CHECK_THAT(firstError<T>("ebg 1\ninner = overlay {\n" + sphere +
                           "}\nobject overlay(bvh = true) {\n  region b = intersection(inner, box((0, 0, 0), (1, 1, "
                           "1))).translate((1, 0, 0))\n}\n")
               .m_message,
             Catch::Matchers::ContainsSubstring("can be moved, but not clipped or drilled"));
  // A clipped overlay deeper down, in a plain overlay in it.
  CHECK_THAT(firstError<T>("ebg 1\ninner = overlay {\n" + sphere +
                           "}\nmiddle = overlay {\n  region c = difference(inner, box((0, 0, 0), (1, 1, 1)))\n}\n"
                           "object overlay(bvh = true) {\n  region b = middle\n}\n")
               .m_message,
             Catch::Matchers::ContainsSubstring("nor hold one that is"));
}

TEMPLATE_TEST_CASE("Language: a file of version 0 reads as version 1, and prints as version 1",
                   "[Language]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const auto model = Language::parse<T>("ebg 0\nobject sphere((0, 0, 0), 1)\n", "test.ebg", pool);

  CHECK(model.sources().front().m_version == 1U);
  CHECK(Language::print(model).rfind("ebg 1\n", 0) == 0U);
}

TEMPLATE_TEST_CASE("Language: spheres(file) is a cloud of spheres read from a file, with one surface, in a tape that "
                   "lists the cloud",
                   "[Language][SphereCloudBVH]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  namespace fs = std::filesystem;

  Pool pool(hostMemoryResource());

  const fs::path folder = fs::temp_directory_path() / ("ebgeometry-language-spheres-" + std::to_string(sizeof(T)));

  fs::remove_all(folder);
  fs::create_directories(folder / "data");
  fs::copy_file(dataPath("spheres.csv"), folder / "data" / "bed.csv");

  const auto write = [&](const fs::path& a_file, const std::string& a_text) {
    std::ofstream(a_file, std::ios::binary) << a_text;
  };

  // The file is relative to the model, and is read once however often the call is used.
  write(folder / "model.ebg",
        "ebg 1\nbed = spheres(\"data/bed.csv\").label(\"beads\")\nobject overlay {\n  region wall = sphere((0, 0, 0), "
        "8)\n  region beads = bed\n  region more = spheres(\"data/../data/bed.csv\").translate((20, 0, 0))\n}\n");

  const auto model = Language::read<T>((folder / "model.ebg").string(), pool);

  REQUIRE(model.files().size() == 2U);
  CHECK_THAT(model.files()[1], Catch::Matchers::EndsWith("bed.csv"));

  // The call's surface is labeled.
  CHECK_FALSE(model.index().findSurfaceLabel("beads").isNone());

  // The distance is the smallest to any of the file's spheres, against each computed by hand.
  const std::vector<SphereCloud::Sphere<T>> spheres = Parser::readSpheres<T>(dataPath("spheres.csv"));

  const Tape<T, TapeFeature::Weld, SphereCloudBVH<T>> tape(pool, model.object(), model.tapeOptions());

  write(folder / "alone.ebg", "ebg 1\nobject spheres(\"data/bed.csv\")\n");

  const auto                       cloud = Language::read<T>((folder / "alone.ebg").string(), pool);
  const Tape<T, SphereCloudBVH<T>> alone(pool, cloud.object());

  // One surface, which a label names as a whole: its parts, the spheres, are numbered and have no names.
  size_t calls = 0;

  for (const auto& site : model.shapes()) {
    if (site.m_shape == "spheres") {
      calls++;

      CHECK(site.m_parts.empty());
    }
  }

  CHECK(calls == 2U);
  CHECK(cloud.index().getNumSurfaces() == 1U);
  CHECK(cloud.index().getNumPartsOfLeaf(0) == spheres.size());

  for (int i = -4; i <= 4; i++) {
    const Vec3T<T> p(T(0.6) * T(i), T(0.25), T(0.4));

    T nearest = (p - spheres[0].m_center).length() - spheres[0].m_radius;

    for (const auto& s : spheres) {
      nearest = std::min(nearest, (p - s.m_center).length() - s.m_radius);
    }

    CHECK_THAT(alone.signedDistance(p), withinAbsT<T>(nearest, looseMargin<T>()));
    CHECK_THAT((p - spheres[alone.closestSurface(p).m_part].m_center).length() -
                 spheres[alone.closestSurface(p).m_part].m_radius,
               withinAbsT<T>(nearest, looseMargin<T>()));
    CHECK(tape.region(p) == (nearest < T(0) ? 2U : 1U));
  }

  CHECK(tape.region(Vec3T<T>(T(20), T(0), T(0))) == 3U);

  // A tape that does not list the cloud refuses the model.
  REQUIRE(abortsWith(
    [&] {
      Pool          other(hostMemoryResource());
      const Tape<T> plain(other, model.object());
    },
    "Tape: a shape's type is not one of the tape's primitive types"));

  // A file that is not there, or not a file of spheres, is an error at the call.
  const auto error = [&](const std::string& a_text) {
    write(folder / "bad.ebg", a_text);

    try {
      (void)Language::read<T>((folder / "bad.ebg").string(), pool);
    } catch (const Language::Error& e) {
      return e.diagnostics().front().m_message;
    }

    return std::string();
  };

  write(folder / "data" / "short.txt", "0 0 0\n");

  CHECK_THAT(error("ebg 1\nobject spheres(\"data/none.txt\")\n"),
             Catch::Matchers::StartsWith("spheres: ") && Catch::Matchers::ContainsSubstring("cannot open"));
  CHECK_THAT(error("ebg 1\nobject spheres(\"data/short.txt\")\n"),
             Catch::Matchers::ContainsSubstring("short.txt:1: expected four numbers"));
}

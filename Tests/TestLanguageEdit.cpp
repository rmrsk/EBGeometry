// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
// SPDX-License-Identifier: BSD-3-Clause

// Test suite for the edits of a model's text (EBGeometry_LanguageEdit.hpp) and the table of built-ins
// (EBGeometry_LanguageBuiltins.hpp): each edit applied to a model's text, compared with the text written by hand, and
// read again.

#include "Source/EBGeometry_LanguageEdit.hpp"
#include "TestFloatingPointUtils.hpp"

#include <optional>
#include <set>
#include <string>
#include <vector>

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

using namespace EBGeometry;

namespace {

// Apply edits to the text of one file, in the order given.
std::string
applied(std::string a_text, const std::vector<Language::TextEdit>& a_edits)
{
  for (const Language::TextEdit& edit : a_edits) {
    REQUIRE(edit.m_file == "test.ebg");
    REQUIRE(edit.m_begin <= edit.m_end);
    REQUIRE(edit.m_end <= a_text.size());

    a_text.replace(edit.m_begin, edit.m_end - edit.m_begin, edit.m_text);
  }

  return a_text;
}

// One edit, as a list.
std::vector<Language::TextEdit>
one(const std::optional<Language::TextEdit>& a_edit)
{
  REQUIRE(a_edit.has_value());

  return {*a_edit};
}

// The text after the edits, read again to check that it is a model.
template <class T>
std::string
appliedAndRead(const std::string& a_text, const std::vector<Language::TextEdit>& a_edits)
{
  const std::string text = applied(a_text, a_edits);

  Pool pool(hostMemoryResource());

  CHECK_NOTHROW((void)Language::parse<T>(text, "test.ebg", pool));

  return text;
}

// The node of a leaf, and the node above a node.
template <class T>
uint32_t
leafNode(const Language::Model<T>& a_model, const uint32_t a_leaf)
{
  return a_model.index().getLeafNode(a_leaf);
}

template <class T>
uint32_t
parentOf(const Language::Model<T>& a_model, const uint32_t a_node)
{
  return a_model.index().getNode(a_node).m_parent;
}

} // namespace

TEST_CASE("LanguageBuiltins: one entry per name, found by name, and the reader binds calls by its arguments",
          "[LanguageBuiltins]")
{
  std::set<std::string> names;

  for (const Language::BuiltinSpec& spec : Language::builtins()) {
    CHECK(names.insert(spec.m_name).second);
    CHECK(Language::builtin(spec.m_name) == &spec);
  }

  CHECK(Language::builtin("boks") == nullptr);

  const Language::BuiltinSpec* sphere = Language::builtin("sphere");

  REQUIRE(sphere != nullptr);
  CHECK(sphere->m_kind == Language::BuiltinKind::Shape);
  REQUIRE(sphere->m_args.size() == 2U);
  CHECK(std::string(sphere->m_args[1].m_name) == "radius");
  CHECK(sphere->m_args[1].m_kind == Language::ArgKind::Number);

  CHECK(Language::builtin("translate")->m_kind == Language::BuiltinKind::Transform);
  CHECK(Language::builtin("difference")->m_kind == Language::BuiltinKind::Combination);
  CHECK(Language::builtin("mesh")->m_args.back().m_optional);

  // A key the table does not give is refused with the table's signature.
  Pool pool(hostMemoryResource());

  CHECK_THROWS_WITH(Language::parse<double>("ebg 1\nobject sphere((0, 0, 0), size = 1)\n", "test.ebg", pool),
                    Catch::Matchers::ContainsSubstring("sphere(center, radius)"));
  CHECK_NOTHROW(Language::parse<double>("ebg 1\nobject sphere(radius = 1, center = (0, 0, 0))\n", "test.ebg", pool));
}

TEST_CASE("LanguageEdit: a call written from its arguments", "[LanguageEdit]")
{
  CHECK(Language::callText(*Language::builtin("sphere"), {{"", "(0, 0, 0)"}, {"radius", "1"}}) ==
        "sphere((0, 0, 0), radius = 1)");
  CHECK(Language::callText(*Language::builtin("union"), {}) == "union()");
}

TEMPLATE_TEST_CASE("LanguageEdit: a param's value", "[LanguageEdit]", EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text  = "ebg 1\nparam r = 1\nobject sphere((0, 0, 0), r)\n";
  const auto        model = Language::parse<T>(text, "test.ebg", pool);

  const auto edit = Language::setParam(model, "r", "2.5");

  REQUIRE(edit.has_value());
  CHECK(appliedAndRead<T>(text, {*edit}) == "ebg 1\nparam r = 2.5\nobject sphere((0, 0, 0), r)\n");
  CHECK_FALSE(Language::setParam(model, "q", "1").has_value());
}

TEMPLATE_TEST_CASE("LanguageEdit: an argument of the call making a node, given, left out, or below it",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text =
    "ebg 1\nobject union(sphere((0, 0, 0), 1), translate(box((0, 0, 0), (1, 1, 1)), (2, 0, 0)), blur(sphere((5, 0, 0), "
    "1), 0.1))\n";
  const auto model = Language::parse<T>(text, "test.ebg", pool);

  // Given by position.
  const auto radius = Language::setArgument(model, leafNode(model, 0), "radius", "3");

  REQUIRE(radius.has_value());
  CHECK_THAT(appliedAndRead<T>(text, {*radius}), Catch::Matchers::ContainsSubstring("union(sphere((0, 0, 0), 3), "));

  // The translation's own argument, and one of the box it moves.
  const uint32_t moved  = parentOf(model, leafNode(model, 1));
  const auto     shift  = Language::setArgument(model, moved, "shift", "(3, 0, 0)");
  const auto     corner = Language::setArgument(model, moved, "hi_corner", "(2, 2, 2)");

  REQUIRE(shift.has_value());
  REQUIRE(corner.has_value());
  CHECK_THAT(appliedAndRead<T>(text, {*shift}),
             Catch::Matchers::ContainsSubstring("translate(box((0, 0, 0), (1, 1, 1)), (3, 0, 0))"));
  CHECK_THAT(appliedAndRead<T>(text, {*corner}),
             Catch::Matchers::ContainsSubstring("translate(box((0, 0, 0), (2, 2, 2)), (2, 0, 0))"));

  // The calls' arguments as written, one left out.
  const auto box  = Language::argumentsOf(model, leafNode(model, 1));
  const auto blur = Language::argumentsOf(model, parentOf(model, leafNode(model, 2)));

  REQUIRE(box.has_value());
  REQUIRE(blur.has_value());
  CHECK(box->m_builtin == "box");
  CHECK(box->m_values == std::vector<std::string>{"(0, 0, 0)", "(1, 1, 1)"});
  CHECK(blur->m_values == std::vector<std::string>{"sphere((5, 0, 0), 1)", "0.1", ""});
  CHECK(Language::argumentsOf(model, 0)->m_values == std::vector<std::string>{""});

  // Not taken by the call nor below it.
  CHECK_FALSE(Language::setArgument(model, moved, "radius", "1").has_value());

  // Left out: added by its key.
  const auto alpha = Language::setArgument(model, parentOf(model, leafNode(model, 2)), "alpha", "0.5");

  REQUIRE(alpha.has_value());
  CHECK_THAT(appliedAndRead<T>(text, {*alpha}),
             Catch::Matchers::ContainsSubstring("blur(sphere((5, 0, 0), 1), 0.1, alpha = 0.5)"));
}

TEMPLATE_TEST_CASE("LanguageEdit: a named value's argument changes where it is defined",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text  = "ebg 1\ns = sphere((0, 0, 0), 1)\nobject union(s, translate(s, (3, 0, 0)))\n";
  const auto        model = Language::parse<T>(text, "test.ebg", pool);

  for (const uint32_t leaf : {0U, 1U}) {
    const auto edit = Language::setArgument(model, leafNode(model, leaf), "radius", "2");

    REQUIRE(edit.has_value());
    CHECK(appliedAndRead<T>(text, {*edit}) ==
          "ebg 1\ns = sphere((0, 0, 0), 2)\nobject union(s, translate(s, (3, 0, 0)))\n");
  }
}

TEMPLATE_TEST_CASE("LanguageEdit: a shape added into an overlay, a combination, or an object that is neither",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string ball = "sphere((0, 0, 2), 0.5)";

  {
    const std::string text  = "ebg 1\nr = 1\nobject overlay {\n  region solid = sphere((0, 0, 0), r)\n}\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    CHECK(appliedAndRead<T>(text, Language::addShape(model, ball, "ball", Language::NoNode)) ==
          "ebg 1\nr = 1\nball = sphere((0, 0, 2), 0.5)\nobject overlay {\n  region solid = sphere((0, 0, 0), r)\n"
          "  region ball = ball\n}\n");

    // Into the region's shape: its overlay takes it.
    CHECK(applied(text, Language::addShape(model, ball, "ball", leafNode(model, 0))) ==
          applied(text, Language::addShape(model, ball, "ball", Language::NoNode)));

    // Names that cannot be new.
    CHECK(Language::addShape(model, ball, "r", Language::NoNode).empty());
    CHECK(Language::addShape(model, ball, "solid", Language::NoNode).empty());
    CHECK(Language::addShape(model, ball, "box", Language::NoNode).empty());
    CHECK(Language::addShape(model, ball, "2ball", Language::NoNode).empty());
  }
  {
    const std::string fixed =
      "ebg 1\nobject smooth_union(sphere((0, 0, 0), 1), box((0, 0, 0), (1, 1, 1)), smooth = 0.1)\n";
    const auto model = Language::parse<T>(fixed, "test.ebg", pool);

    CHECK(
      appliedAndRead<T>(fixed, Language::addShape(model, ball, "ball", leafNode(model, 1))) ==
      "ebg 1\nball = sphere((0, 0, 2), 0.5)\n\nobject smooth_union(sphere((0, 0, 0), 1), box((0, 0, 0), (1, 1, 1)), "
      "ball, smooth = 0.1)\n");
  }
  {
    const std::string text  = "ebg 1\nobject translate(sphere((0, 0, 0), 1), (1, 0, 0))\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    CHECK(appliedAndRead<T>(text, Language::addShape(model, ball, "ball", Language::NoNode)) ==
          "ebg 1\nball = sphere((0, 0, 2), 0.5)\n\nobject union(translate(sphere((0, 0, 0), 1), (1, 0, 0)), ball)\n");
  }
}

TEMPLATE_TEST_CASE("LanguageEdit: a node wrapped in an operation", "[LanguageEdit]", EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text  = "ebg 1\nnut = sphere((0, 0, 0), 1)\nobject union(nut, box((2, 0, 0), (3, 1, 1)))\n";
  const auto        model = Language::parse<T>(text, "test.ebg", pool);

  CHECK(appliedAndRead<T>(text, Language::wrap(model, leafNode(model, 0), "translate", {{"", "(1, 0, 0)"}})) ==
        "ebg 1\nnut = translate(sphere((0, 0, 0), 1), (1, 0, 0))\nobject union(nut, box((2, 0, 0), (3, 1, 1)))\n");
  CHECK(appliedAndRead<T>(text, Language::wrap(model, leafNode(model, 1), "difference", {{"", "nut"}})) ==
        "ebg 1\nnut = sphere((0, 0, 0), 1)\nobject union(nut, difference(box((2, 0, 0), (3, 1, 1)), nut))\n");
  CHECK(appliedAndRead<T>(text, Language::wrap(model, 0, "scale", {{"factor", "2"}})) ==
        "ebg 1\nnut = sphere((0, 0, 0), 1)\nobject scale(union(nut, box((2, 0, 0), (3, 1, 1))), factor = 2)\n");
}

TEMPLATE_TEST_CASE("LanguageEdit: a node taken out of its combination or its overlay",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  {
    const std::string text =
      "ebg 1\nobject union(sphere((0, 0, 0), 1), translate(box((0, 0, 0), (1, 1, 1)), (2, 0, 0)), sphere((5, 0, 0), "
      "1))\n";
    const auto model = Language::parse<T>(text, "test.ebg", pool);

    // The box goes with the translation holding it; the first operand, with the comma after it.
    CHECK(appliedAndRead<T>(text, Language::remove(model, leafNode(model, 1))) ==
          "ebg 1\nobject union(sphere((0, 0, 0), 1), sphere((5, 0, 0), 1))\n");
    CHECK(appliedAndRead<T>(text, Language::remove(model, leafNode(model, 0))) ==
          "ebg 1\nobject union(translate(box((0, 0, 0), (1, 1, 1)), (2, 0, 0)), sphere((5, 0, 0), 1))\n");

    // The object itself: its statement, and the model is empty.
    CHECK(appliedAndRead<T>(text, Language::remove(model, 0)) == "ebg 1\n");
  }
  {
    const std::string text  = "ebg 1\nb = box((0, 0, 0), (1, 1, 1))\nobject union(b, sphere((5, 0, 0), 1))\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    // One operand left: the union becomes it.
    CHECK(appliedAndRead<T>(text, Language::remove(model, leafNode(model, 1))) ==
          "ebg 1\nb = box((0, 0, 0), (1, 1, 1))\nobject b\n");
    CHECK(appliedAndRead<T>(text, Language::remove(model, leafNode(model, 0))) ==
          "ebg 1\nb = box((0, 0, 0), (1, 1, 1))\nobject sphere((5, 0, 0), 1)\n");
  }
  {
    const std::string text  = "ebg 1\nobject difference(box((0, 0, 0), (2, 2, 2)), sphere((0, 0, 0), 1))\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    CHECK(Language::remove(model, leafNode(model, 0)).empty());
    CHECK(appliedAndRead<T>(text, Language::remove(model, leafNode(model, 1))) ==
          "ebg 1\nobject box((0, 0, 0), (2, 2, 2))\n");
  }
  {
    const std::string text =
      "ebg 1\nobject overlay {\n  region a = sphere((0, 0, 0), 1)\n  region b = sphere((3, 0, 0), 1)\n}\n";
    const auto model = Language::parse<T>(text, "test.ebg", pool);

    CHECK(appliedAndRead<T>(text, Language::remove(model, leafNode(model, 0))) ==
          "ebg 1\nobject overlay {\n  region b = sphere((3, 0, 0), 1)\n}\n");

    const std::string one   = "ebg 1\nobject overlay {\n  region b = sphere((3, 0, 0), 1)\n}\n";
    const auto        alone = Language::parse<T>(one, "test.ebg", pool);

    // An overlay's last region takes the overlay, here the object, with it.
    CHECK(appliedAndRead<T>(one, Language::remove(alone, leafNode(alone, 0))) == "ebg 1\n");
  }
}

TEMPLATE_TEST_CASE("LanguageEdit: a region, a material and a surface group renamed where the model uses them",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text  = R"(ebg 1
object overlay {
  region steel = box((0, 0, 0), (1, 1, 1)) material steel
  region water = sphere((0, 0, 3), 1).label("x") material water
}
material steel { density = 7800 }
material water { density = 1000 }
domain flow {
  subdomain fluid = water
  group wall = interface(water, steel), label("x", between = (water, outside))
  group cold = materials(steel)
}
domain heat {
  subdomain solid = steel
  group wall = region(steel)
}
couple c = surface(flow.wall, heat.wall)
view { color.steel = (1, 0, 0), color.water = (0, 0, 1), color.wall = (0, 1, 0) }
)";
  const auto        model = Language::parse<T>(text, "test.ebg", pool);

  // The region: its overlay, the subdomain and the selectors; not the material of the same name, nor its color.
  CHECK(appliedAndRead<T>(text, Language::rename(model, Language::NameKind::Region, "steel", "hull")) == R"(ebg 1
object overlay {
  region hull = box((0, 0, 0), (1, 1, 1)) material steel
  region water = sphere((0, 0, 3), 1).label("x") material water
}
material steel { density = 7800 }
material water { density = 1000 }
domain flow {
  subdomain fluid = water
  group wall = interface(water, hull), label("x", between = (water, outside))
  group cold = materials(steel)
}
domain heat {
  subdomain solid = hull
  group wall = region(hull)
}
couple c = surface(flow.wall, heat.wall)
view { color.steel = (1, 0, 0), color.water = (0, 0, 1), color.wall = (0, 1, 0) }
)");

  // A material sharing its name with a region: the color is left, since it may be either's.
  CHECK_THAT(appliedAndRead<T>(text, Language::rename(model, Language::NameKind::Material, "water", "brine")),
             Catch::Matchers::ContainsSubstring("material brine { density = 1000 }") &&
               Catch::Matchers::ContainsSubstring("region water = sphere((0, 0, 3), 1).label(\"x\") material brine") &&
               Catch::Matchers::ContainsSubstring("color.water = (0, 0, 1)"));

  // A surface group in both domains, and the coupling of the two; and its color.
  CHECK_THAT(appliedAndRead<T>(text, Language::rename(model, Language::NameKind::SurfaceGroup, "wall", "skin")),
             Catch::Matchers::ContainsSubstring("group skin = interface(water, steel)") &&
               Catch::Matchers::ContainsSubstring("group skin = region(steel)") &&
               Catch::Matchers::ContainsSubstring("couple c = surface(flow.skin, heat.skin)") &&
               Catch::Matchers::ContainsSubstring("color.skin = (0, 1, 0)"));

  // Refused: a name the kind has, one it does not, outside, a reserved word.
  CHECK(Language::rename(model, Language::NameKind::Region, "steel", "water").empty());
  CHECK(Language::rename(model, Language::NameKind::Region, "iron", "hull").empty());
  CHECK(Language::rename(model, Language::NameKind::Region, "outside", "hull").empty());
  CHECK(Language::rename(model, Language::NameKind::Region, "steel", "region").empty());
}

TEMPLATE_TEST_CASE("LanguageEdit: an empty model's first shape becomes its object, and taking it out empties it again",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string empty = "ebg 1\n\n# A new model.\n";
  const auto        model = Language::parse<T>(empty, "test.ebg", pool);

  REQUIRE_FALSE(model.hasObject());

  const std::string first =
    appliedAndRead<T>(empty, Language::addShape(model, "sphere((0, 0, 0), 1)", "ball", Language::NoNode));

  CHECK(first == "ebg 1\n\n# A new model.\n\nball = sphere((0, 0, 0), 1)\n\nobject ball\n");

  // The second goes with it into a union, not an overlay.
  const auto withBall = Language::parse<T>(first, "test.ebg", pool);

  CHECK(
    appliedAndRead<T>(first, Language::addShape(withBall, "box((2, 0, 0), (3, 1, 1))", "block", Language::NoNode)) ==
    "ebg 1\n\n# A new model.\n\nball = sphere((0, 0, 0), 1)\nblock = box((2, 0, 0), (3, 1, 1))\n\nobject "
    "union(ball, block)\n");

  CHECK(appliedAndRead<T>(first, Language::remove(withBall, 0)) ==
        "ebg 1\n\n# A new model.\n\nball = sphere((0, 0, 0), 1)\n\n");
  CHECK(Language::remove(model, 0).empty());

  // An operand of a combination written as a method is not taken out.
  {
    const std::string method = "ebg 1\nobject sphere((0, 0, 0), 1).union(box((2, 0, 0), (3, 1, 1)))\n";
    const auto        read   = Language::parse<T>(method, "test.ebg", pool);

    CHECK(Language::remove(read, leafNode(read, 0)).empty());
    CHECK(Language::remove(read, leafNode(read, 1)).empty());
  }

  // A material of an empty model is renamed (an empty model has no surface labels to compare with).
  const std::string withSteel = "ebg 1\n\nmaterial steel { density = 7.8 }\n";
  const auto        steel     = Language::parse<T>(withSteel, "test.ebg", pool);

  REQUIRE_FALSE(steel.hasObject());
  CHECK(appliedAndRead<T>(withSteel, Language::rename(steel, Language::NameKind::Material, "steel", "iron")) ==
        "ebg 1\n\nmaterial iron { density = 7.8 }\n");
}

TEMPLATE_TEST_CASE("LanguageEdit: regions made of the object's top level", "[LanguageEdit]", EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  {
    const std::string text =
      "ebg 1\nball = sphere((0, 0, 0), 1)\nobject union(ball, box((2, 0, 0), (3, 1, 1)), sphere((5, 0, 0), 1))\n";
    const auto model = Language::parse<T>(text, "test.ebg", pool);

    const std::string regions = appliedAndRead<T>(text, one(Language::makeRegions(model)));

    CHECK(regions ==
          "ebg 1\nball = sphere((0, 0, 0), 1)\nobject overlay {\n  region ball = ball\n  region region1 = box((2, "
          "0, 0), (3, 1, 1))\n  region region2 = sphere((5, 0, 0), 1)\n}\n");

    Pool again(hostMemoryResource());

    CHECK(Language::parse<T>(regions, "test.ebg", again).index().getNumRegions() == 4U);
    CHECK_FALSE(Language::makeRegions(Language::parse<T>(regions, "test.ebg", again)).has_value());
  }
  {
    const std::string text  = "ebg 1\nobject part = translate(sphere((0, 0, 0), 1), (1, 0, 0))\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    CHECK(appliedAndRead<T>(text, one(Language::makeRegions(model))) ==
          "ebg 1\nobject part = overlay {\n  region part = translate(sphere((0, 0, 0), 1), (1, 0, 0))\n}\n");
  }
}

TEMPLATE_TEST_CASE("LanguageEdit: params added into their groups, read where used, renamed and removed",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text  = R"(ebg 1

# Flange
param flange_r = 1.2   # outer radius
param flange_t = 0.3

param loose = 2

object cylinder((0, 0, 0), (0, flange_t, 0), flange_r).translate((0, flange_t, 0))
)";
  const auto        model = Language::parse<T>(text, "test.ebg", pool);

  // The groups and descriptions the comments give.
  REQUIRE(model.params().size() == 3U);
  CHECK(model.params()[0].m_group == "Flange");
  CHECK(model.params()[0].m_description == "outer radius");
  CHECK(model.params()[1].m_group == "Flange");
  CHECK(model.params()[1].m_description.empty());
  CHECK(model.params()[2].m_group.empty());

  // Into a group, a new group, and the params with none.
  CHECK_THAT(appliedAndRead<T>(text, one(Language::addParam(model, "flange_h", "0.1", "Flange"))),
             Catch::Matchers::ContainsSubstring("param flange_t = 0.3\nparam flange_h = 0.1\n\nparam loose"));
  CHECK_THAT(appliedAndRead<T>(text, one(Language::addParam(model, "bolt_r", "0.9", "Bolts"))),
             Catch::Matchers::ContainsSubstring("param loose = 2\n\n# Bolts\nparam bolt_r = 0.9\n\nobject"));
  CHECK_THAT(appliedAndRead<T>(text, one(Language::addParam(model, "free", "1", ""))),
             Catch::Matchers::ContainsSubstring("param loose = 2\nparam free = 1\n"));
  CHECK_FALSE(Language::addParam(model, "loose", "1", "").has_value());
  CHECK_FALSE(Language::addParam(model, "2r", "1", "").has_value());

  // The first param of a model: before its first statement.
  {
    const std::string bare  = "ebg 1\n\n# A ball.\nobject sphere((0, 0, 0), 1)\n";
    const auto        plain = Language::parse<T>(bare, "test.ebg", pool);

    CHECK(appliedAndRead<T>(bare, one(Language::addParam(plain, "r", "1", "Sizes"))) ==
          "ebg 1\n\n# Sizes\nparam r = 1\n\n# A ball.\nobject sphere((0, 0, 0), 1)\n");
  }

  // Right under the version line, a group's heading is still its first line.
  {
    const std::string tight = "ebg 1\nobject sphere((0, 0, 0), 1)\n";
    const auto        plain = Language::parse<T>(tight, "test.ebg", pool);
    const std::string added = appliedAndRead<T>(tight, one(Language::addParam(plain, "r", "1", "Sizes")));
    const auto        again = Language::parse<T>(added, "test.ebg", pool);

    REQUIRE(again.params().size() == 1U);
    CHECK(again.params()[0].m_group == "Sizes");
  }

  // Where they are read; renamed there too; removed only when unread.
  CHECK(Language::usesOf(model, "flange_t").size() == 2U);
  CHECK(Language::usesOf(model, "loose").empty());
  CHECK_THAT(appliedAndRead<T>(text, Language::rename(model, Language::NameKind::Param, "flange_t", "thickness")),
             Catch::Matchers::ContainsSubstring("param thickness = 0.3") &&
               Catch::Matchers::ContainsSubstring("(0, thickness, 0), flange_r).translate((0, thickness, 0))"));
  CHECK(Language::rename(model, Language::NameKind::Param, "flange_t", "loose").empty());
  CHECK_FALSE(Language::removeParam(model, "flange_t").has_value());
  CHECK(appliedAndRead<T>(text, one(Language::removeParam(model, "loose"))).find("loose") == std::string::npos);

  // A param read only in an overlay's settings is read: renamed there, and not removed.
  {
    const std::string welded =
      "ebg 1\n\nparam gap = 0.01\n\nobject overlay(weld = gap) {\n  region a = sphere((0, 0, 0), "
      "1)\n  region b = sphere((3, 0, 0), 1)\n}\n";
    const auto overlay = Language::parse<T>(welded, "test.ebg", pool);

    CHECK(Language::usesOf(overlay, "gap").size() == 1U);
    CHECK_FALSE(Language::removeParam(overlay, "gap").has_value());
    CHECK_THAT(appliedAndRead<T>(welded, Language::rename(overlay, Language::NameKind::Param, "gap", "weld_gap")),
               Catch::Matchers::ContainsSubstring("overlay(weld = weld_gap)"));
  }
}

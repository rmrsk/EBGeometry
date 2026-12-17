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
  CHECK(Language::argumentsOf(model, 0)->m_values == std::vector<std::string>{"", ""});

  // Not taken by the call nor below it.
  CHECK_FALSE(Language::setArgument(model, moved, "radius", "1").has_value());

  // Left out: added by its key.
  const auto alpha = Language::setArgument(model, parentOf(model, leafNode(model, 2)), "alpha", "0.5");

  REQUIRE(alpha.has_value());
  CHECK_THAT(appliedAndRead<T>(text, {*alpha}),
             Catch::Matchers::ContainsSubstring("blur(sphere((5, 0, 0), 1), 0.1, alpha = 0.5)"));

  // A union welded: the weld added by its key, and the model still reads.
  const auto weld = Language::setArgument(model, 0, "weld", "0.001");

  REQUIRE(weld.has_value());
  CHECK_THAT(appliedAndRead<T>(text, {*weld}), Catch::Matchers::ContainsSubstring("0.1), weld = 0.001)"));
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

TEMPLATE_TEST_CASE("LanguageEdit: several nodes taken out as one change", "[LanguageEdit]", EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const auto removed = [](const Language::Model<T>& a_model, const std::vector<uint32_t>& a_leaves) {
    std::vector<uint32_t> nodes;

    for (const uint32_t leaf : a_leaves) {
      nodes.push_back(leafNode(a_model, leaf));
    }

    return Language::remove(a_model, nodes);
  };

  {
    const std::string text =
      "ebg 1\nobject union(sphere((0, 0, 0), 1), sphere((2, 0, 0), 1), sphere((4, 0, 0), 1), sphere((6, 0, 0), 1))\n";
    const auto model = Language::parse<T>(text, "test.ebg", pool);

    // Neighbors in the middle, at the start, and two runs apart; the operands are counted together.
    CHECK(appliedAndRead<T>(text, removed(model, {1, 2}).m_edits) ==
          "ebg 1\nobject union(sphere((0, 0, 0), 1), sphere((6, 0, 0), 1))\n");
    CHECK(appliedAndRead<T>(text, removed(model, {1, 0}).m_edits) ==
          "ebg 1\nobject union(sphere((4, 0, 0), 1), sphere((6, 0, 0), 1))\n");
    CHECK(appliedAndRead<T>(text, removed(model, {0, 2}).m_edits) ==
          "ebg 1\nobject union(sphere((2, 0, 0), 1), sphere((6, 0, 0), 1))\n");
    CHECK(appliedAndRead<T>(text, removed(model, {2, 3}).m_edits) ==
          "ebg 1\nobject union(sphere((0, 0, 0), 1), sphere((2, 0, 0), 1))\n");

    // All but one: the union becomes it. All: the object goes.
    CHECK(appliedAndRead<T>(text, removed(model, {0, 1, 3}).m_edits) == "ebg 1\nobject sphere((4, 0, 0), 1)\n");
    CHECK(appliedAndRead<T>(text, removed(model, {0, 1, 2, 3}).m_edits) == "ebg 1\n");

    // No nodes: nothing to do, and nothing refused.
    const Language::EditResult none = Language::remove(model, std::vector<uint32_t>{});

    CHECK(none.m_edits.empty());
    CHECK(none.m_refusal.empty());
  }
  {
    const std::string text =
      "ebg 1\nobject union(sphere((0, 0, 0), 1), translate(box((0, 0, 0), (1, 1, 1)), (2, 0, 0)), sphere((5, 0, 0), "
      "1))\n";
    const auto     model = Language::parse<T>(text, "test.ebg", pool);
    const uint32_t box   = leafNode(model, 1);

    // A node and the operation holding it: the operation goes once.
    CHECK(appliedAndRead<T>(text, Language::remove(model, std::vector<uint32_t>{box, parentOf(model, box)}).m_edits) ==
          "ebg 1\nobject union(sphere((0, 0, 0), 1), sphere((5, 0, 0), 1))\n");
  }
  {
    const std::string text =
      "ebg 1\nobject union(sphere((0, 0, 0), 1), union(sphere((2, 0, 0), 1), sphere((4, 0, 0), 1)))\n";
    const auto model = Language::parse<T>(text, "test.ebg", pool);

    // The inner union loses both operands and goes; the outer one is left with one.
    CHECK(appliedAndRead<T>(text, removed(model, {1, 2}).m_edits) == "ebg 1\nobject sphere((0, 0, 0), 1)\n");
  }
  {
    const std::string text =
      "ebg 1\nobject difference(box((0, 0, 0), (2, 2, 2)), sphere((0, 0, 0), 1), sphere((2, 0, 0), 1))\n";
    const auto model = Language::parse<T>(text, "test.ebg", pool);

    // A difference keeps its first operand, and is refused it.
    CHECK(appliedAndRead<T>(text, removed(model, {1, 2}).m_edits) == "ebg 1\nobject box((0, 0, 0), (2, 2, 2))\n");

    const Language::EditResult first = removed(model, {0, 1});

    CHECK(first.m_edits.empty());
    CHECK_THAT(first.m_refusal, Catch::Matchers::ContainsSubstring("difference removes from"));

    // All its operands, the first included: the difference goes, here the object.
    CHECK(appliedAndRead<T>(text, removed(model, {0, 1, 2}).m_edits) == "ebg 1\n");
  }
  {
    const std::string text =
      "ebg 1\nobject smooth_union(sphere((0, 0, 0), 1), sphere((2, 0, 0), 1), sphere((4, 0, 0), 1), smooth = 0.3)\n";
    const auto model = Language::parse<T>(text, "test.ebg", pool);

    // A keyed argument after the operands stays, with its separator, whichever run goes.
    CHECK(appliedAndRead<T>(text, removed(model, {0, 1}).m_edits) == "ebg 1\nobject sphere((4, 0, 0), 1)\n");
    CHECK(appliedAndRead<T>(text, removed(model, {1, 2}).m_edits) == "ebg 1\nobject sphere((0, 0, 0), 1)\n");
    CHECK(appliedAndRead<T>(text, removed(model, {2}).m_edits) ==
          "ebg 1\nobject smooth_union(sphere((0, 0, 0), 1), sphere((2, 0, 0), 1), smooth = 0.3)\n");
    CHECK(appliedAndRead<T>(text, removed(model, {0}).m_edits) ==
          "ebg 1\nobject smooth_union(sphere((2, 0, 0), 1), sphere((4, 0, 0), 1), smooth = 0.3)\n");
  }
  {
    const std::string text  = "ebg 1\nobject overlay {\n  region a = sphere((0, 0, 0), 1)\n  region b = sphere((3, 0, "
                              "0), 1)\n  region c = sphere((6, 0, 0), 1)\n}\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    CHECK(appliedAndRead<T>(text, removed(model, {0, 2}).m_edits) ==
          "ebg 1\nobject overlay {\n  region b = sphere((3, 0, 0), 1)\n}\n");
    CHECK(appliedAndRead<T>(text, removed(model, {0, 1, 2}).m_edits) == "ebg 1\n");
  }
  {
    const std::string text  = "ebg 1\na = sphere((0, 0, 0), 1)\nobject a.union(sphere((2, 0, 0), 1))\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    // A combination written as a method: refused, with the reason.
    const Language::EditResult method = removed(model, {1});

    CHECK(method.m_edits.empty());
    CHECK_THAT(method.m_refusal, Catch::Matchers::ContainsSubstring("method"));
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

TEMPLATE_TEST_CASE("LanguageEdit: a param edited in its group, moved to another, and refused where it would be read "
                   "before it is defined",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text  = R"(ebg 1

# Flange
param flange_r = 1.2   # outer radius
param flange_t = 0.3

# Bolt
param bolt_r = flange_r / 4

object cylinder((0, 0, 0), (0, flange_t, 0), flange_r)
)";
  const auto        model = Language::parse<T>(text, "test.ebg", pool);

  // Its value, name and description where it is, the name changed where it is read.
  {
    const auto result = Language::editParam(model, "flange_r", "outer", "1.5", "Flange", "the rim");

    REQUIRE(result.m_refusal.empty());
    CHECK(appliedAndRead<T>(text, result.m_edits) == R"(ebg 1

# Flange
param outer = 1.5  # the rim
param flange_t = 0.3

# Bolt
param bolt_r = outer / 4

object cylinder((0, 0, 0), (0, flange_t, 0), outer)
)");
  }

  // Into another group: at its end; the block it leaves empty goes with its heading.
  {
    const auto result = Language::editParam(model, "bolt_r", "bolt_r", "flange_r / 4", "Flange", "");

    REQUIRE(result.m_refusal.empty());
    CHECK(appliedAndRead<T>(text, result.m_edits) == R"(ebg 1

# Flange
param flange_r = 1.2   # outer radius
param flange_t = 0.3
param bolt_r = flange_r / 4

object cylinder((0, 0, 0), (0, flange_t, 0), flange_r)
)");
  }

  // Into a new group: a block of its own after the last param.
  {
    const auto result = Language::editParam(model, "flange_t", "flange_t", "0.3", "Plate", "");

    REQUIRE(result.m_refusal.empty());
    CHECK_THAT(appliedAndRead<T>(text, result.m_edits),
               Catch::Matchers::ContainsSubstring("param bolt_r = flange_r / 4\n\n# Plate\nparam flange_t = 0.3\n"));
  }

  // Refused: read before it is defined, reading itself, a name taken, a line break.
  CHECK_THAT(Language::moveParam(model, "flange_r", "Bolt", "").m_refusal,
             Catch::Matchers::ContainsSubstring("read before it is defined"));
  CHECK_THAT(Language::editParam(model, "flange_t", "flange_t", "flange_t * 2", "Flange", "").m_refusal,
             Catch::Matchers::ContainsSubstring("read itself"));
  CHECK_THAT(Language::editParam(model, "flange_t", "flange_t", "bolt_r", "Flange", "").m_refusal,
             Catch::Matchers::ContainsSubstring("defined after it"));
  CHECK_FALSE(Language::editParam(model, "flange_t", "bolt_r", "0.3", "Flange", "").m_refusal.empty());
  CHECK_FALSE(Language::editParam(model, "flange_t", "flange_t", "0.3", "Two\nlines", "").m_refusal.empty());
  CHECK_FALSE(Language::editParam(model, "nothing", "nothing", "1", "", "").m_refusal.empty());

  // Moved before another param of its group; nothing when it is there already.
  {
    const auto result = Language::moveParam(model, "flange_t", "Flange", "flange_r");

    REQUIRE(result.m_refusal.empty());
    CHECK_THAT(appliedAndRead<T>(text, result.m_edits),
               Catch::Matchers::ContainsSubstring(
                 "# Flange\nparam flange_t = 0.3\nparam flange_r = 1.2   # outer radius\n\n# Bolt"));
    CHECK(Language::moveParam(model, "flange_t", "Flange", "").m_edits.empty());
    CHECK(Language::moveParam(model, "flange_r", "Flange", "flange_t").m_edits.empty());
    CHECK_FALSE(Language::moveParam(model, "flange_t", "Flange", "bolt_r").m_refusal.empty());
  }
}

TEMPLATE_TEST_CASE("LanguageEdit: params tidied into a block per group, after the groups they read",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text  = R"(ebg 1

# Sizes
param r = 1

param free = 2

# A note on the holes.
param hole = r / 2   # the hole

# Sizes
param h = 3

object cylinder((0, 0, 0), (0, h, 0), r + free + hole)
)";
  const auto        model = Language::parse<T>(text, "test.ebg", pool);
  const auto        tidy  = Language::tidyParams(model);

  REQUIRE(tidy.m_refusal.empty());

  const std::string tidied = appliedAndRead<T>(text, tidy.m_edits);

  CHECK(tidied == R"(ebg 1

# Sizes
param r = 1
param h = 3

param free = 2

# A note on the holes.
param hole = r / 2   # the hole

object cylinder((0, 0, 0), (0, h, 0), r + free + hole)
)");

  // Tidy already: nothing.
  CHECK(Language::tidyParams(Language::parse<T>(tidied, "test.ebg", pool)).m_edits.empty());

  // A group reading a later group's param goes after it; two reading each other's are refused.
  {
    const std::string later =
      "ebg 1\n\n# A\nparam a = 1\n\n# B\nparam b = a * 2\n\n# A\nparam c = b\n\nobject sphere((0, 0, 0), c)\n";
    const auto read = Language::parse<T>(later, "test.ebg", pool);

    CHECK_FALSE(Language::tidyParams(read).m_refusal.empty());
  }
  {
    const std::string later = "ebg 1\n\n# B\nparam b = 1\n\n# A\nparam a = b * 2\n\n# B\nparam d = 1\n\nobject "
                              "sphere((0, 0, 0), a + d)\n";
    const auto        read  = Language::parse<T>(later, "test.ebg", pool);
    const auto        moved = Language::tidyParams(read);

    REQUIRE(moved.m_refusal.empty());
    CHECK_THAT(appliedAndRead<T>(later, moved.m_edits),
               Catch::Matchers::ContainsSubstring("# B\nparam b = 1\nparam d = 1\n\n# A\nparam a = b * 2\n\nobject"));
  }

  // Params right under the version line: it stays the first line.
  {
    const std::string tight =
      "ebg 1\nparam a = 1\n\n# G\nparam b = 2\n\nparam c = 3\n\nobject sphere((0, 0, 0), a + b + c)\n";
    const auto read = Language::parse<T>(tight, "test.ebg", pool);
    const auto tidy = Language::tidyParams(read);

    REQUIRE(tidy.m_refusal.empty());

    const std::string after = appliedAndRead<T>(tight, tidy.m_edits);

    CHECK(after.rfind("ebg 1\n", 0) == 0);
    CHECK_THAT(after, Catch::Matchers::ContainsSubstring("# G\nparam b = 2"));
  }
}

TEMPLATE_TEST_CASE("LanguageEdit: parts added, listed, and combined with nodes of the object",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text  = "ebg 1\nbody = box((0, 0, 0), (2, 2, 2))\nobject body\n";
  const auto        model = Language::parse<T>(text, "test.ebg", pool);

  // A part: a value the object does not use.
  const std::string withPart = appliedAndRead<T>(text, one(Language::addValue(model, "sphere((2, 2, 2), 1)", "ball")));

  CHECK(withPart == "ebg 1\nbody = box((0, 0, 0), (2, 2, 2))\nball = sphere((2, 2, 2), 1)\nobject body\n");
  CHECK_FALSE(Language::addValue(model, "sphere((2, 2, 2), 1)", "body").has_value());

  const auto parts = Language::parse<T>(withPart, "test.ebg", pool);

  CHECK(Language::unusedValues(parts) == std::vector<std::string>{"ball"});
  CHECK(Language::unusedValues(model).empty());

  // The object and a part: the object becomes the combination; named, it is a value.
  CHECK(appliedAndRead<T>(withPart, Language::combine(parts, {0}, {"ball"}, "union", "", {}).m_edits) ==
        "ebg 1\nbody = box((0, 0, 0), (2, 2, 2))\nball = sphere((2, 2, 2), 1)\nobject union(body, ball)\n");
  CHECK(appliedAndRead<T>(withPart, Language::combine(parts, {0}, {"ball"}, "difference", "cut", {}).m_edits) ==
        "ebg 1\nbody = box((0, 0, 0), (2, 2, 2))\nball = sphere((2, 2, 2), 1)\ncut = difference(body, ball)\nobject "
        "cut\n");

  // Parts only: a new value, named after the operation when no name is given.
  CHECK(appliedAndRead<T>(withPart, Language::combine(parts, {}, {"body", "ball"}, "intersection", "", {}).m_edits) ==
        "ebg 1\nbody = box((0, 0, 0), (2, 2, 2))\nball = sphere((2, 2, 2), 1)\nintersection1 = intersection(body, "
        "ball)\nobject body\n");

  // Refused: one shape, not a combination, not a part, a name taken.
  CHECK_FALSE(Language::combine(parts, {0}, {}, "union", "", {}).m_refusal.empty());
  CHECK_FALSE(Language::combine(parts, {0}, {"ball"}, "translate", "", {}).m_refusal.empty());
  CHECK_FALSE(Language::combine(parts, {0}, {"nothing"}, "union", "", {}).m_refusal.empty());
  CHECK_FALSE(Language::combine(parts, {0}, {"ball"}, "union", "body", {}).m_refusal.empty());

  // Two operands of a union: the first becomes the combination, the other leaves; a union left with one becomes it.
  {
    const std::string three =
      "ebg 1\nobject union(sphere((0, 0, 0), 1), box((0, 0, 0), (1, 1, 1)), sphere((3, 0, 0), 1))\n";
    const auto m = Language::parse<T>(three, "test.ebg", pool);

    CHECK(
      appliedAndRead<T>(
        three,
        Language::combine(m, {leafNode(m, 0), leafNode(m, 2)}, {}, "smooth_union", "", {{"smooth", "0.2"}}).m_edits) ==
      "ebg 1\nobject union(smooth_union(sphere((0, 0, 0), 1), sphere((3, 0, 0), 1), smooth = 0.2), box((0, 0, 0), "
      "(1, 1, 1)))\n");

    const std::string two = "ebg 1\nobject union(sphere((0, 0, 0), 1), box((0, 0, 0), (1, 1, 1)))\n";
    const auto        m2  = Language::parse<T>(two, "test.ebg", pool);

    CHECK(appliedAndRead<T>(
            two, Language::combine(m2, {leafNode(m2, 1), leafNode(m2, 0)}, {}, "difference", "", {}).m_edits) ==
          "ebg 1\nobject difference(box((0, 0, 0), (1, 1, 1)), sphere((0, 0, 0), 1))\n");

    // A node under another one given.
    CHECK_FALSE(Language::combine(m2, {0, leafNode(m2, 0)}, {}, "union", "", {}).m_refusal.empty());
  }
}

TEMPLATE_TEST_CASE("LanguageEdit: nodes reordered, moved between combinations and overlays, and refused moves",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  {
    const std::string text  = "ebg 1\nb = box((0, 0, 0), (1, 1, 1))\nobject union(sphere((0, 0, 0), 1), b, "
                              "intersection(sphere((5, 0, 0), 1), box((4, 0, 0), (6, 1, 1))))\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    const uint32_t ball   = leafNode(model, 0);
    const uint32_t named  = leafNode(model, 1);
    const uint32_t inner  = parentOf(model, leafNode(model, 2));
    const uint32_t corner = leafNode(model, 3);

    // Reordered within its union; back where it is, nothing.
    CHECK(appliedAndRead<T>(text, Language::moveNode(model, ball, 0, 2).m_edits) ==
          "ebg 1\nb = box((0, 0, 0), (1, 1, 1))\nobject union(b, intersection(sphere((5, 0, 0), 1), box((4, 0, 0), (6, "
          "1, 1))), sphere((0, 0, 0), 1))\n");
    CHECK(Language::moveNode(model, ball, 0, 0).m_edits.empty());

    // A named value moves its name, into the intersection.
    CHECK(appliedAndRead<T>(text, Language::moveNode(model, named, inner, 99).m_edits) ==
          "ebg 1\nb = box((0, 0, 0), (1, 1, 1))\nobject union(sphere((0, 0, 0), 1), intersection(sphere((5, 0, 0), 1), "
          "box((4, 0, 0), (6, 1, 1)), b))\n");

    // Out of the intersection, which is left with one shape and becomes it.
    CHECK(appliedAndRead<T>(text, Language::moveNode(model, corner, 0, 0).m_edits) ==
          "ebg 1\nb = box((0, 0, 0), (1, 1, 1))\nobject union(box((4, 0, 0), (6, 1, 1)), sphere((0, 0, 0), 1), b, "
          "sphere((5, 0, 0), 1))\n");

    // Refused: the object, into itself, into a shape.
    CHECK_FALSE(Language::moveNode(model, 0, 0, 0).m_refusal.empty());
    CHECK_FALSE(Language::moveNode(model, inner, inner, 0).m_refusal.empty());
    CHECK_FALSE(Language::moveNode(model, ball, named, 0).m_refusal.empty());
  }
  {
    // Reordered, each operand keeps its comments: the lines above it and the one ending its line.
    const std::string text  = "ebg 1\nobject union(\n  # first\n  sphere((0, 0, 0), 1),  # A\n  box((2, 0, 0), (3, 1, "
                              "1)),  # B\n  sphere((5, 0, 0), 1)  # C\n)\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    CHECK(appliedAndRead<T>(text, Language::moveNode(model, leafNode(model, 0), 0, 2).m_edits) ==
          "ebg 1\nobject union(\n  box((2, 0, 0), (3, 1, 1)),  # B\n  sphere((5, 0, 0), 1),  # C\n  # first\n  "
          "sphere((0, 0, 0), 1)  # A\n)\n");
  }
  {
    // A keyed argument written between the operands is written once, after them.
    const std::string text  = "ebg 1\nobject smooth_union(sphere((0, 0, 0), 1), smooth = 0.1, sphere((3, 0, 0), 1), "
                              "sphere((6, 0, 0), 1))\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    CHECK(appliedAndRead<T>(text, Language::moveNode(model, leafNode(model, 2), 0, 0).m_edits) ==
          "ebg 1\nobject smooth_union(sphere((6, 0, 0), 1), sphere((0, 0, 0), 1), sphere((3, 0, 0), 1), smooth = "
          "0.1)\n");
  }
  {
    const std::string text  = "ebg 1\nobject difference(box((0, 0, 0), (2, 2, 2)), sphere((0, 0, 0), 1), sphere((2, 0, "
                              "0), 1))\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    CHECK_FALSE(Language::moveNode(model, leafNode(model, 0), 0, 2).m_refusal.empty());
    CHECK_FALSE(Language::moveNode(model, leafNode(model, 2), 0, 0).m_refusal.empty());
    CHECK(appliedAndRead<T>(text, Language::moveNode(model, leafNode(model, 2), 0, 1).m_edits) ==
          "ebg 1\nobject difference(box((0, 0, 0), (2, 2, 2)), sphere((2, 0, 0), 1), sphere((0, 0, 0), 1))\n");
  }
  {
    const std::string text  = "ebg 1\nwheel = sphere((0, 0, 0), 1)\nobject overlay {\n  region a = union(wheel, "
                              "box((3, 0, 0), (4, 1, 1)))\n  region b = sphere((9, 0, 0), 1)\n}\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    // Into the overlay: a region named after its value; out of it, a region's shape.
    CHECK(appliedAndRead<T>(text, Language::moveNode(model, leafNode(model, 0), 0, 99).m_edits) ==
          "ebg 1\nwheel = sphere((0, 0, 0), 1)\nobject overlay {\n  region a = box((3, 0, 0), (4, 1, 1))\n  region b = "
          "sphere((9, 0, 0), 1)\n  region wheel = wheel\n}\n");
    CHECK(appliedAndRead<T>(
            text, Language::moveNode(model, leafNode(model, 2), parentOf(model, leafNode(model, 0)), 0).m_edits) ==
          "ebg 1\nwheel = sphere((0, 0, 0), 1)\nobject overlay {\n  region a = union(sphere((9, 0, 0), 1), wheel, "
          "box((3, 0, 0), (4, 1, 1)))\n}\n");

    // Regions reordered.
    CHECK(appliedAndRead<T>(text, Language::moveNode(model, leafNode(model, 2), 0, 0).m_edits) ==
          "ebg 1\nwheel = sphere((0, 0, 0), 1)\nobject overlay {\n  region b = sphere((9, 0, 0), 1)\n  region a = "
          "union(wheel, box((3, 0, 0), (4, 1, 1)))\n}\n");
  }
  {
    // Regions reordered with their comments.
    const std::string text = "ebg 1\nobject overlay {\n  # the first\n  region a = sphere((0, 0, 0), 1)  # A\n  region "
                             "b = sphere((3, 0, 0), 1)  # B\n}\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    CHECK(appliedAndRead<T>(text, Language::moveNode(model, leafNode(model, 1), 0, 0).m_edits) ==
          "ebg 1\nobject overlay {\n  region b = sphere((3, 0, 0), 1)  # B\n  # the first\n  region a = sphere((0, 0, "
          "0), 1)  # A\n}\n");
  }
  {
    // A value used where it is not yet defined is moved up, with the values it reads that are defined there too.
    const std::string text = "ebg 1\nu = union(sphere((0, 0, 0), 1), box((0, 0, 0), (1, 1, 1)))\nr = sphere((5, 0, 0), "
                             "1)\nlate = translate(r, (1, 0, 0))\nobject union(u, late)\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    CHECK(appliedAndRead<T>(
            text,
            Language::moveNode(model, parentOf(model, leafNode(model, 2)), parentOf(model, leafNode(model, 0)), 0)
              .m_edits) ==
          "ebg 1\nr = sphere((5, 0, 0), 1)\nlate = translate(r, (1, 0, 0))\nu = union(late, sphere((0, 0, 0), 1), "
          "box((0, 0, 0), (1, 1, 1)))\nobject u\n");

    // A param is not moved.
    const std::string withParam = "ebg 1\nu = union(sphere((0, 0, 0), 1), box((0, 0, 0), (1, 1, 1)))\nparam s = "
                                  "1\nobject union(u, sphere((5, 0, 0), s))\n";
    const auto        m         = Language::parse<T>(withParam, "test.ebg", pool);

    CHECK_THAT(Language::moveNode(m, leafNode(m, 2), parentOf(m, leafNode(m, 0)), 0).m_refusal,
               Catch::Matchers::ContainsSubstring("used before it is defined"));
  }
}

TEMPLATE_TEST_CASE("LanguageEdit: shapes combined into a combination given, with the values they read moved up",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  {
    // A union given takes the other shapes, where its value is defined; the name given is not used.
    const std::string text  = "ebg 1\nball = sphere((0, 0, 0), 1)\nlid = box((0, 0, 0), (1, 1, 1))\nu1 = "
                              "union(sphere((3, 0, 0), 1), sphere((4, 0, 0), 1))\nobject union(ball, lid, u1)\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);
    const uint32_t    ball  = leafNode(model, 0);
    const uint32_t    u1    = parentOf(model, leafNode(model, 2));

    CHECK(appliedAndRead<T>(text, Language::combine(model, {ball, u1}, {}, "union", "ignored", {}).m_edits) ==
          "ebg 1\nball = sphere((0, 0, 0), 1)\nlid = box((0, 0, 0), (1, 1, 1))\nu1 = union(sphere((3, 0, 0), 1), "
          "sphere((4, 0, 0), 1), ball)\nobject union(lid, u1)\n");

    // Not a union: an intersection of the two, where the first is.
    CHECK(appliedAndRead<T>(text, Language::combine(model, {ball, u1}, {}, "intersection", "", {}).m_edits) ==
          "ebg 1\nball = sphere((0, 0, 0), 1)\nlid = box((0, 0, 0), (1, 1, 1))\nu1 = union(sphere((3, 0, 0), 1), "
          "sphere((4, 0, 0), 1))\nobject union(intersection(ball, u1), lid)\n");
  }
  {
    // A shape defined after the union it joins is moved up; the object left with one shape becomes it.
    const std::string text  = "ebg 1\nu1 = union(sphere((3, 0, 0), 1), sphere((4, 0, 0), 1))\nball = sphere((0, 0, 0), "
                              "1)\nobject union(u1, ball)\n";
    const auto        model = Language::parse<T>(text, "test.ebg", pool);

    CHECK(appliedAndRead<T>(
            text,
            Language::combine(model, {leafNode(model, 2), parentOf(model, leafNode(model, 0))}, {}, "union", "", {})
              .m_edits) ==
          "ebg 1\nball = sphere((0, 0, 0), 1)\nu1 = union(sphere((3, 0, 0), 1), sphere((4, 0, 0), 1), ball)\nobject "
          "u1\n");
  }
  {
    // A smooth union takes others only with the same radius.
    const std::string text   = "ebg 1\nobject union(smooth_union(sphere((0, 0, 0), 1), sphere((1, 0, 0), 1), smooth = "
                               "0.2), box((0, 0, 0), (1, 1, 1)))\n";
    const auto        model  = Language::parse<T>(text, "test.ebg", pool);
    const uint32_t    smooth = parentOf(model, leafNode(model, 0));
    const uint32_t    box    = leafNode(model, 2);

    CHECK(appliedAndRead<T>(
            text, Language::combine(model, {smooth, box}, {}, "smooth_union", "", {{"smooth", "0.2"}}).m_edits) ==
          "ebg 1\nobject smooth_union(sphere((0, 0, 0), 1), sphere((1, 0, 0), 1), box((0, 0, 0), (1, 1, 1)), smooth = "
          "0.2)\n");
    CHECK(appliedAndRead<T>(
            text, Language::combine(model, {smooth, box}, {}, "smooth_union", "", {{"smooth", "0.3"}}).m_edits) ==
          "ebg 1\nobject smooth_union(smooth_union(sphere((0, 0, 0), 1), sphere((1, 0, 0), 1), smooth = 0.2), box((0, "
          "0, 0), (1, 1, 1)), smooth = 0.3)\n");
  }
  {
    // A difference first takes the others away too; given second, it is an operand of a new one.
    const std::string text =
      "ebg 1\nobject union(difference(box((0, 0, 0), (2, 2, 2)), sphere((0, 0, 0), 1)), sphere((2, 2, 2), 1))\n";
    const auto     model = Language::parse<T>(text, "test.ebg", pool);
    const uint32_t cut   = parentOf(model, leafNode(model, 0));
    const uint32_t ball  = leafNode(model, 2);

    CHECK(appliedAndRead<T>(text, Language::combine(model, {cut, ball}, {}, "difference", "", {}).m_edits) ==
          "ebg 1\nobject difference(box((0, 0, 0), (2, 2, 2)), sphere((0, 0, 0), 1), sphere((2, 2, 2), 1))\n");
    CHECK(appliedAndRead<T>(text, Language::combine(model, {ball, cut}, {}, "difference", "", {}).m_edits) ==
          "ebg 1\nobject difference(sphere((2, 2, 2), 1), difference(box((0, 0, 0), (2, 2, 2)), sphere((0, 0, 0), "
          "1)))\n");
  }
}

TEMPLATE_TEST_CASE("LanguageEdit: an operation taken away, keeping what it holds in its place",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const auto unwrapped = [&](const std::string& a_text, const auto& a_node) {
    const auto     model = Language::parse<T>(a_text, "test.ebg", pool);
    const uint32_t node  = a_node(model);

    return appliedAndRead<T>(a_text, Language::unwrap(model, node).m_edits);
  };
  const auto refusal = [&](const std::string& a_text, const auto& a_node) {
    const auto model = Language::parse<T>(a_text, "test.ebg", pool);

    return Language::unwrap(model, a_node(model)).m_refusal;
  };
  const auto firstParent = [](const auto& a_model) { return parentOf(a_model, leafNode(a_model, 0)); };

  // A move: its shape in its place; a named one, where its value is defined.
  CHECK(unwrapped("ebg 1\nobject union(translate(sphere((0, 0, 0), 1), (1, 0, 0)), box((0, 0, 0), (1, 1, 1)))\n",
                  firstParent) == "ebg 1\nobject union(sphere((0, 0, 0), 1), box((0, 0, 0), (1, 1, 1)))\n");
  CHECK(unwrapped("ebg 1\nball = sphere((0, 0, 0), 1)\nmoved = translate(ball, (1, 0, 0))\nobject union(moved, "
                  "box((0, 0, 0), (1, 1, 1)))\n",
                  firstParent) ==
        "ebg 1\nball = sphere((0, 0, 0), 1)\nmoved = ball\nobject union(moved, box((0, 0, 0), (1, 1, 1)))\n");

  // A named union in the scene: its operands become bodies; its value stays defined.
  const std::string scene = "ebg 1\nball = sphere((0, 0, 0), 1)\nlid = box((0, 0, 0), (1, 1, 1))\nu1 = union(ball, "
                            "lid)\ncyl = cylinder((0, 0, 0), (0, 1, 0), 1)\nobject union(u1, cyl)\n";

  CHECK(unwrapped(scene, firstParent) == "ebg 1\nball = sphere((0, 0, 0), 1)\nlid = box((0, 0, 0), (1, 1, "
                                         "1))\nu1 = union(ball, lid)\ncyl = cylinder((0, 0, 0), (0, 1, 0), "
                                         "1)\nobject union(ball, lid, cyl)\n");

  // The object, a smooth union: its keyed radius goes with it, its operands a plain union.
  CHECK(unwrapped("ebg 1\nobject smooth_union(sphere((0, 0, 0), 1), sphere((1, 0, 0), 1), smooth = 0.2)\n",
                  [](const auto&) { return 0U; }) ==
        "ebg 1\nobject union(sphere((0, 0, 0), 1), sphere((1, 0, 0), 1))\n");

  // The object, a difference: a union of its operands.
  CHECK(unwrapped("ebg 1\nobject difference(box((0, 0, 0), (2, 2, 2)), sphere((0, 0, 0), 1))\n", [](const auto&) {
          return 0U;
        }) == "ebg 1\nobject union(box((0, 0, 0), (2, 2, 2)), sphere((0, 0, 0), 1))\n");

  // In an overlay: the first in the region, the others regions after it.
  CHECK(
    unwrapped("ebg 1\nobject overlay {\n  region a = union(sphere((0, 0, 0), 1), box((2, 0, 0), (3, 1, 1))) "
              "material steel\n}\nmaterial steel\n",
              firstParent) ==
    "ebg 1\nobject overlay {\n  region a = sphere((0, 0, 0), 1) material steel\n  region region1 = box((2, 0, 0), (3, "
    "1, 1))\n}\nmaterial steel\n");

  // Refused: the scene's union, a shape, a union a move holds, a difference's first operand of several.
  CHECK_FALSE(refusal(scene, [](const auto&) { return 0U; }).empty());
  CHECK_FALSE(refusal(scene, [](const auto& a_model) { return leafNode(a_model, 0); }).empty());
  CHECK_FALSE(
    refusal("ebg 1\nobject translate(union(sphere((0, 0, 0), 1), box((0, 0, 0), (1, 1, 1))), (1, 0, 0))\n", firstParent)
      .empty());
  CHECK_FALSE(refusal("ebg 1\nobject difference(union(sphere((0, 0, 0), 1), box((0, 0, 0), (1, 1, 1))), sphere((3, 0, "
                      "0), 1))\n",
                      firstParent)
                .empty());
}

TEMPLATE_TEST_CASE("LanguageEdit: materials added and given to regions, properties set, and labels renamed",
                   "[LanguageEdit]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  Pool pool(hostMemoryResource());

  const std::string text  = "ebg 1\nball = sphere((0, 0, 0), 1)\nball.label(\"skin\")\nobject overlay {\n  region a = "
                            "ball\n  region b = box((2, 0, 0), (3, 1, 1)) material steel\n}\nmaterial steel { density = "
                            "7850 }\ndomain d {\n  subdomain s = a {\n    k = 1\n  }\n  group g = label(\"skin\")\n}\n";
  const auto        model = Language::parse<T>(text, "test.ebg", pool);

  const auto edited = [&](const std::optional<Language::TextEdit>& a_edit) {
    return appliedAndRead<T>(text, one(a_edit));
  };
  const auto replaced = [&](const std::string& a_from, const std::string& a_to) {
    std::string expected = text;

    expected.replace(expected.find(a_from), a_from.size(), a_to);

    return expected;
  };

  // A material: after the last one; refused when taken or not a name, or a key not a property's name.
  CHECK(edited(Language::addMaterial(model, "air", {{"density", "1.2"}, {"color", "(1, 1, 1)"}})) ==
        replaced("7850 }\n", "7850 }\nmaterial air { density = 1.2, color = (1, 1, 1) }\n"));
  CHECK(edited(Language::addMaterial(model, "air", {})) == replaced("7850 }\n", "7850 }\nmaterial air\n"));
  CHECK_FALSE(Language::addMaterial(model, "steel", {}).has_value());
  CHECK_FALSE(Language::addMaterial(model, "2x", {}).has_value());
  CHECK_FALSE(Language::addMaterial(model, "air", {{"bad key", "1"}}).has_value());
  CHECK_FALSE(Language::addMaterial(model, "air", {{"density", "1 }"}}).has_value());

  // With no material yet: before the object.
  {
    const std::string bare = "ebg 1\nobject sphere((0, 0, 0), 1)\n";
    const auto        m    = Language::parse<T>(bare, "test.ebg", pool);

    CHECK(appliedAndRead<T>(bare, one(Language::addMaterial(m, "air", {}))) ==
          "ebg 1\nmaterial air\n\nobject sphere((0, 0, 0), 1)\n");
  }

  // A region's material: written, replaced, taken away; refused for no such region, or no change.
  CHECK(edited(Language::setMaterial(model, "a", "steel")) ==
        replaced("region a = ball", "region a = ball material steel"));
  CHECK(edited(Language::setMaterial(model, "b", "copper")) == replaced("material steel\n}", "material copper\n}"));
  CHECK(edited(Language::setMaterial(model, "b", "")) == replaced(" material steel\n}", "\n}"));
  CHECK_FALSE(Language::setMaterial(model, "nowhere", "steel").has_value());
  CHECK_FALSE(Language::setMaterial(model, "b", "steel").has_value());

  using Language::PropertyOf;

  // A property: replaced, added as the others are separated, taken out (the braces with the last one).
  CHECK(edited(Language::setProperty(model, PropertyOf::Material, "", "steel", "density", "8000")) ==
        replaced("density = 7850", "density = 8000"));
  CHECK(edited(Language::setProperty(model, PropertyOf::Material, "", "steel", "conductivity", "45")) ==
        replaced("density = 7850", "density = 7850, conductivity = 45"));
  CHECK(edited(Language::setProperty(model, PropertyOf::Material, "", "steel", "density", "")) ==
        replaced("material steel { density = 7850 }", "material steel"));
  CHECK(edited(Language::setProperty(model, PropertyOf::Subdomain, "d", "s", "c", "2")) ==
        replaced("    k = 1\n", "    k = 1\n    c = 2\n"));
  CHECK(edited(Language::setProperty(model, PropertyOf::SurfaceGroup, "d", "g", "temperature", "300")) ==
        replaced("label(\"skin\")\n}", "label(\"skin\") { temperature = 300 }\n}"));
  CHECK_FALSE(Language::setProperty(model, PropertyOf::Material, "", "steel", "absent", "").has_value());
  CHECK_FALSE(Language::setProperty(model, PropertyOf::Material, "", "steel", "density", "1 }").has_value());
  CHECK_FALSE(Language::setProperty(model, PropertyOf::Material, "", "steel", "density", "1\n2").has_value());
  CHECK_FALSE(Language::setProperty(model, PropertyOf::Material, "", "steel", "name", "\"open").has_value());
  CHECK_FALSE(Language::setProperty(model, PropertyOf::Material, "", "copper", "density", "1").has_value());
  CHECK_FALSE(Language::setProperty(model, PropertyOf::SurfaceGroup, "other", "g", "t", "1").has_value());

  // A label: in the label statement and the selector.
  CHECK(appliedAndRead<T>(text, Language::rename(model, Language::NameKind::Label, "skin", "hull")) ==
        replaced("ball.label(\"skin\")", "ball.label(\"hull\")").replace(text.find("group g = label") + 17, 4, "hull"));
  CHECK(Language::rename(model, Language::NameKind::Label, "skin", "with \"quote").empty());
  CHECK(Language::rename(model, Language::NameKind::Label, "nothing", "hull").empty());
}

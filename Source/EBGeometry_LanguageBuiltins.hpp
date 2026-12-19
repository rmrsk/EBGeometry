// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_LanguageBuiltins.hpp
 * @brief  The .ebg language's built-in shapes and operations, and the arguments each takes.
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_LANGUAGEBUILTINS_HPP
#define EBGEOMETRY_LANGUAGEBUILTINS_HPP

// Std includes
#include <cstdint>
#include <string_view>
#include <vector>

// Our includes
#include "EBGeometry_Macros.hpp"

namespace EBGeometry {
namespace Language {

/**
 * @brief What an argument of a built-in must be.
 */
enum class ArgKind : uint8_t
{
  Number,       ///< A number.
  Vector,       ///< A vector, (x, y, z).
  String,       ///< A string.
  Bool,         ///< true or false.
  Shape,        ///< A shape.
  Axis,         ///< "x", "y" or "z".
  AxisOrVector, ///< An axis or a vector.
  Count,        ///< A whole number, 0 or more.
  Profile,      ///< A profile, from profile(...).
  Shapes        ///< The remaining positional arguments, each a shape (or a list of shapes).
};

/**
 * @brief What a built-in makes or does: how a menu of them is grouped.
 */
enum class BuiltinKind : uint8_t
{
  Shape,       ///< An analytic shape (a revolved or extruded profile included).
  Mesh,        ///< A shape read from a file: a mesh, a list of them, or a cloud of spheres.
  Profile,     ///< A profile, or one of its curved edges.
  Combination, ///< Shapes combined: a union, an intersection, a difference.
  Transform,   ///< A shape moved: translated, rotated, scaled, reflected.
  Modifier,    ///< A shape changed: complemented, offset, hollowed, elongated, blurred, repeated.
  Label        ///< Names for a shape's surfaces.
};

/**
 * @brief An argument of a built-in: its name (its keyword), its kind, and whether it may be left out.
 */
struct ArgSpec
{
  /**
   * @brief The name, which is also the argument's keyword.
   */
  const char* m_name;

  /**
   * @brief The kind.
   */
  ArgKind m_kind;

  /**
   * @brief Whether it may be left out.
   */
  bool m_optional = false;
};

/**
 * @brief A built-in shape or operation: its name, its kind and its arguments in order.
 * @details A call gives the arguments in this order, or by name (`radius = 1`), and leaves out only the optional
 * ones; a Shapes argument takes the positional arguments that remain. profile(...), its edges arc(...), quad(...) and
 * cubic(...), and label(...) are read by rules of their own (a start point and edges; a shape, then a name and
 * `part = name` pairs), stated in the language reference: their m_args is empty.
 */
struct BuiltinSpec
{
  /**
   * @brief The name, as a call writes it.
   */
  const char* m_name;

  /**
   * @brief What it makes or does.
   */
  BuiltinKind m_kind;

  /**
   * @brief Its arguments, in order.
   */
  std::vector<ArgSpec> m_args;
};

/**
 * @brief Every built-in, the shapes first and then the operations, in the order the language reference lists them.
 * @details The one table the reader checks a call's arguments against. Host only.
 * @return The built-ins.
 */
[[nodiscard]] EBGEOMETRY_HOST
inline const std::vector<BuiltinSpec>&
builtins();

/**
 * @brief A built-in by name.
 * @param[in] a_name The name.
 * @return It, or nullptr for a name that is not a built-in.
 */
[[nodiscard]] EBGEOMETRY_HOST
inline const BuiltinSpec*
builtin(std::string_view a_name) noexcept;

// ---------------------------------------------------------------------------------------------------------------------
// Implementation
// ---------------------------------------------------------------------------------------------------------------------

inline const std::vector<BuiltinSpec>&
builtins()
{
  using K = ArgKind;
  using B = BuiltinKind;

  // The sphere and the Platonic solids take the same arguments.
  static const std::vector<ArgSpec> centerRadius{{"center", K::Vector}, {"radius", K::Number}};

  static const std::vector<BuiltinSpec> table{
    {"plane", B::Shape, {{"point", K::Vector}, {"normal", K::Vector}}},
    {"sphere", B::Shape, centerRadius},
    {"box", B::Shape, {{"lo_corner", K::Vector}, {"hi_corner", K::Vector}}},
    {"torus", B::Shape, {{"center", K::Vector}, {"major_radius", K::Number}, {"minor_radius", K::Number}}},
    {"cylinder", B::Shape, {{"center1", K::Vector}, {"center2", K::Vector}, {"radius", K::Number}}},
    {"infinite_cylinder", B::Shape, {{"center", K::Vector}, {"radius", K::Number}, {"axis", K::Axis}}},
    {"capsule", B::Shape, {{"tip1", K::Vector}, {"tip2", K::Vector}, {"radius", K::Number}}},
    {"infinite_cone", B::Shape, {{"tip", K::Vector}, {"angle", K::Number}}},
    {"cone", B::Shape, {{"tip", K::Vector}, {"height", K::Number}, {"angle", K::Number}}},
    {"rounded_box", B::Shape, {{"center", K::Vector}, {"size", K::Vector}, {"curvature", K::Number}}},
    {"perlin",
     B::Shape,
     {{"noise_amplitude", K::Number},
      {"noise_frequency", K::Vector},
      {"noise_persistence", K::Number},
      {"noise_octaves", K::Count}}},
    {"rounded_cylinder",
     B::Shape,
     {{"center", K::Vector}, {"radius", K::Number}, {"curvature", K::Number}, {"height", K::Number}}},
    {"ellipsoid", B::Shape, {{"center", K::Vector}, {"radii", K::Vector}}},
    {"capped_cone",
     B::Shape,
     {{"center1", K::Vector}, {"center2", K::Vector}, {"radius1", K::Number}, {"radius2", K::Number}}},
    {"round_cone",
     B::Shape,
     {{"center1", K::Vector}, {"center2", K::Vector}, {"radius1", K::Number}, {"radius2", K::Number}}},
    {"polygon_prism",
     B::Shape,
     {{"center1", K::Vector},
      {"center2", K::Vector},
      {"radius", K::Number},
      {"sides", K::Count},
      {"vertex_direction", K::Vector}}},
    {"tube",
     B::Shape,
     {{"center1", K::Vector}, {"center2", K::Vector}, {"inner_radius", K::Number}, {"outer_radius", K::Number}}},
    {"capped_torus",
     B::Shape,
     {{"center", K::Vector}, {"major_radius", K::Number}, {"minor_radius", K::Number}, {"angle", K::Number}}},
    {"cut_sphere", B::Shape, {{"center", K::Vector}, {"radius", K::Number}, {"height", K::Number}}},
    {"cut_hollow_sphere",
     B::Shape,
     {{"center", K::Vector}, {"radius", K::Number}, {"height", K::Number}, {"thickness", K::Number}}},
    {"wedge", B::Shape, {{"tip", K::Vector}, {"angle", K::Number}}},
    {"tetrahedron", B::Shape, centerRadius},
    {"octahedron", B::Shape, centerRadius},
    {"dodecahedron", B::Shape, centerRadius},
    {"icosahedron", B::Shape, centerRadius},
    {"pyramid",
     B::Shape,
     {{"base_center", K::Vector},
      {"apex", K::Vector},
      {"radius", K::Number},
      {"sides", K::Count},
      {"vertex_direction", K::Vector}}},
    {"convex_polyhedron", B::Shape, {{"planes", K::Shapes}}},
    {"box_frame", B::Shape, {{"lo_corner", K::Vector}, {"hi_corner", K::Vector}, {"thickness", K::Number}}},
    {"hyperboloid", B::Shape, {{"center", K::Vector}, {"waist", K::Number}, {"angle", K::Number}}},
    {"hyperboloid_two_sheets", B::Shape, {{"center", K::Vector}, {"tip_distance", K::Number}, {"angle", K::Number}}},
    {"paraboloid", B::Shape, {{"tip", K::Vector}, {"tip_radius", K::Number}}},
    {"superellipsoid",
     B::Shape,
     {{"center", K::Vector}, {"radii", K::Vector}, {"exponent1", K::Number}, {"exponent2", K::Number}}},
    {"solid_angle", B::Shape, {{"center", K::Vector}, {"radius", K::Number}, {"angle", K::Number}}},
    {"vesica", B::Shape, {{"tip1", K::Vector}, {"tip2", K::Vector}, {"radius", K::Number}}},
    {"helix",
     B::Shape,
     {{"center1", K::Vector},
      {"center2", K::Vector},
      {"helix_radius", K::Number},
      {"turns", K::Number},
      {"tube_radius", K::Number},
      {"start_direction", K::Vector}}},
    {"lattice", B::Shape, {{"kind", K::String}, {"cell_size", K::Vector}, {"thickness", K::Number}}},
    {"profile", B::Profile, {}},
    {"arc", B::Profile, {}},
    {"quad", B::Profile, {}},
    {"cubic", B::Profile, {}},
    {"revolve", B::Shape, {{"profile", K::Profile}}},
    {"extrude", B::Shape, {{"profile", K::Profile}, {"height", K::Number}}},
    {"mesh",
     B::Mesh,
     {{"file", K::String},
      {"kind", K::String, true},
      {"groups", K::Bool, true},
      {"on_defect", K::String, true},
      {"parts", K::String, true}}},
    {"meshes",
     B::Mesh,
     {{"pattern", K::String}, {"kind", K::String, true}, {"groups", K::Bool, true}, {"on_defect", K::String, true}}},
    {"spheres", B::Mesh, {{"file", K::String}}},
    {"union", B::Combination, {{"shapes", K::Shapes}, {"weld", K::Number, true}}},
    {"bvh_union", B::Combination, {{"shapes", K::Shapes}, {"weld", K::Number, true}}},
    {"smooth_union",
     B::Combination,
     {{"shapes", K::Shapes}, {"smooth", K::Number}, {"blend", K::String, true}, {"bvh", K::Bool, true}}},
    {"intersection", B::Combination, {{"shapes", K::Shapes}}},
    {"smooth_intersection", B::Combination, {{"shapes", K::Shapes}, {"smooth", K::Number}, {"blend", K::String, true}}},
    {"difference", B::Combination, {{"a", K::Shape}, {"shapes", K::Shapes}}},
    {"bvh_difference", B::Combination, {{"a", K::Shape}, {"shapes", K::Shapes}}},
    {"smooth_difference",
     B::Combination,
     {{"a", K::Shape}, {"shapes", K::Shapes}, {"smooth", K::Number}, {"blend", K::String, true}}},
    {"complement", B::Modifier, {{"a", K::Shape}}},
    {"translate", B::Transform, {{"a", K::Shape}, {"shift", K::Vector}}},
    {"rotate", B::Transform, {{"a", K::Shape}, {"degrees", K::Number}, {"axis", K::AxisOrVector}}},
    {"scale", B::Transform, {{"a", K::Shape}, {"factor", K::Number}}},
    {"reflect", B::Transform, {{"a", K::Shape}, {"axis", K::Axis}}},
    {"offset", B::Modifier, {{"a", K::Shape}, {"offset", K::Number}}},
    {"annular", B::Modifier, {{"a", K::Shape}, {"delta", K::Number}}},
    {"elongate", B::Modifier, {{"a", K::Shape}, {"elongation", K::Vector}}},
    {"blur", B::Modifier, {{"a", K::Shape}, {"blur", K::Number}, {"alpha", K::Number, true}}},
    {"mollify", B::Modifier, {{"a", K::Shape}, {"dist", K::Number}, {"samples", K::Count}}},
    {"repeat",
     B::Modifier,
     {{"a", K::Shape}, {"period", K::Vector}, {"repeat_lo", K::Vector}, {"repeat_hi", K::Vector}}},
    {"label", B::Label, {}}};

  return table;
}

inline const BuiltinSpec*
builtin(std::string_view a_name) noexcept
{
  for (const BuiltinSpec& spec : builtins()) {
    if (a_name == spec.m_name) {
      return &spec;
    }
  }

  return nullptr;
}

} // namespace Language
} // namespace EBGeometry

#endif

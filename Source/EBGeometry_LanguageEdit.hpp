// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_LanguageEdit.hpp
 * @brief  Edits of a model's text: a param's value, a call's argument, a shape added, a node wrapped in an operation or
 *         taken out, a name changed. What a modeler builds a model with. Opt-in: EBGeometry.hpp does not include it.
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_LANGUAGEEDIT_HPP
#define EBGEOMETRY_LANGUAGEEDIT_HPP

// Std includes
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// Our includes
#include "EBGeometry_Language.hpp"

namespace EBGeometry {
namespace Language {

/**
 * @brief No node: for addShape(), the object's top level.
 */
inline constexpr uint32_t NoNode = 0xFFFFFFFFU;

/**
 * @brief An edit of a file's text: bytes [m_begin, m_end) replaced by m_text.
 * @details Nothing is written to disk: the caller applies the edits to the text it holds (or to the file) and reads
 * the model again. The functions returning several edits return them in an order that keeps each one's bytes valid
 * when they are applied one after the other: within a file, the later bytes first.
 */
struct TextEdit
{
  /**
   * @brief The file, as the model names it (Span::m_file).
   */
  std::string m_file;

  /**
   * @brief The first byte replaced.
   */
  uint32_t m_begin = 0;

  /**
   * @brief One past the last byte replaced (m_begin for an insertion).
   */
  uint32_t m_end = 0;

  /**
   * @brief The text put there.
   */
  std::string m_text;
};

/**
 * @brief The call making a node, as the model's text writes it: what setArgument() changes.
 */
struct CallArguments
{
  /**
   * @brief The built-in called.
   */
  std::string m_builtin;

  /**
   * @brief Where the call is written.
   */
  Span m_span;

  /**
   * @brief Each of the built-in's arguments (BuiltinSpec::m_args), in order, as its text gives it; "" for one left out
   * and for a Shapes argument.
   */
  std::vector<std::string> m_values;
};

/**
 * @brief The kinds of name rename() changes.
 */
enum class NameKind : uint8_t
{
  Region,       ///< A region of an overlay.
  Material,     ///< A material.
  SurfaceGroup, ///< A surface group of a domain.
  Param         ///< A param: its statement and every expression reading it.
};

/**
 * @brief A call written canonically: `sphere((0, 0, 0), 1)`, an argument given with a key as `key = value`.
 * @param[in] a_spec The built-in called.
 * @param[in] a_args The arguments in order, each a key ("" for a positional one) and its value as text.
 * @return The call's text.
 */
[[nodiscard]] EBGEOMETRY_HOST
inline std::string
callText(const BuiltinSpec& a_spec, const std::vector<std::pair<std::string, std::string>>& a_args);

/**
 * @brief Change a param's value: the expression of the statement defining it.
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_name  The param.
 * @param[in] a_value Its new value, as text in the language.
 * @return The edit; nothing when no file of the model defines that param.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::optional<TextEdit>
setParam(const Model<T>& a_model, std::string_view a_name, std::string_view a_value);

/**
 * @brief The call making a node and its arguments: the first call of a built-in found from the node's text, through
 * the values it names and the labels put on it (what setArgument() looks in first).
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_node  The node (ExprIndex's numbering).
 * @return The call; nothing when no call of a built-in makes the node.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::optional<CallArguments>
argumentsOf(const Model<T>& a_model, uint32_t a_node);

/**
 * @brief Change an argument of the call making a node, by its name: replaced where it is given (by position or by
 * key), or added as `name = value` when it is left out.
 * @details When the call making the node does not take that argument (a translation of a sphere asked for its
 * radius), the shape the call operates on is looked in, and so on down. A node of a named value changes where the
 * value is defined, so every use of it changes.
 * @tparam T Precision.
 * @param[in] a_model    The model.
 * @param[in] a_node     The node (ExprIndex's numbering).
 * @param[in] a_argument The argument's name (ArgSpec::m_name).
 * @param[in] a_value    Its new value, as text in the language.
 * @return The edit; nothing when no call making the node, or under it, takes the argument.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::optional<TextEdit>
setArgument(const Model<T>& a_model, uint32_t a_node, std::string_view a_argument, std::string_view a_value);

/**
 * @brief Add a shape: `name = call` as a new value, before the statement that uses it and after the values before
 * that, and the name added into a node of the object.
 * @details Into a combination (a union, an intersection, a difference) the name is a new operand; into an overlay, a
 * new region named after it. Into another node, the nearest combination or overlay holding the node takes it. For
 * NoNode, or when nothing holding the node is one, the object's own top level takes it, and an object that is
 * neither becomes `union(object, name)`. In an empty model (Model::hasObject()), the shape becomes the object:
 * `name = call` and `object name` at the end of its file, a_into ignored.
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_call  The shape's call, as text (callText()).
 * @param[in] a_name  Its name: a new value's, and a new region's in an overlay.
 * @param[in] a_into  The node it goes into (ExprIndex's numbering), or NoNode.
 * @return The edits; none when the name is not a name, is reserved, or is already a value's or a region's there.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::vector<TextEdit>
addShape(const Model<T>& a_model, std::string_view a_call, std::string_view a_name, uint32_t a_into);

/**
 * @brief Wrap a node in an operation: the call making it replaced by `operation(call, arguments...)`, so that
 * `translate(nut, (1, 0, 0))` or `difference(body, holes)`.
 * @details A node of a named value is wrapped where the value is defined, so every use of it is.
 * @tparam T Precision.
 * @param[in] a_model     The model.
 * @param[in] a_node      The node (ExprIndex's numbering).
 * @param[in] a_operation The operation's name.
 * @param[in] a_arguments Its other arguments in order, each a key ("" for a positional one) and its value as text.
 * @return The edits; none when no call of the text makes the node.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::vector<TextEdit>
wrap(const Model<T>&                                         a_model,
     uint32_t                                                a_node,
     std::string_view                                        a_operation,
     const std::vector<std::pair<std::string, std::string>>& a_arguments);

/**
 * @brief Take a node out of what holds it: an operand out of a combination (the combination replaced by its other
 * operand when one would be left), a region out of its overlay. A node inside a translation or another operation of
 * one shape is taken out with it.
 * @details The values it used stay defined. The object itself (node 0) is taken out with its statement, leaving the
 * model empty; an overlay's last region takes the overlay with it. A difference's first operand, and an operand of a
 * combination written as a method (`a.union(b)`), are not taken out.
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_node  The node (ExprIndex's numbering).
 * @return The edits; none when the node cannot be taken out.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::vector<TextEdit>
remove(const Model<T>& a_model, uint32_t a_node);

/**
 * @brief Where a value or a param is read: every name of it in the expressions of the model's files (values, the
 * object, label statements, properties, selectors surfaces(name)), its definition left out.
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_name  The value's or param's name.
 * @return The places, in file order.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::vector<Span>
usesOf(const Model<T>& a_model, std::string_view a_name);

/**
 * @brief Add a param, `param name = value`, to the model's own file, in a group (see Param::m_group).
 * @details Into its group's block, after its last param; a group the file has not yet, as a block of its own
 * (`# group` over it) after the last param; the first param, before the first statement and the comments right above
 * it. An empty group is the params with no heading.
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_name  The param's name.
 * @param[in] a_value Its value, as text in the language.
 * @param[in] a_group Its group, "" for none.
 * @return The edit; nothing when the name is not a name, is reserved or is taken, or the group spans lines.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::optional<TextEdit>
addParam(const Model<T>& a_model, std::string_view a_name, std::string_view a_value, std::string_view a_group);

/**
 * @brief Remove a param nothing reads: its statement's line, with the comment ending it.
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_name  The param's name.
 * @return The edit; nothing when no file of the model defines it, or something reads it (usesOf()).
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::optional<TextEdit>
removeParam(const Model<T>& a_model, std::string_view a_name);

/**
 * @brief Make the object's top level regions: `object union(a, b, c)` becomes an overlay with a region for each
 * operand, any other object an overlay with one region. A region is named after the value its operand is (`region a =
 * a`), else the object's name for a single region, else region1, region2, ...
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @return The edit; nothing for an empty model or an object that is an overlay already.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::optional<TextEdit>
makeRegions(const Model<T>& a_model);

/**
 * @brief Rename a region, a material, a surface group or a param wherever the model's files use it as that.
 * @details A region's name in its overlay, the subdomains and the selectors; a material's in its statement, the
 * regions and the selectors; a surface group's in every domain having one of that name, and the couplings; a param's
 * in its statement and wherever it is read (usesOf()). A color in the view block is renamed when no name of another
 * kind is the same. A region and a material of the same name are
 * told apart. Files that include the model are not seen.
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_kind  What is renamed.
 * @param[in] a_from  The name.
 * @param[in] a_to    The new name.
 * @return The edits; none when nothing of that kind has the name, or the new name is not a name, is reserved or is
 * already one of that kind.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::vector<TextEdit>
rename(const Model<T>& a_model, NameKind a_kind, std::string_view a_from, std::string_view a_to);

} // namespace Language
} // namespace EBGeometry

#include "EBGeometry_LanguageEditImplem.hpp"

#endif

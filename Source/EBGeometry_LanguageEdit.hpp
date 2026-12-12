// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_LanguageEdit.hpp
 * @brief  Edits of a model's text: a param's value, a call's argument, a shape added, a node wrapped in an operation,
 *         taken out, moved or combined with others, a name changed, params moved and tidied, materials and properties
 *         set. What a modeler builds a model with. Opt-in: EBGeometry.hpp does not include it.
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
 * @brief The edits of a change that can be refused, and why: a param moved where something reads it before it is
 * defined, a node moved into itself.
 */
struct EditResult
{
  /**
   * @brief The edits, in the order TextEdit describes; none when refused, or when nothing changes.
   */
  std::vector<TextEdit> m_edits;

  /**
   * @brief Why the change is refused, in words; "" when it is not.
   */
  std::string m_refusal;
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
  Param,        ///< A param: its statement and every expression reading it.
  Label         ///< A surface label: in the label statements and calls, the label() selectors and the view's colors.
};

/**
 * @brief What a property belongs to, for setProperty().
 */
enum class PropertyOf : uint8_t
{
  Material,     ///< A material.
  Subdomain,    ///< A subdomain of a domain.
  SurfaceGroup, ///< A surface group of a domain.
  Coupling      ///< A coupling.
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
 * @brief Take several nodes out as one change, each as remove() takes one out.
 * @details A node inside another of the nodes goes with it, and a combination or an overlay all of whose operands or
 * regions are among the nodes goes itself (the whole object, when it comes to that; a difference too, its first operand
 * included, while its first operand with only some of the others is refused). A combination losing all its
 * operands but one is replaced by that one, as with one node. The edits are computed together, so the operands taken
 * from one combination are counted together. Refused, with no edits, when any node is not taken out (see remove()).
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_nodes The nodes (ExprIndex's numbering), in any order.
 * @return The edits, or none and why.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
EditResult
remove(const Model<T>& a_model, const std::vector<uint32_t>& a_nodes);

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
 * @brief Change a param: its name, its value, its group and its description, in one edit of its line.
 * @details A new name is changed wherever the param is read (usesOf()). A new group moves the line to the end of that
 * group's block, or to a block of its own after the last param when the file has none of that group (as addParam()
 * places one); a block the line leaves empty goes with its heading. The description is the comment ending the line.
 * @tparam T Precision.
 * @param[in] a_model       The model.
 * @param[in] a_name        The param.
 * @param[in] a_newName     Its name afterwards (a_name to keep it).
 * @param[in] a_value       Its value, as text in the language.
 * @param[in] a_group       Its group, "" for none.
 * @param[in] a_description Its description, "" for none.
 * @return The edits; refused when no file of the model defines the param, the new name is not a name, is reserved or
 * is taken, a group or a description spans lines, or the line would be read before it is defined, or would read a
 * value defined after it.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
EditResult
editParam(const Model<T>&  a_model,
          std::string_view a_name,
          std::string_view a_newName,
          std::string_view a_value,
          std::string_view a_group,
          std::string_view a_description);

/**
 * @brief Move a param's line into a group: before another param of that group, or at the group's end.
 * @details Into a group the file has not yet, as a block of its own after the last param. A block the line leaves
 * empty goes with its heading.
 * @tparam T Precision.
 * @param[in] a_model  The model.
 * @param[in] a_name   The param.
 * @param[in] a_group  The group, "" for the params with no heading.
 * @param[in] a_before The param of that group it goes before; "" for the group's end.
 * @return The edits; none when it is there already. Refused when no file defines the param, a_before is not a param of
 * that group, or the line would be read before it is defined, or would read a value defined after it.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
EditResult
moveParam(const Model<T>& a_model, std::string_view a_name, std::string_view a_group, std::string_view a_before);

/**
 * @brief Gather the params of the model's own file into one block per group, where the first param block is.
 * @details The groups go in the order they first appear and keep the order of their params; the params with no
 * group are a group like the others. A group that reads a param of a group after it goes after that group. The lines
 * between the param blocks that are not params (values, comments) stay, after the params, in their order.
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @return The edits; none when the params are tidy already. Refused when two groups read each other's params, or a
 * param reads a value written between the param blocks.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
EditResult
tidyParams(const Model<T>& a_model);

/**
 * @brief Move a node: to another place among its combination's operands (or its overlay's regions), or into another
 * combination or overlay.
 * @details The node moves with what holds it up to its combination or overlay, as remove() takes it out (a sphere
 * inside a translation moves with the translation), and a combination left with one operand becomes it. A node of a
 * named value moves only its name. Into an overlay, an operand becomes a region named after its value (else region1,
 * region2, ...); out of an overlay into a combination, a region's shape becomes an operand; a region moved between
 * overlays keeps its name and material.
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_node  The node (ExprIndex's numbering).
 * @param[in] a_into  The combination or overlay it goes into (ExprIndex's numbering): what holds it, to reorder.
 * @param[in] a_index Its place among a_into's operands (regions) afterwards; past the last, at the end.
 * A value the node reads that is defined at or after the statement it goes into is moved up, its statement put before
 * that statement (with the values it reads that are defined there too), unless it is defined in another file or its
 * statement is one the move changes.
 * @return The edits. Refused for the object itself, a node in no combination or overlay, a difference's first operand
 * (or a place before it), a node into itself or a node under it, a target that is neither a combination nor an
 * overlay, a value used where it is not yet defined and that cannot be moved up, and an overlay's last region.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
EditResult
moveNode(const Model<T>& a_model, uint32_t a_node, uint32_t a_into, uint32_t a_index);

/**
 * @brief Add a part: `name = call` as a value the object does not use, after the values before the object's
 * statement. In an empty model (Model::hasObject()), it becomes the object, as addShape() makes it.
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_call  The shape's call, as text (callText()).
 * @param[in] a_name  The value's name.
 * @return The edit; nothing when the name is not a name, is reserved, or is already a value's or a region's.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::optional<TextEdit>
addValue(const Model<T>& a_model, std::string_view a_call, std::string_view a_name);

/**
 * @brief The parts of a model: the values that are shapes, that no node of the object is made from and that no other
 * value reads (a label statement on one does not count).
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @return Their names, in file order.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::vector<std::string>
unusedValues(const Model<T>& a_model);

/**
 * @brief Combine shapes: nodes of the object and parts by name, into `operation(first, others..., parts...,
 * arguments...)`.
 * @details The combination goes where the first node is (node 0: the object becomes the combination); the other
 * nodes are taken out of where they are, as remove() takes them out. With no node, it is a new value (named
 * a_name, else after the operation: union1, union2, ...), placed as addValue() places one. With a name and nodes, it
 * is defined as that value, and the name goes where the first node is.
 *
 * A node that is already a combination of the operation, with the same other arguments (a smooth union with the same
 * radius), takes the other shapes instead: they are added after its operands, where it is (where its value is defined,
 * for a named one), and a_name is ignored. For a difference, only the first node does: the others are added to what it
 * takes away. The first such node given takes them.
 *
 * A value a shape reads that is defined at or after the statement the combination is written in is moved up, its
 * statement put before that statement (with the values it reads that are defined there too), unless it is defined in
 * another file or its statement is one the combination changes.
 * @tparam T Precision.
 * @param[in] a_model     The model.
 * @param[in] a_nodes     The nodes (ExprIndex's numbering), the first where the combination goes.
 * @param[in] a_values    The parts, by name (unusedValues()).
 * @param[in] a_operation The combination's built-in (a union, an intersection, a difference: the first shape is the
 * one the others are taken from).
 * @param[in] a_name      The value it is defined as; "" for none.
 * @param[in] a_arguments Its other arguments in order, each a key ("" for a positional one) and its value as text.
 * @return The edits. Refused when the operation is not a combination, fewer than two shapes are given, a part is not a
 * value, the name is not a name or is taken, a node is under another one given, a node other than the first is the
 * object, a difference's first operand or in no combination or overlay, or a shape would be used where it is not yet
 * defined and cannot be moved up.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
EditResult
combine(const Model<T>&                                         a_model,
        const std::vector<uint32_t>&                            a_nodes,
        const std::vector<std::string>&                         a_values,
        std::string_view                                        a_operation,
        std::string_view                                        a_name,
        const std::vector<std::pair<std::string, std::string>>& a_arguments);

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
 * in its statement and wherever it is read (usesOf()); a surface label's in the label statements and label calls
 * (`.label("inlet")`, `.label(xmin = "inlet")`) and the label() selectors. A color in the view block is renamed when no
 * name of another kind is the same. A region and a material of the same name are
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

/**
 * @brief Take an operation away and keep what it holds, in its place.
 * @details A move or a modifier (translate, rotate, offset, ...) is replaced by its shape, where the operation is
 * written (where its value is defined, for a named one, so every use of it changes). A combination's operands (a
 * union's, an intersection's, a difference's) each take its place among the operands of the combination holding it,
 * where the node is used (a named combination's value stays defined, unused); in an overlay, the first stays in the
 * node's region and the others become regions after it, named after their values (else region1, ...); the object
 * itself, a combination other than the scene's union (a union written in the object statement), becomes a union of
 * them. A value an operand reads that is defined after the statement it goes into is moved up, as combine() moves one.
 * @tparam T Precision.
 * @param[in] a_model The model.
 * @param[in] a_node  The node (ExprIndex's numbering).
 * @return The edits. Refused for a shape (it holds nothing), the scene's union, a combination held by a move or a
 * modifier (which holds one shape), a combination of several operands that is a difference's first operand (the
 * others would be taken from all of them), and an operand reading a value that cannot be moved up.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
EditResult
unwrap(const Model<T>& a_model, uint32_t a_node);

/**
 * @brief Add a material, `material name { key = value, ... }` (no braces without properties): after the last material
 * statement of the model's own file, else before its object statement, else at the file's end.
 * @tparam T Precision.
 * @param[in] a_model      The model.
 * @param[in] a_name       The material's name.
 * @param[in] a_properties Its properties in order, each a key and its value as text in the language.
 * @return The edit; nothing when the name is not a name, is reserved, or is already a material's, a key is not a
 * property's name, or a value is not one expression.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::optional<TextEdit>
addMaterial(const Model<T>&                                         a_model,
            std::string_view                                        a_name,
            const std::vector<std::pair<std::string, std::string>>& a_properties);

/**
 * @brief Set a region's material: `region a = shape material m`, written, replaced, or taken away ("").
 * @details The material need not be declared: the model then reads with the warning a typed one gives.
 * @tparam T Precision.
 * @param[in] a_model    The model.
 * @param[in] a_region   The region's name.
 * @param[in] a_material The material's name; "" for none.
 * @return The edit; nothing when no overlay has the region, the material is not a name, or the region has that
 * material already.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::optional<TextEdit>
setMaterial(const Model<T>& a_model, std::string_view a_region, std::string_view a_material);

/**
 * @brief Set a property, `key = value`, in the braces of a material, a subdomain, a surface group or a coupling:
 * replaced where it is given, added after the others when it is not, or taken out (value "").
 * @details Braces are written after the owner when it has none, and taken away with the last property taken out. A
 * property added is separated from the others as they are (a comma, or a new line).
 * @tparam T Precision.
 * @param[in] a_model  The model.
 * @param[in] a_of     What the property belongs to.
 * @param[in] a_domain The domain of a subdomain or a surface group; ignored for a material and a coupling.
 * @param[in] a_name   The owner's name.
 * @param[in] a_key    The property's name (names joined by dots, as color.inlet).
 * @param[in] a_value  Its value, as text in the language; "" to take it out.
 * @return The edit; nothing when no such owner is found, the key is not a property's name, the value is not one
 * expression, or nothing changes (a property taken out that is not given).
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST
std::optional<TextEdit>
setProperty(const Model<T>&  a_model,
            PropertyOf       a_of,
            std::string_view a_domain,
            std::string_view a_name,
            std::string_view a_key,
            std::string_view a_value);

} // namespace Language
} // namespace EBGeometry

#include "EBGeometry_LanguageEditImplem.hpp"

#endif

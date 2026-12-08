// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_LanguageEditImplem.hpp
 * @brief  Implementation of EBGeometry_LanguageEdit.hpp.
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_LANGUAGEEDITIMPLEM_HPP
#define EBGEOMETRY_LANGUAGEEDITIMPLEM_HPP

// Std includes
#include <algorithm>
#include <cctype>
#include <map>
#include <set>
#include <tuple>

// Our includes
#include "EBGeometry_LanguageEdit.hpp"

namespace EBGeometry {
namespace Language {
namespace LanguageDetail {

/**
 * @brief The edits of a model's text, computed from its parsed files and the call making each node of its object.
 * @details Every edit is found in the syntax the model was read from (Model::sources()): a node's call by where it is
 * written (Model::m_nodeCalls), an argument by binding the call's arguments to its built-in's as the reader does, a
 * named value by its definition. Nothing is checked by reading the result: the caller reads the model again, and an
 * edit that makes it wrong is reported as any error is.
 * @tparam T Precision.
 */
template <class T>
class Editor
{
public:
  using Node     = Syntax::Node;
  using NK       = Syntax::NodeKind;
  using SK       = Syntax::StatementKind;
  using Edits    = std::vector<TextEdit>;
  using Argument = std::pair<std::string, std::string>;

  /**
   * @brief A node of a file's syntax: the file, the statement it is in, and the nodes from the statement's
   * expression down to it.
   */
  struct Found
  {
    const Syntax::File*      m_file      = nullptr;
    const Syntax::Statement* m_statement = nullptr;
    std::vector<const Node*> m_path;

    const Node&
    node() const
    {
      return *m_path.back();
    }
  };

  /**
   * @brief Whether a name can be a new value's or region's: a name of the language, not reserved, not a built-in.
   * @param[in] a_name The name.
   * @return Whether.
   */
  static bool
  isNewName(std::string_view a_name)
  {
    if (a_name.empty() || !(std::isalpha(static_cast<unsigned char>(a_name[0])) != 0 || a_name[0] == '_')) {
      return false;
    }

    for (const char c : a_name) {
      if (std::isalnum(static_cast<unsigned char>(c)) == 0 && c != '_') {
        return false;
      }
    }

    return !Syntax::isReserved(a_name) && Language::builtin(a_name) == nullptr;
  }

  /**
   * @brief A parsed file of the model by its name.
   * @param[in] a_model The model.
   * @param[in] a_name  The file's name (Span::m_file).
   * @return It, or nullptr.
   */
  static const Syntax::File*
  file(const Model<T>& a_model, const std::string& a_name)
  {
    for (const Syntax::File& f : a_model.m_sources) {
      if (f.m_name == a_name) {
        return &f;
      }
    }

    return nullptr;
  }

  /**
   * @brief Where the call making a node is written.
   * @param[in] a_model The model.
   * @param[in] a_node  The node.
   * @return The span, or nullptr for none.
   */
  static const Span*
  callOf(const Model<T>& a_model, const uint32_t a_node)
  {
    return (a_node < a_model.m_nodeCalls.size() && a_model.m_nodeCalls[a_node].m_line != 0)
             ? &a_model.m_nodeCalls[a_node]
             : nullptr;
  }

  /**
   * @brief Whether two spans are the same text.
   */
  static bool
  same(const Span& a_first, const Span& a_second)
  {
    return a_first.m_file == a_second.m_file && a_first.m_begin == a_second.m_begin && a_first.m_end == a_second.m_end;
  }

  /**
   * @brief The nodes from a node down to the call (or overlay) written at a span.
   * @param[in]     a_node The node to look in.
   * @param[in]     a_at   The span.
   * @param[in,out] a_path The nodes, a_node first; left as it was when not found.
   * @return Whether found.
   */
  static bool
  findPath(const Node& a_node, const Span& a_at, std::vector<const Node*>& a_path)
  {
    if (a_at.m_begin < a_node.m_span.m_begin || a_at.m_end > a_node.m_span.m_end) {
      return false;
    }

    a_path.push_back(&a_node);

    const bool call = a_node.m_kind == NK::Call || a_node.m_kind == NK::Method || a_node.m_kind == NK::Overlay;

    if (call && a_node.m_span.m_begin == a_at.m_begin && a_node.m_span.m_end == a_at.m_end) {
      return true;
    }

    for (const Node& child : a_node.m_children) {
      if (findPath(child, a_at, a_path)) {
        return true;
      }
    }

    a_path.pop_back();

    return false;
  }

  /**
   * @brief The call (or overlay) written at a span, in the value or object statement holding it.
   * @param[in] a_model The model.
   * @param[in] a_at    The span.
   * @return It, or nothing.
   */
  static std::optional<Found>
  find(const Model<T>& a_model, const Span& a_at)
  {
    Found found;

    found.m_file = file(a_model, a_at.m_file);

    if (found.m_file == nullptr) {
      return std::nullopt;
    }

    for (const Syntax::Statement& statement : found.m_file->m_statements) {
      if ((statement.m_kind == SK::Value || statement.m_kind == SK::Object) &&
          findPath(statement.m_expr, a_at, found.m_path)) {
        found.m_statement = &statement;

        return found;
      }
    }

    return std::nullopt;
  }

  /**
   * @brief A value's definition, by its name, in any file of the model.
   * @param[in] a_model The model.
   * @param[in] a_name  The name.
   * @return The statement, or nullptr.
   */
  static const Syntax::Statement*
  definition(const Model<T>& a_model, std::string_view a_name)
  {
    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        if (statement.m_kind == SK::Value && statement.m_name == a_name) {
          return &statement;
        }
      }
    }

    return nullptr;
  }

  /**
   * @brief The object statement and its file.
   * @param[in] a_model The model.
   * @return They, or nothing.
   */
  static std::optional<std::pair<const Syntax::File*, const Syntax::Statement*>>
  objectStatement(const Model<T>& a_model)
  {
    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        if (statement.m_kind == SK::Object) {
          return std::make_pair(&f, &statement);
        }
      }
    }

    return std::nullopt;
  }

  /**
   * @brief A span's text.
   */
  static std::string
  text(const Syntax::File& a_file, const Span& a_span)
  {
    return a_file.m_text.substr(a_span.m_begin, a_span.m_end - a_span.m_begin);
  }

  /**
   * @brief The position of a call's closing bracket (or an overlay's closing brace): the last one in its text.
   */
  static uint32_t
  closing(const Syntax::File& a_file, const Node& a_node, const char a_bracket)
  {
    uint32_t at = a_node.m_span.m_end;

    while (at > a_node.m_span.m_begin && a_file.m_text[at - 1] != a_bracket) {
      at--;
    }

    return at > a_node.m_span.m_begin ? at - 1 : a_node.m_span.m_end;
  }

  /**
   * @brief The child of a call given for each argument of its built-in (-1 for one left out), bound as the reader binds
   * them: the keyed ones by key, the others in order, skipping those given by key; a Shapes argument takes the rest.
   * @param[in] a_call The call (a method's receiver is its first argument).
   * @param[in] a_spec Its built-in.
   * @return The children's indices, by argument.
   */
  static std::vector<int>
  bound(const Node& a_call, const BuiltinSpec& a_spec)
  {
    std::vector<int> slots(a_spec.m_args.size(), -1);

    for (size_t k = 0; k < a_call.m_children.size() && k < a_call.m_keys.size(); k++) {
      for (size_t i = 0; i < a_spec.m_args.size(); i++) {
        if (!a_call.m_keys[k].empty() && a_call.m_keys[k] == a_spec.m_args[i].m_name) {
          slots[i] = static_cast<int>(k);
        }
      }
    }

    size_t next = 0;

    for (size_t k = 0; k < a_call.m_children.size(); k++) {
      if (k < a_call.m_keys.size() && !a_call.m_keys[k].empty()) {
        continue;
      }

      while (next < a_spec.m_args.size() && a_spec.m_args[next].m_kind != ArgKind::Shapes && slots[next] != -1) {
        next++;
      }

      if (next >= a_spec.m_args.size()) {
        break;
      }
      if (a_spec.m_args[next].m_kind == ArgKind::Shapes) {
        slots[next] = slots[next] == -1 ? static_cast<int>(k) : slots[next];

        continue;
      }

      slots[next++] = static_cast<int>(k);
    }

    return slots;
  }

  /**
   * @brief Whether a call is of a combination.
   */
  static bool
  isCombination(const Node& a_node)
  {
    if (a_node.m_kind != NK::Call && a_node.m_kind != NK::Method) {
      return false;
    }

    const BuiltinSpec* spec = Language::builtin(a_node.m_text);

    return spec != nullptr && spec->m_kind == BuiltinKind::Combination;
  }

  /**
   * @brief Whether a combination keeps its first operand apart (a difference: the shape the others are removed from).
   */
  static bool
  hasFirst(const Node& a_node)
  {
    const BuiltinSpec* spec = Language::builtin(a_node.m_text);

    return spec != nullptr && !spec->m_args.empty() && spec->m_args[0].m_kind == ArgKind::Shape;
  }

  /**
   * @brief Edits ordered for applying one after the other: by file, the later bytes first.
   */
  static Edits
  ordered(Edits a_edits)
  {
    std::stable_sort(a_edits.begin(), a_edits.end(), [](const TextEdit& a_first, const TextEdit& a_second) {
      return std::tie(a_first.m_file, a_second.m_begin, a_second.m_end) <
             std::tie(a_second.m_file, a_first.m_begin, a_first.m_end);
    });

    a_edits.erase(std::unique(a_edits.begin(),
                              a_edits.end(),
                              [](const TextEdit& a_first, const TextEdit& a_second) {
                                return a_first.m_file == a_second.m_file && a_first.m_begin == a_second.m_begin &&
                                       a_first.m_end == a_second.m_end;
                              }),
                  a_edits.end());

    return a_edits;
  }

  static std::optional<TextEdit>
  setParam(const Model<T>& a_model, std::string_view a_name, std::string_view a_value)
  {
    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        if (statement.m_kind == SK::Value && statement.m_param && statement.m_name == a_name) {
          return TextEdit{
            f.m_name, statement.m_expr.m_span.m_begin, statement.m_expr.m_span.m_end, std::string(a_value)};
        }
      }
    }

    return std::nullopt;
  }

  /**
   * @brief Follow a node to the call of a built-in with arguments: through the values it names and the labels put on
   * it.
   * @param[in]     a_model The model.
   * @param[in,out] a_file  The file the node is in.
   * @param[in,out] a_call  The node; the call when found.
   * @return Whether found.
   */
  static bool
  toBuiltinCall(const Model<T>& a_model, const Syntax::File*& a_file, const Node*& a_call)
  {
    for (size_t depth = 0; a_call != nullptr && a_file != nullptr && depth < 256; depth++) {
      if (a_call->m_kind == NK::Name) {
        const Syntax::Statement* value = definition(a_model, a_call->m_text);

        a_file = value != nullptr ? file(a_model, value->m_span.m_file) : nullptr;
        a_call = value != nullptr ? &value->m_expr : nullptr;

        continue;
      }
      if (a_call->m_kind != NK::Call && a_call->m_kind != NK::Method) {
        return false;
      }
      if (a_call->m_text == "label") {
        a_call = a_call->m_children.empty() ? nullptr : &a_call->m_children[0];

        continue;
      }

      return Language::builtin(a_call->m_text) != nullptr;
    }

    return false;
  }

  static std::optional<CallArguments>
  argumentsOf(const Model<T>& a_model, const uint32_t a_node)
  {
    const Span* at = callOf(a_model, a_node);

    if (at == nullptr) {
      return std::nullopt;
    }

    const std::optional<Found> found = find(a_model, *at);

    if (!found.has_value()) {
      return std::nullopt;
    }

    const Syntax::File* in   = found->m_file;
    const Node*         call = &found->node();

    if (!toBuiltinCall(a_model, in, call)) {
      return std::nullopt;
    }

    const BuiltinSpec&     spec  = *Language::builtin(call->m_text);
    const std::vector<int> slots = bound(*call, spec);

    CallArguments arguments;

    arguments.m_builtin = call->m_text;
    arguments.m_span    = call->m_span;

    for (size_t i = 0; i < spec.m_args.size(); i++) {
      const bool given = slots[i] >= 0 && spec.m_args[i].m_kind != ArgKind::Shapes;

      arguments.m_values.push_back(given ? text(*in, call->m_children[static_cast<size_t>(slots[i])].m_span) : "");
    }

    return arguments;
  }

  static std::optional<TextEdit>
  setArgument(const Model<T>& a_model, const uint32_t a_node, std::string_view a_argument, std::string_view a_value)
  {
    const Span* at = callOf(a_model, a_node);

    if (at == nullptr) {
      return std::nullopt;
    }

    const std::optional<Found> found = find(a_model, *at);

    if (!found.has_value()) {
      return std::nullopt;
    }

    const Syntax::File* in   = found->m_file;
    const Node*         call = &found->node();

    // Down through the shapes the calls operate on, and the values they name, to a call taking the argument.
    for (size_t depth = 0; call != nullptr && depth < 256; depth++) {
      if (!toBuiltinCall(a_model, in, call)) {
        return std::nullopt;
      }

      const BuiltinSpec* spec = Language::builtin(call->m_text);

      const std::vector<int> slots = bound(*call, *spec);

      for (size_t i = 0; i < spec->m_args.size(); i++) {
        if (spec->m_args[i].m_kind == ArgKind::Shapes || a_argument != spec->m_args[i].m_name) {
          continue;
        }
        if (slots[i] >= 0) {
          const Span& given = call->m_children[static_cast<size_t>(slots[i])].m_span;

          return TextEdit{in->m_name, given.m_begin, given.m_end, std::string(a_value)};
        }

        const uint32_t end = closing(*in, *call, ')');

        return TextEdit{in->m_name,
                        end,
                        end,
                        std::string(call->m_children.empty() ? "" : ", ") + std::string(a_argument) + " = " +
                          std::string(a_value)};
      }

      const Node* operand = nullptr;

      for (size_t i = 0; i < spec->m_args.size() && operand == nullptr; i++) {
        if (spec->m_args[i].m_kind == ArgKind::Shape && slots[i] >= 0) {
          operand = &call->m_children[static_cast<size_t>(slots[i])];
        }
      }

      call = operand;
    }

    return std::nullopt;
  }

  /**
   * @brief Whether a name is a value's, or a region's of an overlay, anywhere in the model's files.
   */
  static bool
  isTaken(const Model<T>& a_model, std::string_view a_name)
  {
    if (definition(a_model, a_name) != nullptr) {
      return true;
    }

    bool taken = false;

    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        visit(statement.m_expr,
              [&](const Node& a_node) { taken = taken || (a_node.m_kind == NK::Region && a_node.m_text == a_name); });

        taken = taken || statement.m_name == a_name;
      }
    }

    return taken;
  }

  /**
   * @brief Call a function on a node and every node below it, an overlay's settings included.
   */
  template <class F>
  static void
  visit(const Node& a_node, F&& a_function)
  {
    a_function(a_node);

    for (const Node& option : a_node.m_options) {
      visit(option, a_function);
    }

    for (const Node& child : a_node.m_children) {
      visit(child, a_function);
    }
  }

  /**
   * @brief A new value, `name = call`, placed for a statement that uses it: after the last value before the statement,
   * else at the statement's start.
   */
  static TextEdit
  newValue(const Syntax::File& a_file, const Syntax::Statement& a_user, const std::string& a_definition)
  {
    const Syntax::Statement* last = nullptr;

    for (const Syntax::Statement& statement : a_file.m_statements) {
      if (&statement == &a_user) {
        break;
      }
      if (statement.m_kind == SK::Value) {
        last = &statement;
      }
    }

    if (last != nullptr) {
      return TextEdit{a_file.m_name, last->m_span.m_end, last->m_span.m_end, "\n" + a_definition};
    }

    return TextEdit{a_file.m_name, a_user.m_span.m_begin, a_user.m_span.m_begin, a_definition + "\n\n"};
  }

  static Edits
  addShape(const Model<T>& a_model, std::string_view a_call, std::string_view a_name, const uint32_t a_into)
  {
    const std::string name(a_name);

    if (!isNewName(name) || isTaken(a_model, name)) {
      return {};
    }

    const std::string definition = name + " = " + std::string(a_call);

    // An empty model: the shape is its object, at the end of its file.
    if (!a_model.hasObject()) {
      if (a_model.m_sources.empty()) {
        return {};
      }

      const Syntax::File& f   = a_model.m_sources[0];
      const auto          end = static_cast<uint32_t>(f.m_text.size());
      const bool          cut = !f.m_text.empty() && f.m_text.back() != '\n';

      return {
        TextEdit{f.m_name, end, end, std::string(cut ? "\n" : "") + "\n" + definition + "\n\nobject " + name + "\n"}};
    }

    const ExprIndex<T>& index = a_model.index();

    const uint32_t start = (a_into == NoNode) ? 0U : a_into;

    if (start >= index.getNumNodes()) {
      return {};
    }

    for (uint32_t n = start; n != ExprIndex<T>::None; n = index.getNode(n).m_parent) {
      const Span* at = callOf(a_model, n);

      if (at == nullptr) {
        continue;
      }

      const std::optional<Found> found = find(a_model, *at);

      if (!found.has_value()) {
        continue;
      }

      const Syntax::File& f      = *found->m_file;
      const Node&         target = found->node();

      if (target.m_kind == NK::Overlay) {
        if (target.m_children.empty()) {
          const uint32_t brace = closing(f, target, '}');

          return ordered({TextEdit{f.m_name, brace, brace, "  region " + name + " = " + name + "\n"},
                          newValue(f, *found->m_statement, definition)});
        }

        const Node&       last   = target.m_children.back();
        const std::string indent = std::string(last.m_span.m_column > 0 ? last.m_span.m_column - 1 : 2, ' ');

        return ordered(
          {TextEdit{f.m_name, last.m_span.m_end, last.m_span.m_end, "\n" + indent + "region " + name + " = " + name},
           newValue(f, *found->m_statement, definition)});
      }
      if (isCombination(target)) {
        uint32_t after = closing(f, target, ')');

        for (size_t k = 0; k < target.m_children.size(); k++) {
          if (k >= target.m_keys.size() || target.m_keys[k].empty()) {
            after = target.m_children[k].m_span.m_end;
          }
        }

        return ordered({TextEdit{f.m_name, after, after, ", " + name}, newValue(f, *found->m_statement, definition)});
      }
    }

    // The object is no combination: it becomes one.
    const auto object = objectStatement(a_model);

    if (!object.has_value()) {
      return {};
    }

    const Syntax::File&      f         = *object->first;
    const Syntax::Statement& statement = *object->second;

    return ordered({TextEdit{f.m_name,
                             statement.m_expr.m_span.m_begin,
                             statement.m_expr.m_span.m_end,
                             "union(" + text(f, statement.m_expr.m_span) + ", " + name + ")"},
                    newValue(f, statement, definition)});
  }

  static Edits
  wrap(const Model<T>&              a_model,
       const uint32_t               a_node,
       std::string_view             a_operation,
       const std::vector<Argument>& a_arguments)
  {
    const Span* at = callOf(a_model, a_node);

    if (at == nullptr) {
      return {};
    }

    const Syntax::File* f = file(a_model, at->m_file);

    if (f == nullptr) {
      return {};
    }

    std::string wrapped = std::string(a_operation) + "(" + text(*f, *at);

    for (const Argument& argument : a_arguments) {
      wrapped += ", " + (argument.first.empty() ? "" : argument.first + " = ") + argument.second;
    }

    return {TextEdit{f->m_name, at->m_begin, at->m_end, wrapped + ")"}};
  }

  /**
   * @brief Which child of a call or an overlay holds a node: the one written as the node's call, naming the value it is
   * defined as, or holding its call.
   * @return The child's index (a region's, for an overlay), or -1.
   */
  static int
  childHolding(const Model<T>& a_model, const Node& a_parent, const Span& a_at)
  {
    const Syntax::Statement* named = nullptr;

    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        if (statement.m_kind == SK::Value && same(statement.m_expr.m_span, a_at)) {
          named = &statement;
        }
      }
    }

    for (size_t k = 0; k < a_parent.m_children.size(); k++) {
      const Node& child = (a_parent.m_kind == NK::Overlay && !a_parent.m_children[k].m_children.empty())
                            ? a_parent.m_children[k].m_children[0]
                            : a_parent.m_children[k];

      const bool written =
        child.m_span.m_file == a_at.m_file && child.m_span.m_begin <= a_at.m_begin && a_at.m_end <= child.m_span.m_end;
      const bool naming = named != nullptr && child.m_kind == NK::Name && child.m_text == named->m_name;

      if (written || naming) {
        return static_cast<int>(k);
      }
    }

    return -1;
  }

  /**
   * @brief Remove a span with the whitespace before it on its line and its line's end, when nothing else is on the line.
   */
  static TextEdit
  removeLine(const Syntax::File& a_file, const Span& a_span)
  {
    const std::string& t     = a_file.m_text;
    uint32_t           begin = a_span.m_begin;
    uint32_t           end   = a_span.m_end;

    while (begin > 0 && (t[begin - 1] == ' ' || t[begin - 1] == '\t')) {
      begin--;
    }

    uint32_t after = end;

    while (after < t.size() && (t[after] == ' ' || t[after] == '\t')) {
      after++;
    }

    if ((begin == 0 || t[begin - 1] == '\n') && (after == t.size() || t[after] == '\n')) {
      return TextEdit{a_file.m_name, begin, after < t.size() ? after + 1 : after, ""};
    }

    return TextEdit{a_file.m_name, a_span.m_begin, a_span.m_end, ""};
  }

  static Edits
  remove(const Model<T>& a_model, const uint32_t a_node, const size_t a_depth = 0)
  {
    if (!a_model.hasObject()) {
      return {};
    }

    const ExprIndex<T>& index = a_model.index();

    if (a_node >= index.getNumNodes() || a_depth > 256) {
      return {};
    }

    // The object itself: its statement goes, and the model is empty.
    if (a_node == 0) {
      const auto object = objectStatement(a_model);

      return object.has_value() ? Edits{removeLine(*object->first, object->second->m_span)} : Edits{};
    }

    const Span* at = callOf(a_model, a_node);

    if (at == nullptr) {
      return {};
    }

    // The nearest node above it made by another call.
    uint32_t parent = index.getNode(a_node).m_parent;

    while (parent != ExprIndex<T>::None &&
           (callOf(a_model, parent) == nullptr || same(*callOf(a_model, parent), *at))) {
      parent = index.getNode(parent).m_parent;
    }

    if (parent == ExprIndex<T>::None) {
      return {};
    }

    const std::optional<Found> found = find(a_model, *callOf(a_model, parent));

    if (!found.has_value()) {
      return {};
    }

    const Syntax::File& f     = *found->m_file;
    const Node&         holds = found->node();
    const int           k     = childHolding(a_model, holds, *at);

    if (k < 0) {
      return {};
    }

    const auto kk = static_cast<size_t>(k);

    // An overlay's last region goes with the overlay.
    if (holds.m_kind == NK::Overlay) {
      return holds.m_children.size() > 1 ? Edits{removeLine(f, holds.m_children[kk].m_span)}
                                         : remove(a_model, parent, a_depth + 1);
    }
    if (!isCombination(holds)) {
      return remove(a_model, parent, a_depth + 1);
    }

    // A combination written as a method (a.union(b)): its receiver is not one of the arguments, so the operands
    // cannot be taken out as arguments are; refused.
    if (holds.m_kind == NK::Method) {
      return {};
    }

    const BuiltinSpec&     spec  = *Language::builtin(holds.m_text);
    const std::vector<int> slots = bound(holds, spec);
    const bool             first = hasFirst(holds);

    if (first && slots[0] == k) {
      return {};
    }

    // The operands: the positional children past the first of a difference.
    std::vector<size_t> operands;

    for (size_t c = 0; c < holds.m_children.size(); c++) {
      const bool positional = c >= holds.m_keys.size() || holds.m_keys[c].empty();

      if (positional && !(first && slots[0] == static_cast<int>(c))) {
        operands.push_back(c);
      }
    }

    const size_t least = first ? 1 : 2;

    if (operands.size() > least) {
      const Span& span = holds.m_children[kk].m_span;

      if (kk > 0) {
        return {TextEdit{f.m_name, holds.m_children[kk - 1].m_span.m_end, span.m_end, ""}};
      }

      return {TextEdit{f.m_name, span.m_begin, holds.m_children[kk + 1].m_span.m_begin, ""}};
    }

    // One operand would be left: the combination becomes the shape that remains.
    const Node* remains = nullptr;

    if (first) {
      remains = &holds.m_children[static_cast<size_t>(slots[0])];
    }
    else {
      for (const size_t c : operands) {
        remains = (c != kk) ? &holds.m_children[c] : remains;
      }
    }

    if (remains == nullptr) {
      return {};
    }

    return {TextEdit{f.m_name, holds.m_span.m_begin, holds.m_span.m_end, text(f, remains->m_span)}};
  }

  /**
   * @brief A node in words, for a refusal: its value's name, or the start of the call making it.
   */
  static std::string
  nodeWords(const Model<T>& a_model, const uint32_t a_node)
  {
    const NodeSite* site = a_model.siteOfNode(a_node);

    if (site != nullptr && !site->m_names.empty()) {
      return "'" + site->m_names.front() + "'";
    }

    const Span* at = callOf(a_model, a_node);

    if (at != nullptr) {
      if (const std::optional<Found> found = find(a_model, *at)) {
        std::string call = text(*found->m_file, at->m_begin < at->m_end ? *at : found->node().m_span);

        if (call.size() > 40) {
          call = call.substr(0, 37) + "...";
        }

        return "'" + call + "'";
      }
    }

    return "node " + std::to_string(a_node);
  }

  /**
   * @brief Take several nodes out as one change (see Language::remove()).
   * @details The nodes are first brought to the level where they are taken out, as remove() does with one: a node
   * inside another marked node is dropped, a node inside an operation of one shape stands for that operation, and a
   * combination or an overlay all of whose operands or regions are marked (a difference's first included) stands for
   * itself. This repeats until
   * nothing moves. Then each combination holding marked operands loses them together: each run of neighboring operands
   * with the separators of one side, or, when one operand would be left (a difference: none but the first), the
   * combination is replaced by it. The edits are computed from the one model, so a run of operands is never
   * counted against operands that go too.
   */
  static EditResult
  remove(const Model<T>& a_model, const std::vector<uint32_t>& a_nodes)
  {
    EditResult result;

    if (a_nodes.empty()) {
      return result;
    }

    if (!a_model.hasObject()) {
      result.m_refusal = "the model has no object";

      return result;
    }

    const ExprIndex<T>& index = a_model.index();
    std::set<uint32_t>  marked;

    for (const uint32_t node : a_nodes) {
      if (node >= index.getNumNodes()) {
        result.m_refusal = "node " + std::to_string(node) + " is not a node of the object";

        return result;
      }

      marked.insert(node);
    }

    // A marked operand, by the combination or overlay holding it: its syntax and which children of it are marked.
    struct Holder
    {
      Found            m_found;
      std::set<size_t> m_children;
    };

    std::map<uint32_t, Holder> holders;

    const auto refuse = [&](const uint32_t a_node, const std::string& a_why) {
      result.m_refusal = nodeWords(a_model, a_node) + " is not taken out: " + a_why;
      result.m_edits.clear();

      return result;
    };

    for (size_t round = 0;; round++) {
      if (round > 256) {
        result.m_refusal = "the nodes are not taken out: the tree is too deep";

        return result;
      }

      // A node inside another marked node goes with it.
      for (auto at = marked.begin(); at != marked.end();) {
        bool inside = false;

        for (uint32_t p = index.getNode(*at).m_parent; p != ExprIndex<T>::None && !inside;
             p          = index.getNode(p).m_parent) {
          inside = marked.count(p) > 0;
        }

        at = inside ? marked.erase(at) : std::next(at);
      }

      // The object marked: everything goes with its statement.
      if (marked.count(0U) > 0) {
        result.m_edits = remove(a_model, 0U);

        if (result.m_edits.empty()) {
          result.m_refusal = "the object's statement is not found";
        }

        return result;
      }

      holders.clear();

      std::set<uint32_t> raised;

      for (const uint32_t node : marked) {
        const Span* at = callOf(a_model, node);

        if (at == nullptr) {
          return refuse(node, "no call of the text makes it");
        }

        // The nearest node above it made by another call.
        uint32_t parent = index.getNode(node).m_parent;

        while (parent != ExprIndex<T>::None &&
               (callOf(a_model, parent) == nullptr || same(*callOf(a_model, parent), *at))) {
          parent = index.getNode(parent).m_parent;
        }

        if (parent == ExprIndex<T>::None) {
          return refuse(node, "nothing in the text holds it");
        }

        const std::optional<Found> found = find(a_model, *callOf(a_model, parent));

        if (!found.has_value()) {
          return refuse(node, "the call holding it is not found");
        }

        const Node& holds = found->node();
        const int   k     = childHolding(a_model, holds, *at);

        if (k < 0) {
          return refuse(node, "the call holding it is not found");
        }

        // In an operation of one shape: the operation goes.
        if (holds.m_kind != NK::Overlay && !isCombination(holds)) {
          raised.insert(parent);

          continue;
        }
        if (holds.m_kind == NK::Method) {
          return refuse(node, "it is an operand of a combination written as a method (a.union(b))");
        }

        Holder& holder = holders[parent];

        holder.m_found = *found;
        holder.m_children.insert(static_cast<size_t>(k));
      }

      // A combination or an overlay losing all it holds goes itself.
      for (const auto& [node, holder] : holders) {
        const Node& holds = holder.m_found.node();

        if (holds.m_kind == NK::Overlay) {
          if (holder.m_children.size() >= holds.m_children.size()) {
            raised.insert(node);
          }

          continue;
        }

        const BuiltinSpec&     spec  = *Language::builtin(holds.m_text);
        const std::vector<int> slots = bound(holds, spec);
        const bool             first = hasFirst(holds);

        // A difference losing its first operand goes whole when all its operands go, and is refused otherwise.
        if (first && holder.m_children.count(static_cast<size_t>(slots[0])) > 0) {
          bool all = true;

          for (size_t c = 0; c < holds.m_children.size(); c++) {
            const bool positional = c >= holds.m_keys.size() || holds.m_keys[c].empty();

            all = all && (!positional || holder.m_children.count(c) > 0);
          }

          if (all) {
            raised.insert(node);

            continue;
          }

          for (const uint32_t other : marked) {
            const Span* at = callOf(a_model, other);

            if (at != nullptr && childHolding(a_model, holds, *at) == slots[0]) {
              return refuse(other, "it is the shape a difference removes from");
            }
          }

          return refuse(node, "it would lose the shape it removes from");
        }

        size_t left = 0;

        for (size_t c = 0; c < holds.m_children.size(); c++) {
          const bool positional = c >= holds.m_keys.size() || holds.m_keys[c].empty();

          if (positional && !(first && slots[0] == static_cast<int>(c)) && holder.m_children.count(c) == 0) {
            left++;
          }
        }

        if (!first && left == 0) {
          raised.insert(node);
        }
      }

      if (raised.empty()) {
        break;
      }

      for (const uint32_t node : raised) {
        marked.insert(node);
      }
    }

    for (const auto& [node, holder] : holders) {
      const Syntax::File& f     = *holder.m_found.m_file;
      const Node&         holds = holder.m_found.node();

      if (holds.m_kind == NK::Overlay) {
        for (const size_t c : holder.m_children) {
          result.m_edits.push_back(removeLine(f, holds.m_children[c].m_span));
        }

        continue;
      }

      const BuiltinSpec&     spec  = *Language::builtin(holds.m_text);
      const std::vector<int> slots = bound(holds, spec);
      const bool             first = hasFirst(holds);

      std::vector<size_t> left;

      for (size_t c = 0; c < holds.m_children.size(); c++) {
        const bool positional = c >= holds.m_keys.size() || holds.m_keys[c].empty();

        if (positional && !(first && slots[0] == static_cast<int>(c)) && holder.m_children.count(c) == 0) {
          left.push_back(c);
        }
      }

      // One shape would be left (for a difference, its first): the combination becomes it.
      if (first ? left.empty() : left.size() == 1U) {
        const Node& remains = holds.m_children[first ? static_cast<size_t>(slots[0]) : left[0]];

        result.m_edits.push_back(TextEdit{f.m_name, holds.m_span.m_begin, holds.m_span.m_end, text(f, remains.m_span)});

        continue;
      }

      // Each run of neighboring marked operands, with the separators before it (after it, for a run at the start).
      const std::vector<size_t> taken(holder.m_children.begin(), holder.m_children.end());

      for (size_t i = 0; i < taken.size();) {
        size_t j = i;

        while (j + 1 < taken.size() && taken[j + 1] == taken[j] + 1) {
          j++;
        }

        const size_t from = taken[i];
        const size_t to   = taken[j];

        if (from > 0) {
          result.m_edits.push_back(
            TextEdit{f.m_name, holds.m_children[from - 1].m_span.m_end, holds.m_children[to].m_span.m_end, ""});
        }
        else {
          result.m_edits.push_back(
            TextEdit{f.m_name, holds.m_children[from].m_span.m_begin, holds.m_children[to + 1].m_span.m_begin, ""});
        }

        i = j + 1;
      }
    }

    // Later bytes first, within a file; edits that meet are refused rather than written over each other.
    std::sort(result.m_edits.begin(), result.m_edits.end(), [](const TextEdit& a_first, const TextEdit& a_second) {
      return std::tie(a_first.m_file, a_second.m_begin) < std::tie(a_second.m_file, a_first.m_begin);
    });

    for (size_t e = 1; e < result.m_edits.size(); e++) {
      const TextEdit& later   = result.m_edits[e - 1];
      const TextEdit& earlier = result.m_edits[e];

      if (later.m_file == earlier.m_file && earlier.m_end > later.m_begin) {
        result.m_edits.clear();
        result.m_refusal = "the nodes are not taken out: their changes to the text would overlap";

        return result;
      }
    }

    return result;
  }

  /**
   * @brief Whether a node is a label call: a shape's labels (`.label("inlet")`) or a selector (`label("inlet")`).
   */
  static bool
  isLabelCall(const Node& a_node)
  {
    return (a_node.m_kind == NK::Method || a_node.m_kind == NK::Call) && a_node.m_text == "label";
  }

  /**
   * @brief The names of each kind the model's files give: regions, materials, surface groups; and the surface labels.
   */
  static std::set<std::string>
  namesOf(const Model<T>& a_model, const NameKind a_kind)
  {
    std::set<std::string> names;

    if (a_kind == NameKind::Label && a_model.hasObject()) {
      const ExprIndex<T>& index = a_model.index();

      for (uint32_t l = 0; l < index.getNumSurfaceLabels(); l++) {
        names.insert(index.getSurfaceLabelName(SurfaceLabelId(l)));
      }
    }

    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        visit(statement.m_expr, [&](const Node& a_node) {
          if (a_kind == NameKind::Label && isLabelCall(a_node)) {
            for (const Node& child : a_node.m_children) {
              if (child.m_kind == NK::String) {
                names.insert(child.m_text);
              }
            }
          }
          if (a_node.m_kind == NK::Region && a_kind == NameKind::Region) {
            names.insert(a_node.m_text);
          }
          if (a_node.m_kind == NK::Region && a_kind == NameKind::Material && !a_node.m_material.empty()) {
            names.insert(a_node.m_material);
          }
        });

        if (statement.m_kind == SK::Material && a_kind == NameKind::Material) {
          names.insert(statement.m_name);
        }
        if (statement.m_kind == SK::Domain && a_kind == NameKind::SurfaceGroup) {
          for (const Syntax::DomainItem& item : statement.m_items) {
            if (!item.m_subdomain) {
              names.insert(item.m_name);
            }
          }
        }
      }
    }

    return names;
  }

  static Edits
  rename(const Model<T>& a_model, const NameKind a_kind, std::string_view a_from, std::string_view a_to)
  {
    const std::string from(a_from);
    const std::string to(a_to);

    if (a_kind == NameKind::Param) {
      return renameParam(a_model, from, to);
    }

    const std::set<std::string> ofKind = namesOf(a_model, a_kind);

    // A label is a string: any text on one line, without quotes or backslashes.
    const bool labelText = a_kind == NameKind::Label && !to.empty() && to.find_first_of("\"\\\n") == std::string::npos;

    if (from == to || from == "outside" || ofKind.count(from) == 0 || ofKind.count(to) > 0 ||
        !(a_kind == NameKind::Label ? labelText : isNewName(to))) {
      return {};
    }

    // A color is renamed when no name of another kind is the same.
    bool shared = false;

    for (const NameKind other : {NameKind::Region, NameKind::Material, NameKind::SurfaceGroup}) {
      shared = shared || (other != a_kind && namesOf(a_model, other).count(from) > 0);
    }

    // The surface labels, of an object (an empty model has none, and no index).
    if (a_model.hasObject()) {
      const ExprIndex<T>& index = a_model.index();

      for (uint32_t l = 0; a_kind != NameKind::Label && l < index.getNumSurfaceLabels(); l++) {
        shared = shared || index.getSurfaceLabelName(SurfaceLabelId(l)) == from;
      }
    }

    Edits edits;

    const auto renameName = [&](const Syntax::File& a_file, const Node& a_node) {
      if (a_node.m_kind == NK::Name && a_node.m_text == from) {
        edits.push_back(TextEdit{a_file.m_name, a_node.m_span.m_begin, a_node.m_span.m_end, to});
      }
    };

    // A label's strings in label calls.
    const auto renameLabels = [&](const Syntax::File& a_file, const Node& a_node) {
      visit(a_node, [&](const Node& a_call) {
        for (size_t k = 0; isLabelCall(a_call) && k < a_call.m_children.size(); k++) {
          const Node& child = a_call.m_children[k];

          if (child.m_kind == NK::String && child.m_text == from) {
            edits.push_back(TextEdit{a_file.m_name, child.m_span.m_begin, child.m_span.m_end, "\"" + to + "\""});
          }
        }
      });
    };

    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        if (a_kind == NameKind::Label) {
          renameLabels(f, statement.m_expr);

          for (const Syntax::DomainItem& item : statement.m_items) {
            for (const Node& selector : item.m_list) {
              renameLabels(f, selector);
            }
          }
        }

        visit(statement.m_expr, [&](const Node& a_node) {
          if (a_node.m_kind != NK::Region) {
            return;
          }
          if (a_kind == NameKind::Region && a_node.m_text == from) {
            edits.push_back(TextEdit{f.m_name, a_node.m_nameSpan.m_begin, a_node.m_nameSpan.m_end, to});
          }
          if (a_kind == NameKind::Material && a_node.m_material == from) {
            edits.push_back(TextEdit{f.m_name, a_node.m_materialSpan.m_begin, a_node.m_materialSpan.m_end, to});
          }
        });

        if (statement.m_kind == SK::Material && a_kind == NameKind::Material && statement.m_name == from) {
          edits.push_back(TextEdit{f.m_name, statement.m_nameSpan.m_begin, statement.m_nameSpan.m_end, to});
        }
        if (statement.m_kind == SK::Domain) {
          for (const Syntax::DomainItem& item : statement.m_items) {
            if (a_kind == NameKind::SurfaceGroup && !item.m_subdomain && item.m_name == from) {
              edits.push_back(TextEdit{f.m_name, item.m_nameSpan.m_begin, item.m_nameSpan.m_end, to});
            }
            if (a_kind == NameKind::Region && item.m_subdomain) {
              for (const Node& region : item.m_list) {
                renameName(f, region);
              }
            }
            if (a_kind == NameKind::Region && !item.m_subdomain) {
              for (const Node& selector : item.m_list) {
                const bool regions = selector.m_text == "interface" || selector.m_text == "region";

                for (size_t k = 0; k < selector.m_children.size(); k++) {
                  const Node& child = selector.m_children[k];

                  if (regions) {
                    renameName(f, child);
                  }
                  if (k < selector.m_keys.size() && selector.m_keys[k] == "between") {
                    for (const Node& end : child.m_children) {
                      renameName(f, end);
                    }
                  }
                }
              }
            }
            if (a_kind == NameKind::Material && !item.m_subdomain) {
              for (const Node& selector : item.m_list) {
                if (selector.m_text == "materials") {
                  for (const Node& child : selector.m_children) {
                    renameName(f, child);
                  }
                }
              }
            }
          }
        }
        if (statement.m_kind == SK::Couple && a_kind == NameKind::SurfaceGroup) {
          for (const int end : {1, 3}) {
            if (statement.m_ends[end] == from && domainHasGroup(a_model, statement.m_ends[end - 1], from)) {
              edits.push_back(
                TextEdit{f.m_name, statement.m_endSpans[end].m_begin, statement.m_endSpans[end].m_end, to});
            }
          }
        }
        if (statement.m_kind == SK::View && !shared) {
          for (const Syntax::Property& property : statement.m_properties.m_entries) {
            if (property.m_key == "color." + from) {
              edits.push_back(TextEdit{f.m_name, property.m_keySpan.m_begin, property.m_keySpan.m_end, "color." + to});
            }
          }
        }
      }
    }

    return ordered(edits);
  }

  /**
   * @brief Call a function on every expression of the model's files that can read a value: the values', the object's,
   * the label statements', the properties' (materials, subdomains, surface groups, couplings, the view), and the
   * selectors surfaces(name).
   */
  template <class F>
  static void
  everyExpression(const Model<T>& a_model, F&& a_function)
  {
    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        a_function(f, statement.m_expr);

        for (const Syntax::Property& property : statement.m_properties.m_entries) {
          a_function(f, property.m_value);
        }

        for (const Syntax::DomainItem& item : statement.m_items) {
          for (const Syntax::Property& property : item.m_properties.m_entries) {
            a_function(f, property.m_value);
          }

          if (!item.m_subdomain) {
            for (const Node& selector : item.m_list) {
              if (selector.m_text == "surfaces" && !selector.m_children.empty()) {
                a_function(f, selector.m_children[0]);
              }
            }
          }
        }
      }
    }
  }

  static std::vector<Span>
  usesOf(const Model<T>& a_model, std::string_view a_name)
  {
    std::vector<Span> uses;

    everyExpression(a_model, [&](const Syntax::File&, const Node& a_expression) {
      visit(a_expression, [&](const Node& a_node) {
        if (a_node.m_kind == NK::Name && a_node.m_text == a_name) {
          uses.push_back(a_node.m_span);
        }
      });
    });

    return uses;
  }

  /**
   * @brief A param's statement, by its name, and its file.
   */
  static std::optional<std::pair<const Syntax::File*, const Syntax::Statement*>>
  paramStatement(const Model<T>& a_model, std::string_view a_name)
  {
    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        if (statement.m_kind == SK::Value && statement.m_param && statement.m_name == a_name) {
          return std::make_pair(&f, &statement);
        }
      }
    }

    return std::nullopt;
  }

  static Edits
  renameParam(const Model<T>& a_model, const std::string& a_from, const std::string& a_to)
  {
    const auto param = paramStatement(a_model, a_from);

    if (!param.has_value() || a_from == a_to || !isNewName(a_to) || isTaken(a_model, a_to)) {
      return {};
    }

    Edits edits{
      TextEdit{param->first->m_name, param->second->m_nameSpan.m_begin, param->second->m_nameSpan.m_end, a_to}};

    for (const Span& use : usesOf(a_model, a_from)) {
      edits.push_back(TextEdit{use.m_file, use.m_begin, use.m_end, a_to});
    }

    return ordered(edits);
  }

  static std::optional<TextEdit>
  removeParam(const Model<T>& a_model, std::string_view a_name)
  {
    const auto param = paramStatement(a_model, a_name);

    if (!param.has_value() || !usesOf(a_model, a_name).empty()) {
      return std::nullopt;
    }

    // Its line, with the comment ending it, when nothing else is on it.
    const std::string& t     = param->first->m_text;
    const Span&        span  = param->second->m_span;
    const size_t       start = LanguageDetail::lineStartOf(t, span.m_begin);

    if (LanguageDetail::firstWordOf(t, start) != span.m_begin) {
      return TextEdit{param->first->m_name, span.m_begin, span.m_end, ""};
    }

    size_t end = t.find('\n', span.m_end);

    end = (end == std::string::npos) ? t.size() : end + 1;

    return TextEdit{param->first->m_name, static_cast<uint32_t>(start), static_cast<uint32_t>(end), ""};
  }

  static std::optional<TextEdit>
  addParam(const Model<T>& a_model, std::string_view a_name, std::string_view a_value, std::string_view a_group)
  {
    const std::string name(a_name);
    const std::string group(a_group);

    if (a_model.m_sources.empty() || !isNewName(name) || isTaken(a_model, name) ||
        group.find('\n') != std::string::npos) {
      return std::nullopt;
    }

    const Syntax::File& f    = a_model.m_sources[0];
    const std::string   line = "param " + name + " = " + std::string(a_value);
    const std::string   head = group.empty() ? std::string() : "# " + group + "\n";

    // The params of the file, and the group of each.
    const Syntax::Statement* last      = nullptr;
    const Syntax::Statement* lastOfOwn = nullptr;

    for (const Syntax::Statement& statement : f.m_statements) {
      if (statement.m_kind != SK::Value || !statement.m_param) {
        continue;
      }

      std::string of;
      std::string description;

      LanguageDetail::paramNotes(f.m_text, statement.m_span, of, description);

      last      = &statement;
      lastOfOwn = (of == group) ? &statement : lastOfOwn;
    }

    // Into its group's block, after its last param (and the comment ending that param's line).
    const auto lineEnd = [&](const Syntax::Statement& a_statement) {
      const size_t end = f.m_text.find('\n', a_statement.m_span.m_end);

      return static_cast<uint32_t>(end == std::string::npos ? f.m_text.size() : end);
    };

    if (lastOfOwn != nullptr) {
      const uint32_t at = lineEnd(*lastOfOwn);

      return TextEdit{f.m_name, at, at, "\n" + line};
    }

    // A block of its own after the last param.
    if (last != nullptr) {
      const uint32_t at = lineEnd(*last);

      return TextEdit{f.m_name, at, at, "\n\n" + head + line};
    }

    // The first params: before the first statement, and the comments right above it.
    if (!f.m_statements.empty()) {
      size_t at = LanguageDetail::lineStartOf(f.m_text, f.m_statements.front().m_span.m_begin);

      while (at > 0) {
        const size_t above = LanguageDetail::lineStartOf(f.m_text, at - 1);
        const size_t word  = LanguageDetail::firstWordOf(f.m_text, above);

        if (word >= f.m_text.size() || f.m_text[word] != '#') {
          break;
        }

        at = above;
      }

      return TextEdit{f.m_name, static_cast<uint32_t>(at), static_cast<uint32_t>(at), head + line + "\n\n"};
    }

    // A file with no statement: at its end.
    const auto end = static_cast<uint32_t>(f.m_text.size());
    const bool cut = !f.m_text.empty() && f.m_text.back() != '\n';

    return TextEdit{f.m_name, end, end, std::string(cut ? "\n" : "") + "\n" + head + line + "\n"};
  }

  static std::optional<TextEdit>
  makeRegions(const Model<T>& a_model)
  {
    const auto object = objectStatement(a_model);

    if (!object.has_value() || object->second->m_expr.m_kind == NK::Overlay) {
      return std::nullopt;
    }

    const Syntax::File&      f         = *object->first;
    const Syntax::Statement& statement = *object->second;
    const Node&              expr      = statement.m_expr;

    // A union's operands, each a region; else the whole object one.
    std::vector<const Node*> operands;

    const bool plainUnion = expr.m_kind == NK::Call && expr.m_text == "union";

    for (size_t k = 0; plainUnion && k < expr.m_children.size(); k++) {
      if (k < expr.m_keys.size() && !expr.m_keys[k].empty()) {
        operands.clear();

        break;
      }

      operands.push_back(&expr.m_children[k]);
    }

    if (operands.empty()) {
      operands.push_back(&expr);
    }

    // Each region named after the value it is, else region1, region2, ... (names not taken).
    std::set<std::string> used;
    std::string           regions;
    int                   next = 1;

    const size_t column = 2;

    for (const Node* operand : operands) {
      std::string name = (operand->m_kind == NK::Name)                         ? operand->m_text
                         : (operands.size() == 1 && !statement.m_name.empty()) ? statement.m_name
                                                                               : std::string();

      while (name.empty() || used.count(name) > 0) {
        name = "region" + std::to_string(next++);

        name = isTaken(a_model, name) ? std::string() : name;
      }

      used.insert(name);

      regions += std::string(column, ' ') + "region " + name + " = " + text(f, operand->m_span) + "\n";
    }

    return TextEdit{f.m_name, expr.m_span.m_begin, expr.m_span.m_end, "overlay {\n" + regions + "}"};
  }

  /**
   * @brief Whether a domain of the model's files has a surface group of a name.
   */
  static bool
  domainHasGroup(const Model<T>& a_model, const std::string& a_domain, const std::string& a_group)
  {
    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        if (statement.m_kind != SK::Domain || statement.m_name != a_domain) {
          continue;
        }

        for (const Syntax::DomainItem& item : statement.m_items) {
          if (!item.m_subdomain && item.m_name == a_group) {
            return true;
          }
        }
      }
    }

    return false;
  }

  // -------------------------------------------------------------------------------------------------------------------
  // Values the object does not use
  // -------------------------------------------------------------------------------------------------------------------

  /**
   * @brief Whether an expression is a shape: an overlay, a call of a built-in making or changing one, or a name of a
   * value that is.
   */
  static bool
  isShape(const Model<T>& a_model, const Node& a_expression, const size_t a_depth = 0)
  {
    if (a_depth > 256) {
      return false;
    }
    if (a_expression.m_kind == NK::Overlay) {
      return true;
    }
    if (a_expression.m_kind == NK::Name) {
      const Syntax::Statement* value = definition(a_model, a_expression.m_text);

      return value != nullptr && !value->m_param && isShape(a_model, value->m_expr, a_depth + 1);
    }
    if (a_expression.m_kind != NK::Call && a_expression.m_kind != NK::Method) {
      return false;
    }

    const BuiltinSpec* spec = Language::builtin(a_expression.m_text);

    return spec != nullptr && spec->m_kind != BuiltinKind::Profile;
  }

  static std::optional<TextEdit>
  addValue(const Model<T>& a_model, std::string_view a_call, std::string_view a_name)
  {
    const std::string name(a_name);

    if (!a_model.hasObject()) {
      const Edits edits = addShape(a_model, a_call, a_name, NoNode);

      return edits.size() == 1 ? std::optional<TextEdit>(edits[0]) : std::nullopt;
    }
    if (!isNewName(name) || isTaken(a_model, name)) {
      return std::nullopt;
    }

    const auto object = objectStatement(a_model);

    if (!object.has_value()) {
      return std::nullopt;
    }

    return newValue(*object->first, *object->second, name + " = " + std::string(a_call));
  }

  static std::vector<std::string>
  unusedValues(const Model<T>& a_model)
  {
    // The names read anywhere, but for the shape a label statement labels.
    std::set<std::string> read;

    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        const Node* labeled = (statement.m_kind == SK::Label && !statement.m_expr.m_children.empty())
                                ? &statement.m_expr.m_children[0]
                                : nullptr;

        const auto collect = [&](const Syntax::File&, const Node& a_expression) {
          visit(a_expression, [&](const Node& a_node) {
            if (a_node.m_kind == NK::Name && &a_node != labeled) {
              read.insert(a_node.m_text);
            }
          });
        };

        collect(f, statement.m_expr);

        for (const Syntax::Property& property : statement.m_properties.m_entries) {
          collect(f, property.m_value);
        }

        for (const Syntax::DomainItem& item : statement.m_items) {
          for (const Syntax::Property& property : item.m_properties.m_entries) {
            collect(f, property.m_value);
          }

          for (const Node& listed : item.m_list) {
            collect(f, listed);
          }
        }
      }
    }

    std::vector<std::string> unused;

    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        if (statement.m_kind == SK::Value && !statement.m_param && read.count(statement.m_name) == 0 &&
            isShape(a_model, statement.m_expr)) {
          unused.push_back(statement.m_name);
        }
      }
    }

    return unused;
  }

  // -------------------------------------------------------------------------------------------------------------------
  // Operands moved and combined
  // -------------------------------------------------------------------------------------------------------------------

  /**
   * @brief Where an operand is written: the combination or overlay holding it, which of its children holds the
   * operand (a region, for an overlay), and the operand's node.
   */
  struct Place
  {
    Found    m_holder;
    size_t   m_child   = 0;
    uint32_t m_operand = 0;

    const Node&
    holder() const
    {
      return m_holder.node();
    }

    // The operand's text: a combination's child, a region's shape.
    const Node&
    operand() const
    {
      const Node& child = holder().m_children[m_child];

      return (holder().m_kind == NK::Overlay && !child.m_children.empty()) ? child.m_children[0] : child;
    }
  };

  /**
   * @brief The node above a node made by another call, and the child of that call holding the node.
   * @return They, or nothing for the object and a node whose call is not found.
   */
  static std::optional<std::pair<uint32_t, Place>>
  heldBy(const Model<T>& a_model, const uint32_t a_node)
  {
    const ExprIndex<T>& index = a_model.index();
    const Span*         at    = callOf(a_model, a_node);

    if (at == nullptr || a_node == 0 || a_node >= index.getNumNodes()) {
      return std::nullopt;
    }

    uint32_t parent = index.getNode(a_node).m_parent;

    while (parent != ExprIndex<T>::None &&
           (callOf(a_model, parent) == nullptr || same(*callOf(a_model, parent), *at))) {
      parent = index.getNode(parent).m_parent;
    }

    if (parent == ExprIndex<T>::None) {
      return std::nullopt;
    }

    std::optional<Found> found = find(a_model, *callOf(a_model, parent));

    if (!found.has_value()) {
      return std::nullopt;
    }

    const int k = childHolding(a_model, found->node(), *at);

    if (k < 0) {
      return std::nullopt;
    }

    return std::make_pair(parent, Place{*found, static_cast<size_t>(k), a_node});
  }

  /**
   * @brief Where a node is an operand: up through what holds it (a translation, a label) to the nearest combination
   * or overlay, as remove() takes it out.
   * @return The place, or nothing for the object and a node in no combination or overlay.
   */
  static std::optional<Place>
  placeOf(const Model<T>& a_model, const uint32_t a_node)
  {
    uint32_t n = a_node;

    for (size_t depth = 0; depth < 256; depth++) {
      const auto held = heldBy(a_model, n);

      if (!held.has_value()) {
        return std::nullopt;
      }
      if (held->second.holder().m_kind == NK::Overlay || isCombination(held->second.holder())) {
        return held->second;
      }

      n = held->first;
    }

    return std::nullopt;
  }

  /**
   * @brief Whether a node is another or under it.
   */
  static bool
  isUnder(const Model<T>& a_model, uint32_t a_node, const uint32_t a_above)
  {
    const ExprIndex<T>& index = a_model.index();

    for (size_t depth = 0; a_node != ExprIndex<T>::None && depth < index.getNumNodes(); depth++) {
      if (a_node == a_above) {
        return true;
      }

      a_node = index.getNode(a_node).m_parent;
    }

    return false;
  }

  /**
   * @brief The child of a difference that is the shape the others are taken from, or -1 (for another combination too).
   */
  static int
  firstOperand(const Node& a_holder)
  {
    if (!isCombination(a_holder) || !hasFirst(a_holder)) {
      return -1;
    }

    return bound(a_holder, *Language::builtin(a_holder.m_text))[0];
  }

  /**
   * @brief Why a shape's text cannot be used in a statement: a value or a param it reads defined in the statement's
   * file at or after the statement. "" when it can.
   */
  static std::string
  readTooEarly(const Model<T>& a_model, const Node& a_shape, const Syntax::File& a_file, const Span& a_statement)
  {
    std::string refusal;

    visit(a_shape, [&](const Node& a_node) {
      if (!refusal.empty() || a_node.m_kind != NK::Name) {
        return;
      }

      const Syntax::Statement* value = definition(a_model, a_node.m_text);

      if (value != nullptr && value->m_span.m_file == a_file.m_name && value->m_span.m_begin >= a_statement.m_begin) {
        refusal = a_node.m_text + " would be used before it is defined";
      }
    });

    return refusal;
  }

  /**
   * @brief Why a value cannot be used in a statement, as readTooEarly(); "" when it can.
   */
  static std::string
  valueTooEarly(const Model<T>& a_model, const std::string& a_name, const Syntax::File& a_file, const Span& a_statement)
  {
    Node name;

    name.m_kind = NK::Name;
    name.m_text = a_name;

    return readTooEarly(a_model, name, a_file, a_statement);
  }

  /**
   * @brief The values to move up for a statement to read what some texts and names read: each value defined in the
   * statement's file at or after the statement, and the values it reads that are defined there too, in file order.
   * @details They keep their order, so a value still comes after those it reads. A param is not moved (params keep
   * their blocks), nor a value whose statement another edit changes (a_changed, the statement itself included).
   * @param[in]  a_model     The model.
   * @param[in]  a_shapes    Texts read at the statement.
   * @param[in]  a_names     Names read at the statement.
   * @param[in]  a_file      The statement's file.
   * @param[in]  a_statement The statement.
   * @param[in]  a_changed   Statements other edits change.
   * @param[out] a_moved     The statements to move.
   * @return Why one cannot be moved; "" when they can (or none needs to be).
   */
  static std::string
  toMoveUp(const Model<T>&                              a_model,
           const std::vector<const Node*>&              a_shapes,
           const std::vector<std::string>&              a_names,
           const Syntax::File&                          a_file,
           const Syntax::Statement&                     a_statement,
           const std::vector<const Syntax::Statement*>& a_changed,
           std::vector<const Syntax::Statement*>&       a_moved)
  {
    std::vector<std::string> pending = a_names;
    std::set<std::string>    seen;

    const auto reads = [&](const Node& a_node) {
      visit(a_node, [&](const Node& a_name) {
        if (a_name.m_kind == NK::Name) {
          pending.push_back(a_name.m_text);
        }
      });
    };

    for (const Node* shape : a_shapes) {
      reads(*shape);
    }

    while (!pending.empty()) {
      const std::string name = pending.back();

      pending.pop_back();

      if (!seen.insert(name).second) {
        continue;
      }

      const Syntax::Statement* value = definition(a_model, name);

      if (value == nullptr || value->m_span.m_file != a_file.m_name ||
          value->m_span.m_begin < a_statement.m_span.m_begin) {
        continue;
      }

      const bool changed =
        value == &a_statement || std::find(a_changed.begin(), a_changed.end(), value) != a_changed.end();

      if (value->m_param || changed) {
        return name + " would be used before it is defined";
      }

      a_moved.push_back(value);

      reads(value->m_expr);
    }

    std::sort(a_moved.begin(), a_moved.end(), [](const Syntax::Statement* a_first, const Syntax::Statement* a_second) {
      return a_first->m_span.m_begin < a_second->m_span.m_begin;
    });

    return "";
  }

  /**
   * @brief The edits moving statements up before a statement: each taken out of its line, all put before the
   * statement in one place (as newValue() places a value), followed by a_more (a new value's definition) when given.
   */
  static Edits
  movedUp(const Syntax::File&                          a_file,
          const Syntax::Statement&                     a_user,
          const std::vector<const Syntax::Statement*>& a_moved,
          const std::string&                           a_more)
  {
    Edits       edits;
    std::string definitions;

    for (const Syntax::Statement* statement : a_moved) {
      edits.push_back(removeLine(a_file, statement->m_span));

      definitions += (definitions.empty() ? "" : "\n") + text(a_file, statement->m_span);
    }

    if (a_moved.empty()) {
      if (!a_more.empty()) {
        edits.push_back(newValue(a_file, a_user, a_more));
      }

      return edits;
    }
    if (!a_more.empty()) {
      definitions += "\n" + a_more;
    }

    // After the last value before the statement, else on the lines right above it.
    TextEdit put = newValue(a_file, a_user, definitions);

    if (put.m_begin == a_user.m_span.m_begin) {
      put.m_text = definitions + "\n";
    }

    edits.push_back(put);

    return edits;
  }

  /**
   * @brief A combination's operands (positional children) or an overlay's regions, written anew: each the child it
   * was (with the edits inside it applied) or a new text.
   */
  struct Rewrite
  {
    const Syntax::File* m_file   = nullptr;
    const Node*         m_holder = nullptr;

    // Each operand afterwards: a child's index, or -1 for m_texts' text at the same place.
    std::vector<int>         m_children;
    std::vector<std::string> m_texts;

    // A child that keeps its place but is written anew (the combination replacing the first node combined).
    int         m_replaced = -1;
    std::string m_replacement;
  };

  /**
   * @brief A rewrite of a holder leaving it as it is.
   */
  static Rewrite
  rewriteOf(const Syntax::File& a_file, const Node& a_holder)
  {
    Rewrite rewrite;

    rewrite.m_file   = &a_file;
    rewrite.m_holder = &a_holder;

    for (size_t k = 0; k < a_holder.m_children.size(); k++) {
      const bool positional =
        a_holder.m_kind == NK::Overlay || k >= a_holder.m_keys.size() || a_holder.m_keys[k].empty();

      if (positional) {
        rewrite.m_children.push_back(static_cast<int>(k));
        rewrite.m_texts.emplace_back();
      }
    }

    return rewrite;
  }

  /**
   * @brief A span's text with the edits inside it applied; those edits are taken out of a_pending.
   */
  static std::string
  textWith(const Syntax::File& a_file, const Span& a_span, Edits& a_pending)
  {
    Edits inside;
    Edits outside;

    for (TextEdit& edit : a_pending) {
      const bool in = edit.m_file == a_file.m_name && edit.m_begin >= a_span.m_begin && edit.m_end <= a_span.m_end;

      (in ? inside : outside).push_back(std::move(edit));
    }

    a_pending = std::move(outside);

    std::string result = text(a_file, a_span);

    for (const TextEdit& edit : ordered(inside)) {
      result.replace(edit.m_begin - a_span.m_begin, edit.m_end - edit.m_begin, edit.m_text);
    }

    return result;
  }

  /**
   * @brief Operands written again in another order or number, each with its own comments: the comment lines right
   * above it and the comment ending its line go with it, and the operands are joined as the first two were (on one
   * line, or a line each with the comma, if any, before a comment).
   * @param[in] a_file     The file.
   * @param[in] a_holder   The overlay or combination.
   * @param[in] a_operands Its operands as written (children's indices, in order; at least one).
   * @param[in] a_items    The texts written in their place.
   * @param[in] a_sources  For each text, the child it is (its comments go with it), or -1 for a new one.
   * @param[in] a_comma    Whether operands are separated by commas.
   * @return The edit, over the operands and their comments.
   */
  static TextEdit
  joined(const Syntax::File&             a_file,
         const Node&                     a_holder,
         const std::vector<size_t>&      a_operands,
         const std::vector<std::string>& a_items,
         const std::vector<int>&         a_sources,
         const bool                      a_comma)
  {
    const std::string& t     = a_file.m_text;
    const Node&        first = a_holder.m_children[a_operands.front()];
    const Node&        last  = a_holder.m_children[a_operands.back()];

    const auto onlyComment = [&](const size_t a_line) {
      const size_t word = firstWordOf(t, a_line);

      return word < t.size() && t[word] == '#';
    };

    const auto lineText = [&](const size_t a_line) {
      const size_t word = firstWordOf(t, a_line);
      const size_t end  = t.find('\n', word);

      return t.substr(word, (end == std::string::npos ? t.size() : end) - word);
    };

    // An operand's comment lines above it (after the operand before, or the bracket opening the list), and the comment
    // ending its line (with nothing but commas before it).
    const auto leading = [&](const size_t a_index, size_t& a_top) {
      const Node& child = a_holder.m_children[a_operands[a_index]];
      size_t      bound = a_index > 0 ? size_t(a_holder.m_children[a_operands[a_index - 1]].m_span.m_end)
                                      : size_t(a_holder.m_span.m_begin);

      if (a_index == 0) {
        const size_t open = t.find_last_of("({", child.m_span.m_begin);

        bound = (open != std::string::npos && open >= bound) ? open : bound;
      }

      std::vector<std::string> lines;

      a_top = child.m_span.m_begin;

      size_t line = lineStartOf(t, child.m_span.m_begin);

      while (line > 0 && lineStartOf(t, line - 1) > bound) {
        const size_t above = lineStartOf(t, line - 1);

        if (!onlyComment(above)) {
          break;
        }

        lines.insert(lines.begin(), lineText(above));

        line  = above;
        a_top = firstWordOf(t, above);
      }

      return lines;
    };

    const auto trailing = [&](const size_t a_index, size_t& a_end) {
      const Node&  child = a_holder.m_children[a_operands[a_index]];
      const size_t end   = t.find('\n', child.m_span.m_end);
      const size_t stop  = end == std::string::npos ? t.size() : end;
      const size_t hash  = t.find('#', child.m_span.m_end);

      a_end = child.m_span.m_end;

      if (hash == std::string::npos || hash >= stop || t.find_first_not_of(", \t", child.m_span.m_end) != hash) {
        return std::string();
      }

      a_end = stop;

      return t.substr(hash, stop - hash);
    };

    // A line each, when the first two operands are (or the only one is on a line of its own).
    const size_t at =
      lineStartOf(t, (a_operands.size() >= 2 ? a_holder.m_children[a_operands[1]] : first).m_span.m_begin);
    const std::string indent    = t.substr(at, firstWordOf(t, at) - at);
    const bool        multiline = a_operands.size() >= 2 ? t.find('\n', first.m_span.m_end) <
                                                      size_t(a_holder.m_children[a_operands[1]].m_span.m_begin)
                                                         : firstWordOf(t, at) == size_t(first.m_span.m_begin);

    std::vector<std::vector<std::string>> leads(a_operands.size());
    std::vector<std::string>              trails(a_operands.size());

    size_t begin = first.m_span.m_begin;
    size_t end   = last.m_span.m_end;

    for (size_t i = 0; multiline && i < a_operands.size(); i++) {
      size_t top   = 0;
      size_t after = 0;

      leads[i]  = leading(i, top);
      trails[i] = trailing(i, after);

      if (i == 0) {
        begin = top;
      }
      if (i + 1 == a_operands.size()) {
        end = after;
      }
    }

    std::string text;

    for (size_t i = 0; i < a_items.size(); i++) {
      const bool   more   = i + 1 < a_items.size();
      const int    source = a_sources[i];
      const size_t index =
        size_t(std::find(a_operands.begin(), a_operands.end(), size_t(source < 0 ? 0 : source)) - a_operands.begin());
      const bool known = source >= 0 && index < a_operands.size();

      if (known) {
        for (const std::string& comment : leads[index]) {
          text += comment + "\n" + indent;
        }
      }

      text += a_items[i] + (more && a_comma ? "," : "");

      if (known && !trails[index].empty()) {
        text += "  " + trails[index];
      }
      if (more) {
        text += multiline ? "\n" + indent : (a_comma ? " " : "\n" + indent);
      }
    }

    return TextEdit{a_file.m_name, uint32_t(begin), uint32_t(end), text};
  }

  /**
   * @brief The edit a rewrite makes, with the pending edits inside the children it keeps applied to them.
   * @param[in]     a_rewrite The rewrite.
   * @param[in,out] a_pending The edits of rewrites inside it; those inside it are taken out.
   * @param[out]    a_refusal Why it cannot be made (an overlay with no region left).
   * @return The edit; nothing when refused.
   */
  static std::optional<TextEdit>
  render(const Rewrite& a_rewrite, Edits& a_pending, std::string& a_refusal)
  {
    const Syntax::File& f      = *a_rewrite.m_file;
    const Node&         holder = *a_rewrite.m_holder;
    const bool          over   = holder.m_kind == NK::Overlay;

    // Each operand's text afterwards.
    const auto childText = [&](const size_t a_child) {
      if (static_cast<int>(a_child) == a_rewrite.m_replaced) {
        return a_rewrite.m_replacement;
      }

      return textWith(f, holder.m_children[a_child].m_span, a_pending);
    };

    std::vector<std::string> items;

    for (size_t i = 0; i < a_rewrite.m_children.size(); i++) {
      items.push_back(a_rewrite.m_children[i] >= 0 ? childText(static_cast<size_t>(a_rewrite.m_children[i]))
                                                   : a_rewrite.m_texts[i]);
    }

    // The keyed children of a combination (a smooth union's radius) stay.
    std::vector<size_t> keyed;

    for (size_t k = 0; !over && k < holder.m_children.size(); k++) {
      if (k < holder.m_keys.size() && !holder.m_keys[k].empty()) {
        keyed.push_back(k);
      }
    }

    // Edits left inside the holder were in children it drops.
    const auto drop = [&]() {
      a_pending.erase(std::remove_if(a_pending.begin(),
                                     a_pending.end(),
                                     [&](const TextEdit& a_edit) {
                                       return a_edit.m_file == f.m_name && a_edit.m_begin >= holder.m_span.m_begin &&
                                              a_edit.m_end <= holder.m_span.m_end;
                                     }),
                      a_pending.end());
    };

    if (over) {
      if (items.empty()) {
        a_refusal = "an overlay keeps one region at least";

        return std::nullopt;
      }

      if (holder.m_children.empty()) {
        const uint32_t brace = closing(f, holder, '}');
        std::string    regions;

        for (const std::string& item : items) {
          regions += "  " + item + "\n";
        }

        return TextEdit{f.m_name, brace, brace, regions};
      }

      std::vector<size_t> regions(holder.m_children.size());

      for (size_t k = 0; k < regions.size(); k++) {
        regions[k] = k;
      }

      const TextEdit edit = joined(f, holder, regions, items, a_rewrite.m_children, false);

      drop();

      return edit;
    }

    // A combination left with one shape becomes it; with none, it cannot be.
    const int  base = firstOperand(holder);
    const bool baseKeyed =
      base >= 0 && base < static_cast<int>(holder.m_keys.size()) && !holder.m_keys[static_cast<size_t>(base)].empty();
    const size_t shapes = items.size() + (baseKeyed ? 1 : 0);

    if (shapes == 0) {
      a_refusal = "a combination keeps one shape at least";

      return std::nullopt;
    }
    if (shapes == 1) {
      const std::string remains = items.empty() ? childText(static_cast<size_t>(base)) : items[0];

      drop();

      return TextEdit{f.m_name, holder.m_span.m_begin, holder.m_span.m_end, remains};
    }

    std::vector<size_t> positional;

    for (size_t k = 0; k < holder.m_children.size(); k++) {
      if (k >= holder.m_keys.size() || holder.m_keys[k].empty()) {
        positional.push_back(k);
      }
    }

    // A method's receiver is not separated from the arguments as they are: it is written as a call.
    if (holder.m_kind == NK::Method || positional.empty()) {
      std::string call = holder.m_text + "(";

      for (size_t i = 0; i < items.size(); i++) {
        call += (i > 0 ? ", " : "") + items[i];
      }

      for (const size_t k : keyed) {
        call += ", " + holder.m_keys[k] + " = " + childText(k);
      }

      drop();

      return TextEdit{f.m_name, holder.m_span.m_begin, holder.m_span.m_end, call + ")"};
    }

    const Node& first = holder.m_children[positional.front()];
    const Node& last  = holder.m_children[positional.back()];

    // The keyed children written between the operands go after them.
    std::vector<std::string> written = items;
    std::vector<int>         sources = a_rewrite.m_children;

    for (const size_t k : keyed) {
      const Span& span = holder.m_children[k].m_span;

      if (span.m_begin > first.m_span.m_begin && span.m_end < last.m_span.m_end) {
        written.push_back(holder.m_keys[k] + " = " + childText(k));
        sources.push_back(-1);
      }
    }

    const TextEdit edit = joined(f, holder, positional, written, sources, true);

    drop();

    return edit;
  }

  /**
   * @brief The edits of rewrites (inner holders first, so that an outer one carries an inner one's edit) and of other
   * edits: a_inner ones inside the holders' children, a_outer ones elsewhere.
   */
  static EditResult
  rewritten(std::vector<Rewrite> a_rewrites, Edits a_inner, const Edits& a_outer)
  {
    std::stable_sort(a_rewrites.begin(), a_rewrites.end(), [](const Rewrite& a_first, const Rewrite& a_second) {
      return a_first.m_holder->m_span.m_end - a_first.m_holder->m_span.m_begin <
             a_second.m_holder->m_span.m_end - a_second.m_holder->m_span.m_begin;
    });

    Edits pending = std::move(a_inner);

    for (const Rewrite& rewrite : a_rewrites) {
      std::string                   refusal;
      const std::optional<TextEdit> edit = render(rewrite, pending, refusal);

      if (!edit.has_value()) {
        return EditResult{{}, refusal};
      }

      pending.push_back(*edit);
    }

    pending.insert(pending.end(), a_outer.begin(), a_outer.end());

    return EditResult{ordered(pending), ""};
  }

  /**
   * @brief A name for a new region not taken: a value's name when no region has it, else region1, region2, ...
   */
  static std::string
  regionName(const Model<T>& a_model, const Node& a_shape)
  {
    const std::set<std::string> regions = namesOf(a_model, NameKind::Region);

    if (a_shape.m_kind == NK::Name && regions.count(a_shape.m_text) == 0) {
      return a_shape.m_text;
    }

    for (int next = 1;; next++) {
      const std::string name = "region" + std::to_string(next);

      if (!isTaken(a_model, name)) {
        return name;
      }
    }
  }

  static EditResult
  moveNode(const Model<T>& a_model, const uint32_t a_node, const uint32_t a_into, const uint32_t a_index)
  {
    if (!a_model.hasObject()) {
      return {{}, "the model is empty"};
    }

    const ExprIndex<T>& index = a_model.index();

    if (a_node >= index.getNumNodes() || a_into >= index.getNumNodes()) {
      return {{}, "no such node"};
    }
    if (a_node == 0) {
      return {{}, "the object itself cannot be moved"};
    }

    const std::optional<Place> from = placeOf(a_model, a_node);

    if (!from.has_value()) {
      return {{}, "only an operand of a combination or a region of an overlay can be moved"};
    }

    const Node& source = from->holder();

    if (firstOperand(source) == static_cast<int>(from->m_child)) {
      return {{}, "a difference's first operand stays: the other operands are taken from it"};
    }
    if (isUnder(a_model, a_into, from->m_operand)) {
      return {{}, "a node cannot go into itself or a node under it"};
    }

    const Span*                at     = callOf(a_model, a_into);
    const std::optional<Found> target = at != nullptr ? find(a_model, *at) : std::nullopt;

    if (!target.has_value() || (target->node().m_kind != NK::Overlay && !isCombination(target->node()))) {
      return {{}, "a node can only go into a combination or an overlay"};
    }

    const Node& into   = target->node();
    const Node& moved  = source.m_children[from->m_child];
    const Node& shape  = from->operand();
    const Span& within = moved.m_span;

    if (from->m_holder.m_file == target->m_file && into.m_span.m_begin >= within.m_begin &&
        into.m_span.m_end <= within.m_end) {
      return {{}, "a node cannot go into itself or a node under it"};
    }

    std::vector<const Syntax::Statement*> moveUp;

    if (&into != &source) {
      const std::string early =
        toMoveUp(a_model, {&shape}, {}, *target->m_file, *target->m_statement, {from->m_holder.m_statement}, moveUp);

      if (!early.empty()) {
        return {{}, early};
      }
    }

    // Its text where it goes.
    const bool  toOverlay   = into.m_kind == NK::Overlay;
    const bool  fromOverlay = source.m_kind == NK::Overlay;
    std::string placed      = text(*from->m_holder.m_file, shape.m_span);

    if (toOverlay && fromOverlay) {
      placed = text(*from->m_holder.m_file, moved.m_span);
    }
    else if (toOverlay) {
      placed = "region " + regionName(a_model, shape) + " = " + placed;
    }

    // Its place among the operands afterwards, after a difference's first one.
    const auto insert = [&](Rewrite& a_rewrite, const int a_child, const std::string& a_text) -> std::string {
      const size_t at     = a_index < a_rewrite.m_children.size() ? a_index : a_rewrite.m_children.size();
      const int    first  = firstOperand(*a_rewrite.m_holder);
      const bool beforeIt = first >= 0 && at == 0 && !a_rewrite.m_children.empty() && a_rewrite.m_children[0] == first;

      if (beforeIt) {
        return "nothing goes before a difference's first operand: the other operands are taken from it";
      }

      a_rewrite.m_children.insert(a_rewrite.m_children.begin() + static_cast<std::ptrdiff_t>(at), a_child);
      a_rewrite.m_texts.insert(a_rewrite.m_texts.begin() + static_cast<std::ptrdiff_t>(at), a_text);

      return "";
    };

    const auto takeOut = [&](Rewrite& a_rewrite) {
      for (size_t i = 0; i < a_rewrite.m_children.size(); i++) {
        if (a_rewrite.m_children[i] == static_cast<int>(from->m_child)) {
          a_rewrite.m_children.erase(a_rewrite.m_children.begin() + static_cast<std::ptrdiff_t>(i));
          a_rewrite.m_texts.erase(a_rewrite.m_texts.begin() + static_cast<std::ptrdiff_t>(i));

          break;
        }
      }
    };

    // Within its holder: reordered.
    if (&into == &source) {
      Rewrite reorder = rewriteOf(*from->m_holder.m_file, source);

      takeOut(reorder);

      const std::string refusal = insert(reorder, static_cast<int>(from->m_child), "");

      if (!refusal.empty()) {
        return {{}, refusal};
      }

      EditResult result = rewritten({reorder}, {}, {});

      // Nothing changes when it goes back where it was.
      if (result.m_edits.size() == 1 &&
          result.m_edits[0].m_text ==
            text(*from->m_holder.m_file,
                 Span{source.m_span.m_file, result.m_edits[0].m_begin, result.m_edits[0].m_end, 0, 0})) {
        result.m_edits.clear();
      }

      return result;
    }

    Rewrite out = rewriteOf(*from->m_holder.m_file, source);
    Rewrite in  = rewriteOf(*target->m_file, into);

    takeOut(out);

    const std::string refusal = insert(in, -1, placed);

    if (!refusal.empty()) {
      return {{}, refusal};
    }

    return rewritten({out, in}, {}, movedUp(*target->m_file, *target->m_statement, moveUp, ""));
  }

  /**
   * @brief A name not taken for a new value: an operation's name and 1, 2, ...
   */
  static std::string
  freshName(const Model<T>& a_model, const std::string& a_base)
  {
    for (int next = 1;; next++) {
      const std::string name = a_base + std::to_string(next);

      if (!isTaken(a_model, name)) {
        return name;
      }
    }
  }

  /**
   * @brief Text without the spaces around it.
   */
  static std::string
  trimmed(const std::string& a_text)
  {
    const size_t begin = a_text.find_first_not_of(" \t\n");

    return begin == std::string::npos ? std::string()
                                      : a_text.substr(begin, a_text.find_last_not_of(" \t\n") - begin + 1);
  }

  /**
   * @brief Whether a node is a combination of an operation whose other arguments (keyed: a smooth union's radius) are
   * the ones given: what combine() adds the other shapes to.
   */
  static bool
  joins(const Model<T>&              a_model,
        const uint32_t               a_node,
        const std::string&           a_operation,
        const std::vector<Argument>& a_arguments)
  {
    const Span*                at    = callOf(a_model, a_node);
    const std::optional<Found> found = at != nullptr ? find(a_model, *at) : std::nullopt;

    if (!found.has_value() || !isCombination(found->node()) || found->node().m_text != a_operation) {
      return false;
    }

    const Node& holder = found->node();

    std::vector<Argument> keyed;

    for (size_t k = 0; k < holder.m_children.size(); k++) {
      if (k < holder.m_keys.size() && !holder.m_keys[k].empty()) {
        keyed.emplace_back(holder.m_keys[k], trimmed(text(*found->m_file, holder.m_children[k].m_span)));
      }
    }

    if (keyed.size() != a_arguments.size()) {
      return false;
    }

    for (const Argument& argument : a_arguments) {
      if (std::find(keyed.begin(), keyed.end(), Argument(argument.first, trimmed(argument.second))) == keyed.end()) {
        return false;
      }
    }

    return true;
  }

  /**
   * @brief combine() into a combination given, a_nodes[a_into]: the other nodes taken out of where they are and, with
   * the parts, added after its operands, where it is written.
   */
  static EditResult
  joined(const Model<T>&                 a_model,
         const std::vector<uint32_t>&    a_nodes,
         const size_t                    a_into,
         const std::vector<std::string>& a_values)
  {
    const Found         into = *find(a_model, *callOf(a_model, a_nodes[a_into]));
    const Node&         join = into.node();
    const Syntax::File& file = *into.m_file;

    std::vector<Rewrite>                  rewrites{rewriteOf(file, join)};
    std::vector<std::string>              added;
    std::vector<const Node*>              shapes;
    std::vector<const Syntax::Statement*> changed;

    for (size_t i = 0; i < a_nodes.size(); i++) {
      if (i == a_into) {
        continue;
      }

      const std::optional<Place> place = placeOf(a_model, a_nodes[i]);

      if (!place.has_value()) {
        return {{}, "a node in no combination or overlay can only be the first node"};
      }
      if (firstOperand(place->holder()) == static_cast<int>(place->m_child)) {
        return {{}, "a difference's first operand can only be the first node: the other operands are taken from it"};
      }

      Rewrite* rewrite = nullptr;

      for (Rewrite& r : rewrites) {
        rewrite = r.m_holder == &place->holder() ? &r : rewrite;
      }

      if (rewrite == nullptr) {
        rewrites.push_back(rewriteOf(*place->m_holder.m_file, place->holder()));

        rewrite = &rewrites.back();
      }

      for (size_t c = 0; c < rewrite->m_children.size(); c++) {
        if (rewrite->m_children[c] == static_cast<int>(place->m_child)) {
          rewrite->m_children.erase(rewrite->m_children.begin() + static_cast<std::ptrdiff_t>(c));
          rewrite->m_texts.erase(rewrite->m_texts.begin() + static_cast<std::ptrdiff_t>(c));

          break;
        }
      }

      shapes.push_back(&place->operand());
      changed.push_back(place->m_holder.m_statement);
      added.push_back(text(*place->m_holder.m_file, place->operand().m_span));
    }

    std::vector<const Syntax::Statement*> moveUp;

    const std::string early = toMoveUp(a_model, shapes, a_values, file, *into.m_statement, changed, moveUp);

    if (!early.empty()) {
      return {{}, early};
    }

    added.insert(added.end(), a_values.begin(), a_values.end());

    for (const std::string& shape : added) {
      rewrites.front().m_children.push_back(-1);
      rewrites.front().m_texts.push_back(shape);
    }

    return rewritten(rewrites, {}, movedUp(file, *into.m_statement, moveUp, ""));
  }

  static EditResult
  combine(const Model<T>&                 a_model,
          const std::vector<uint32_t>&    a_nodes,
          const std::vector<std::string>& a_values,
          std::string_view                a_operation,
          std::string_view                a_name,
          const std::vector<Argument>&    a_arguments)
  {
    const std::string  operation(a_operation);
    const std::string  name(a_name);
    const BuiltinSpec* spec = Language::builtin(operation);

    if (spec == nullptr || spec->m_kind != BuiltinKind::Combination) {
      return {{}, operation + " is not a combination"};
    }

    std::vector<uint32_t> nodes;

    for (const uint32_t node : a_nodes) {
      if (std::find(nodes.begin(), nodes.end(), node) == nodes.end()) {
        nodes.push_back(node);
      }
    }

    if (nodes.size() + a_values.size() < 2) {
      return {{}, "a combination takes two shapes at least"};
    }
    if (!name.empty() && (!isNewName(name) || isTaken(a_model, name))) {
      return {{}, name + " cannot be a new value's name: it is not a name, is reserved or is taken"};
    }

    for (const std::string& value : a_values) {
      const Syntax::Statement* statement = definition(a_model, value);

      if (statement == nullptr || statement->m_param || !isShape(a_model, statement->m_expr)) {
        return {{}, "no part is named " + value};
      }
    }

    std::string rest;

    for (const std::string& value : a_values) {
      rest += ", " + value;
    }

    for (const Argument& argument : a_arguments) {
      rest += ", " + (argument.first.empty() ? "" : argument.first + " = ") + argument.second;
    }

    // Parts only: a new value.
    if (nodes.empty()) {
      const std::string named = name.empty() ? freshName(a_model, operation) : name;
      const std::string call  = operation + "(" + rest.substr(2) + ")";

      if (!a_model.hasObject()) {
        const Edits edits = addShape(a_model, call, named, NoNode);

        return {edits, edits.empty() ? "the combination cannot be added" : ""};
      }

      const auto                            object = objectStatement(a_model);
      std::vector<const Syntax::Statement*> moveUp;

      const std::string early = toMoveUp(a_model, {}, a_values, *object->first, *object->second, {}, moveUp);

      if (!early.empty()) {
        return {{}, early};
      }

      return {ordered(movedUp(*object->first, *object->second, moveUp, named + " = " + call)), ""};
    }

    if (!a_model.hasObject()) {
      return {{}, "the model is empty"};
    }

    const ExprIndex<T>& index = a_model.index();

    for (const uint32_t node : nodes) {
      if (node >= index.getNumNodes()) {
        return {{}, "no such node"};
      }
    }

    for (size_t i = 0; i < nodes.size(); i++) {
      for (size_t j = 0; j < nodes.size(); j++) {
        if (i != j && isUnder(a_model, nodes[j], nodes[i])) {
          return {{}, "a node given is under another one given: give one of them"};
        }
      }
    }

    // A node that is a combination of the operation already takes the others.
    const bool fromFirst = !spec->m_args.empty() && spec->m_args[0].m_kind == ArgKind::Shape;

    for (size_t i = 0; i < nodes.size() && (i == 0 || !fromFirst); i++) {
      if (joins(a_model, nodes[i], operation, a_arguments)) {
        return joined(a_model, nodes, i, a_values);
      }
    }

    const auto combined = [&](const std::string& a_first, const std::string& a_others) {
      return operation + "(" + a_first + a_others + rest + ")";
    };

    // The object itself: it becomes the combination (and the nodes under it cannot be given too).
    if (nodes[0] == 0) {
      const auto                            object    = objectStatement(a_model);
      const Syntax::File&                   f         = *object->first;
      const Syntax::Statement&              statement = *object->second;
      std::vector<const Syntax::Statement*> moveUp;

      const std::string early = toMoveUp(a_model, {}, a_values, f, statement, {}, moveUp);

      if (!early.empty()) {
        return {{}, early};
      }

      const std::string whole = combined(text(f, statement.m_expr.m_span), "");
      const Span&       expr  = statement.m_expr.m_span;

      Edits edits = movedUp(f, statement, moveUp, name.empty() ? "" : name + " = " + whole);

      edits.push_back(TextEdit{f.m_name, expr.m_begin, expr.m_end, name.empty() ? whole : name});

      return {ordered(edits), ""};
    }

    // Where the first node is: the child of the call above it holding it.
    const auto first = heldBy(a_model, nodes[0]);

    if (!first.has_value()) {
      return {{}, "the first node's place is not found"};
    }

    const Place&        at   = first->second;
    const Syntax::File& file = *at.m_holder.m_file;

    // The others, taken out of their combinations and overlays.
    std::vector<Rewrite>                  rewrites;
    std::string                           others;
    std::vector<const Node*>              shapes;
    std::vector<const Syntax::Statement*> changed;

    const auto rewriteFor = [&](const Place& a_place) -> Rewrite& {
      for (Rewrite& rewrite : rewrites) {
        if (rewrite.m_holder == &a_place.holder()) {
          return rewrite;
        }
      }

      rewrites.push_back(rewriteOf(*a_place.m_holder.m_file, a_place.holder()));

      return rewrites.back();
    };

    for (size_t i = 1; i < nodes.size(); i++) {
      const std::optional<Place> place = placeOf(a_model, nodes[i]);

      if (!place.has_value()) {
        return {{}, "only the first node can be one in no combination or overlay"};
      }
      if (firstOperand(place->holder()) == static_cast<int>(place->m_child)) {
        return {{}, "a difference's first operand can only be the first node: the other operands are taken from it"};
      }
      if (&place->holder() == &at.holder() && place->m_child == at.m_child) {
        return {{}, "two nodes given are the same operand"};
      }

      shapes.push_back(&place->operand());
      changed.push_back(place->m_holder.m_statement);

      Rewrite& rewrite = rewriteFor(*place);

      for (size_t c = 0; c < rewrite.m_children.size(); c++) {
        if (rewrite.m_children[c] == static_cast<int>(place->m_child)) {
          rewrite.m_children.erase(rewrite.m_children.begin() + static_cast<std::ptrdiff_t>(c));
          rewrite.m_texts.erase(rewrite.m_texts.begin() + static_cast<std::ptrdiff_t>(c));

          break;
        }
      }

      others += ", " + text(*place->m_holder.m_file, place->operand().m_span);
    }

    std::vector<const Syntax::Statement*> moveUp;

    const std::string early = toMoveUp(a_model, shapes, a_values, file, *at.m_holder.m_statement, changed, moveUp);

    if (!early.empty()) {
      return {{}, early};
    }

    // The first node's text, made the combination (or its name).
    const Node&       shape = at.operand();
    const std::string whole = combined(text(file, shape.m_span), others);
    const std::string put   = name.empty() ? whole : name;
    const Edits       outer = movedUp(file, *at.m_holder.m_statement, moveUp, name.empty() ? "" : name + " = " + whole);

    if (at.holder().m_kind == NK::Overlay || isCombination(at.holder())) {
      Rewrite&    rewrite = rewriteFor(at);
      const Node& child   = at.holder().m_children[at.m_child];

      rewrite.m_replaced    = static_cast<int>(at.m_child);
      rewrite.m_replacement = text(file, Span{file.m_name, child.m_span.m_begin, shape.m_span.m_begin, 0, 0}) + put +
                              text(file, Span{file.m_name, shape.m_span.m_end, child.m_span.m_end, 0, 0});

      return rewritten(rewrites, {}, outer);
    }

    return rewritten(rewrites, {TextEdit{file.m_name, shape.m_span.m_begin, shape.m_span.m_end, put}}, outer);
  }

  /**
   * @brief Where a node is a region's shape: the overlay, its region, and the node; nothing for any other node. The
   * object's overlay's k-th node under it is its k-th region's shape.
   */
  static std::optional<Place>
  regionPlace(const Model<T>& a_model, const uint32_t a_node)
  {
    const ExprIndex<T>& index = a_model.index();

    if (a_node == 0U || a_node >= index.getNumNodes() || index.getNode(a_node).m_parent != 0U) {
      return std::nullopt;
    }

    const Span*                at      = callOf(a_model, 0U);
    const std::optional<Found> overlay = at != nullptr ? find(a_model, *at) : std::nullopt;

    if (!overlay.has_value() || overlay->node().m_kind != NK::Overlay) {
      return std::nullopt;
    }

    size_t k = 0;

    for (uint32_t n = 1; n < a_node; n++) {
      k += index.getNode(n).m_parent == 0U ? 1 : 0;
    }

    if (k >= overlay->node().m_children.size() || overlay->node().m_children[k].m_children.empty()) {
      return std::nullopt;
    }

    return Place{*overlay, k, a_node};
  }

  static EditResult
  unwrap(const Model<T>& a_model, const uint32_t a_node)
  {
    if (!a_model.hasObject()) {
      return {{}, "the model is empty"};
    }
    if (a_node >= a_model.index().getNumNodes()) {
      return {{}, "no such node"};
    }

    const Span*          at    = callOf(a_model, a_node);
    std::optional<Found> found = at != nullptr ? find(a_model, *at) : std::nullopt;

    // A region's shape (the reader records no call for it, which is named for its overlay): the overlay's region at
    // the node's place among the overlay's nodes.
    const std::optional<Place> region = regionPlace(a_model, a_node);

    if (region.has_value()) {
      found = region->m_holder;

      found->m_path.push_back(&region->holder().m_children[region->m_child]);
      found->m_path.push_back(&region->operand());
    }

    const BuiltinSpec* spec = found.has_value() ? Language::builtin(found->node().m_text) : nullptr;

    const bool call = found.has_value() && (found->node().m_kind == NK::Call || found->node().m_kind == NK::Method);

    if (!call || spec == nullptr) {
      return {{}, "a shape holds nothing to keep: delete it instead"};
    }

    const Node&         node = found->node();
    const Syntax::File& f    = *found->m_file;

    // A move or a modifier: its shape, where it is written.
    if (spec->m_kind == BuiltinKind::Transform || spec->m_kind == BuiltinKind::Modifier) {
      const std::vector<int> slots = bound(node, *spec);

      for (size_t i = 0; i < spec->m_args.size(); i++) {
        if (spec->m_args[i].m_kind == ArgKind::Shape && slots[i] >= 0) {
          const Node& shape = node.m_children[static_cast<size_t>(slots[i])];

          return {{TextEdit{f.m_name, node.m_span.m_begin, node.m_span.m_end, text(f, shape.m_span)}}, ""};
        }
      }

      return {{}, "the operation's shape is not found"};
    }

    if (spec->m_kind != BuiltinKind::Combination) {
      return {{}, "a shape holds nothing to keep: delete it instead"};
    }

    // A combination: its operands, as they are written.
    std::vector<std::string> operands;
    std::vector<const Node*> shapes;

    for (const int c : rewriteOf(f, node).m_children) {
      shapes.push_back(&node.m_children[static_cast<size_t>(c)]);
      operands.push_back(text(f, shapes.back()->m_span));
    }

    if (operands.empty()) {
      return {{}, "the combination holds no shape"};
    }

    std::vector<const Syntax::Statement*> moveUp;

    // The object itself: a union of them, unless it is the scene's union already.
    if (a_node == 0U) {
      const auto               object    = objectStatement(a_model);
      const Syntax::File&      of        = *object->first;
      const Syntax::Statement& statement = *object->second;

      bool keyed = false;

      for (const std::string& key : statement.m_expr.m_keys) {
        keyed = keyed || !key.empty();
      }

      if (statement.m_expr.m_kind == NK::Call && statement.m_expr.m_text == "union" && !keyed) {
        return {{}, "the scene's union holds its bodies: delete a body, or take its own operation away"};
      }

      const std::string early = toMoveUp(a_model, shapes, {}, of, statement, {}, moveUp);

      if (!early.empty()) {
        return {{}, early};
      }

      std::string joined;

      for (const std::string& operand : operands) {
        joined += (joined.empty() ? "" : ", ") + operand;
      }

      Edits edits = movedUp(of, statement, moveUp, "");

      edits.push_back(
        TextEdit{of.m_name, statement.m_expr.m_span.m_begin, statement.m_expr.m_span.m_end, "union(" + joined + ")"});

      return {ordered(edits), ""};
    }

    const auto held = region.has_value() ? std::make_optional(std::make_pair(0U, *region)) : heldBy(a_model, a_node);

    if (!held.has_value()) {
      return {{}, "the combination's place is not found"};
    }

    const Place&             place     = held->second;
    const Node&              holder    = place.holder();
    const Syntax::File&      hf        = *place.m_holder.m_file;
    const Syntax::Statement& statement = *place.m_holder.m_statement;

    if (holder.m_kind != NK::Overlay && !isCombination(holder)) {
      return {{}, "a " + holder.m_text + " holds one shape: take its operation away first"};
    }
    if (firstOperand(holder) == static_cast<int>(place.m_child) && operands.size() > 1) {
      return {{}, "a difference's first operand is one shape: the others would be taken from all of them"};
    }

    const std::string early = toMoveUp(a_model, shapes, {}, hf, statement, {}, moveUp);

    if (!early.empty()) {
      return {{}, early};
    }

    Rewrite rewrite = rewriteOf(hf, holder);

    size_t where = 0;

    while (where < rewrite.m_children.size() && rewrite.m_children[where] != static_cast<int>(place.m_child)) {
      where++;
    }

    if (where == rewrite.m_children.size()) {
      return {{}, "the combination's place is not found"};
    }

    if (holder.m_kind == NK::Overlay) {
      // The first in the node's region (written as the region was around it), the others regions after it.
      const Node& region = holder.m_children[place.m_child];
      const Node& shape  = place.operand();

      rewrite.m_replaced    = static_cast<int>(place.m_child);
      rewrite.m_replacement = text(hf, Span{hf.m_name, region.m_span.m_begin, shape.m_span.m_begin, 0, 0}) +
                              operands[0] + text(hf, Span{hf.m_name, shape.m_span.m_end, region.m_span.m_end, 0, 0});

      std::set<std::string> taken = namesOf(a_model, NameKind::Region);

      for (size_t k = 1; k < operands.size(); k++) {
        std::string name = shapes[k]->m_kind == NK::Name ? shapes[k]->m_text : std::string();

        for (int next = 1; name.empty() || taken.count(name) > 0; next++) {
          name = "region" + std::to_string(next);
        }

        taken.insert(name);

        rewrite.m_children.insert(rewrite.m_children.begin() + static_cast<std::ptrdiff_t>(where + k), -1);
        rewrite.m_texts.insert(rewrite.m_texts.begin() + static_cast<std::ptrdiff_t>(where + k),
                               "region " + name + " = " + operands[k]);
      }

      return rewritten({rewrite}, {}, movedUp(hf, statement, moveUp, ""));
    }

    // Among the holder's operands, in the node's place.
    rewrite.m_children.erase(rewrite.m_children.begin() + static_cast<std::ptrdiff_t>(where));
    rewrite.m_texts.erase(rewrite.m_texts.begin() + static_cast<std::ptrdiff_t>(where));

    for (size_t k = 0; k < operands.size(); k++) {
      rewrite.m_children.insert(rewrite.m_children.begin() + static_cast<std::ptrdiff_t>(where + k), -1);
      rewrite.m_texts.insert(rewrite.m_texts.begin() + static_cast<std::ptrdiff_t>(where + k), operands[k]);
    }

    return rewritten({rewrite}, {}, movedUp(hf, statement, moveUp, ""));
  }

  // -------------------------------------------------------------------------------------------------------------------
  // Materials and properties
  // -------------------------------------------------------------------------------------------------------------------

  /**
   * @brief Whether a text is a property's name: names joined by dots.
   */
  static bool
  isKey(const std::string& a_key)
  {
    size_t start = 0;

    for (size_t parts = 0; parts <= a_key.size(); parts++) {
      const size_t      dot  = a_key.find('.', start);
      const std::string part = a_key.substr(start, dot == std::string::npos ? std::string::npos : dot - start);

      if (part.empty() || std::isdigit(static_cast<unsigned char>(part[0])) != 0) {
        return false;
      }

      for (const char c : part) {
        if (std::isalnum(static_cast<unsigned char>(c)) == 0 && c != '_') {
          return false;
        }
      }

      if (dot == std::string::npos) {
        return true;
      }

      start = dot + 1;
    }

    return false;
  }

  /**
   * @brief Whether a text is one expression of the language: a property's value, written into braces as it is.
   */
  static bool
  isExpression(const std::string& a_text)
  {
    try {
      (void)Syntax::parseExpression(a_text, "value");
    } catch (const Error&) {
      return false;
    }

    return true;
  }

  /**
   * @brief A properties block's text, `{ key = value, ... }`.
   */
  static std::string
  block(const std::vector<Argument>& a_properties)
  {
    std::string text = "{ ";

    for (size_t i = 0; i < a_properties.size(); i++) {
      text += (i > 0 ? ", " : "") + a_properties[i].first + " = " + a_properties[i].second;
    }

    return text + " }";
  }

  static std::optional<TextEdit>
  addMaterial(const Model<T>& a_model, std::string_view a_name, const std::vector<Argument>& a_properties)
  {
    const std::string name(a_name);

    if (a_model.m_sources.empty() || !isNewName(name) || namesOf(a_model, NameKind::Material).count(name) > 0) {
      return std::nullopt;
    }

    for (const Argument& property : a_properties) {
      if (!isKey(property.first) || !isExpression(property.second)) {
        return std::nullopt;
      }
    }

    const Syntax::File& f    = a_model.m_sources[0];
    const std::string   line = "material " + name + (a_properties.empty() ? "" : " " + block(a_properties));

    const Syntax::Statement* lastMaterial = nullptr;
    const Syntax::Statement* object       = nullptr;

    for (const Syntax::Statement& statement : f.m_statements) {
      lastMaterial = statement.m_kind == SK::Material ? &statement : lastMaterial;
      object       = (statement.m_kind == SK::Object && object == nullptr) ? &statement : object;
    }

    if (lastMaterial != nullptr) {
      return TextEdit{f.m_name, lastMaterial->m_span.m_end, lastMaterial->m_span.m_end, "\n" + line};
    }
    if (object != nullptr) {
      return TextEdit{f.m_name, object->m_span.m_begin, object->m_span.m_begin, line + "\n\n"};
    }

    const uint32_t end = static_cast<uint32_t>(f.m_text.size());
    const bool     cut = !f.m_text.empty() && f.m_text.back() != '\n';

    return TextEdit{f.m_name, end, end, std::string(cut ? "\n" : "") + line + "\n"};
  }

  static std::optional<TextEdit>
  setMaterial(const Model<T>& a_model, std::string_view a_region, std::string_view a_material)
  {
    const std::string material(a_material);

    if (!material.empty() && !isNewName(material)) {
      return std::nullopt;
    }

    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        const Node* region = nullptr;

        visit(statement.m_expr, [&](const Node& a_node) {
          region = (region == nullptr && a_node.m_kind == NK::Region && a_node.m_text == a_region) ? &a_node : region;
        });

        if (region == nullptr || region->m_children.empty()) {
          continue;
        }
        if (region->m_material == material) {
          return std::nullopt;
        }

        const Span&    materialAt = region->m_materialSpan;
        const uint32_t shapeEnd   = region->m_children[0].m_span.m_end;

        if (material.empty()) {
          return TextEdit{f.m_name, shapeEnd, materialAt.m_end, ""};
        }
        if (!region->m_material.empty()) {
          return TextEdit{f.m_name, materialAt.m_begin, materialAt.m_end, material};
        }

        return TextEdit{f.m_name, shapeEnd, shapeEnd, " material " + material};
      }
    }

    return std::nullopt;
  }

  static std::optional<TextEdit>
  setProperty(const Model<T>&  a_model,
              const PropertyOf a_of,
              std::string_view a_domain,
              std::string_view a_name,
              std::string_view a_key,
              std::string_view a_value)
  {
    const std::string key(a_key);
    const std::string value(trimmed(std::string(a_value)));

    if (!isKey(key) || (!value.empty() && !isExpression(value))) {
      return std::nullopt;
    }

    // The owner: its file, its properties, and where braces go when it has none.
    const Syntax::File*       file  = nullptr;
    const Syntax::Properties* props = nullptr;
    uint32_t                  after = 0;

    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        if (props != nullptr) {
          break;
        }

        const bool material = a_of == PropertyOf::Material && statement.m_kind == SK::Material;
        const bool coupling = a_of == PropertyOf::Coupling && statement.m_kind == SK::Couple;

        if ((material || coupling) && statement.m_name == a_name) {
          file  = &f;
          props = &statement.m_properties;
          after = statement.m_properties.m_written ? statement.m_properties.m_span.m_begin : statement.m_span.m_end;
        }

        const bool inDomain = (a_of == PropertyOf::Subdomain || a_of == PropertyOf::SurfaceGroup) &&
                              statement.m_kind == SK::Domain && statement.m_name == a_domain;

        for (size_t i = 0; inDomain && i < statement.m_items.size(); i++) {
          const Syntax::DomainItem& item = statement.m_items[i];

          if (item.m_subdomain == (a_of == PropertyOf::Subdomain) && item.m_name == a_name && props == nullptr) {
            file  = &f;
            props = &item.m_properties;
            after = item.m_properties.m_written ? item.m_properties.m_span.m_begin : item.m_span.m_end;
          }
        }
      }
    }

    if (props == nullptr) {
      return std::nullopt;
    }

    const Syntax::File&                  f       = *file;
    const std::vector<Syntax::Property>& entries = props->m_entries;

    size_t at = entries.size();

    for (size_t i = 0; i < entries.size(); i++) {
      at = (at == entries.size() && entries[i].m_key == key) ? i : at;
    }

    // No braces yet, or empty ones.
    if (entries.empty()) {
      if (value.empty()) {
        return std::nullopt;
      }

      const std::string braces = block({{key, value}});

      if (props->m_written) {
        return TextEdit{f.m_name, props->m_span.m_begin, props->m_span.m_end, braces};
      }

      return TextEdit{f.m_name, after, after, " " + braces};
    }

    // Given: replaced, or taken out.
    if (at < entries.size()) {
      const Syntax::Property& entry = entries[at];

      if (!value.empty()) {
        return TextEdit{f.m_name, entry.m_value.m_span.m_begin, entry.m_value.m_span.m_end, value};
      }
      if (entries.size() == 1) {
        uint32_t begin = props->m_span.m_begin;

        while (begin > 0 && (f.m_text[begin - 1] == ' ' || f.m_text[begin - 1] == '\t')) {
          begin--;
        }

        return TextEdit{f.m_name, begin, props->m_span.m_end, ""};
      }
      if (at + 1 < entries.size()) {
        return TextEdit{f.m_name, entry.m_keySpan.m_begin, entries[at + 1].m_keySpan.m_begin, ""};
      }

      return TextEdit{f.m_name, entries[at - 1].m_value.m_span.m_end, entry.m_value.m_span.m_end, ""};
    }

    if (value.empty()) {
      return std::nullopt;
    }

    // Added after the others, separated as they are.
    const Syntax::Property& last = entries.back();
    std::string             separator;

    if (entries.size() >= 2) {
      separator = f.m_text.substr(entries[0].m_value.m_span.m_end,
                                  entries[1].m_keySpan.m_begin - entries[0].m_value.m_span.m_end);
    }
    else {
      const std::string between =
        f.m_text.substr(props->m_span.m_begin, last.m_keySpan.m_begin - props->m_span.m_begin);

      separator = between.find('\n') != std::string::npos
                    ? "\n" + std::string(last.m_keySpan.m_column > 0 ? last.m_keySpan.m_column - 1 : 2, ' ')
                    : ", ";
    }

    return TextEdit{f.m_name, last.m_value.m_span.m_end, last.m_value.m_span.m_end, separator + key + " = " + value};
  }

  // -------------------------------------------------------------------------------------------------------------------
  // Params moved and gathered
  // -------------------------------------------------------------------------------------------------------------------

  /**
   * @brief A param of a file and the lines it is written on: [m_begin, m_end) from its first line's start to past its
   * last line's end, and the run of lines holding them, [m_top, m_bottom), up to a blank line above and below.
   */
  struct ParamLines
  {
    const Syntax::Statement* m_statement = nullptr;
    std::string              m_group;
    std::string              m_description;
    size_t                   m_begin  = 0;
    size_t                   m_end    = 0;
    size_t                   m_top    = 0;
    size_t                   m_bottom = 0;
  };

  /**
   * @brief Whether the line starting at a byte is blank (or the text's end).
   */
  static bool
  isBlank(const std::string& a_text, const size_t a_line)
  {
    const size_t word = firstWordOf(a_text, a_line);

    return word >= a_text.size() || a_text[word] == '\n';
  }

  /**
   * @brief Past the end of the line holding a byte: after its newline, or the text's end.
   */
  static size_t
  pastLine(const std::string& a_text, const size_t a_at)
  {
    const size_t end = a_text.find('\n', a_at);

    return end == std::string::npos ? a_text.size() : end + 1;
  }

  /**
   * @brief The params of a file, in order, with their lines.
   */
  static std::vector<ParamLines>
  paramLines(const Syntax::File& a_file)
  {
    const std::string& t = a_file.m_text;

    std::vector<ParamLines> params;

    for (const Syntax::Statement& statement : a_file.m_statements) {
      if (statement.m_kind != SK::Value || !statement.m_param) {
        continue;
      }

      ParamLines param;

      param.m_statement = &statement;
      param.m_begin     = lineStartOf(t, statement.m_span.m_begin);
      param.m_end       = pastLine(t, statement.m_span.m_end);
      param.m_top       = param.m_begin;
      param.m_bottom    = param.m_end;

      paramNotes(t, statement.m_span, param.m_group, param.m_description);

      // Its run of lines: up to a blank line, or the version line above it.
      while (param.m_top > 0 && !isBlank(t, lineStartOf(t, param.m_top - 1)) &&
             !isVersionLine(t, firstWordOf(t, lineStartOf(t, param.m_top - 1)))) {
        param.m_top = lineStartOf(t, param.m_top - 1);
      }

      while (param.m_bottom < t.size() && !isBlank(t, param.m_bottom)) {
        param.m_bottom = pastLine(t, param.m_bottom);
      }

      params.push_back(param);
    }

    return params;
  }

  /**
   * @brief Whether a line is a param's of a list.
   */
  static bool
  isParamLine(const std::vector<ParamLines>& a_params, const size_t a_line)
  {
    for (const ParamLines& param : a_params) {
      if (a_line >= param.m_begin && a_line < param.m_end) {
        return true;
      }
    }

    return false;
  }

  /**
   * @brief Whether the run of lines [a_top, a_bottom) holds nothing but a heading comment and the lines of params of a
   * list.
   */
  static bool
  onlyParams(const std::string&             a_text,
             const std::vector<ParamLines>& a_params,
             const size_t                   a_top,
             const size_t                   a_bottom)
  {
    for (size_t line = a_top; line < a_bottom; line = pastLine(a_text, line)) {
      const size_t word    = firstWordOf(a_text, line);
      const bool   heading = line == a_top && word < a_text.size() && a_text[word] == '#';

      if (!heading && !isParamLine(a_params, line)) {
        return false;
      }
    }

    return true;
  }

  /**
   * @brief The edit taking a param's lines out: with its block's heading and a blank line when nothing else is left in
   * the block.
   */
  static TextEdit
  takeOutParam(const Syntax::File& a_file, const ParamLines& a_param)
  {
    const std::string& t = a_file.m_text;

    if (!onlyParams(t, {a_param}, a_param.m_top, a_param.m_bottom)) {
      return TextEdit{a_file.m_name, static_cast<uint32_t>(a_param.m_begin), static_cast<uint32_t>(a_param.m_end), ""};
    }

    size_t top    = a_param.m_top;
    size_t bottom = a_param.m_bottom;

    if (bottom < t.size() && isBlank(t, bottom)) {
      bottom = pastLine(t, bottom);
    }
    else if (top > 0 && isBlank(t, lineStartOf(t, top - 1))) {
      top = lineStartOf(t, top - 1);
    }

    return TextEdit{a_file.m_name, static_cast<uint32_t>(top), static_cast<uint32_t>(bottom), ""};
  }

  /**
   * @brief The names a value's text reads: its words outside strings and comments.
   */
  static std::vector<std::string>
  wordsOf(const std::string& a_text)
  {
    std::vector<std::string> words;

    for (size_t i = 0; i < a_text.size();) {
      const char c = a_text[i];

      if (c == '#') {
        break;
      }
      if (c == '"') {
        const size_t end = a_text.find('"', i + 1);

        i = end == std::string::npos ? a_text.size() : end + 1;

        continue;
      }
      if (std::isalpha(static_cast<unsigned char>(c)) != 0 || c == '_') {
        size_t end = i;

        while (end < a_text.size() &&
               (std::isalnum(static_cast<unsigned char>(a_text[end])) != 0 || a_text[end] == '_')) {
          end++;
        }

        words.push_back(a_text.substr(i, end - i));

        i = end;

        continue;
      }
      if (std::isdigit(static_cast<unsigned char>(c)) != 0) {
        // A number, its exponent included.
        while (i < a_text.size() && (std::isalnum(static_cast<unsigned char>(a_text[i])) != 0 || a_text[i] == '.')) {
          i++;
        }

        continue;
      }

      i++;
    }

    return words;
  }

  /**
   * @brief Why a param written at a byte of its file would be wrong: its value reading a value defined there or
   * after, or something reading it before. "" when it would not.
   */
  static std::string
  misplaced(const Model<T>&          a_model,
            const Syntax::File&      a_file,
            const Syntax::Statement& a_param,
            const std::string&       a_value,
            const size_t             a_at)
  {
    for (const std::string& word : wordsOf(a_value)) {
      const Syntax::Statement* value = definition(a_model, word);

      if (value == &a_param) {
        return a_param.m_name + " would read itself";
      }
      if (value != nullptr && value->m_span.m_file == a_file.m_name && value->m_span.m_begin >= a_at) {
        return a_param.m_name + " would read " + word + ", which is defined after it";
      }
    }

    for (const Span& use : usesOf(a_model, a_param.m_name)) {
      const bool own = use.m_begin >= a_param.m_span.m_begin && use.m_end <= a_param.m_span.m_end;

      if (use.m_file == a_file.m_name && use.m_begin < a_at && !own) {
        return a_param.m_name + " would be read before it is defined, on line " + std::to_string(use.m_line);
      }
    }

    return "";
  }

  /**
   * @brief Where a param's line goes at the end of a group (insertion point and text), the other params a_params:
   * after the group's last param, else as a block of its own after the last param, else before the first statement and
   * the comments right above it.
   */
  static std::pair<size_t, std::string>
  endOfGroup(const Syntax::File&            a_file,
             const std::vector<ParamLines>& a_params,
             const std::string&             a_group,
             const std::string&             a_line)
  {
    const std::string& t = a_file.m_text;

    const ParamLines* last      = nullptr;
    const ParamLines* lastOfOwn = nullptr;

    for (const ParamLines& param : a_params) {
      last      = &param;
      lastOfOwn = param.m_group == a_group ? &param : lastOfOwn;
    }

    const auto lineEnd = [&](const ParamLines& a_param) {
      return (a_param.m_end > a_param.m_begin && t[a_param.m_end - 1] == '\n') ? a_param.m_end - 1 : a_param.m_end;
    };

    const std::string head = a_group.empty() ? std::string() : "# " + a_group + "\n";

    if (lastOfOwn != nullptr) {
      return {lineEnd(*lastOfOwn), "\n" + a_line};
    }
    if (last != nullptr) {
      return {lineEnd(*last), "\n\n" + head + a_line};
    }

    size_t at = t.size();

    for (const Syntax::Statement& statement : a_file.m_statements) {
      if (!(statement.m_kind == SK::Value && statement.m_param)) {
        at = lineStartOf(t, statement.m_span.m_begin);

        break;
      }
    }

    while (at > 0 && at < t.size()) {
      const size_t above = lineStartOf(t, at - 1);
      const size_t word  = firstWordOf(t, above);

      if (word >= t.size() || t[word] != '#') {
        break;
      }

      at = above;
    }

    if (at == t.size()) {
      return {at, std::string(!t.empty() && t.back() != '\n' ? "\n" : "") + "\n" + head + a_line + "\n"};
    }

    return {at, head + a_line + "\n\n"};
  }

  /**
   * @brief A param's line moved: taken out where it is, and put at a byte with a text; the order checked.
   */
  static EditResult
  relocated(const Model<T>&                       a_model,
            const Syntax::File&                   a_file,
            const ParamLines&                     a_param,
            const std::string&                    a_value,
            const std::pair<size_t, std::string>& a_to,
            Edits                                 a_also)
  {
    const std::string refusal = misplaced(a_model, a_file, *a_param.m_statement, a_value, a_to.first);

    if (!refusal.empty()) {
      return {{}, refusal};
    }

    a_also.push_back(takeOutParam(a_file, a_param));
    a_also.push_back(
      TextEdit{a_file.m_name, static_cast<uint32_t>(a_to.first), static_cast<uint32_t>(a_to.first), a_to.second});

    return {ordered(a_also), ""};
  }

  /**
   * @brief A param's lines and the file holding them, and the file's other params.
   */
  static std::optional<std::tuple<const Syntax::File*, ParamLines, std::vector<ParamLines>>>
  paramAndOthers(const Model<T>& a_model, std::string_view a_name)
  {
    const auto param = paramStatement(a_model, a_name);

    if (!param.has_value()) {
      return std::nullopt;
    }

    ParamLines              own;
    std::vector<ParamLines> others;

    for (const ParamLines& lines : paramLines(*param->first)) {
      if (lines.m_statement == param->second) {
        own = lines;
      }
      else {
        others.push_back(lines);
      }
    }

    return std::make_tuple(param->first, own, others);
  }

  static EditResult
  editParam(const Model<T>&  a_model,
            std::string_view a_name,
            std::string_view a_newName,
            std::string_view a_value,
            std::string_view a_group,
            std::string_view a_description)
  {
    const auto found = paramAndOthers(a_model, a_name);

    if (!found.has_value()) {
      return {{}, "no param is named " + std::string(a_name)};
    }

    const Syntax::File&            f      = *std::get<0>(*found);
    const ParamLines&              param  = std::get<1>(*found);
    const std::vector<ParamLines>& others = std::get<2>(*found);
    const std::string              name(a_newName);
    const std::string              value(a_value);
    const std::string              group(a_group);
    const std::string              description(a_description);

    if (name != a_name && (!isNewName(name) || isTaken(a_model, name))) {
      return {{}, name + " cannot be the param's name: it is not a name, is reserved or is taken"};
    }
    if (group.find('\n') != std::string::npos || description.find('\n') != std::string::npos ||
        value.find('\n') != std::string::npos) {
      return {{}, "a param's value, group and description are one line each"};
    }

    const std::string line = "param " + name + " = " + value + (description.empty() ? "" : "  # " + description);

    Edits renames;

    for (const Span& use : usesOf(a_model, a_name)) {
      renames.push_back(TextEdit{use.m_file, use.m_begin, use.m_end, name});
    }

    // In its group: the line written anew where it is (and the comment ending it, its description).
    if (group == param.m_group) {
      const std::string refusal = misplaced(a_model, f, *param.m_statement, value, param.m_statement->m_span.m_begin);

      if (!refusal.empty()) {
        return {{}, refusal};
      }

      const std::string& t     = f.m_text;
      const size_t       after = firstWordOf(t, param.m_statement->m_span.m_end);
      const size_t end = (after < t.size() && t[after] == '#') ? t.find('\n', after) : param.m_statement->m_span.m_end;

      renames.push_back(TextEdit{f.m_name,
                                 param.m_statement->m_span.m_begin,
                                 static_cast<uint32_t>(end == std::string::npos ? t.size() : end),
                                 line});

      return {ordered(renames), ""};
    }

    return relocated(a_model, f, param, value, endOfGroup(f, others, group, line), renames);
  }

  static EditResult
  moveParam(const Model<T>& a_model, std::string_view a_name, std::string_view a_group, std::string_view a_before)
  {
    const auto found = paramAndOthers(a_model, a_name);

    if (!found.has_value()) {
      return {{}, "no param is named " + std::string(a_name)};
    }

    const Syntax::File&            f      = *std::get<0>(*found);
    const ParamLines&              param  = std::get<1>(*found);
    const std::vector<ParamLines>& others = std::get<2>(*found);
    const std::string              group(a_group);
    const std::string&             t     = f.m_text;
    const std::string              value = text(f, param.m_statement->m_expr.m_span);

    if (a_before == a_name) {
      return {};
    }

    // The line as it is, its description included.
    std::string line = t.substr(param.m_begin, param.m_end - param.m_begin);

    while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) {
      line.pop_back();
    }

    if (a_before.empty()) {
      bool alone = param.m_group == group;

      for (const ParamLines& other : others) {
        alone = alone && other.m_group != group;
      }

      // The only param of its group.
      if (alone) {
        return {};
      }

      const auto to = endOfGroup(f, others, group, line);

      // At its group's end already.
      if (param.m_group == group && to.first + 1 == param.m_begin) {
        return {};
      }

      return relocated(a_model, f, param, value, to, {});
    }

    for (size_t i = 0; i < others.size(); i++) {
      if (others[i].m_statement->m_name != a_before) {
        continue;
      }
      if (others[i].m_group != group) {
        return {{},
                std::string(a_before) + " is not a param of " + (group.empty() ? "the params with no group" : group)};
      }

      // Right before it already.
      if (param.m_end == others[i].m_begin) {
        return {};
      }

      return relocated(a_model, f, param, value, {others[i].m_begin, line + "\n"}, {});
    }

    return {{}, "no param is named " + std::string(a_before)};
  }

  static EditResult
  tidyParams(const Model<T>& a_model)
  {
    if (a_model.m_sources.empty()) {
      return {};
    }

    const Syntax::File&           f      = a_model.m_sources[0];
    const std::string&            t      = f.m_text;
    const std::vector<ParamLines> params = paramLines(f);

    if (params.empty()) {
      return {};
    }

    // The groups in the order they first appear, and their params in order.
    std::vector<std::string>         groups;
    std::vector<std::vector<size_t>> members;

    for (size_t p = 0; p < params.size(); p++) {
      const auto at = std::find(groups.begin(), groups.end(), params[p].m_group);

      if (at == groups.end()) {
        groups.push_back(params[p].m_group);
        members.emplace_back();
      }

      members[static_cast<size_t>(std::find(groups.begin(), groups.end(), params[p].m_group) - groups.begin())]
        .push_back(p);
    }

    // A group goes after the groups whose params it reads.
    const auto groupOf = [&](const std::string& a_param) -> int {
      for (const ParamLines& param : params) {
        if (param.m_statement->m_name == a_param) {
          return static_cast<int>(std::find(groups.begin(), groups.end(), param.m_group) - groups.begin());
        }
      }

      return -1;
    };

    const size_t                  top    = params.front().m_top;
    size_t                        bottom = 0;
    std::vector<std::set<size_t>> after(groups.size());

    for (size_t g = 0; g < groups.size(); g++) {
      for (const size_t p : members[g]) {
        bottom = params[p].m_bottom > bottom ? params[p].m_bottom : bottom;

        for (const std::string& word : wordsOf(text(f, params[p].m_statement->m_expr.m_span))) {
          const int read = groupOf(word);

          if (read >= 0 && static_cast<size_t>(read) != g) {
            after[g].insert(static_cast<size_t>(read));
          }

          const Syntax::Statement* value = definition(a_model, word);

          if (read < 0 && value != nullptr && value->m_span.m_file == f.m_name && value->m_span.m_begin >= top) {
            return {{}, params[p].m_statement->m_name + " reads " + word + ", which would come after it"};
          }
        }
      }
    }

    std::vector<size_t> order;
    std::vector<bool>   placed(groups.size(), false);

    while (order.size() < groups.size()) {
      bool any = false;

      for (size_t g = 0; g < groups.size() && !any; g++) {
        bool ready = !placed[g];

        for (const size_t read : after[g]) {
          ready = ready && placed[read];
        }

        if (ready) {
          placed[g] = true;
          any       = true;

          order.push_back(g);
        }
      }

      if (!any) {
        for (size_t g = 0; g < groups.size(); g++) {
          for (const size_t read : after[g]) {
            if (!placed[g] && !placed[read]) {
              const auto named = [](const std::string& a_group) {
                return a_group.empty() ? std::string("the params with no group") : a_group;
              };

              return {{}, named(groups[g]) + " and " + named(groups[read]) + " read each other's params"};
            }
          }
        }

        return {{}, "the groups read each other's params"};
      }
    }

    // The params, a block per group.
    std::string tidy;

    for (const size_t g : order) {
      tidy += (tidy.empty() ? "" : "\n") + (groups[g].empty() ? std::string() : "# " + groups[g] + "\n");

      for (const size_t p : members[g]) {
        std::string line = t.substr(params[p].m_begin, params[p].m_end - params[p].m_begin);

        tidy += line + (line.empty() || line.back() != '\n' ? "\n" : "");
      }
    }

    // Then the other lines between the first block and the last, a blank line between them at most.
    std::string rest;
    bool        blank = true;

    for (size_t line = top; line < bottom; line = pastLine(t, line)) {
      bool heading = false;

      for (const ParamLines& param : params) {
        const size_t word = firstWordOf(t, line);

        heading = heading || (line == param.m_top && line != param.m_begin && word < t.size() && t[word] == '#');
      }

      if (heading || isParamLine(params, line)) {
        continue;
      }
      if (isBlank(t, line)) {
        rest += blank ? "" : "\n";
        blank = true;

        continue;
      }

      std::string kept = t.substr(line, pastLine(t, line) - line);

      rest += kept + (kept.back() != '\n' ? "\n" : "");
      blank = false;
    }

    while (!rest.empty() && rest.size() >= 2 && rest[rest.size() - 1] == '\n' && rest[rest.size() - 2] == '\n') {
      rest.pop_back();
    }

    const std::string whole = rest.empty() ? tidy : tidy + "\n" + rest;

    if (whole == t.substr(top, bottom - top)) {
      return {};
    }

    return {{TextEdit{f.m_name, static_cast<uint32_t>(top), static_cast<uint32_t>(bottom), whole}}, ""};
  }
};

} // namespace LanguageDetail

inline std::string
callText(const BuiltinSpec& a_spec, const std::vector<std::pair<std::string, std::string>>& a_args)
{
  std::string call = std::string(a_spec.m_name) + "(";

  for (size_t i = 0; i < a_args.size(); i++) {
    call += (i > 0 ? ", " : "") + (a_args[i].first.empty() ? "" : a_args[i].first + " = ") + a_args[i].second;
  }

  return call + ")";
}

template <class T>
std::optional<TextEdit>
setParam(const Model<T>& a_model, std::string_view a_name, std::string_view a_value)
{
  return LanguageDetail::Editor<T>::setParam(a_model, a_name, a_value);
}

template <class T>
std::optional<TextEdit>
setArgument(const Model<T>& a_model, const uint32_t a_node, std::string_view a_argument, std::string_view a_value)
{
  return LanguageDetail::Editor<T>::setArgument(a_model, a_node, a_argument, a_value);
}

template <class T>
std::optional<CallArguments>
argumentsOf(const Model<T>& a_model, const uint32_t a_node)
{
  return LanguageDetail::Editor<T>::argumentsOf(a_model, a_node);
}

template <class T>
std::vector<TextEdit>
addShape(const Model<T>& a_model, std::string_view a_call, std::string_view a_name, const uint32_t a_into)
{
  return LanguageDetail::Editor<T>::addShape(a_model, a_call, a_name, a_into);
}

template <class T>
std::vector<TextEdit>
wrap(const Model<T>&                                         a_model,
     const uint32_t                                          a_node,
     std::string_view                                        a_operation,
     const std::vector<std::pair<std::string, std::string>>& a_arguments)
{
  return LanguageDetail::Editor<T>::wrap(a_model, a_node, a_operation, a_arguments);
}

template <class T>
std::vector<TextEdit>
remove(const Model<T>& a_model, const uint32_t a_node)
{
  return LanguageDetail::Editor<T>::remove(a_model, a_node);
}

template <class T>
EditResult
remove(const Model<T>& a_model, const std::vector<uint32_t>& a_nodes)
{
  return LanguageDetail::Editor<T>::remove(a_model, a_nodes);
}

template <class T>
std::vector<TextEdit>
rename(const Model<T>& a_model, const NameKind a_kind, std::string_view a_from, std::string_view a_to)
{
  return LanguageDetail::Editor<T>::rename(a_model, a_kind, a_from, a_to);
}

template <class T>
std::vector<Span>
usesOf(const Model<T>& a_model, std::string_view a_name)
{
  return LanguageDetail::Editor<T>::usesOf(a_model, a_name);
}

template <class T>
std::optional<TextEdit>
addParam(const Model<T>& a_model, std::string_view a_name, std::string_view a_value, std::string_view a_group)
{
  return LanguageDetail::Editor<T>::addParam(a_model, a_name, a_value, a_group);
}

template <class T>
std::optional<TextEdit>
removeParam(const Model<T>& a_model, std::string_view a_name)
{
  return LanguageDetail::Editor<T>::removeParam(a_model, a_name);
}

template <class T>
std::optional<TextEdit>
makeRegions(const Model<T>& a_model)
{
  return LanguageDetail::Editor<T>::makeRegions(a_model);
}

template <class T>
EditResult
editParam(const Model<T>&  a_model,
          std::string_view a_name,
          std::string_view a_newName,
          std::string_view a_value,
          std::string_view a_group,
          std::string_view a_description)
{
  return LanguageDetail::Editor<T>::editParam(a_model, a_name, a_newName, a_value, a_group, a_description);
}

template <class T>
EditResult
moveParam(const Model<T>& a_model, std::string_view a_name, std::string_view a_group, std::string_view a_before)
{
  return LanguageDetail::Editor<T>::moveParam(a_model, a_name, a_group, a_before);
}

template <class T>
EditResult
tidyParams(const Model<T>& a_model)
{
  return LanguageDetail::Editor<T>::tidyParams(a_model);
}

template <class T>
EditResult
moveNode(const Model<T>& a_model, const uint32_t a_node, const uint32_t a_into, const uint32_t a_index)
{
  return LanguageDetail::Editor<T>::moveNode(a_model, a_node, a_into, a_index);
}

template <class T>
std::optional<TextEdit>
addValue(const Model<T>& a_model, std::string_view a_call, std::string_view a_name)
{
  return LanguageDetail::Editor<T>::addValue(a_model, a_call, a_name);
}

template <class T>
std::vector<std::string>
unusedValues(const Model<T>& a_model)
{
  return LanguageDetail::Editor<T>::unusedValues(a_model);
}

template <class T>
EditResult
combine(const Model<T>&                                         a_model,
        const std::vector<uint32_t>&                            a_nodes,
        const std::vector<std::string>&                         a_values,
        std::string_view                                        a_operation,
        std::string_view                                        a_name,
        const std::vector<std::pair<std::string, std::string>>& a_arguments)
{
  return LanguageDetail::Editor<T>::combine(a_model, a_nodes, a_values, a_operation, a_name, a_arguments);
}

template <class T>
EditResult
unwrap(const Model<T>& a_model, const uint32_t a_node)
{
  return LanguageDetail::Editor<T>::unwrap(a_model, a_node);
}

template <class T>
std::optional<TextEdit>
addMaterial(const Model<T>&                                         a_model,
            std::string_view                                        a_name,
            const std::vector<std::pair<std::string, std::string>>& a_properties)
{
  return LanguageDetail::Editor<T>::addMaterial(a_model, a_name, a_properties);
}

template <class T>
std::optional<TextEdit>
setMaterial(const Model<T>& a_model, std::string_view a_region, std::string_view a_material)
{
  return LanguageDetail::Editor<T>::setMaterial(a_model, a_region, a_material);
}

template <class T>
std::optional<TextEdit>
setProperty(const Model<T>&  a_model,
            const PropertyOf a_of,
            std::string_view a_domain,
            std::string_view a_name,
            std::string_view a_key,
            std::string_view a_value)
{
  return LanguageDetail::Editor<T>::setProperty(a_model, a_of, a_domain, a_name, a_key, a_value);
}

} // namespace Language
} // namespace EBGeometry

#endif

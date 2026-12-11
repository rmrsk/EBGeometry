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
   * @brief The names of each kind the model's files give: regions, materials, surface groups; and the surface labels.
   */
  static std::set<std::string>
  namesOf(const Model<T>& a_model, const NameKind a_kind)
  {
    std::set<std::string> names;

    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
        visit(statement.m_expr, [&](const Node& a_node) {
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

    if (from == to || from == "outside" || ofKind.count(from) == 0 || ofKind.count(to) > 0 || !isNewName(to)) {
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

      for (uint32_t l = 0; l < index.getNumSurfaceLabels(); l++) {
        shared = shared || index.getSurfaceLabelName(SurfaceLabelId(l)) == from;
      }
    }

    Edits edits;

    const auto renameName = [&](const Syntax::File& a_file, const Node& a_node) {
      if (a_node.m_kind == NK::Name && a_node.m_text == from) {
        edits.push_back(TextEdit{a_file.m_name, a_node.m_span.m_begin, a_node.m_span.m_end, to});
      }
    };

    for (const Syntax::File& f : a_model.m_sources) {
      for (const Syntax::Statement& statement : f.m_statements) {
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

} // namespace Language
} // namespace EBGeometry

#endif

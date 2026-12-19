// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
// SPDX-License-Identifier: BSD-3-Clause

// ebgstudio's writer: the viewer's edits of a domain's surface groups, written into the model's files as text.
//
// A surface the user clicked is written by its label: label("x"), narrowed to a piece with between = (a, b). A shape
// (or a part of one) without a label of its own gets one first: the writer asks for a name, through the viewer, and
// writes .label("name") (or .label(part = "name")) after the shape's call in the file that makes it. A level above a
// shape (a range of surfaces, see SurfaceSelector::surfaces()) is written by the shape value making it: surfaces(name).
// A level no value names gets one: the writer asks for a name, and hoists the call making it into a value of that
// name, on a line before the statement holding it, the call replaced by the name. Only the edited
// domain's block is rewritten: its subdomain lines and unchanged groups are kept as written, comments included; a
// changed or new group is written in canonical form, keeping the properties it had. A model without the domain gets
// it appended to its setup file. Every write keeps the files' previous text, for undo and redo; it first checks that no
// file changed on disk since the model was read (an editor saving between that check and the write is not seen); and it
// changes all its files or none. The files are read and written through a store, the disk unless the program gives
// its own (ebgstudio keeps the model's main file in memory until it is saved, see Document.hpp).

#ifndef EBGEOMETRY_STUDIO_WRITER_HPP
#define EBGEOMETRY_STUDIO_WRITER_HPP

#include "EBGeometry.hpp"
#include "Source/EBGeometry_Language.hpp"
#include "Source/EBGeometry_LanguageEdit.hpp"

#include "LineEndings.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

namespace Studio {

using namespace EBGeometry;

// One replacement of a byte range of a file.
struct Edit
{
  std::string m_file;
  uint32_t    m_begin = 0;
  uint32_t    m_end   = 0;
  std::string m_text;
};

// Files' texts, nothing for a file that does not exist.
using Texts = std::vector<std::pair<std::string, std::optional<std::string>>>;

// A write: each file's text before and after (a file the write made has none before: undone, it is removed).
struct Write
{
  Texts m_before;
  Texts m_after;
};

// Where a writer reads and writes files' texts: a file's text, or nothing when there is none; and files' texts written
// (a_files) over what they were (a_previous), all or none, false when they were not.
struct Store
{
  std::function<std::optional<std::string>(const std::string&)> m_read;
  std::function<bool(const Texts&, const Texts&)>               m_write;
};

// A file's text on disk, or nothing.
inline std::optional<std::string>
readFile(const std::string& a_path)
{
  std::ifstream in(a_path, std::ios::binary);

  if (!in) {
    return std::nullopt;
  }

  std::stringstream text;

  text << in.rdbuf();

  return text.str();
}

// A name made valid in the language: letters, digits and underscores, not starting with a digit, not reserved.
inline std::string
validName(const std::string& a_name)
{
  std::string name;

  for (const char c : a_name) {
    name += (std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '_') ? c : '_';
  }

  if (name.empty() || std::isdigit(static_cast<unsigned char>(name[0])) != 0) {
    name = "_" + name;
  }

  return Language::Syntax::isReserved(name) ? name + "_" : name;
}

// A subdomain a_name of the regions a_regions added to the domain a_domain: a line after the domain's last subdomain
// (or first in its block, after the line of its opening brace). A model with no such domain gets the domain, holding
// the subdomain, at the end of a_file (the file it was read from). Nothing when the line has no place (a block written
// on one line) or a_file is not one the model read.
template <class T>
std::optional<Language::TextEdit>
subdomainEdit(const Language::Model<T>& a_model,
              const std::string&        a_domain,
              const std::string&        a_name,
              const std::string&        a_regions,
              const std::string&        a_file)
{
  const std::string line = "subdomain " + a_name + " = " + a_regions;

  for (const Language::Syntax::File& f : a_model.sources()) {
    for (const Language::Syntax::Statement& statement : f.m_statements) {
      if (statement.m_kind != Language::Syntax::StatementKind::Domain || statement.m_name != a_domain) {
        continue;
      }

      const Language::Syntax::DomainItem* last = nullptr;

      for (const Language::Syntax::DomainItem& item : statement.m_items) {
        last = item.m_subdomain ? &item : last;
      }

      const std::string& text  = f.m_text;
      const size_t       brace = text.find('{', statement.m_nameSpan.m_end);
      const size_t       after = (last != nullptr) ? size_t(last->m_span.m_end) : brace;
      const size_t       end   = (after == std::string::npos) ? after : text.find('\n', after);

      if (end == std::string::npos || end >= statement.m_span.m_end) {
        return std::nullopt;
      }

      return Language::TextEdit{f.m_name, uint32_t(end), uint32_t(end), "\n  " + line};
    }
  }

  for (const Language::Syntax::File& f : a_model.sources()) {
    if (f.m_name == a_file) {
      const uint32_t end = uint32_t(f.m_text.size());

      return Language::TextEdit{f.m_name, end, end, "\ndomain " + a_domain + " {\n  " + line + "\n}\n"};
    }
  }

  return std::nullopt;
}

// A domain's item taken out of the file a_file's text: its line, with its line break (or, on a line shared with other
// text, the item alone).
inline Language::TextEdit
itemRemoval(const Language::Syntax::File& a_file, const Language::Syntax::DomainItem& a_item)
{
  const std::string& text  = a_file.m_text;
  const size_t       start = text.rfind('\n', a_item.m_span.m_begin == 0U ? 0U : a_item.m_span.m_begin - 1U);
  const size_t       from  = (start == std::string::npos) ? 0U : start + 1U;
  const size_t       end   = text.find('\n', a_item.m_span.m_end);

  // Alone on its line (blanks and a comment after it aside): the whole line goes.
  const bool before = text.find_first_not_of(" \t", from) == a_item.m_span.m_begin;
  const auto rest   = text.find_first_not_of(" \t", a_item.m_span.m_end);
  const bool after  = rest == std::string::npos || rest == end || text[rest] == '#';

  if (before && after && end != std::string::npos) {
    return Language::TextEdit{a_file.m_name, uint32_t(from), uint32_t(end + 1U), ""};
  }

  return Language::TextEdit{a_file.m_name, a_item.m_span.m_begin, a_item.m_span.m_end, ""};
}

// The subdomain a_name taken out of the domain a_domain (see itemRemoval()). Nothing when the domain has no such
// subdomain.
template <class T>
std::optional<Language::TextEdit>
subdomainRemoval(const Language::Model<T>& a_model, const std::string& a_domain, const std::string& a_name)
{
  for (const Language::Syntax::File& f : a_model.sources()) {
    for (const Language::Syntax::Statement& statement : f.m_statements) {
      if (statement.m_kind != Language::Syntax::StatementKind::Domain || statement.m_name != a_domain) {
        continue;
      }

      for (const Language::Syntax::DomainItem& item : statement.m_items) {
        if (item.m_subdomain && item.m_name == a_name) {
          return itemRemoval(f, item);
        }
      }
    }
  }

  return std::nullopt;
}

// The domain a_domain reset: its surface groups taken out (its conditions, with their values), and with a_all its
// subdomains too, leaving the domain empty. No edits when the domain has nothing to take out.
template <class T>
std::vector<Language::TextEdit>
domainReset(const Language::Model<T>& a_model, const std::string& a_domain, const bool a_all)
{
  std::vector<Language::TextEdit> edits;

  for (const Language::Syntax::File& f : a_model.sources()) {
    for (const Language::Syntax::Statement& statement : f.m_statements) {
      if (statement.m_kind != Language::Syntax::StatementKind::Domain || statement.m_name != a_domain) {
        continue;
      }

      for (const Language::Syntax::DomainItem& item : statement.m_items) {
        if (a_all || !item.m_subdomain) {
          edits.push_back(itemRemoval(f, item));
        }
      }
    }
  }

  return edits;
}

// The label calls on the shape the model's site a_site builds (Language::Model::shapes()): those chained on its call,
// `box(...).label(...)`, and the label statements on the value its statement defines, `duct.label(...)`; each with its
// file, and whether it is a statement of its own.
struct LabelCall
{
  const EBGeometry::Language::Syntax::File*      m_file      = nullptr;
  const EBGeometry::Language::Syntax::Statement* m_statement = nullptr;
  const EBGeometry::Language::Syntax::Node*      m_node      = nullptr;
};

template <class T>
std::vector<LabelCall>
labelCalls(const EBGeometry::Language::Model<T>& a_model, const uint32_t a_site)
{
  using namespace EBGeometry::Language;
  using Syntax::Node;
  using Syntax::NodeKind;
  using Syntax::StatementKind;

  std::vector<LabelCall> calls;

  if (a_site >= a_model.shapes().size()) {
    return calls;
  }

  const Span& call = a_model.shapes()[a_site].m_span;

  // A label call chained on the call starts where it does (a method's span starts at its receiver's).
  const std::function<void(const Syntax::File&, const Syntax::Statement&, const Node&)> chained =
    [&](const Syntax::File& a_file, const Syntax::Statement& a_statement, const Node& a_node) {
      if (a_node.m_kind == NodeKind::Method && a_node.m_text == "label" && a_node.m_span.m_begin == call.m_begin) {
        calls.push_back(LabelCall{&a_file, &a_statement, &a_node});
      }

      for (const Node& child : a_node.m_children) {
        chained(a_file, a_statement, child);
      }

      for (const Node& option : a_node.m_options) {
        chained(a_file, a_statement, option);
      }
    };

  std::string value;

  for (const Syntax::File& f : a_model.sources()) {
    if (f.m_name != call.m_file) {
      continue;
    }

    for (const Syntax::Statement& statement : f.m_statements) {
      if (statement.m_span.m_begin <= call.m_begin && call.m_end <= statement.m_span.m_end) {
        chained(f, statement, statement.m_expr);

        // The call the whole value: its name's label statements label it too.
        if (statement.m_kind == StatementKind::Value && !statement.m_param) {
          const Node* top = &statement.m_expr;

          while (top->m_kind == NodeKind::Method && top->m_text == "label") {
            top = &top->m_children.front();
          }

          value = top->m_span.m_begin == call.m_begin && top->m_span.m_end == call.m_end ? statement.m_name : "";
        }
      }
    }
  }

  for (const Syntax::File& f : a_model.sources()) {
    for (const Syntax::Statement& statement : f.m_statements) {
      if (!value.empty() && statement.m_kind == StatementKind::Label && statement.m_name == value) {
        calls.push_back(LabelCall{&f, &statement, &statement.m_expr});
      }
    }
  }

  return calls;
}

// The label of the shape the model's site a_site builds, or of its part a_part ("" for the whole surface), made
// a_label ("" takes it out). A label given already is changed in place (the language refuses a second one); a new one
// is chained on the call, `box(...).label(xmin = "inlet")`, after the labels there. No edits when there is nothing to
// change, the site is not one, or the label holds a quote, a backslash or a line break.
template <class T>
std::vector<EBGeometry::Language::TextEdit>
surfaceLabelEdit(const EBGeometry::Language::Model<T>& a_model,
                 const uint32_t                        a_site,
                 const std::string&                    a_part,
                 const std::string&                    a_label)
{
  using namespace EBGeometry::Language;
  using Syntax::Node;
  using Syntax::NodeKind;

  if (a_site >= a_model.shapes().size() || a_label.find_first_of("\"\\\n") != std::string::npos) {
    return {};
  }

  const std::vector<LabelCall> calls = labelCalls(a_model, a_site);

  // The argument giving the label now: the part's keyword, or the positional string for the whole surface.
  for (const LabelCall& c : calls) {
    const Node&        node = *c.m_node;
    const std::string& text = c.m_file->m_text;

    for (size_t i = 1; i < node.m_children.size(); i++) {
      const std::string& key = i < node.m_keys.size() ? node.m_keys[i] : std::string();

      if (key != a_part || node.m_children[i].m_kind != NodeKind::String) {
        continue;
      }

      const Node& argument = node.m_children[i];

      if (!a_label.empty()) {
        return {TextEdit{c.m_file->m_name, argument.m_span.m_begin, argument.m_span.m_end, "\"" + a_label + "\""}};
      }

      // Its only argument: the whole label call goes (a statement of its own, its line).
      if (node.m_children.size() == 2U) {
        if (&node == &c.m_statement->m_expr && c.m_statement->m_kind == Syntax::StatementKind::Label) {
          const Span&  at    = c.m_statement->m_span;
          const size_t start = text.rfind('\n', at.m_begin == 0U ? 0U : at.m_begin - 1U);
          const size_t from  = (start == std::string::npos) ? 0U : start + 1U;
          const size_t end   = text.find('\n', at.m_end);

          return {
            TextEdit{c.m_file->m_name, uint32_t(from), uint32_t(end == std::string::npos ? at.m_end : end + 1U), ""}};
        }

        return {TextEdit{c.m_file->m_name, node.m_children.front().m_span.m_end, node.m_span.m_end, ""}};
      }

      // One of several: from its keyword (or its start) to the next argument, or from the comma before it.
      size_t begin = argument.m_span.m_begin;

      if (!key.empty()) {
        begin = text.rfind(key, begin);
      }

      const size_t after = text.find_first_not_of(" \t\n", argument.m_span.m_end);

      if (after != std::string::npos && text[after] == ',') {
        const size_t next = text.find_first_not_of(" \t\n", after + 1U);

        return {TextEdit{c.m_file->m_name, uint32_t(begin), uint32_t(next), ""}};
      }

      const size_t comma = text.rfind(',', begin);

      return {TextEdit{c.m_file->m_name, uint32_t(comma), argument.m_span.m_end, ""}};
    }
  }

  if (a_label.empty()) {
    return {};
  }

  // A new label, chained after the last label chained on the call (or right after the call).
  const Span& call = a_model.shapes()[a_site].m_span;
  uint32_t    end  = call.m_end;

  for (const LabelCall& c : calls) {
    if (c.m_node->m_span.m_begin == call.m_begin && c.m_file->m_name == call.m_file) {
      end = std::max(end, c.m_node->m_span.m_end);
    }
  }

  const std::string label = a_part.empty() ? "\"" + a_label + "\"" : a_part + " = \"" + a_label + "\"";

  return {TextEdit{call.m_file, end, end, ".label(" + label + ")"}};
}

// The surfaces labeled a_label added to the surface group a_group of the domain a_domain: `, label("inlet")` after its
// selectors (before the braces of its values), or, a group not written yet, the group written with them on a line after
// the domain's last item. Nothing when the model has no such domain, or the label holds a quote, a backslash or a line
// break.
template <class T>
std::optional<EBGeometry::Language::TextEdit>
selectorAddition(const EBGeometry::Language::Model<T>& a_model,
                 const std::string&                    a_domain,
                 const std::string&                    a_group,
                 const std::string&                    a_label)
{
  using namespace EBGeometry::Language;

  if (a_label.empty() || a_label.find_first_of("\"\\\n") != std::string::npos) {
    return std::nullopt;
  }

  const std::string selector = "label(\"" + a_label + "\")";

  for (const Syntax::File& f : a_model.sources()) {
    for (const Syntax::Statement& statement : f.m_statements) {
      if (statement.m_kind != Syntax::StatementKind::Domain || statement.m_name != a_domain) {
        continue;
      }

      const std::string& text = f.m_text;

      for (const Syntax::DomainItem& item : statement.m_items) {
        if (item.m_subdomain || item.m_name != a_group) {
          continue;
        }

        const size_t brace = text.find('{', item.m_nameSpan.m_end);
        const bool   block = brace != std::string::npos && brace < item.m_span.m_end;
        const size_t at    = block ? text.find_last_not_of(" \t", brace - 1U) + 1U : size_t(item.m_span.m_end);

        return TextEdit{f.m_name, uint32_t(at), uint32_t(at), ", " + selector};
      }

      // Not written yet: a line of its own, after the last item (or the domain's brace).
      const size_t after = statement.m_items.empty() ? text.find('{', statement.m_nameSpan.m_end)
                                                     : size_t(statement.m_items.back().m_span.m_end);
      const size_t end   = (after == std::string::npos) ? after : text.find('\n', after);

      if (end == std::string::npos || end >= statement.m_span.m_end) {
        return std::nullopt;
      }

      return TextEdit{f.m_name, uint32_t(end), uint32_t(end), "\n  group " + a_group + " = " + selector};
    }
  }

  return std::nullopt;
}

// An empty domain a_name at the end of the file a_file (the main file), or nothing when the model has a domain of that
// name or does not read the file.
template <class T>
std::optional<Language::TextEdit>
domainAddition(const Language::Model<T>& a_model, const std::string& a_name, const std::string& a_file)
{
  for (uint32_t d = 0; d < a_model.getNumDomains(); d++) {
    if (a_model.domain(d).name() == a_name) {
      return std::nullopt;
    }
  }

  for (const Language::Syntax::File& f : a_model.sources()) {
    if (f.m_name == a_file) {
      const uint32_t end = uint32_t(f.m_text.size());

      return Language::TextEdit{f.m_name, end, end, "\ndomain " + a_name + " {\n}\n"};
    }
  }

  return std::nullopt;
}

template <class T>
class Writer
{
public:
  // The writer of a model read from a .ebg file.
  explicit Writer(std::string a_path) : m_path(std::move(a_path))
  {
    m_store.m_read  = [](const std::string& a_file) { return readFile(a_file); };
    m_store.m_write = [](const Texts& a_files, const Texts& a_previous) { return writeFiles(a_files, a_previous); };
  }

  // The model's file, saved under another name (Save as): what is added to it and what undo writes back go there.
  void
  moveTo(const std::string& a_path)
  {
    const auto rekey = [&](std::vector<Write>& a_steps) {
      for (Write& step : a_steps) {
        for (Texts* texts : {&step.m_before, &step.m_after}) {
          for (auto& [file, text] : *texts) {
            if (file == m_path) {
              file = a_path;
            }
          }
        }
      }
    };

    rekey(m_undo);
    rekey(m_redo);

    m_path = a_path;
  }

  // The model's file.
  const std::string&
  path() const noexcept
  {
    return m_path;
  }

  // Read and write through another store than the disk.
  void
  setStore(Store a_store)
  {
    m_store = std::move(a_store);
  }

  // Write edits the program made itself (a param's value, say), as one step that undo takes back: false, with the
  // reason in the note, when they were not written.
  bool
  write(const std::vector<Edit>& a_edits)
  {
    return this->apply(a_edits);
  }

  // Write files' texts (removing a file with none), all or none, on disk: each text to a temporary next to its file,
  // and once every temporary is written, each renamed over its file. False when a file could not be written: the files
  // are then as before (a_previous, in the same order), put back the same way; only a failure while putting them back
  // (the disk full, say) can leave one changed. A file put back that the write removed gets the default permissions.
  static bool
  writeFiles(const Texts& a_files, const Texts& a_previous)
  {
    if (!stage(a_files)) {
      return false;
    }

    const size_t done = commit(a_files);

    if (done < a_files.size()) {
      const Texts back(a_previous.begin(), a_previous.begin() + static_cast<std::ptrdiff_t>(done));

      if (stage(back)) {
        (void)commit(back);
      }

      return false;
    }

    return true;
  }

  // The model as last read: what edits are written against.
  void
  attach(const Language::Model<T>& a_model)
  {
    m_model = &a_model;
  }

  // What the title shows ("" for nothing).
  const std::string&
  note() const noexcept
  {
    return m_note;
  }

  // Forget the note (its document shown again, the note said before).
  void
  clearNote() noexcept
  {
    m_note.clear();
  }

  // The name to give the domain an edit of a model with none makes, instead of asking for it ("" asks): made a name of
  // the language, apart from every name the text defines.
  void
  newDomainName(const std::string& a_name)
  {
    m_newDomain = a_name;
  }

  // The viewer's edit of the active domain (or of surface groups with no domain yet): written, or a question.
  std::string
  edited(const RegionNames& a_names, const DomainSetup& a_setup)
  {
    m_pending = Pending{};

    // An empty model has no surfaces to group.
    if (!m_model->hasObject()) {
      return "";
    }

    m_pending.m_setup = a_setup;
    m_pending.m_names.clear();

    if (a_names.getNumDomains() > 0U) {
      m_pending.m_domain = a_names.domainName(a_names.getActiveDomain());
    }
    else if (!m_newDomain.empty()) {
      std::string name = validName(m_newDomain);

      while (this->taken(name, m_pending.m_needs.size())) {
        name += "_2";
      }

      m_pending.m_domain = name;
    }

    // The groups' names, made names of the language and kept apart: from each other and from the subdomains'.
    std::vector<std::string> taken;

    for (uint32_t d = 0; d < m_model->getNumDomains(); d++) {
      const Language::ModelDomain& domain = m_model->domain(d);

      if (domain.name() == m_pending.m_domain) {
        for (uint32_t s = 0; s < domain.getNumSubdomains(); s++) {
          taken.push_back(domain.subdomainName(s));
        }
      }
    }

    for (uint32_t g = 0; g < a_setup.getNumSurfaceGroups(); g++) {
      std::string name = validName(a_names.surfaceGroup(g, false));

      while (std::find(taken.begin(), taken.end(), name) != taken.end()) {
        name += "_2";
      }

      taken.push_back(name);
      m_pending.m_names.push_back(name);
    }

    // Every clicked surface that has no label to write it by, and every level no value names, needs a name.
    for (uint32_t i = 0; i < a_setup.getNumSelectors(); i++) {
      const SurfaceSelector& s = a_setup.getSelector(i);

      if (this->isLevel(s)) {
        const uint32_t node = this->nodeOf(s);

        const bool known = std::any_of(
          m_pending.m_needs.begin(), m_pending.m_needs.end(), [&](const Need& n) { return n.m_node == node; });

        if (!known && this->levelName(s).empty()) {
          m_pending.m_needs.push_back(Need{0U, SurfaceSelector::Any, "", node});
        }

        continue;
      }

      if (s.m_surface != SurfaceSelector::Any && !this->isMember(s) && this->labelFor(s).empty()) {
        const uint32_t leaf = m_model->index().getLeafOfSurface(s.m_surface);
        const uint32_t part = s.m_part;

        const bool known = std::any_of(m_pending.m_needs.begin(), m_pending.m_needs.end(), [&](const Need& n) {
          return n.m_node == ExprIndex<T>::None && n.m_leaf == leaf && n.m_part == part;
        });

        if (!known) {
          m_pending.m_needs.push_back(Need{leaf, part, ""});
        }
      }
    }

    m_pending.m_active = true;

    return this->next();
  }

  // The name typed for the last question ("" cancels the edit, which then stays in the viewer only).
  std::string
  named(const std::string& a_name)
  {
    if (!m_pending.m_active) {
      return "";
    }

    if (a_name.empty()) {
      m_pending = Pending{};
      m_note    = "the edit was not written (a name was cancelled)";

      return "";
    }

    if (m_pending.m_domain.empty()) {
      m_pending.m_domain = validName(a_name);
    }
    else {
      Need& need = m_pending.m_needs[m_pending.m_asked];

      need.m_name = validName(a_name);

      // A level's name becomes a value's: kept apart from every name the text defines, the built-in shapes and
      // operations, and the names given.
      const std::string typed = need.m_name;

      for (int k = 2; need.m_node != ExprIndex<T>::None && this->taken(need.m_name, m_pending.m_asked); k++) {
        need.m_name = typed + "_" + std::to_string(k);
      }
    }

    return this->next();
  }

  // Put a file's text back as a whole, whatever it is now (text typed that does not read): one write, which undo takes
  // back. False when the file could not be written. A text with any CRLF line ending is written with CRLF on every line,
  // so a text that mixed the two comes back with CRLF throughout.
  bool
  restore(const std::string& a_file, const std::string& a_text)
  {
    Write record;

    record.m_before.emplace_back(a_file, m_store.m_read(a_file));
    record.m_after.emplace_back(a_file, withOneLineEnding(a_text));

    if (!m_store.m_write(record.m_after, record.m_before)) {
      m_note = "not written: " + a_file + " could not be written";

      return false;
    }

    m_undo.push_back(record);
    m_redo.clear();

    m_note = "back to the last text that read; Ctrl+Z undoes";

    return true;
  }

  // Undo the last write; false when there is none, or a file changed since it.
  bool
  undo()
  {
    return this->step(m_undo, m_redo, true);
  }

  // Redo the last write undone.
  bool
  redo()
  {
    return this->step(m_redo, m_undo, false);
  }

  // Faces picked on a mesh (by its leaf) written as a part of that name: into the mesh's parts file, taken out of any
  // other part there; a mesh with no parts file gets one next to it (its name, with .parts), named in its call. ""
  // when written (Ctrl+Z undoes it), or why not.
  std::string
  faceParts(const uint32_t a_leaf, const std::vector<uint32_t>& a_faces, const std::string& a_name)
  {
    namespace fs = std::filesystem;

    const Language::ShapeSite* site = m_model->siteOfLeaf(a_leaf);

    if (site == nullptr || site->m_meshFile.empty()) {
      return "not written: faces are parts of a mesh read with mesh()";
    }

    for (const char c : a_name) {
      if (std::isalnum(static_cast<unsigned char>(c)) == 0 && c != '_') {
        return "not written: a part's name is letters, digits and underscores";
      }
    }

    if (a_name.empty() || std::isdigit(static_cast<unsigned char>(a_name[0])) != 0 ||
        Language::Syntax::isReserved(a_name)) {
      return "not written: '" + a_name + "' cannot name a part (it starts with a digit, or the language uses it)";
    }

    try {
      const PolygonSoup<T> soup  = Parser::readIntoPolygonSoup<T>(site->m_meshFile);
      const uint32_t       faces = static_cast<uint32_t>(soup.numFacets());

      const bool        named = !site->m_partsFile.empty();
      const std::string file =
        named ? site->m_partsFile : fs::path(site->m_meshFile).replace_extension(".parts").string();

      if (!named && fs::exists(file)) {
        return "not written: " + file + " exists, and the mesh's call names no parts file; add parts = to it first";
      }

      FaceGroups parts;

      if (named && fs::exists(file)) {
        parts = Parser::readFaceParts(file, soup);
      }
      else {
        parts.m_group.assign(faces, FaceGroups::None);
      }

      // The part's group, the faces moved into it, and the parts left with no face dropped.
      auto     at   = std::find(parts.m_names.begin(), parts.m_names.end(), a_name);
      uint32_t part = static_cast<uint32_t>(at - parts.m_names.begin());

      if (at == parts.m_names.end()) {
        parts.m_names.push_back(a_name);
      }

      for (const uint32_t face : a_faces) {
        if (face >= faces) {
          return "not written: face " + std::to_string(face) + " is not on the mesh as it is now (it reloads)";
        }

        parts.m_group[face] = part;
      }

      std::vector<uint32_t> used(parts.m_names.size(), 0U);

      for (const uint32_t group : parts.m_group) {
        if (group != FaceGroups::None) {
          used[group]++;
        }
      }

      FaceGroups            kept;
      std::vector<uint32_t> renumbered(parts.m_names.size(), FaceGroups::None);

      for (uint32_t g = 0; g < parts.m_names.size(); g++) {
        if (used[g] > 0U) {
          renumbered[g] = static_cast<uint32_t>(kept.m_names.size());

          kept.m_names.push_back(parts.m_names[g]);
        }
      }

      for (const uint32_t group : parts.m_group) {
        kept.m_group.push_back(group == FaceGroups::None ? FaceGroups::None : renumbered[group]);
      }

      const std::string meshName = fs::path(site->m_meshFile).filename().string();
      const std::string text     = Parser::FacePartsDetail::text(kept, soup, meshName);
      const auto        before   = m_store.m_read(file);

      std::vector<Edit> edits{Edit{file, 0, static_cast<uint32_t>(before.value_or("").size()), text}};

      // A mesh with no parts file: the call names the new one, relative to the file the call is in.
      if (!named) {
        const Language::Syntax::File* source = this->source(site->m_span.m_file);

        if (source == nullptr || site->m_span.m_end == 0U || site->m_span.m_end > source->m_text.size() ||
            source->m_text[site->m_span.m_end - 1U] != ')') {
          return "not written: the mesh's call was not found in " + site->m_span.m_file;
        }

        const std::string relative = fs::absolute(file)
                                       .lexically_normal()
                                       .lexically_relative(fs::absolute(site->m_span.m_file).parent_path())
                                       .generic_string();

        if (relative.empty()) {
          return "not written: the parts file's path relative to " + site->m_span.m_file + " was not found";
        }

        // The call has its file argument (the language reads no trailing comma), so the new one follows a comma.
        edits.push_back(Edit{
          site->m_span.m_file, site->m_span.m_end - 1U, site->m_span.m_end - 1U, ", parts = \"" + relative + "\""});
      }

      if (!this->apply(edits)) {
        return m_note;
      }

      return "";
    } catch (const std::exception& e) {
      return std::string("not written: ") + e.what();
    }
  }

private:
  // A shape or part that needs a name, or a level (a node: m_node), and the name given.
  struct Need
  {
    uint32_t    m_leaf = 0;
    uint32_t    m_part = SurfaceSelector::Any;
    std::string m_name;
    uint32_t    m_node = ExprIndex<T>::None;
  };

  // An edit waiting for names.
  struct Pending
  {
    bool                     m_active = false;
    std::string              m_domain;
    DomainSetup              m_setup;
    std::vector<std::string> m_names;
    std::vector<Need>        m_needs;
    size_t                   m_asked = 0;
  };

  std::string               m_path;
  Store                     m_store;
  const Language::Model<T>* m_model = nullptr;
  std::string               m_note;
  std::string               m_leftOut;
  std::string               m_newDomain;
  Pending                   m_pending;
  std::vector<Write>        m_undo;
  std::vector<Write>        m_redo;

  // The next question, or "" once the edit is written.
  std::string
  next()
  {
    if (m_pending.m_domain.empty()) {
      return "Name the new domain";
    }

    for (size_t n = 0; n < m_pending.m_needs.size(); n++) {
      const Need& need = m_pending.m_needs[n];

      if (need.m_name.empty() && need.m_node != ExprIndex<T>::None) {
        m_pending.m_asked = n;

        const std::string refusal = this->levelRefusal(need.m_node);

        if (!refusal.empty()) {
          m_pending = Pending{};
          m_note    = "not written: " + refusal;

          return "";
        }

        const Language::NodeSite* site = m_model->siteOfNode(need.m_node);

        return "Name the " + this->operationOf(need.m_node) + " at " + site->m_span.m_file + ":" +
               std::to_string(site->m_span.m_line);
      }

      if (need.m_name.empty()) {
        m_pending.m_asked = n;

        const Language::ShapeSite* site = m_model->siteOfLeaf(need.m_leaf);

        const std::string refusal = this->refusal(need, site);

        if (!refusal.empty()) {
          m_pending = Pending{};
          m_note    = "not written: " + refusal;

          return "";
        }

        const std::string part = (need.m_part != SurfaceSelector::Any && need.m_part < site->m_parts.size())
                                   ? " (its part '" + site->m_parts[need.m_part] + "')"
                                   : "";

        return "Name the " + site->m_shape + " at " + site->m_span.m_file + ":" + std::to_string(site->m_span.m_line) +
               part;
      }
    }

    try {
      this->write();
    } catch (const std::exception& e) {
      m_note = std::string("not written: ") + e.what();
    }

    m_pending = Pending{};

    return "";
  }

  // Why a shape (or part) cannot be given a name where it is made, or "" when it can.
  std::string
  refusal(const Need& a_need, const Language::ShapeSite* a_site) const
  {
    if (a_site == nullptr) {
      return "a picked surface is not a shape the model's text makes";
    }
    if (this->source(a_site->m_span.m_file) == nullptr) {
      return "the " + a_site->m_shape + " picked is made outside the model's files (" + a_site->m_span.m_file + ")";
    }

    const std::string where =
      "the " + a_site->m_shape + " at " + a_site->m_span.m_file + ":" + std::to_string(a_site->m_span.m_line);

    // A value used in several places: a label where it is made would name every one of them.
    const uint32_t site  = m_model->siteIndexOfLeaf(a_need.m_leaf);
    uint32_t       count = 0;

    for (uint32_t leaf = 0; leaf < m_model->index().getNumLeaves(); leaf++) {
      count += m_model->siteIndexOfLeaf(leaf) == site ? 1U : 0U;
    }

    if (count > 1U) {
      return where + " is used " + std::to_string(count) + " times; give the one picked a value of its own";
    }

    // A label the text gives it already, which names other surfaces too.
    if (a_need.m_part == SurfaceSelector::Any && !a_site->m_label.empty()) {
      return where + " is labeled \"" + a_site->m_label +
             "\" with other shapes; give it a label of its own in the file";
    }
    if (a_need.m_part != SurfaceSelector::Any && a_need.m_part < a_site->m_partLabeled.size() &&
        a_site->m_partLabeled[a_need.m_part]) {
      return where + ": its part '" + a_site->m_parts[a_need.m_part] + "' is labeled \"" +
             a_site->m_partLabels[a_need.m_part] + "\" with others; give it a label of its own in the file";
    }

    return "";
  }

  // The leaves a label names (as their own label or a part's).
  std::vector<std::pair<uint32_t, uint32_t>>
  usesOf(const SurfaceLabelId a_label) const
  {
    const ExprIndex<T>& index = m_model->index();

    std::vector<std::pair<uint32_t, uint32_t>> uses;

    for (uint32_t leaf = 0; leaf < index.getNumLeaves(); leaf++) {
      if (index.getSurfaceLabel(leaf) == a_label) {
        uses.emplace_back(leaf, SurfaceSelector::Any);
      }

      for (uint32_t part = 0; part < index.getNumPartsOfLeaf(leaf); part++) {
        if (index.getPartSurfaceLabel(leaf, part) == a_label) {
          uses.emplace_back(leaf, part);
        }
      }
    }

    return uses;
  }

  // Whether a name is one the model's text defines (a value, the object, a material, a domain, a coupling, a region),
  // a built-in shape's or operation's, or one given to another level of this edit.
  bool
  taken(const std::string& a_name, const size_t a_need) const
  {
    const std::vector<std::string>& builtins = Language::LanguageDetail::builtinNames();

    if (std::find(builtins.begin(), builtins.end(), a_name) != builtins.end()) {
      return true;
    }

    for (const Language::Syntax::File& file : m_model->sources()) {
      for (const Language::Syntax::Statement& statement : file.m_statements) {
        if (statement.m_name == a_name) {
          return true;
        }
      }
    }

    for (size_t n = 0; n < m_pending.m_needs.size(); n++) {
      if (n != a_need && m_pending.m_needs[n].m_node != ExprIndex<T>::None && m_pending.m_needs[n].m_name == a_name) {
        return true;
      }
    }

    return m_model->index().findRegion(a_name) != ExprIndex<T>::None;
  }

  // Whether a selector is a level above a shape: a range of more than one surface.
  static bool
  isLevel(const SurfaceSelector& a_selector) noexcept
  {
    return a_selector.m_surface != SurfaceSelector::Any && a_selector.m_numSurfaces != 1U;
  }

  // Whether a selector picks one member of a collection (a sphere of a cloud): the language names no single member,
  // and a label of the collection would name every member.
  bool
  isMember(const SurfaceSelector& a_selector) const
  {
    if (a_selector.m_surface == SurfaceSelector::Any || a_selector.m_numSurfaces != 1U) {
      return false;
    }

    const ExprIndex<T>& index = m_model->index();

    if (a_selector.m_surface >= index.getNumSurfaces()) {
      return false;
    }

    const uint32_t leaf = index.getLeafOfSurface(a_selector.m_surface);

    return index.getFirstSurface(leaf + 1U) - index.getFirstSurface(leaf) > 1U;
  }

  // The node a level is: of those covering its surfaces, the outermost a value of the text makes, else the outermost.
  uint32_t
  nodeOf(const SurfaceSelector& a_selector) const
  {
    const ExprIndex<T>& index = m_model->index();

    uint32_t found = ExprIndex<T>::None;

    for (uint32_t n = 0; n < index.getNumNodes(); n++) {
      const auto& node = index.getNode(n);

      if (node.m_firstSurface == a_selector.m_surface && node.m_numSurfaces == a_selector.m_numSurfaces) {
        if (m_model->siteOfNode(n) != nullptr) {
          return n;
        }

        found = (found == ExprIndex<T>::None) ? n : found;
      }
    }

    return found;
  }

  // What a node does, in words ("union").
  std::string
  operationOf(const uint32_t a_node) const
  {
    std::string operation = m_model->index().getNode(a_node).m_operation;

    for (char& c : operation) {
      c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }

    return operation;
  }

  // Why a level cannot be named where it is made, or "" when it can.
  std::string
  levelRefusal(const uint32_t a_node) const
  {
    const Language::NodeSite* site = (a_node != ExprIndex<T>::None) ? m_model->siteOfNode(a_node) : nullptr;

    if (site == nullptr || site->m_span.m_line == 0U) {
      return "a picked level is not a call the model's text makes on its own";
    }
    if (this->source(site->m_span.m_file) == nullptr) {
      return "the " + this->operationOf(a_node) + " picked is made outside the model's files (" + site->m_span.m_file +
             ")";
    }
    if (site->m_uses > 1U) {
      return "the " + this->operationOf(a_node) + " at " + site->m_span.m_file + ":" +
             std::to_string(site->m_span.m_line) + " is used " + std::to_string(site->m_uses) +
             " times; give the one picked a value of its own";
    }

    return "";
  }

  // The name a level is written by: a value of the text making its node alone, or a name given in this edit; "" for
  // none.
  std::string
  levelName(const SurfaceSelector& a_selector) const
  {
    const uint32_t node = this->nodeOf(a_selector);

    if (node == ExprIndex<T>::None) {
      return "";
    }

    for (const Need& need : m_pending.m_needs) {
      if (need.m_node == node && !need.m_name.empty()) {
        return need.m_name;
      }
    }

    const Language::NodeSite* site = m_model->siteOfNode(node);

    return (site != nullptr && site->m_uses == 1U && !site->m_names.empty()) ? site->m_names.front() : "";
  }

  // The label a clicked surface (or part) is written by: one that names it alone; "" for none.
  std::string
  labelFor(const SurfaceSelector& a_selector) const
  {
    const ExprIndex<T>& index = m_model->index();
    const uint32_t      leaf  = index.getLeafOfSurface(a_selector.m_surface);

    // A name given in this edit.
    for (const Need& need : m_pending.m_needs) {
      if (need.m_leaf == leaf && need.m_part == a_selector.m_part && !need.m_name.empty()) {
        return need.m_name;
      }
    }

    // A selector picking a label (a mesh's face group, see RegionNames::setPickedByLabel()) is written by it, when only
    // this shape carries it.
    if (a_selector.m_label != SurfaceSelector::Any) {
      const SurfaceLabelId picked(a_selector.m_label);

      for (const auto& use : this->usesOf(picked)) {
        if (use.first != leaf) {
          return "";
        }
      }

      return index.getSurfaceLabelName(picked);
    }

    const SurfaceLabelId label = (a_selector.m_part != SurfaceSelector::Any)
                                   ? index.getPartSurfaceLabel(leaf, a_selector.m_part)
                                   : index.getSurfaceLabel(leaf);

    if (label.isNone()) {
      return "";
    }

    for (const auto& [l, p] : this->usesOf(label)) {
      if (l != leaf || (a_selector.m_part != SurfaceSelector::Any && p != a_selector.m_part)) {
        return "";
      }
    }

    return index.getSurfaceLabelName(label);
  }

  // A region's name in the text.
  std::string
  regionName(const uint32_t a_region) const
  {
    return a_region == 0 ? "outside" : m_model->index().getRegion(a_region).m_name;
  }

  // A selector as text; "" when the language cannot write it.
  std::string
  selectorText(const SurfaceSelector& a_s) const
  {
    const ExprIndex<T>& index = m_model->index();

    // A region with no name (an object that is not an overlay) cannot be written.
    for (const uint32_t region : {a_s.m_regionA, a_s.m_regionB}) {
      if (region != SurfaceSelector::Any && this->regionName(region).empty()) {
        return "";
      }
    }

    const auto between = [&]() {
      return (a_s.m_regionA != SurfaceSelector::Any && a_s.m_regionB != SurfaceSelector::Any)
               ? ", between = (" + this->regionName(a_s.m_regionA) + ", " + this->regionName(a_s.m_regionB) + ")"
               : std::string();
    };

    if (a_s.m_rest) {
      return "remaining()";
    }
    if (isLevel(a_s)) {
      const std::string name = this->levelName(a_s);

      return name.empty() ? "" : "surfaces(" + name + between() + ")";
    }
    if (this->isMember(a_s)) {
      return "";
    }
    if (a_s.m_surface != SurfaceSelector::Any) {
      const std::string label = this->labelFor(a_s);

      return label.empty() ? "" : "label(\"" + label + "\"" + between() + ")";
    }
    if (a_s.m_label != SurfaceSelector::Any) {
      return "label(\"" + index.getSurfaceLabelName(SurfaceLabelId(a_s.m_label)) + "\"" + between() + ")";
    }
    if (a_s.m_regionA != SurfaceSelector::Any && a_s.m_regionB != SurfaceSelector::Any) {
      return "interface(" + this->regionName(a_s.m_regionA) + ", " + this->regionName(a_s.m_regionB) + ")";
    }
    if (a_s.m_regionA != SurfaceSelector::Any) {
      return "region(" + this->regionName(a_s.m_regionA) + ")";
    }
    if (a_s.m_materialA != SurfaceSelector::Any) {
      return "materials(" + index.getMaterialLabelName(MaterialLabelId(a_s.m_materialA)) +
             (a_s.m_materialB != SurfaceSelector::Any
                ? ", " + index.getMaterialLabelName(MaterialLabelId(a_s.m_materialB))
                : "") +
             ")";
    }

    return "";
  }

  // A file's text as the model read it.
  const Language::Syntax::File*
  source(const std::string& a_file) const
  {
    for (const Language::Syntax::File& file : m_model->sources()) {
      if (file.m_name == a_file) {
        return &file;
      }
    }

    return nullptr;
  }

  // The file a new domain is appended to: the file the model was read from.
  std::string
  setupFile() const
  {
    return m_path;
  }

  // The domain's block, the edit applied: the edits to make, or none when the block cannot be placed. The groups the
  // language cannot write (an empty group, a selector) are named in m_leftOut.
  std::optional<std::vector<Edit>>
  domainEdits()
  {
    std::vector<Edit> edits;

    m_leftOut.clear();

    const auto leaveOut = [this](const uint32_t a_group) {
      m_leftOut += (m_leftOut.empty() ? "" : ", ") + m_pending.m_names[a_group];
    };

    // The groups' lines, as the edit has them.
    std::vector<std::string> lines(m_pending.m_setup.getNumSurfaceGroups());
    std::vector<bool>        written(lines.size(), true);

    for (uint32_t i = 0; i < m_pending.m_setup.getNumSelectors(); i++) {
      const uint32_t    g    = m_pending.m_setup.getSurfaceGroupOfSelector(i);
      const std::string text = this->selectorText(m_pending.m_setup.getSelector(i));

      if (text.empty()) {
        written[g] = false;

        continue;
      }

      lines[g] += (lines[g].empty() ? "" : ", ") + text;
    }

    // The domain as written, if it is.
    const Language::Syntax::Statement* statement = nullptr;
    const Language::Syntax::File*      file      = nullptr;

    for (const Language::Syntax::File& f : m_model->sources()) {
      for (const Language::Syntax::Statement& s : f.m_statements) {
        if (s.m_kind == Language::Syntax::StatementKind::Domain && s.m_name == m_pending.m_domain) {
          statement = &s;
          file      = &f;
        }
      }
    }

    const auto groupLine = [&](const uint32_t a_group, const Language::Syntax::DomainItem* a_old) {
      std::string line = "group " + m_pending.m_names[a_group] + " = " + lines[a_group];

      if (a_old != nullptr && a_old->m_properties.m_written) {
        line += " " + file->m_text.substr(a_old->m_properties.m_span.m_begin,
                                          a_old->m_properties.m_span.m_end - a_old->m_properties.m_span.m_begin);
      }

      return line;
    };

    if (statement == nullptr) {
      std::string block = "\ndomain " + m_pending.m_domain + " {\n";

      for (uint32_t g = 0; g < lines.size(); g++) {
        if (!lines[g].empty()) {
          block += "  " + groupLine(g, nullptr) + "\n";
        }

        // A group with lines can still have lost a selector the language cannot write.
        if (lines[g].empty() || !written[g]) {
          leaveOut(g);
        }
      }

      block += "}\n";

      // A file that is not there is started; one that is there, or may be (its folder cannot be read), but cannot be
      // read is not replaced.
      const std::string target = this->setupFile();
      const auto        text   = m_store.m_read(target);

      std::error_code unknown;

      if (!text.has_value() && (std::filesystem::exists(target, unknown) || unknown)) {
        m_note = "not written: " + target + " cannot be read";

        return std::nullopt;
      }

      const uint32_t end = text.has_value() ? static_cast<uint32_t>(text->size()) : 0U;

      edits.push_back(Edit{target, end, end, text.has_value() ? block : "ebg 1\n" + block});

      return edits;
    }

    // The block's items: subdomains kept as written; each group kept if unchanged, rewritten otherwise. Each item
    // keeps the text before it (its line break, indentation and the comments above it).
    const std::string& text = file->m_text;

    const auto slice = [&text](const uint32_t a_begin, const uint32_t a_end) {
      return text.substr(a_begin, a_end - a_begin);
    };

    // Past the block's opening brace, which the parser requires on the name's line, after blanks only (a comment runs
    // to the line's end).
    size_t brace = statement->m_nameSpan.m_end;

    while (brace < statement->m_span.m_end && (text[brace] == ' ' || text[brace] == '\t')) {
      brace++;
    }

    if (brace >= statement->m_span.m_end || text[brace] != '{') {
      m_note = "not written: the opening brace of domain " + m_pending.m_domain + " was not found";

      return std::nullopt;
    }

    const uint32_t open = static_cast<uint32_t>(brace) + 1U;

    std::map<std::string, std::string>                         leading;
    std::map<std::string, const Language::Syntax::DomainItem*> oldGroups;
    std::vector<const Language::Syntax::DomainItem*>           oldOrder;

    uint32_t previousEnd = open;

    for (const Language::Syntax::DomainItem& item : statement->m_items) {
      leading[item.m_name] = slice(previousEnd, item.m_span.m_begin);
      previousEnd          = item.m_span.m_end;

      if (!item.m_subdomain) {
        oldGroups[item.m_name] = &item;

        oldOrder.push_back(&item);
      }
    }

    // A group's line as written: by its name, or, renamed, by its number (a group keeps its number when renamed),
    // when no group of the edit has the old name.
    const auto oldItemOf = [&](const uint32_t a_group) -> const Language::Syntax::DomainItem* {
      const auto byName = oldGroups.find(m_pending.m_names[a_group]);

      if (byName != oldGroups.end()) {
        return byName->second;
      }

      if (a_group < oldOrder.size() &&
          std::find(m_pending.m_names.begin(), m_pending.m_names.end(), oldOrder[a_group]->m_name) ==
            m_pending.m_names.end()) {
        return oldOrder[a_group];
      }

      return nullptr;
    };

    std::string block = slice(statement->m_span.m_begin, open);

    for (const Language::Syntax::DomainItem& item : statement->m_items) {
      if (item.m_subdomain) {
        block += leading[item.m_name] + slice(item.m_span.m_begin, item.m_span.m_end);
      }
    }

    for (uint32_t g = 0; g < lines.size(); g++) {
      const Language::Syntax::DomainItem* item = oldItemOf(g);

      // The same selectors as the model read, whatever the text they are written in: kept as written, renamed.
      if (item != nullptr && this->sameSelectors(*item, oldOrder, g)) {
        block += leading[item->m_name] + slice(item->m_span.m_begin, item->m_nameSpan.m_begin) + m_pending.m_names[g] +
                 slice(item->m_nameSpan.m_end, item->m_span.m_end);
        written[g] = true;

        continue;
      }

      if (lines[g].empty()) {
        written[g] = false;

        continue;
      }

      block += (item != nullptr) ? leading[item->m_name] : "\n  ";
      block += groupLine(g, item);
    }

    // What follows the last item: comments below it and the closing brace.
    block += slice(previousEnd, statement->m_span.m_end);

    edits.push_back(Edit{file->m_name, statement->m_span.m_begin, statement->m_span.m_end, block});

    for (uint32_t g = 0; g < written.size(); g++) {
      if (!written[g]) {
        leaveOut(g);
      }
    }

    return edits;
  }

  // Whether a group of the edit holds the selectors the model read for a group as written, in the same order.
  bool
  sameSelectors(const Language::Syntax::DomainItem&                     a_item,
                const std::vector<const Language::Syntax::DomainItem*>& a_order,
                const uint32_t                                          a_group) const
  {
    const auto     position = std::find(a_order.begin(), a_order.end(), &a_item);
    const uint32_t read     = static_cast<uint32_t>(position - a_order.begin());

    const DomainSetup& before = m_model->domain(m_pending.m_domain).setup();
    const DomainSetup& after  = m_pending.m_setup;

    const auto selectorsOf = [](const DomainSetup& a_setup, const uint32_t a_of) {
      std::vector<SurfaceSelector> selectors;

      for (uint32_t i = 0; i < a_setup.getNumSelectors(); i++) {
        if (a_setup.getSurfaceGroupOfSelector(i) == a_of) {
          selectors.push_back(a_setup.getSelector(i));
        }
      }

      return selectors;
    };

    const std::vector<SurfaceSelector> a = selectorsOf(before, read);
    const std::vector<SurfaceSelector> b = selectorsOf(after, a_group);

    const auto same = [](const SurfaceSelector& x, const SurfaceSelector& y) {
      return x.m_surface == y.m_surface && x.m_part == y.m_part && x.m_regionA == y.m_regionA &&
             x.m_regionB == y.m_regionB && x.m_label == y.m_label && x.m_materialA == y.m_materialA &&
             x.m_materialB == y.m_materialB && x.m_rest == y.m_rest &&
             (x.m_surface == SurfaceSelector::Any || x.m_numSurfaces == y.m_numSurfaces);
    };

    return position != a_order.end() && read < before.getNumSurfaceGroups() &&
           std::equal(a.begin(), a.end(), b.begin(), b.end(), same);
  }

  // The labels to add after the shapes' calls.
  std::vector<Edit>
  labelEdits() const
  {
    std::vector<Edit> edits;

    for (const Need& need : m_pending.m_needs) {
      if (need.m_node != ExprIndex<T>::None) {
        continue;
      }

      const Language::ShapeSite* site = m_model->siteOfLeaf(need.m_leaf);

      const std::string label = (need.m_part != SurfaceSelector::Any && need.m_part < site->m_parts.size())
                                  ? ".label(" + site->m_parts[need.m_part] + " = \"" + need.m_name + "\")"
                                  : ".label(\"" + need.m_name + "\")";

      edits.push_back(Edit{site->m_span.m_file, site->m_span.m_end, site->m_span.m_end, label});
    }

    return edits;
  }

  // The levels named in this edit: each call hoisted into a value of its name, on a line before the statement holding
  // it, the call replaced by the name. Nothing when another edit falls inside a call (a shape labeled inside it).
  std::optional<std::vector<Edit>>
  hoistEdits(const std::vector<Edit>& a_others) const
  {
    std::vector<Edit> edits;

    for (const Need& need : m_pending.m_needs) {
      if (need.m_node == ExprIndex<T>::None) {
        continue;
      }

      const Language::Span&         span = m_model->siteOfNode(need.m_node)->m_span;
      const Language::Syntax::File* file = this->source(span.m_file);

      const Language::Syntax::Statement* holder = nullptr;

      for (const Language::Syntax::Statement& statement : file->m_statements) {
        if (statement.m_span.m_begin <= span.m_begin && span.m_end <= statement.m_span.m_end) {
          holder = &statement;
        }
      }

      if (holder == nullptr) {
        return std::nullopt;
      }

      // Another edit inside the call, or another level's call overlapping it.
      for (const Edit& other : a_others) {
        if (other.m_file == span.m_file && other.m_begin >= span.m_begin && other.m_begin <= span.m_end) {
          return std::nullopt;
        }
      }

      for (const Edit& other : edits) {
        if (other.m_file == span.m_file && other.m_begin != other.m_end && other.m_begin < span.m_end &&
            span.m_begin < other.m_end) {
          return std::nullopt;
        }
      }

      const std::string call = file->m_text.substr(span.m_begin, span.m_end - span.m_begin);

      edits.push_back(
        Edit{span.m_file, holder->m_span.m_begin, holder->m_span.m_begin, need.m_name + " = " + call + "\n"});
      edits.push_back(Edit{span.m_file, span.m_begin, span.m_end, need.m_name});
    }

    return edits;
  }

  // Write the pending edit: the labels, the levels named and the domain's block, every file checked against the text
  // the model read.
  void
  write()
  {
    std::vector<Edit> edits = this->labelEdits();

    const std::optional<std::vector<Edit>> hoisted = this->hoistEdits(edits);

    if (!hoisted.has_value()) {
      m_note = "not written: a level and a shape or level inside it were named together; name one, then the other";

      return;
    }

    edits.insert(edits.end(), hoisted->begin(), hoisted->end());

    const std::optional<std::vector<Edit>> domain = this->domainEdits();

    if (!domain.has_value()) {
      return;
    }

    for (const Edit& edit : *domain) {
      edits.push_back(edit);
    }

    if (!this->apply(edits)) {
      return;
    }

    if (!m_leftOut.empty()) {
      m_note +=
        "; left out what the language cannot write (an empty group, a selector, one member of a collection) of " +
        m_leftOut;
    }
  }

  // Write edits, all or none, each file checked against the text the model read (a file it did not read, against
  // nothing): false, with the reason in the note, when they were not written; else recorded for undo.
  bool
  apply(std::vector<Edit> edits)
  {
    // The files, and their new text: the edits applied from the end, so that earlier positions hold.
    std::map<std::string, std::optional<std::string>> before;

    for (const Edit& edit : edits) {
      if (before.count(edit.m_file) > 0) {
        continue;
      }

      const auto                    disk = m_store.m_read(edit.m_file);
      const Language::Syntax::File* read = this->source(edit.m_file);

      if (read != nullptr && (!disk.has_value() || *disk != read->m_text)) {
        // Changed on disk (it reloads), or the document's own text changed and does not read yet (until it is fixed).
        m_note = edit.m_file + " has changed since the model was last read: not written until it reads again (an " +
                 "error in it is shown in Messages)";

        return false;
      }

      before[edit.m_file] = disk;
    }

    std::map<std::string, std::string> after;

    for (const auto& [file, text] : before) {
      after[file] = text.value_or("");
    }

    std::stable_sort(edits.begin(), edits.end(), [](const Edit& a, const Edit& b) { return a.m_begin > b.m_begin; });

    for (const Edit& edit : edits) {
      std::string& text = after[edit.m_file];

      if (edit.m_begin > edit.m_end || edit.m_end > text.size()) {
        m_note = "not written: an edit falls outside " + edit.m_file;

        return false;
      }

      text.replace(edit.m_begin, edit.m_end - edit.m_begin, edit.m_text);
    }

    Write record;

    // An edited file keeps CRLF line endings when it has them: the edits' new lines are written with them too.
    for (const auto& [file, text] : before) {
      record.m_before.emplace_back(file, text);
      record.m_after.emplace_back(file, withOneLineEnding(after[file]));
    }

    if (!m_store.m_write(record.m_after, record.m_before)) {
      m_note = "not written: a file could not be written";

      return false;
    }

    m_undo.push_back(record);
    m_redo.clear();

    m_note = "changed " + std::to_string(record.m_after.size()) + " file(s); Ctrl+Z undoes";

    return true;
  }

  // A file written through a link is its target: the target is replaced, the link kept.
  static std::string
  target(const std::string& a_file)
  {
    std::error_code ec;

    const std::filesystem::path resolved =
      std::filesystem::is_symlink(a_file, ec) ? std::filesystem::canonical(a_file, ec) : std::filesystem::path(a_file);

    return ec ? a_file : resolved.string();
  }

  // The temporary a file's text is written to before it is renamed over the file.
  static std::string
  temporary(const std::string& a_file)
  {
    return target(a_file) + ".ebgstudio-new";
  }

  // Write each text to its file's temporary (a file with no text has none); false, the temporaries removed, when one
  // could not be written. A file a temporary replaces must be writable itself (renaming over a read-only file would
  // succeed), and the temporary takes its permissions.
  static bool
  stage(const Texts& a_files)
  {
    namespace fs = std::filesystem;

    std::vector<std::string> made;

    bool ok = true;

    for (const auto& [file, text] : a_files) {
      if (!ok || !text.has_value()) {
        continue;
      }

      std::error_code ec;

      const bool exists = fs::exists(file, ec);

      if (exists && !std::ofstream(file, std::ios::binary | std::ios::app)) {
        ok = false;

        continue;
      }

      std::ofstream out(temporary(file), std::ios::binary);

      if (out) {
        made.push_back(temporary(file));
      }

      out << *text;
      out.close();

      ok = !out.fail();

      if (ok && exists) {
        fs::permissions(temporary(file), fs::status(target(file), ec).permissions(), ec);

        ok = !ec;
      }
    }

    if (!ok) {
      for (const std::string& file : made) {
        std::error_code ec;

        fs::remove(file, ec);
      }
    }

    return ok;
  }

  // Rename each staged temporary over its file, or remove a file with no text; how many were done before one failed
  // (the temporaries left are then removed).
  static size_t
  commit(const Texts& a_files)
  {
    namespace fs = std::filesystem;

    for (size_t i = 0; i < a_files.size(); i++) {
      const auto& [file, text] = a_files[i];

      std::error_code ec;

      if (text.has_value()) {
        fs::rename(temporary(file), target(file), ec);
      }
      else {
        fs::remove(file, ec);
      }

      if (ec) {
        for (size_t k = i; k < a_files.size(); k++) {
          fs::remove(temporary(a_files[k].first), ec);
        }

        return i;
      }
    }

    return a_files.size();
  }

  // Undo or redo: restore one side of a write, if the files still hold the other.
  bool
  step(std::vector<Write>& a_from, std::vector<Write>& a_to, const bool a_undo)
  {
    if (a_from.empty()) {
      return false;
    }

    const Write& record = a_from.back();

    const auto& expected = a_undo ? record.m_after : record.m_before;
    const auto& restored = a_undo ? record.m_before : record.m_after;

    for (const auto& [file, text] : expected) {
      if (m_store.m_read(file) != text) {
        m_note = file + " changed since the write: nothing " + (a_undo ? "undone" : "redone");

        return true;
      }
    }

    if (!m_store.m_write(restored, expected)) {
      m_note = std::string("a file could not be written: not ") + (a_undo ? "undone" : "redone");

      return true;
    }

    a_to.push_back(record);
    a_from.pop_back();

    m_note = a_undo ? "undone" : "redone";

    return true;
  }
};

// A number as a field shows it: short, to six significant digits, so that a coordinate in the thousands keeps its
// units. (The studio never sets the locale, so the point is a point.)
inline std::string
numberText(const double a_value)
{
  char text[32];

  std::snprintf(text, sizeof(text), "%.6g", std::abs(a_value) < 1e-12 ? 0.0 : a_value);

  return text;
}

// A vector as the language writes it.
inline std::string
vectorText(const double a_x, const double a_y, const double a_z)
{
  return "(" + numberText(a_x) + ", " + numberText(a_y) + ", " + numberText(a_z) + ")";
}

// An argument's value in a new call of a built-in, for a shape of size a_size at a_center: points at the center (two
// ends apart along z), lengths the size or a fraction of it, each chosen so that the built-in accepts them together
// (a cut sphere's height within its radius, a vesica's radius under half the distance between its tips), and angles
// and counts that make a plain shape. "" leaves an optional argument out, or an operand the caller fills.
inline std::string
defaultArgument(const Language::BuiltinSpec& a_spec,
                const Language::ArgSpec&     a_arg,
                const double                 a_center[3],
                const double                 a_size)
{
  using Language::ArgKind;

  const std::string name(a_arg.m_name);
  const std::string shape(a_spec.m_name);
  const double*     c = a_center;
  const double      s = a_size;

  if (a_arg.m_optional) {
    return "";
  }

  const auto has = [&](const char* a_part) { return name.find(a_part) != std::string::npos; };

  switch (a_arg.m_kind) {
  case ArgKind::Vector: {
    if (name == "lo_corner" || name == "repeat_lo") {
      return name == "repeat_lo" ? "(1, 1, 1)" : vectorText(c[0] - s, c[1] - s, c[2] - s);
    }
    if (name == "hi_corner" || name == "repeat_hi") {
      return name == "repeat_hi" ? "(1, 1, 1)" : vectorText(c[0] + s, c[1] + s, c[2] + s);
    }
    if (name == "center1" || name == "tip1" || name == "base_center") {
      return vectorText(c[0], c[1], c[2] - s);
    }
    if (name == "center2" || name == "tip2" || name == "apex") {
      return vectorText(c[0], c[1], c[2] + s);
    }
    if (has("direction") || name == "normal") {
      return name == "normal" ? "(0, 0, 1)" : "(1, 0, 0)";
    }
    if (name == "size" || name == "radii" || name == "cell_size") {
      return vectorText(s, s, s);
    }
    if (name == "period") {
      return vectorText(3.0 * s, 3.0 * s, 3.0 * s);
    }
    if (name == "noise_frequency") {
      return "(1, 1, 1)";
    }
    if (name == "shift" || name == "elongation") {
      return vectorText(s, 0.0, 0.0);
    }

    return vectorText(c[0], c[1], c[2]);
  }
  case ArgKind::Number: {
    if (name == "angle") {
      return "30";
    }
    if (name == "degrees") {
      return "45";
    }
    if (name == "turns") {
      return "3";
    }
    if (has("exponent")) {
      return "2";
    }
    if (name == "factor") {
      return "2";
    }
    if (name == "noise_amplitude" || name == "noise_persistence") {
      return "0.5";
    }
    if (name == "height") {
      // A cut sphere is cut at a height within its radius.
      return numberText((shape == "cut_sphere" || shape == "cut_hollow_sphere") ? 0.5 * s : 2.0 * s);
    }
    if (name == "tube_radius") {
      // Under half the distance between the helix's turns.
      return numberText(0.1 * s);
    }
    if (name == "radius" && (shape == "vesica" || shape == "capsule")) {
      // Under half the distance between the tips.
      return numberText(0.5 * s);
    }
    if (name == "minor_radius" || name == "inner_radius" || name == "radius2" || name == "waist" ||
        name == "tip_distance" || name == "tip_radius") {
      return numberText(0.5 * s);
    }
    if (name == "weld") {
      // The widest gap welded shut: far below the shapes' size.
      return numberText(1e-3 * s);
    }
    if (name == "thickness" || name == "smooth" || name == "curvature" || name == "offset" || name == "delta" ||
        name == "blur" || name == "dist") {
      return numberText(0.1 * s);
    }

    return numberText(s);
  }
  case ArgKind::Count: {
    return name == "sides" ? "6" : (name == "samples" ? "2" : "4");
  }
  case ArgKind::Axis:
  case ArgKind::AxisOrVector: {
    return "\"z\"";
  }
  case ArgKind::String: {
    return name == "kind" ? "\"gyroid\"" : "\"\"";
  }
  case ArgKind::Bool: {
    return "false";
  }
  case ArgKind::Profile: {
    return "profile((0, 0), (" + numberText(s) + ", 0), (" + numberText(s) + ", " + numberText(2.0 * s) + "), (0, " +
           numberText(2.0 * s) + "))";
  }
  case ArgKind::Shape:
  case ArgKind::Shapes: {
    return "";
  }
  }

  return "";
}

} // namespace Studio

#endif

// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// ebgstudio's document: the model's main .ebg file, held in memory while it is edited and written only when saved.
// Every edit (the writer's, a param's value) changes the text in memory, which the model is read from again; the files
// it includes are read from disk as they are. A copy of unsaved text is kept in a hidden backup file beside the model
// (.model.ebg.backup) a few seconds after each change, removed once the text is saved or the edits are discarded, and
// offered back when the model is opened again with its backup newer than it. A change of the file on disk is taken
// when nothing is unsaved, and otherwise left to the user.

#ifndef EBGEOMETRY_STUDIO_DOCUMENT_HPP
#define EBGEOMETRY_STUDIO_DOCUMENT_HPP

#include <array>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "LineEndings.hpp"

namespace Studio {

class Document
{
public:
  // The text a new model starts from: an empty model, whose first shape the studio makes its object.
  static constexpr const char* NewModel = "ebg 1\n"
                                          "\n"
                                          "# A new model.\n";

  // The name an unsaved new model is read under (in the folder the studio started in).
  static constexpr const char* Untitled = "untitled.ebg";

  // Open a file: its text read from disk; false, with the reason, when it cannot be read.
  bool
  open(const std::string& a_path, std::string& a_error)
  {
    const std::optional<std::string> text = readText(a_path);

    if (!text.has_value()) {
      a_error = "cannot read '" + a_path + "'";

      return false;
    }

    m_path     = a_path;
    m_untitled = false;
    m_text     = *text;
    m_saved    = *text;
    m_backedUp = *text;
    m_stamp    = stampOf(a_path);

    m_generation = nextGeneration();

    return true;
  }

  // Start a new model, not yet saved anywhere, read under a_name (another new model open has another name).
  void
  blank(const std::string& a_name = Untitled)
  {
    m_path     = a_name;
    m_untitled = true;
    m_text     = NewModel;
    m_saved    = NewModel;
    m_backedUp = NewModel;
    m_stamp    = {};

    m_generation = nextGeneration();
    m_changed    = std::chrono::steady_clock::now();
  }

  // The path the model is read under.
  const std::string&
  path() const noexcept
  {
    return m_path;
  }

  // The file's name, for the title.
  std::string
  name() const
  {
    return std::filesystem::path(m_path).filename().string();
  }

  // Whether it was never saved.
  bool
  untitled() const noexcept
  {
    return m_untitled;
  }

  // Whether the text differs from the file's (a new model's: from the text it started from).
  bool
  modified() const noexcept
  {
    return m_text != m_saved;
  }

  // The text.
  const std::string&
  text() const noexcept
  {
    return m_text;
  }

  // A number that changes with the text, and differs between documents.
  uint64_t
  generation() const noexcept
  {
    return m_generation;
  }

  // Change the text.
  void
  setText(std::string a_text)
  {
    if (a_text == m_text) {
      return;
    }

    m_text = std::move(a_text);

    m_generation = nextGeneration();
    m_changed    = std::chrono::steady_clock::now();
  }

  // Whether a path is the document's file (as the model names it, or another path to the same file).
  bool
  isFile(const std::string& a_path) const
  {
    if (a_path == m_path) {
      return true;
    }

    std::error_code ec;

    return !m_untitled && std::filesystem::equivalent(a_path, m_path, ec);
  }

  // Save the text to the file; false, with the reason, when it could not be written (the file is then as it was).
  bool
  save(std::string& a_error)
  {
    if (m_untitled) {
      a_error = "a new model is saved with Save as";

      return false;
    }

    return this->saveAs(m_path, a_error);
  }

  // Save the text to another file, which the document is from then on; false, with the reason, when it could not be
  // written. The text is written to a temporary beside the file and renamed over it, so that a failed write leaves
  // the file whole.
  bool
  saveAs(const std::string& a_path, std::string& a_error)
  {
    namespace fs = std::filesystem;

    const std::string temporary = a_path + ".ebgstudio-new";

    // Lines typed into a text with CRLF line endings get them too. The document takes that text once it is written.
    const std::string text = withOneLineEnding(m_text);

    {
      std::ofstream out(temporary, std::ios::binary);

      out << text;
      out.close();

      if (out.fail()) {
        std::error_code ec;

        fs::remove(temporary, ec);

        a_error = "cannot write '" + a_path + "'";

        return false;
      }
    }

    std::error_code ec;

    // A file written over keeps its permissions.
    if (fs::exists(a_path, ec)) {
      fs::permissions(temporary, fs::status(a_path, ec).permissions(), ec);
    }

    fs::rename(temporary, a_path, ec);

    if (ec) {
      fs::remove(temporary, ec);

      a_error = "cannot write '" + a_path + "'";

      return false;
    }

    this->dropBackup();

    // Saved under another name, the model is read again under it (its text's places name the file); and with line
    // endings it did not have, since the model's places are positions in its text, and the editor shows the text.
    if (a_path != m_path || text != m_text) {
      m_generation = nextGeneration();
    }

    m_text     = text;
    m_path     = a_path;
    m_untitled = false;
    m_saved    = m_text;
    m_backedUp = m_text;
    m_stamp    = stampOf(a_path);

    return true;
  }

  // The hidden backup beside the file: .name.backup.
  std::string
  backupPath() const
  {
    const std::filesystem::path path(m_path);

    return (path.parent_path() / ("." + path.filename().string() + ".backup")).string();
  }

  // Write the backup when the text has unsaved changes it does not hold and has not changed for a few seconds.
  void
  backupIfDue()
  {
    if (std::chrono::steady_clock::now() - m_changed < std::chrono::seconds(3)) {
      return;
    }

    this->backup();
  }

  // Write the backup now when the text has unsaved changes it does not hold (a document put away in another tab, which
  // backupIfDue() is not called for).
  void
  backup()
  {
    if (!this->modified() || m_text == m_backedUp) {
      return;
    }

    std::ofstream out(this->backupPath(), std::ios::binary);

    out << m_text;
    out.close();

    m_backedUp = out.fail() ? m_backedUp : m_text;
  }

  // Remove the backup (once saved, or when the changes are discarded).
  void
  dropBackup()
  {
    std::error_code ec;

    std::filesystem::remove(this->backupPath(), ec);

    m_backedUp = m_text;
  }

  // A backup left by an earlier run, newer than the file and differing from it: its text, else nothing.
  std::optional<std::string>
  leftBackup() const
  {
    namespace fs = std::filesystem;

    std::error_code ec;

    const std::string backup = this->backupPath();

    if (m_untitled || !fs::exists(backup, ec) || fs::last_write_time(backup, ec) < m_stamp) {
      return std::nullopt;
    }

    const std::optional<std::string> text = readText(backup);

    return (text.has_value() && *text != m_saved) ? text : std::nullopt;
  }

  // Whether the file changed on disk since it was opened or saved (or since the change was last seen).
  bool
  changedOnDisk() const
  {
    return !m_untitled && stampOf(m_path) != m_stamp;
  }

  // Take the file's text from disk (the edits in memory, if any, discarded).
  void
  revert()
  {
    const std::optional<std::string> text = readText(m_path);

    m_stamp = stampOf(m_path);

    if (text.has_value()) {
      m_saved = *text;

      this->setText(*text);
      this->dropBackup();
    }
  }

  // Keep the text in memory over a change on disk: the change is not reported again, and the text stays unsaved.
  void
  keep()
  {
    m_stamp = stampOf(m_path);
    m_saved.clear();
  }

  // A file's text, or nothing.
  static std::optional<std::string>
  readText(const std::string& a_path)
  {
    std::ifstream in(a_path, std::ios::binary);

    if (!in) {
      return std::nullopt;
    }

    std::ostringstream text;

    text << in.rdbuf();

    return text.str();
  }

private:
  // A number no document has had: a new document's text never has the number another's had, so that what follows the
  // numbers (the source pane's tabs) sees it change.
  static uint64_t
  nextGeneration() noexcept
  {
    static uint64_t last = 0;

    return ++last;
  }

  static std::filesystem::file_time_type
  stampOf(const std::string& a_path)
  {
    std::error_code ec;

    return std::filesystem::last_write_time(a_path, ec);
  }

  std::string                           m_path;
  bool                                  m_untitled = false;
  std::string                           m_text;
  std::string                           m_saved;
  std::string                           m_backedUp;
  std::filesystem::file_time_type       m_stamp{};
  uint64_t                              m_generation = 0;
  std::chrono::steady_clock::time_point m_changed    = std::chrono::steady_clock::now();
};

// What the window asks of the program besides the viewer: a file opened, a new model, or the model closed.
enum class Request
{
  None,
  Open,
  New,
  Close,
  Switch,
  Revert
};

// A change the window asks the program to build into the model's text, from the model as it was read: an argument of
// the call making a node set, a shape added, a node wrapped in an operation or taken out, a name changed.
struct Build
{
  enum class Action
  {
    SetArgument, // m_node's call: argument m_name set to m_value.
    AddShape,    // m_value, a call, added as a value named m_name, into m_node (or the object's top level).
    Wrap,        // m_node (or each of m_nodes) wrapped in operation m_name, with m_arguments after it.
    Unwrap,      // m_node's operation taken away, what it holds kept in its place.
    Remove,      // m_node (or each of m_nodes, together) taken out of what holds it.
    Rename,      // m_name renamed m_value: a region, a material, a surface group, a param or a label (m_rename).
    AddParam,    // A param m_name = m_value, in group m_group.
    RemoveParam, // The param m_name, read nowhere.
    MakeParam,   // A param m_param = m_value, in group m_group, read by m_node's argument m_name in place of the value.
    MakeRegions, // The object's top level made regions.
    EditParam,   // The param m_name made m_param = m_value, in group m_group, with description m_description.
    MoveParam,   // The param m_name moved into group m_group, before the param m_param ("" for the group's end).
    TidyParams,  // The params gathered into a block per group.
    MoveNode,    // m_node moved into m_into (a combination or an overlay), at place m_index among its operands.
    AddValue,    // m_value, a call, added as a part (a value the object does not use) named m_name.
    Combine, // m_nodes and the parts m_parts combined by operation m_name, with m_arguments after them; named m_param.
    AddBody, // m_value, a call, added as a value named m_name, and the value added to the scene as a body.
    AddToScene,   // The value m_name added to the scene as a body.
    AddMaterial,  // A material m_name with the properties m_arguments.
    SetMaterial,  // The region m_name given the material m_value ("" for none).
    SetProperty,  // The property m_param of m_name (an m_of, in the domain m_group) set to m_value ("" takes it out).
    AddSubdomain, // A subdomain m_name of the region m_value in the domain m_group (made, when the model has none).
    RemoveSubdomain, // The subdomain m_name of the domain m_group taken out.
    AddDomain,       // An empty domain m_name, at the end of the main file.
    ResetDomain,     // The domain m_group's surface groups taken out, and its subdomains too when m_value is "all".
    LabelSurface,    // The shape site m_index's surface (or its part m_param) labeled m_value ("" takes the label out).
    AddLabelSelector // The surface group m_name of the domain m_group given the surfaces labeled m_value.
  };

  enum class Renamed
  {
    Region,
    Material,
    SurfaceGroup,
    Param,
    Label
  };

  // What a property set belongs to (Language::PropertyOf's order).
  enum class Of
  {
    Material,
    Subdomain,
    SurfaceGroup,
    Coupling
  };

  Action                                           m_action = Action::SetArgument;
  uint32_t                                         m_node   = 0xFFFFFFFFU;
  std::string                                      m_name;
  std::string                                      m_value;
  std::vector<std::pair<std::string, std::string>> m_arguments;
  Renamed                                          m_rename = Renamed::Region;
  std::string                                      m_group;
  std::string                                      m_param;
  std::string                                      m_description;
  uint32_t                                         m_into  = 0xFFFFFFFFU;
  uint32_t                                         m_index = 0;
  std::vector<uint32_t>                            m_nodes;
  std::vector<std::string>                         m_parts;
  Of                                               m_of = Of::Material;
};

// What the window and the program share: the document, what is changed live while a control is dragged (params, by
// override; names' colors), the requests and questions between the two, and how the program writes an edit the window
// makes.
struct Session
{
  Document m_document;

  // The name a model with no domain gives the one its first surface group is written in, chosen in the Domain mode
  // (the writer asks for one when it is empty).
  std::string m_newDomain = "domain1";

  // The params' values and the names' colors (display RGB in [0, 1]) shown while dragged, before they are written; a
  // number that changes with them.
  std::map<std::string, std::string>           m_liveParams;
  std::map<std::string, std::array<double, 3>> m_liveColors;
  uint64_t                                     m_live = 0;

  // A file to open, a new model, the shown model closed, another tab shown, or the last text that read put back, asked
  // for.
  Request m_request = Request::None;

  // Why the document's text does not read ("" when it does): the model shown is then the last that read, and the
  // builder waits. Request::Revert puts the last text that read back, as one step undo takes back.
  std::string m_unread;
  std::string m_requestPath;
  size_t      m_requestTab = 0;

  // The models open, in their tabs' order, each one's name and whether it has unsaved changes, and the tab shown. The
  // shown model's entry is as it was when it was shown: its document is the one to ask.
  std::vector<std::pair<std::string, bool>> m_tabs;
  size_t                                    m_tab = 0;

  // The file changed on disk while its text in memory is unsaved: the window asks which to keep.
  bool m_conflict = false;

  // The text of a backup left by an earlier run, offered back.
  std::optional<std::string> m_backup;

  // Write a param's value, or a name's color (display RGB), into the text, as one step undo takes back; "" when
  // written, else why not.
  std::function<std::string(const std::string&, const std::string&)>           m_writeParam;
  std::function<std::string(const std::string&, const std::array<double, 3>&)> m_writeColor;

  // A name's color taken out of the view block (its color.NAME entry), as one step undo takes back; why not, or "".
  std::function<std::string(const std::string&)> m_clearColor;

  // Build a change into the text, as one step undo takes back; "" when written, else why not.
  std::function<std::string(const Build&)> m_build;
};

} // namespace Studio

#endif

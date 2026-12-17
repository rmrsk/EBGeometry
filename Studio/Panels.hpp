// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// The contents of ebgstudio's panes, in Dear ImGui, over a Render::Viewer: the render settings, the section plane, the
// regions and materials, the CSG tree, the viewer's own panel (picking, surface groups, the probe, the pieces) and the
// model's text. Each draws into the pane the window gives it (Window.hpp places them), edits a copy of the viewer's
// state and gives it back (setSettings(), setSection(), setCamera(), act()), or presses the key the viewer binds to
// what it does, so that the panes and the keys stay one.

#ifndef EBGEOMETRY_STUDIO_PANELS_HPP
#define EBGEOMETRY_STUDIO_PANELS_HPP

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "imgui.h"

#include "Document.hpp"
#include "EBGeometry.hpp"
#include "Source/EBGeometry_LanguageBuiltins.hpp"
#include "Writer.hpp"

namespace Studio {

// No node.
constexpr uint32_t NoNode = EBGeometry::ExprIndex<float>::None;

// A node of the model's CSG tree, as the pane lists it: its parent (ExprIndex's numbering), what it does, the names
// the model's text gives it and where it is written (the file as the model names it, its bytes and first line; line 0
// for nowhere).
// An argument of the call making a node, as the inspector shows it: its name and kind, whether it may be left out,
// and its text ("" when left out).
struct ArgField
{
  std::string                   m_name;
  EBGeometry::Language::ArgKind m_kind     = EBGeometry::Language::ArgKind::Number;
  bool                          m_optional = false;
  std::string                   m_value;
};

struct TreeNode
{
  // The built-in whose call makes the node ("" for none) and its arguments.
  std::string           m_call;
  std::vector<ArgField> m_args;

  uint32_t    m_parent = NoNode;
  std::string m_operation;
  std::string m_names;
  std::string m_file;
  uint32_t    m_begin       = 0;
  uint32_t    m_end         = 0;
  uint32_t    m_line        = 0;
  uint32_t    m_numSurfaces = 0;

  // Whether shapes can go into it: a combination or an overlay.
  bool
  holdsShapes() const
  {
    for (const char* kind : {"Union", "Intersection", "SmoothUnion", "SmoothIntersection", "Overlay"}) {
      if (m_operation == kind || m_operation.rfind(std::string(kind) + " ", 0) == 0) {
        return true;
      }
    }

    return false;
  }
};

// What the CSG tree pane was asked: a node clicked (with Ctrl, to add it to the nodes marked, or take it out; with
// Shift, to mark the rows from the last one clicked), or a node dragged onto another: into it, at m_index among its
// operands. m_rows: the nodes shown, top to bottom.
struct TreeAction
{
  uint32_t              m_clicked = NoNode;
  bool                  m_ctrl    = false;
  bool                  m_shift   = false;
  std::vector<uint32_t> m_rows;
  uint32_t              m_moved = NoNode;
  uint32_t              m_into  = NoNode;
  uint32_t              m_index = 0;

  // A node right-clicked, for its menu.
  uint32_t m_menu = NoNode;
};

// A material the model declares: its name and its properties, each a key and its value as written.
struct MaterialItem
{
  std::string                                      m_name;
  std::vector<std::pair<std::string, std::string>> m_properties;
};

// A param of the model, as the Parameters pane shows it: its name, its value as text, its type ("number", "vector",
// "string", "bool", "shape"), the file it is written in, whether the pane can change it (it is written in the
// document's own file, and the command line does not set it), its group and description, and where it is read.
struct ParamItem
{
  std::string m_name;
  std::string m_value;
  std::string m_type;
  std::string m_file;
  bool        m_editable = false;

  // Its group and description, from the comments around it, and where it is read (each file and line).
  std::string                                   m_group;
  std::string                                   m_description;
  std::vector<std::pair<std::string, uint32_t>> m_uses;
};

// What the window shows of a model besides the viewer: its file's name (the window's title), its CSG tree, the files it
// is read from (the document's own
// first; the meshes among them are left out of the source pane), its number of regions, its params and the units its
// view block names ("" for none).
// A subdomain or a surface group as the model writes it: its name, its own properties (each key with its value as
// written), and, for a subdomain, those its regions' materials give it.
struct PropertyOwner
{
  std::string                                      m_name;
  std::vector<std::pair<std::string, std::string>> m_own;
  std::vector<std::pair<std::string, std::string>> m_inherited;

  // The properties in words: key = value, separated by commas.
  std::string
  text() const
  {
    std::string words;

    for (const auto* list : {&m_own, &m_inherited}) {
      for (const auto& [key, value] : *list) {
        words += (words.empty() ? "" : ", ") + key + " = " + value;
      }
    }

    return words;
  }
};

// A domain as the model writes it, for the Domain mode: its name, its subdomains and its surface groups (found by name,
// since surface groups are added in the viewer before they are written).
struct DomainPanes
{
  std::string                m_name;
  std::vector<PropertyOwner> m_subdomains;
  std::vector<PropertyOwner> m_groups;

  // An owner by name (as the viewer names it, or as the writer writes that name), or nullptr.
  static const PropertyOwner*
  find(const std::vector<PropertyOwner>& a_owners, const std::string& a_name)
  {
    for (const PropertyOwner& owner : a_owners) {
      if (owner.m_name == a_name || owner.m_name == validName(a_name)) {
        return &owner;
      }
    }

    return nullptr;
  }
};

// The region a point is in: its number (0 for none, outside the object), its name ("the solid" for an object that is not
// an overlay), and whether it is bounded (one the camera can step out of).
struct PointRegion
{
  uint32_t    m_region = 0;
  std::string m_name;
  bool        m_bounded = false;
};

struct ModelPanes
{
  std::string              m_name;
  std::vector<TreeNode>    m_tree;
  std::vector<std::string> m_files;
  uint32_t                 m_numRegions = 0;
  std::vector<ParamItem>   m_params;
  std::string              m_units;

  // The values that are shapes the object does not use, by name.
  std::vector<std::string> m_parts;

  // Whether the object's top level is a scene of bodies (a union written in the object statement, or an overlay of
  // regions) rather than one body, and whether it is an overlay; its regions with their materials, in order; the
  // materials declared.
  bool                                             m_scene   = false;
  bool                                             m_overlay = false;
  std::vector<std::pair<std::string, std::string>> m_regions;
  std::vector<MaterialItem>                        m_materials;

  // The node of each leaf (a shape of the object, as the tape numbers them): what a click on a surface picks.
  std::vector<uint32_t> m_leafNodes;

  // The label of each leaf's surfaces ("" for none).
  std::vector<std::string> m_leafLabels;

  // Each shape the text builds (Language::Model::shapes()): its name in the language, where its call is written, the
  // node it is (NoNode if none), its parts with their labels ("" for none), and its own label; a mesh's parts are its
  // face groups, labeled by face parts rather than here. And each leaf's shape (an index of them), or NoNode.
  struct ShapeItem
  {
    std::string              m_shape;
    std::string              m_file;
    uint32_t                 m_line = 0;
    uint32_t                 m_node = 0xFFFFFFFFU;
    std::vector<std::string> m_parts;
    std::vector<std::string> m_partLabels;
    std::string              m_label;
    bool                     m_mesh = false;
  };

  std::vector<ShapeItem> m_shapes;
  std::vector<uint32_t>  m_leafShapes;

  // The surface labels, by number (the key the frame colors them by).
  std::vector<std::string> m_labelNames;

  // The domains, and the couplings between them, each in words.
  std::vector<DomainPanes> m_domains;
  std::vector<std::string> m_couplings;

  // Whether the model is empty (no object yet): the frame shows how to begin.
  bool m_empty = false;

  // The scene's box, which the grid lines on the section plane stay inside.
  EBGeometry::Vec3T<double> m_boxLow  = EBGeometry::Vec3T<double>::zeros();
  EBGeometry::Vec3T<double> m_boxHigh = EBGeometry::Vec3T<double>::zeros();

  // The region a point is in, for the badge saying where the camera is; none for a program that does not tell.
  std::function<PointRegion(const EBGeometry::Vec3T<double>&)> m_regionAt;
};

// How the grid lines on the section plane are drawn: on or off, their color and opacity, their width in screen units,
// and their spacing in the model's units, set by hand or (auto) following the zoom; the spacing in use.
struct GridStyle
{
  bool   m_on       = false;
  float  m_color[4] = {0.12F, 0.12F, 0.12F, 0.7F};
  float  m_width    = 1.0F;
  bool   m_auto     = true;
  double m_spacing  = 1.0;
  double m_used     = 1.0;
};

// A text file of the model, as the source pane shows it: its lines, and where each starts.
struct SourceFile
{
  std::string              m_path;
  std::string              m_label;
  std::vector<std::string> m_lines;
  std::vector<uint32_t>    m_starts;

  // The line (from 1) holding a byte.
  uint32_t
  lineOf(const uint32_t a_byte) const
  {
    const auto at = std::upper_bound(m_starts.begin(), m_starts.end(), a_byte);

    return static_cast<uint32_t>(at - m_starts.begin());
  }
};

namespace PanelsDetail {

// What the viewer is waiting to be typed, for the window's dialog: the viewer asks a question of its own only for the
// program's questions, and starts a surface group's name or the exploded view's factor on an action.
inline std::string&
typingPrompt()
{
  static std::string prompt;

  return prompt;
}

// Act on the viewer, keeping the prompt of the text an action starts to type.
template <class S>
void
act(EBGeometry::Render::Viewer<S>&        a_viewer,
    const EBGeometry::Render::PanelAction a_action,
    const uint32_t                        a_value = 0U)
{
  using EBGeometry::Render::PanelAction;

  if (a_action == PanelAction::NewGroup) {
    typingPrompt() = "Name of the new surface group";
  }
  else if (a_action == PanelAction::RenameGroup) {
    typingPrompt() = "New name of the surface group";
  }
  else if (a_action == PanelAction::ExplodeType) {
    typingPrompt() = "The exploded view's factor";
  }

  a_viewer.act(a_action, a_value);
}

// A section's heading, a line with its title: with some space above it, so that sections stand apart, unless it is the
// first thing in its pane.
inline void
heading(const char* a_title)
{
  if (ImGui::GetCursorPosY() > ImGui::GetStyle().WindowPadding.y + ImGui::GetStyle().ItemSpacing.y + 1.0F) {
    ImGui::Dummy(ImVec2(0.0F, 0.6F * ImGui::GetFontSize()));
  }

  ImGui::SeparatorText(a_title);
}

// A hint: grayed, wrapped at the pane's edge.
inline void
hint(const char* a_text)
{
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", a_text);
  ImGui::PopStyleColor();
}

// A text field over a string, which grows as it is typed in.
inline bool
inputString(const char* a_id, std::string& a_text, const ImGuiInputTextFlags a_flags = 0)
{
  const auto grow = [](ImGuiInputTextCallbackData* a_data) {
    if (a_data->EventFlag == ImGuiInputTextFlags_CallbackResize) {
      std::string* text = static_cast<std::string*>(a_data->UserData);

      text->resize(size_t(a_data->BufTextLen));

      a_data->Buf = text->data();
    }

    return 0;
  };

  return ImGui::InputText(
    a_id, a_text.data(), a_text.capacity() + 1U, a_flags | ImGuiInputTextFlags_CallbackResize, grow, &a_text);
}

// A name renamed in place: its key, the text typed, and whether the field takes the focus next.
struct Renaming
{
  std::string m_editing;
  std::string m_typed;
  bool        m_focus = false;
};

// The name being renamed in place, if any (one at a time).
inline Renaming&
renaming()
{
  static Renaming state;

  return state;
}

// Start renaming a name in place, as a double-click on it does (a name just made, to be named at once).
inline void
startRenaming(const std::string& a_key, const std::string& a_name)
{
  renaming() = Renaming{a_key, a_name, true};
}

// A name shown as a selectable, renamed in place: double-clicked, it becomes a field holding the name, written with
// Enter and left with Escape or a click elsewhere. One name at a time is being renamed, known by its key. a_clicked
// tells whether the name was clicked (selected). a_shown, given, is what the selectable shows in place of the name (a
// region's number and material around it); the field holds the name alone. Returns the new name when one different
// from the old is entered.
inline std::optional<std::string>
renamable(const std::string& a_name,
          const std::string& a_key,
          const bool         a_selected,
          bool&              a_clicked,
          const std::string& a_shown = std::string())
{
  std::string& editing = renaming().m_editing;
  std::string& typed   = renaming().m_typed;
  bool&        focus   = renaming().m_focus;

  a_clicked = false;

  if (editing == a_key) {
    if (focus) {
      ImGui::SetKeyboardFocusHere();

      focus = false;
    }

    ImGui::SetNextItemWidth(-1.0F);

    if (inputString("##rename", typed, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll)) {
      editing.clear();

      if (!typed.empty() && typed != a_name) {
        return typed;
      }
    }
    else if (ImGui::IsItemDeactivated()) {
      editing.clear();
    }

    return std::nullopt;
  }

  a_clicked =
    ImGui::Selectable((a_shown.empty() ? a_name : a_shown).c_str(), a_selected, ImGuiSelectableFlags_AllowDoubleClick);

  if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
    editing = a_key;
    typed   = a_name;
    focus   = true;
  }
  else if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
    ImGui::SetTooltip("Double-click to rename");
  }

  return std::nullopt;
}

// A slider of a value of the build's precision.
template <class T>
bool
slider(const char* a_label, T& a_value, const float a_min, const float a_max, const char* a_format = "%.2f")
{
  float value = static_cast<float>(a_value);

  if (ImGui::SliderFloat(a_label, &value, a_min, a_max, a_format)) {
    a_value = T(value);

    return true;
  }

  return false;
}

// A drag of a value of the build's precision.
template <class T>
bool
drag(const char* a_label, T& a_value, const float a_speed, const char* a_format = "%.3f")
{
  float value = static_cast<float>(a_value);

  if (ImGui::DragFloat(a_label, &value, a_speed, 0.0F, 0.0F, a_format)) {
    a_value = T(value);

    return true;
  }

  return false;
}

// Three values of the build's precision (a point, a direction), dragged or typed (Ctrl + click), in double precision.
template <class T>
bool
vector(const char* a_label, EBGeometry::Vec3T<T>& a_value, const float a_speed = 0.01F)
{
  double value[3] = {double(a_value[0]), double(a_value[1]), double(a_value[2])};

  if (ImGui::DragScalarN(a_label, ImGuiDataType_Double, value, 3, a_speed, nullptr, nullptr, "%.4g")) {
    a_value = EBGeometry::Vec3T<T>(T(value[0]), T(value[1]), T(value[2]));

    return true;
  }

  return false;
}

// A combo over a list of names; true when another was chosen. a_prefix, given, goes before the name the closed combo
// shows ("Color: Material"), for a combo without a label beside it.
inline bool
combo(const char* a_label, int& a_index, const std::vector<std::string>& a_names, const char* a_prefix = nullptr)
{
  bool chosen = false;

  const std::string shown = std::string(a_prefix != nullptr ? a_prefix : "") +
                            ((a_index >= 0 && a_index < int(a_names.size())) ? a_names[a_index] : std::string());

  if (ImGui::BeginCombo(a_label, shown.c_str())) {
    for (int i = 0; i < int(a_names.size()); i++) {
      if (ImGui::Selectable(a_names[i].c_str(), i == a_index)) {
        chosen  = chosen || i != a_index;
        a_index = i;
      }
    }

    ImGui::EndCombo();
  }

  return chosen;
}

// An RGBA pixel (0xRRGGBBAA) as a color.
inline ImVec4
colorOf(const uint32_t a_pixel)
{
  return ImVec4(float((a_pixel >> 24U) & 0xFFU) / 255.0F,
                float((a_pixel >> 16U) & 0xFFU) / 255.0F,
                float((a_pixel >> 8U) & 0xFFU) / 255.0F,
                float(a_pixel & 0xFFU) / 255.0F);
}

// A color between linear RGB (the renderer's and the view block's) and display RGB (gamma-encoded, as a color picker,
// a hex code or a CMYK code gives it).
inline double
linearOf(const double a_display)
{
  return a_display <= 0.04045 ? a_display / 12.92 : std::pow((a_display + 0.055) / 1.055, 2.4);
}

inline double
displayOf(const double a_linear)
{
  return a_linear <= 0.0031308 ? 12.92 * a_linear : 1.055 * std::pow(a_linear, 1.0 / 2.4) - 0.055;
}

// A number written alone ("1.2", "-3e-2"): its value.
inline bool
numberOf(const std::string& a_text, double& a_value)
{
  const char* begin = a_text.c_str();
  char*       end   = nullptr;

  a_value = std::strtod(begin, &end);

  while (end != begin && (*end == ' ' || *end == '\t')) {
    end++;
  }

  return end != begin && *end == '\0';
}

// A vector of three numbers written alone ("(1, 2, 3)"): its values.
inline bool
vectorOf(const std::string& a_text, double a_value[3])
{
  int used = 0;

  return std::sscanf(a_text.c_str(), " ( %lf , %lf , %lf ) %n", &a_value[0], &a_value[1], &a_value[2], &used) == 3 &&
         used == int(a_text.size());
}

// A number as the language writes it back: as short as keeps it.
inline std::string
numberText(const double a_value)
{
  char text[32];

  std::snprintf(text, sizeof(text), "%.6g", a_value);

  return text;
}

// A collapsing section of a pane, drawn like a field rather than in the color of what is selected.
inline bool
section(const char* a_label)
{
  const ImGuiStyle& style = ImGui::GetStyle();

  ImGui::PushStyleColor(ImGuiCol_Header, style.Colors[ImGuiCol_FrameBg]);
  ImGui::PushStyleColor(ImGuiCol_HeaderHovered, style.Colors[ImGuiCol_FrameBgHovered]);
  ImGui::PushStyleColor(ImGuiCol_HeaderActive, style.Colors[ImGuiCol_FrameBgActive]);

  const bool open = ImGui::CollapsingHeader(a_label);

  ImGui::PopStyleColor(3);

  return open;
}

// The coloring of settings (one color, by object, by normal; for a view of regions by a kind of key) as a combo; true
// when another was chosen. a_label and a_prefix as for combo(): the frame's corner shows it as "Color: Material".
template <class S>
bool
colorBy(EBGeometry::Render::Settings<EBGeometry::ShapePrecision<S>>& settings,
        const char*                                                  a_label  = "Color by",
        const char*                                                  a_prefix = nullptr)
{
  using namespace EBGeometry;

  if constexpr (hasRegionVisibility<S>) {
    const char* kinds[] = {"Material", "Region", "Surface group", "Surface label", "Surface", "Part", "Interface"};
    const RegionColoring keys[] = {RegionColoring::Material,
                                   RegionColoring::Region,
                                   RegionColoring::SurfaceGroup,
                                   RegionColoring::SurfaceLabel,
                                   RegionColoring::Surface,
                                   RegionColoring::Part,
                                   RegionColoring::Interface};

    std::vector<std::string> names(std::begin(kinds), std::end(kinds));

    names.emplace_back("Normal");
    names.emplace_back("One color");

    int coloring = (settings.m_colorBy == Render::ColorBy::Normal)    ? 7
                   : (settings.m_colorBy == Render::ColorBy::Uniform) ? 8
                                                                      : 0;

    for (int k = 0; k < 7 && settings.m_colorBy == Render::ColorBy::Primitive; k++) {
      coloring = (keys[k] == settings.m_regions.m_coloring) ? k : coloring;
    }

    if (combo(a_label, coloring, names, a_prefix)) {
      settings.m_colorBy = (coloring == 7)   ? Render::ColorBy::Normal
                           : (coloring == 8) ? Render::ColorBy::Uniform
                                             : Render::ColorBy::Primitive;

      if (coloring < 7) {
        settings.m_regions.setColoring(keys[coloring]);
      }

      return true;
    }
  }
  else {
    int coloring = static_cast<int>(settings.m_colorBy);

    if (combo(a_label, coloring, {"One color", "Object", "Normal"}, a_prefix)) {
      settings.m_colorBy = static_cast<Render::ColorBy>(coloring);
      return true;
    }
  }

  return false;
}

// A color picked on a wheel, or typed as RGB, HSV, a hex code or CMYK (percent), in display RGB; true when changed.
inline bool
colorEditor(float a_color[3])
{
  bool changed = ImGui::ColorPicker3("##wheel",
                                     a_color,
                                     ImGuiColorEditFlags_PickerHueWheel | ImGuiColorEditFlags_NoSidePreview |
                                       ImGuiColorEditFlags_NoAlpha);

  // CMYK from RGB: the black is what the brightest channel leaves; each ink, what its channel lacks of the rest.
  const float black = 1.0F - std::max(a_color[0], std::max(a_color[1], a_color[2]));
  const float rest  = 1.0F - black;
  float       cmyk[4];

  for (int c = 0; c < 3; c++) {
    cmyk[c] = (rest > 0.0F) ? 100.0F * (rest - a_color[c]) / rest : 0.0F;
  }

  cmyk[3] = 100.0F * black;

  if (ImGui::DragFloat4("CMYK %", cmyk, 0.5F, 0.0F, 100.0F, "%.1f")) {
    for (int c = 0; c < 3; c++) {
      a_color[c] = (1.0F - cmyk[c] / 100.0F) * (1.0F - cmyk[3] / 100.0F);
    }

    changed = true;
  }

  return changed;
}

// A small button, on the same line, that puts a setting back to its default: drawn (a circular arrow) only while the
// setting differs from it, so that it also shows what was changed. True when pressed.
inline bool
resetButton(const char* a_id, const bool a_differs)
{
  if (!a_differs) {
    return false;
  }

  ImGui::SameLine(0.0F, ImGui::GetStyle().ItemInnerSpacing.x);
  ImGui::PushID(a_id);

  const float  side    = ImGui::GetFrameHeight();
  const ImVec2 lo      = ImGui::GetCursorScreenPos();
  const bool   pressed = ImGui::InvisibleButton("reset", ImVec2(side, side));
  const bool   hovered = ImGui::IsItemHovered();

  ImDrawList*  draw = ImGui::GetWindowDrawList();
  const ImVec2 c(lo.x + 0.5F * side, lo.y + 0.5F * side);
  const float  r    = 0.28F * side;
  const ImU32  line = ImGui::GetColorU32(hovered ? ImGuiCol_Text : ImGuiCol_TextDisabled);

  if (hovered) {
    draw->AddRectFilled(lo,
                        ImVec2(lo.x + side, lo.y + side),
                        ImGui::GetColorU32(ImGuiCol_ButtonHovered),
                        ImGui::GetStyle().FrameRounding);
    ImGui::SetTooltip("Back to the default");
  }

  // Three quarters of a circle, and the arrow's head at its open end.
  draw->PathArcTo(c, r, -0.25F * 3.14159265F, 1.25F * 3.14159265F, 16);
  draw->PathStroke(line, 0, 1.5F);

  const ImVec2 end(c.x + r * 0.7071F, c.y - r * 0.7071F);

  draw->AddTriangleFilled(ImVec2(end.x - 0.35F * side * 0.5F, end.y - 0.3F * side * 0.5F),
                          ImVec2(end.x + 0.35F * side * 0.5F, end.y - 0.05F * side),
                          ImVec2(end.x + 0.05F * side, end.y + 0.32F * side * 0.5F),
                          line);

  ImGui::PopID();

  return pressed;
}

// A setting put back to its default by its reset button (resetButton()). True when it was.
template <class V>
bool
resetTo(const char* a_id, V& a_value, const V& a_default)
{
  if (resetButton(a_id, !(a_value == a_default))) {
    a_value = a_default;

    return true;
  }

  return false;
}

// A group's reset, as a small button on the group's first line, drawn while any of its settings differs. True when
// pressed.
inline bool
resetGroup(const char* a_label, const bool a_differs)
{
  if (!a_differs) {
    return false;
  }

  const bool pressed = ImGui::SmallButton(a_label);

  if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
    ImGui::SetTooltip("Every setting here back to its default");
  }

  return pressed;
}

// A color of the renderer's settings (linear RGB) as a swatch with its name, which opens the color editor; shown and
// edited in display RGB. True when it changed.
template <class T>
bool
colorSetting(const char* a_label, EBGeometry::Vec3T<T>& a_linear)
{
  float shown[3];

  for (int c = 0; c < 3; c++) {
    shown[c] = float(displayOf(double(a_linear[c])));
  }

  ImGui::PushID(a_label);

  if (ImGui::ColorButton(a_label, ImVec4(shown[0], shown[1], shown[2], 1.0F))) {
    ImGui::OpenPopup("color");
  }

  ImGui::SameLine(0.0F, ImGui::GetStyle().ItemInnerSpacing.x);
  ImGui::TextUnformatted(a_label);

  bool changed = false;

  if (ImGui::BeginPopup("color")) {
    ImGui::TextUnformatted(a_label);

    if (colorEditor(shown)) {
      a_linear = EBGeometry::Vec3T<T>(
        T(linearOf(double(shown[0]))), T(linearOf(double(shown[1]))), T(linearOf(double(shown[2]))));
      changed = true;
    }

    ImGui::EndPopup();
  }

  ImGui::PopID();

  return changed;
}

} // namespace PanelsDetail

// The render settings: the view, the coloring, the look, the light and the camera's projection.
template <class S>
void
renderPane(EBGeometry::Render::Viewer<S>& a_viewer)
{
  using namespace EBGeometry;
  using T = ShapePrecision<S>;

  Render::Settings<T> settings = a_viewer.settings();

  // What the reset buttons put back: the renderer's settings as first made.
  const Render::Settings<T> defaults;
  Render::Camera<T>         camera = a_viewer.camera();

  bool changed = false;

  // The views, in ViewMode's order.
  int view = static_cast<int>(settings.m_viewMode);

  if (PanelsDetail::combo(
        "View", view, {"Shaded", "Depth", "X-ray", "Cost of firstHit()", "Cost of firstCrossing()"})) {
    settings.m_viewMode = static_cast<Render::ViewMode>(view);
    changed             = true;
  }

  // The coloring: one color, by object (by a kind of key, for a view of regions), by normal.
  changed = PanelsDetail::colorBy<S>(settings) || changed;

  // The looks of the backdrop and the floor (B steps through them): the one the settings are, found by giving a copy
  // of them each look and comparing what the two write; "Custom" when the backdrop or the floor was changed since.
  std::vector<std::string> looks;

  const std::string current = Render::toCode(Render::Camera<T>(), settings);

  int look = Render::NumLooks;

  for (uint8_t l = 0; l < Render::NumLooks; l++) {
    Render::Settings<T> candidate = settings;

    Render::setLook(candidate, Render::Look(l));

    look = (look == Render::NumLooks && Render::toCode(Render::Camera<T>(), candidate) == current) ? l : look;

    looks.emplace_back(Render::lookName(Render::Look(l)));
  }

  looks.emplace_back("Custom");

  if (PanelsDetail::combo("Look", look, looks) && look < Render::NumLooks) {
    Render::setLook(settings, Render::Look(look));

    changed = true;
  }

  changed = ImGui::Checkbox("Shadows", &settings.m_shadows) || changed;
  ImGui::SameLine();
  changed = ImGui::Checkbox("Ambient occlusion", &settings.m_occlusion) || changed;
  ImGui::SameLine();
  changed = ImGui::Checkbox("Floor", &settings.m_floor) || changed;

  // How much a mirror floor (the mirror look) reflects.
  if (settings.m_floor && settings.m_floorStyle == Render::FloorStyle::Mirror) {
    changed = PanelsDetail::slider("Floor reflection", settings.m_floorReflectance, 0.0F, 1.0F) || changed;
    changed =
      PanelsDetail::resetTo("floor reflection", settings.m_floorReflectance, defaults.m_floorReflectance) || changed;
  }

  int rays = static_cast<int>(settings.m_supersampling);

  if (ImGui::SliderInt("Rays per pixel (side)", &rays, 1, 8)) {
    settings.m_supersampling = static_cast<uint32_t>(rays);
    changed                  = true;
  }

  if (PanelsDetail::section("Light")) {
    const bool lightChanged =
      settings.m_lightFromCamera != defaults.m_lightFromCamera ||
      settings.m_lightIntensity != defaults.m_lightIntensity || settings.m_ambient != defaults.m_ambient ||
      settings.m_fillIntensity != defaults.m_fillIntensity || settings.m_specular != defaults.m_specular ||
      settings.m_shininess != defaults.m_shininess;

    if (PanelsDetail::resetGroup("Reset the light", lightChanged)) {
      settings.m_lightFromCamera = defaults.m_lightFromCamera;
      settings.m_lightIntensity  = defaults.m_lightIntensity;
      settings.m_ambient         = defaults.m_ambient;
      settings.m_fillIntensity   = defaults.m_fillIntensity;
      settings.m_specular        = defaults.m_specular;
      settings.m_shininess       = defaults.m_shininess;
      changed                    = true;
    }

    changed = ImGui::Checkbox("Light follows the camera", &settings.m_lightFromCamera) || changed;
    changed = PanelsDetail::resetTo("from camera", settings.m_lightFromCamera, defaults.m_lightFromCamera) || changed;
    changed = PanelsDetail::slider("Key light", settings.m_lightIntensity, 0.0F, 3.0F) || changed;
    changed = PanelsDetail::resetTo("key", settings.m_lightIntensity, defaults.m_lightIntensity) || changed;
    changed = PanelsDetail::slider("Ambient", settings.m_ambient, 0.0F, 1.5F) || changed;
    changed = PanelsDetail::resetTo("ambient", settings.m_ambient, defaults.m_ambient) || changed;
    changed = PanelsDetail::slider("Fill light", settings.m_fillIntensity, 0.0F, 1.5F) || changed;
    changed = PanelsDetail::resetTo("light fill", settings.m_fillIntensity, defaults.m_fillIntensity) || changed;
    changed = PanelsDetail::slider("Highlights", settings.m_specular, 0.0F, 1.5F) || changed;
    changed = PanelsDetail::resetTo("specular", settings.m_specular, defaults.m_specular) || changed;
    changed = PanelsDetail::slider("Tightness", settings.m_shininess, 2.0F, 512.0F, "%.0f") || changed;
    changed = PanelsDetail::resetTo("shininess", settings.m_shininess, defaults.m_shininess) || changed;
  }

  if (changed) {
    a_viewer.setSettings(settings);
  }

  if (PanelsDetail::section("Camera")) {
    // Where it is and what it looks at, typed or dragged: the eye and the target (the camera looking from one to the
    // other), or the angles and the distance around the target.
    Vec3T<T> eye    = camera.eye();
    Vec3T<T> target = camera.m_target;

    // Both fields are drawn every frame, so neither call may be skipped by a short-circuit.
    const bool movedEye    = PanelsDetail::vector("Eye", eye);
    const bool movedTarget = PanelsDetail::vector("Target", target);
    const bool placed      = movedEye || movedTarget;

    if (placed && (eye - target).length() > T(0)) {
      Render::Camera<T> looking = Render::Camera<T>::lookAt(eye, target, camera.m_up, camera.m_fieldOfView);

      looking.m_orthographic = camera.m_orthographic;
      looking.m_nearClip     = camera.m_nearClip;

      camera = looking;

      a_viewer.setCamera(camera);
    }

    bool moved = PanelsDetail::drag("Yaw", camera.m_yaw, 0.5F, "%.2f deg");

    moved = PanelsDetail::drag("Pitch", camera.m_pitch, 0.5F, "%.2f deg") || moved;
    moved = PanelsDetail::drag("Distance", camera.m_distance, 0.01F, "%.4g") || moved;

    // Which axis is up.
    int up = (camera.m_up[2] > T(0.5)) ? 2 : (camera.m_up[0] > T(0.5)) ? 0 : 1;

    if (PanelsDetail::combo("Up", up, {"x", "y", "z"})) {
      camera.m_up = Vec3T<T>(T(up == 0), T(up == 1), T(up == 2));
      moved       = true;
    }

    moved = ImGui::Checkbox("Orthographic", &camera.m_orthographic) || moved;
    moved = PanelsDetail::slider("Field of view", camera.m_fieldOfView, 10.0F, 120.0F, "%.0f deg") || moved;
    moved = PanelsDetail::resetTo("field of view", camera.m_fieldOfView, Render::Camera<T>().m_fieldOfView) || moved;
    moved = PanelsDetail::drag("Near clip", camera.m_nearClip, 0.01F) || moved;
    moved = PanelsDetail::resetTo("near clip", camera.m_nearClip, Render::Camera<T>().m_nearClip) || moved;

    if (moved) {
      camera.m_nearClip = Math::max(camera.m_nearClip, T(0));
      camera.m_distance = Math::max(camera.m_distance, T(1e-6));
      camera.m_pitch    = Math::clamp(camera.m_pitch, T(-90), T(90));

      a_viewer.setCamera(camera);
    }

    if (ImGui::Button("Front")) {
      a_viewer.key(Render::Key::Digit1, Render::Modifiers());
    }

    ImGui::SameLine();

    if (ImGui::Button("Side")) {
      a_viewer.key(Render::Key::Digit2, Render::Modifiers());
    }

    ImGui::SameLine();

    if (ImGui::Button("Top")) {
      a_viewer.key(Render::Key::Digit3, Render::Modifiers());
    }

    ImGui::SameLine();

    if (ImGui::Button("Reset (R)")) {
      a_viewer.key(Render::Key::R, Render::Modifiers());
    }

    // What a drag orbits about: the target, a pivot (the key . sets it to the point under the cursor), or the point
    // each drag grabs. The view does not move when the pivot does.
    bool grab = a_viewer.orbitsAboutGrab();

    if (ImGui::Checkbox("Orbit about the point grabbed", &grab)) {
      a_viewer.setOrbitAboutGrab(grab);
    }

    if (ImGui::Button("Pivot: center of the model")) {
      a_viewer.setPivot(a_viewer.center());
    }

    ImGui::SameLine();
    ImGui::BeginDisabled(!a_viewer.pivoted());

    if (ImGui::Button("Reset pivot")) {
      a_viewer.resetPivot();
    }

    ImGui::EndDisabled();
  }

  // The device, when there is one.
  bool device = a_viewer.onDevice();

  if (ImGui::Checkbox("Render on the GPU (G)", &device)) {
    a_viewer.key(Render::Key::G, Render::Modifiers());
  }
}

// The grid lines and rulers over the frame: on or off, and their look.
inline void
gridPane(GridStyle& a_grid)
{
  // The grid lines: on or off, and folded, their color (a wheel, RGB, HSV, hex or CMYK, and an opacity), width and
  // spacing.
  ImGui::Checkbox("Grid lines and rulers", &a_grid.m_on);

  {
    const GridStyle grid;
    const bool      styled = a_grid.m_on && (a_grid.m_width != grid.m_width || a_grid.m_auto != grid.m_auto ||
                                        std::memcmp(a_grid.m_color, grid.m_color, sizeof(grid.m_color)) != 0);

    if (PanelsDetail::resetButton("grid style", styled)) {
      a_grid.m_color[0] = grid.m_color[0];
      a_grid.m_color[1] = grid.m_color[1];
      a_grid.m_color[2] = grid.m_color[2];
      a_grid.m_color[3] = grid.m_color[3];
      a_grid.m_width    = grid.m_width;
      a_grid.m_auto     = grid.m_auto;
    }
  }

  if (a_grid.m_on && ImGui::TreeNodeEx("grid style tree", ImGuiTreeNodeFlags_SpanAvailWidth, "Grid style")) {
    if (ImGui::ColorButton("##gridcolor",
                           ImVec4(a_grid.m_color[0], a_grid.m_color[1], a_grid.m_color[2], a_grid.m_color[3]),
                           ImGuiColorEditFlags_AlphaPreviewHalf)) {
      ImGui::OpenPopup("grid color");
    }

    if (ImGui::BeginPopup("grid color")) {
      ImGui::TextUnformatted("Grid lines");
      (void)PanelsDetail::colorEditor(a_grid.m_color);
      ImGui::SliderFloat("Opacity", &a_grid.m_color[3], 0.05F, 1.0F, "%.2f");
      ImGui::EndPopup();
    }

    ImGui::SliderFloat("Line width", &a_grid.m_width, 0.5F, 4.0F, "%.1f px");

    ImGui::BeginDisabled(a_grid.m_auto);

    double spacing = a_grid.m_auto ? a_grid.m_used : a_grid.m_spacing;

    if (ImGui::DragScalar("Spacing", ImGuiDataType_Double, &spacing, float(0.01 * spacing), nullptr, nullptr, "%.4g")) {
      a_grid.m_spacing = std::max(spacing, 1e-9);
    }

    ImGui::EndDisabled();
    ImGui::SameLine();

    if (ImGui::Checkbox("Auto", &a_grid.m_auto) && !a_grid.m_auto) {
      a_grid.m_spacing = a_grid.m_used;
    }

    ImGui::TreePop();
  }
}

// The section plane: the slice view, where the plane is, which side is removed and how, the field on the sheet (its
// lines of equal distance, and which function it shows), and folded, its look (opacities, fills and colors).
template <class S>
void
sectionPane(EBGeometry::Render::Viewer<S>& a_viewer)
{
  using namespace EBGeometry;
  using T       = ShapePrecision<S>;
  using Section = Render::SectionState<T>;

  Section section = a_viewer.section();

  bool moved = false;

  if (ImGui::Button("Slice view (Z)")) {
    a_viewer.key(Render::Key::Z, Render::Modifiers());
  }

  if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
    ImGui::SetTooltip("Look straight at the section plane, or back");
  }

  int plane = static_cast<int>(section.m_plane);

  if (PanelsDetail::combo("Plane", plane, {"Off", "Custom", "Across x", "Across y", "Across z"})) {
    const typename Section::Plane chosen = static_cast<typename Section::Plane>(plane);

    // A custom plane starts where the plane drawn is, its offset taken into its point.
    Vec3T<T> point;
    Vec3T<T> normal;

    if (chosen == Section::Plane::AsGiven && a_viewer.sectionPlane(point, normal)) {
      section.m_point  = point;
      section.m_normal = section.m_reversed ? -normal : normal;
      section.m_offset = T(0);
    }

    section.m_plane = chosen;
    moved           = true;
  }

  // A custom plane: its normal by two angles (around the vertical y axis from x towards z, and up from the
  // horizontal) or as a vector, and a point on it, typed exactly or dragged; or taken from the pick or the camera.
  if (section.m_plane == Section::Plane::AsGiven) {
    constexpr double degrees = 180.0 / 3.14159265358979323846;

    const Vec3T<T> n         = section.m_normal / Math::max(section.m_normal.length(), T(1e-30));
    double         azimuth   = std::atan2(double(n[2]), double(n[0])) * degrees;
    double         elevation = std::asin(std::max(-1.0, std::min(1.0, double(n[1])))) * degrees;

    bool turned = ImGui::DragScalar("Around y", ImGuiDataType_Double, &azimuth, 0.25F, nullptr, nullptr, "%.2f deg");

    turned =
      ImGui::DragScalar("Up from level", ImGuiDataType_Double, &elevation, 0.25F, nullptr, nullptr, "%.2f deg") ||
      turned;

    if (turned) {
      elevation = std::max(-90.0, std::min(90.0, elevation));

      section.m_normal = Vec3T<T>(T(std::cos(elevation / degrees) * std::cos(azimuth / degrees)),
                                  T(std::sin(elevation / degrees)),
                                  T(std::cos(elevation / degrees) * std::sin(azimuth / degrees)));
      moved            = true;
    }

    moved = PanelsDetail::vector("Normal", section.m_normal) || moved;
    moved = PanelsDetail::vector("Through", section.m_point) || moved;

    const auto selection = a_viewer.selection();

    ImGui::BeginDisabled(!selection.m_picked);

    if (ImGui::SmallButton("Through the pick")) {
      section.m_point  = selection.m_hit.m_point;
      section.m_offset = T(0);
      moved            = true;
    }

    ImGui::SameLine();

    if (ImGui::SmallButton("Along the pick's normal")) {
      section.m_point  = selection.m_hit.m_point;
      section.m_normal = selection.m_hit.m_normal;
      section.m_offset = T(0);
      moved            = true;
    }

    ImGui::EndDisabled();
    ImGui::SameLine();

    if (ImGui::SmallButton("Facing the camera")) {
      Vec3T<T> forward;
      Vec3T<T> right;
      Vec3T<T> up;

      a_viewer.camera().frame(forward, right, up);

      // The side towards the eye is the one removed.
      section.m_normal   = -forward;
      section.m_point    = a_viewer.camera().m_target;
      section.m_offset   = T(0);
      section.m_reversed = false;
      moved              = true;
    }
  }

  if (section.m_plane != Section::Plane::Off) {
    // A drag moves the plane by a fraction of the view's height at the target per pixel, so that it follows the
    // zoom like the wheel's and the keys' steps: dragged across the window, it crosses about what is seen.
    const auto&  camera = a_viewer.camera();
    const double angle  = 0.5 * double(camera.m_fieldOfView) * pi<double> / 180.0;
    const double height = 2.0 * double(camera.m_distance) * std::tan(angle);
    const float  speed  = (std::isfinite(height) && height > 0.0) ? float(0.002 * height) : 0.005F;

    moved = PanelsDetail::drag("Offset", section.m_offset, speed, "%.5g") || moved;
    moved = ImGui::Checkbox("Keep the other side", &section.m_reversed) || moved;

    int other = !section.m_ghost ? 0 : section.m_solid ? 2 : 1;

    if (PanelsDetail::combo("Removed side", other, {"Left out", "Ghosted", "Solid"})) {
      section.m_ghost   = other > 0;
      section.m_solid   = other == 2;
      section.m_swapped = false;
      moved             = true;
    }

    int lines = static_cast<int>(section.m_lines);

    if (PanelsDetail::combo("Lines of equal distance", lines, {"None", "As given", "Coarse", "Fine", "Finer"})) {
      section.m_lines = static_cast<typename Section::Lines>(lines);
      moved           = true;
    }
  }

  if (moved) {
    a_viewer.setSection(section);
  }

  if (section.m_plane != Section::Plane::Off) {
    Render::Settings<T>       settings = a_viewer.settings();
    const Render::Settings<T> defaults;

    bool changed = false;

    Render::Modifiers shift;

    shift.m_shift = true;

    if (ImGui::Button("Clean cutaway (Shift + N)")) {
      a_viewer.key(Render::Key::N, shift);
    }

    if constexpr (hasRegionVisibility<S>) {
      if (a_viewer.names().getNumDomains() > 0U && ImGui::Button("Next field: domain, subdomains, regions (E)")) {
        a_viewer.key(Render::Key::E, Render::Modifiers());
      }
    }

    if (ImGui::TreeNodeEx("section style", ImGuiTreeNodeFlags_SpanAvailWidth, "Section style")) {
      // The section's look, back to the renderer's at once.
      const bool looks =
        settings.m_sheetOpacity != defaults.m_sheetOpacity || settings.m_cutOpacity != defaults.m_cutOpacity ||
        settings.m_sectionFill != defaults.m_sectionFill || settings.m_contourWidth != defaults.m_contourWidth ||
        settings.m_sectionFillOutside != defaults.m_sectionFillOutside ||
        !(settings.m_sheetColor == defaults.m_sheetColor) || !(settings.m_cutColor == defaults.m_cutColor) ||
        !(settings.m_contourColor == defaults.m_contourColor) || !(settings.m_isoColor == defaults.m_isoColor);

      if (PanelsDetail::resetGroup("Reset the section style", looks)) {
        settings.m_sheetOpacity       = defaults.m_sheetOpacity;
        settings.m_cutOpacity         = defaults.m_cutOpacity;
        settings.m_sectionFill        = defaults.m_sectionFill;
        settings.m_contourWidth       = defaults.m_contourWidth;
        settings.m_sectionFillOutside = defaults.m_sectionFillOutside;
        settings.m_sheetColor         = defaults.m_sheetColor;
        settings.m_cutColor           = defaults.m_cutColor;
        settings.m_contourColor       = defaults.m_contourColor;
        settings.m_isoColor           = defaults.m_isoColor;
        changed                       = true;
      }

      changed = PanelsDetail::slider("Sheet opacity", settings.m_sheetOpacity, 0.0F, 1.0F) || changed;
      changed = PanelsDetail::resetTo("sheet opacity", settings.m_sheetOpacity, defaults.m_sheetOpacity) || changed;
      changed = PanelsDetail::slider("Cut face opacity", settings.m_cutOpacity, 0.0F, 1.0F) || changed;
      changed = PanelsDetail::resetTo("cut opacity", settings.m_cutOpacity, defaults.m_cutOpacity) || changed;
      changed = PanelsDetail::slider("Fill", settings.m_sectionFill, 0.0F, 1.0F) || changed;
      changed = PanelsDetail::resetTo("section fill", settings.m_sectionFill, defaults.m_sectionFill) || changed;
      changed = PanelsDetail::slider("Contour width", settings.m_contourWidth, 0.0F, 10.0F, "%.1f px") || changed;
      changed = PanelsDetail::resetTo("contour width", settings.m_contourWidth, defaults.m_contourWidth) || changed;
      changed = ImGui::Checkbox("Fill outside the shape", &settings.m_sectionFillOutside) || changed;
      changed =
        PanelsDetail::resetTo("fill outside", settings.m_sectionFillOutside, defaults.m_sectionFillOutside) || changed;

      // The section's colors: the sheet, the cut face, the contour and the lines of equal distance, each with its reset.
      changed = PanelsDetail::colorSetting("Sheet", settings.m_sheetColor) || changed;
      changed = PanelsDetail::resetTo("sheet", settings.m_sheetColor, defaults.m_sheetColor) || changed;
      ImGui::SameLine();
      changed = PanelsDetail::colorSetting("Cut face", settings.m_cutColor) || changed;
      changed = PanelsDetail::resetTo("cut face", settings.m_cutColor, defaults.m_cutColor) || changed;
      changed = PanelsDetail::colorSetting("Contour", settings.m_contourColor) || changed;
      changed = PanelsDetail::resetTo("contour", settings.m_contourColor, defaults.m_contourColor) || changed;
      ImGui::SameLine();
      changed = PanelsDetail::colorSetting("Lines of equal distance", settings.m_isoColor) || changed;
      changed = PanelsDetail::resetTo("lines", settings.m_isoColor, defaults.m_isoColor) || changed;

      if (changed) {
        a_viewer.setSettings(settings);
      }

      ImGui::TreePop();
    }
  }
}

// The exploded view of a view of regions: on or off (Ctrl + E), and how far the regions move apart (the slider runs to
// 2; Ctrl + click types up to 10).
template <class S>
void
explodePane(EBGeometry::Render::Viewer<S>& a_viewer)
{
  using namespace EBGeometry;
  using T = ShapePrecision<S>;

  bool on = a_viewer.explode() > T(0);

  if (ImGui::Checkbox("Exploded (Ctrl + E)", &on)) {
    a_viewer.act(Render::PanelAction::Explode);
  }

  // Off, the slider is at 0; moved, it turns the view on.
  float factor = static_cast<float>(a_viewer.explode());

  if (ImGui::SliderFloat("How far", &factor, 0.0F, 2.0F, "%.2f")) {
    a_viewer.setExplode(T(factor));
  }

  if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
    ImGui::SetTooltip("How far the regions move apart from the middle; Ctrl + Shift + wheel over the frame changes it "
                      "(with no section plane)");
  }

  if (on) {
    ImGui::SameLine();

    if (ImGui::SmallButton("Put together")) {
      a_viewer.setExplode(T(0));
    }
  }
}

// The regions and materials of a view of regions: the active domain, each region shown, translucent or hidden, with its
// material and color, a highlight of its surfaces. a_materialCell, given, draws each region's material
// cell (region k, from 1) in place of its name.
template <class S>
void
regionsPane(EBGeometry::Render::Viewer<S>&       a_viewer,
            const uint32_t                       a_numRegions,
            Session&                             a_session,
            std::string&                         a_note,
            const std::function<void(uint32_t)>& a_materialCell = {})
{
  using namespace EBGeometry;
  using T = ShapePrecision<S>;

  const RegionNames& names = a_viewer.names();

  // The active domain.
  if (names.getNumDomains() > 0U) {
    std::vector<std::string> domains;

    for (uint32_t i = 0; i < names.getNumDomains(); i++) {
      domains.push_back(names.domainName(i));
    }

    int active = static_cast<int>(names.getActiveDomain());

    if (PanelsDetail::combo("Active domain", active, domains)) {
      a_viewer.act(Render::PanelAction::SelectDomain, static_cast<uint32_t>(active));
    }

    if (ImGui::Button("Only the domain")) {
      a_viewer.act(Render::PanelAction::OnlyDomain);
    }

    ImGui::SameLine();
  }

  if (ImGui::Button("Show all regions")) {
    a_viewer.act(Render::PanelAction::ShowAllRegions);
  }

  // The regions: up to 64 can be hidden or made translucent (the settings' masks).
  Render::Settings<T> settings = a_viewer.settings();
  RegionSettings&     regions  = settings.m_regions;

  bool changed = false;

  // With a material cell of the caller's, the table is as tall as its rows (what holds it scrolls) and the cell has a
  // share of the width; alone, it scrolls in the space left.
  const ImGuiTableFlags flags = ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingFixedFit |
                                (a_materialCell ? ImGuiTableFlags_None : ImGuiTableFlags_ScrollY);

  if (ImGui::BeginTable("regions", 5, flags, ImVec2(0.0F, 0.0F))) {
    ImGui::TableSetupColumn("");
    ImGui::TableSetupColumn("Shown");
    ImGui::TableSetupColumn("Translucent");
    ImGui::TableSetupColumn("Region", ImGuiTableColumnFlags_WidthStretch, 1.0F);
    ImGui::TableSetupColumn("Material", a_materialCell ? ImGuiTableColumnFlags_WidthStretch : 0, 1.0F);
    ImGui::TableHeadersRow();

    for (uint32_t k = 1; k < a_numRegions; k++) {
      ImGui::PushID(static_cast<int>(k));
      ImGui::TableNextRow();

      // Its color: its own, or its material's, as the names give them; else the palette's, as the renderer picks it: its
      // material's palette color (materials numbered from 0), or its own (regions from 1) when it has no material.
      ImGui::TableNextColumn();

      Vec3T<double> color;

      const bool named = names.colorOf(RegionColoring::Region, k, color) ||
                         (names.materialOf(k) != RegionNames::None &&
                          names.colorOf(RegionColoring::Material, names.materialOf(k), color));

      if (!named) {
        const uint32_t material = names.materialOf(k);
        const Vec3T<T> palette  = Render::RenderDetail::palette<T>(material != RegionNames::None ? material : k);

        color = Vec3T<double>(double(palette[0]), double(palette[1]), double(palette[2]));
      }

      // Clicked, a color editor for the region's own color if it has one, else its material's (else its own): shown
      // live while picked, written into the view block when the editor closes.
      // A region's color falls back to its material's, so the region has one of its own only where the two differ.
      Vec3T<double> own;
      Vec3T<double> ofMaterial;

      const uint32_t material = names.materialOf(k);
      const bool     ofRegion = material == RegionNames::None ||
                            (names.colorOf(RegionColoring::Region, k, own) &&
                             !(names.colorOf(RegionColoring::Material, material, ofMaterial) && own == ofMaterial));
      const std::string name = ofRegion ? names.region(k) : names.material(material, false);
      const auto        live = a_session.m_liveColors.find(name);

      float swatch[3];

      for (int c = 0; c < 3; c++) {
        swatch[c] = (live != a_session.m_liveColors.end()) ? float(live->second[size_t(c)])
                                                           : float(PanelsDetail::displayOf(color[c]));
      }

      if (ImGui::ColorButton("##color", ImVec4(swatch[0], swatch[1], swatch[2], 1.0F))) {
        ImGui::OpenPopup("color");
      }

      static std::string editing;

      const std::string key = name + "#" + std::to_string(k);

      if (ImGui::BeginPopup("color")) {
        editing = key;

        ImGui::Text("%s %s", ofRegion ? "Region" : "Material", name.c_str());

        if (PanelsDetail::colorEditor(swatch)) {
          a_session.m_liveColors[name] = {double(swatch[0]), double(swatch[1]), double(swatch[2])};
          a_session.m_live++;
        }

        // A color the view block gives it, taken out: the region falls back to its material's, a material to the
        // palette's.
        Vec3T<double> given;

        const bool written = ofRegion ? names.colorOf(RegionColoring::Region, k, given)
                                      : names.colorOf(RegionColoring::Material, material, given);

        if (written && ImGui::Button(ofRegion ? "Back to its material's color" : "Back to the palette's color")) {
          const std::string error = a_session.m_clearColor ? a_session.m_clearColor(name) : std::string();

          a_session.m_liveColors.erase(name);
          a_session.m_live++;
          editing.clear();

          if (!error.empty()) {
            a_note = error;
          }

          ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
      }
      else if (editing == key) {
        editing.clear();

        const auto picked = a_session.m_liveColors.find(name);

        if (picked != a_session.m_liveColors.end()) {
          const std::array<double, 3> written = picked->second;

          const std::string error = a_session.m_writeColor ? a_session.m_writeColor(name, written) : std::string();

          a_session.m_liveColors.erase(name);
          a_session.m_live++;

          if (!error.empty()) {
            a_note = error;
          }
        }
      }

      const bool inMask = k < 64U;

      ImGui::TableNextColumn();

      bool shown = regions.isVisible(k, a_numRegions);

      ImGui::BeginDisabled(!inMask);

      if (ImGui::Checkbox("##shown", &shown)) {
        regions.setVisible(k, shown);

        changed = true;
      }

      ImGui::TableNextColumn();

      bool translucent = regions.isRegionSeenThrough(k);

      if (ImGui::Checkbox("##translucent", &translucent)) {
        regions.setRegionSeenThrough(k, translucent);

        changed = true;
      }

      ImGui::EndDisabled();

      // Its name highlights its surfaces.
      ImGui::TableNextColumn();

      const bool lit = inMask && regions.m_highlightRegions == (uint64_t(1) << k);

      // Double-clicked, a region or a material is renamed where the model's text uses it.
      const auto rename = [&](const Build::Renamed a_kind, const std::string& a_from, const std::string& a_to) {
        Build build;

        build.m_action = Build::Action::Rename;
        build.m_rename = a_kind;
        build.m_name   = a_from;
        build.m_value  = a_to;

        const std::string error = a_session.m_build ? a_session.m_build(build) : std::string("no model to rename in");

        if (!error.empty()) {
          a_note = error;
        }
      };

      bool clicked = false;

      // The name the text writes: what the row shows without the number and the material.
      std::string written = names.region(k, false);

      if (const std::size_t at = written.rfind(" ("); at != std::string::npos && written.back() == ')') {
        written.resize(at);
      }

      if (const auto to =
            PanelsDetail::renamable(written, "region " + names.region(k), lit, clicked, names.region(k))) {
        rename(Build::Renamed::Region, written, *to);
      }

      if (clicked) {
        a_viewer.act(Render::PanelAction::HighlightRegion, k);
      }

      ImGui::TableNextColumn();

      // The material: drawn by the caller (a choice of it), else its name, renamed when double-clicked.
      if (a_materialCell) {
        a_materialCell(k);
      }
      else if (material != RegionNames::None) {
        const std::string& of = names.material(material, false);

        if (const auto to = PanelsDetail::renamable(of, "material " + of + "#" + std::to_string(k), false, clicked)) {
          rename(Build::Renamed::Material, of, *to);
        }
      }

      ImGui::PopID();
    }

    ImGui::EndTable();
  }

  if (changed) {
    a_viewer.setSettings(settings);
  }
}

// The model's params, by group (the comment heading their block in the text), each row its name (its description as a
// tooltip; double-clicked, edited in the Parameter dialog; dragged onto another param, moved before it, or onto a
// group's heading, to the group's end), its value and where it is read. A number or a vector is dragged (or typed, with
// Ctrl + click), true or false ticked, anything else typed and written with Enter. While a value is dragged, the model
// is read with it (the session's live params); once let go, it is written into the text, as one step undo takes back.
// A param read nowhere can be removed; Tidy gathers the params into a block per group. A param written in another file
// than the document's own, or set on the command line, is shown but not changed. Returns whether a new param is asked
// for; a_edit gets the param double-clicked, a_note why a write failed.
inline bool
paramsPane(const std::vector<ParamItem>& a_params, Session& a_session, std::string& a_note, std::string& a_edit)
{
  const bool asked = ImGui::SmallButton("+ New parameter");

  bool tidy = false;

  if (!a_params.empty()) {
    ImGui::SameLine();

    tidy = ImGui::SmallButton("Tidy");

    if (ImGui::IsItemHovered()) {
      ImGui::SetTooltip("Gather the params into one block per group (Model > Tidy parameters)");
    }
  }

  if (a_params.empty()) {
    ImGui::TextDisabled("The model has no params");

    return asked;
  }

  // Write a param's value into the text, and stop reading it live.
  const auto write = [&](const std::string& a_name, const std::string& a_value) {
    const std::string error = a_session.m_writeParam ? a_session.m_writeParam(a_name, a_value) : std::string();

    a_session.m_liveParams.erase(a_name);
    a_session.m_live++;

    if (!error.empty()) {
      a_note = error;
    }
  };

  const auto build = [&](const Build& a_build) {
    const std::string error = a_session.m_build ? a_session.m_build(a_build) : std::string("no model to change");

    if (!error.empty()) {
      a_note = error;
    }
  };

  if (tidy) {
    Build tidied;

    tidied.m_action = Build::Action::TidyParams;

    build(tidied);
  }

  // A param dropped into a group, before another param ("" for the group's end).
  const auto dropped = [&](const std::string& a_group, const std::string& a_before) {
    if (!ImGui::BeginDragDropTarget()) {
      return;
    }

    if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("ebgstudio param")) {
      Build move;

      move.m_action = Build::Action::MoveParam;
      move.m_name   = std::string(static_cast<const char*>(payload->Data));
      move.m_group  = a_group;
      move.m_param  = a_before;

      build(move);
    }

    ImGui::EndDragDropTarget();
  };

  // The groups, in the order they first appear.
  std::vector<std::string> groups;

  for (const ParamItem& param : a_params) {
    if (std::find(groups.begin(), groups.end(), param.m_group) == groups.end()) {
      groups.push_back(param.m_group);
    }
  }

  for (const std::string& group : groups) {
    ImGui::PushID(group.c_str());

    const bool shown = group.empty() || ImGui::CollapsingHeader(group.c_str(), ImGuiTreeNodeFlags_DefaultOpen);

    if (!group.empty()) {
      dropped(group, "");
    }

    if (!shown) {
      ImGui::PopID();

      continue;
    }

    if (!ImGui::BeginTable("params", 3, ImGuiTableFlags_SizingStretchProp)) {
      ImGui::PopID();

      continue;
    }

    ImGui::TableSetupColumn("name", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("uses", ImGuiTableColumnFlags_WidthFixed);

    for (const ParamItem& param : a_params) {
      if (param.m_group != group) {
        continue;
      }

      ImGui::PushID(param.m_name.c_str());
      ImGui::TableNextRow();

      // The name: double-clicked, edited; dragged, moved.
      ImGui::TableNextColumn();

      if (param.m_editable) {
        ImGui::Selectable(param.m_name.c_str(), false, ImGuiSelectableFlags_AllowDoubleClick);

        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
          a_edit = param.m_name;
        }

        if (ImGui::BeginDragDropSource()) {
          ImGui::SetDragDropPayload("ebgstudio param", param.m_name.c_str(), param.m_name.size() + 1);
          ImGui::Text("%s", param.m_name.c_str());
          ImGui::EndDragDropSource();
        }

        dropped(param.m_group, param.m_name);
      }
      else {
        ImGui::TextUnformatted(param.m_name.c_str());
      }

      if (!param.m_description.empty() && ImGui::IsItemHovered()) {
        ImGui::SetTooltip("%s", param.m_description.c_str());
      }

      // The value.
      ImGui::TableNextColumn();
      ImGui::SetNextItemWidth(-1.0F);
      ImGui::BeginDisabled(!param.m_editable);

      const auto        live  = a_session.m_liveParams.find(param.m_name);
      const std::string value = (live != a_session.m_liveParams.end()) ? live->second : param.m_value;

      double number = 0.0;
      double vector[3];

      std::string dragged;

      if (param.m_type == "number" && PanelsDetail::numberOf(value, number)) {
        const float speed = float(std::max(std::abs(number) * 0.005, 1e-3));

        if (ImGui::DragScalar("##value", ImGuiDataType_Double, &number, speed, nullptr, nullptr, "%.6g")) {
          dragged = PanelsDetail::numberText(number);
        }
      }
      else if (param.m_type == "vector" && PanelsDetail::vectorOf(value, vector)) {
        if (ImGui::DragScalarN("##value", ImGuiDataType_Double, vector, 3, 0.01F, nullptr, nullptr, "%.6g")) {
          dragged = "(" + PanelsDetail::numberText(vector[0]) + ", " + PanelsDetail::numberText(vector[1]) + ", " +
                    PanelsDetail::numberText(vector[2]) + ")";
        }
      }
      else if (param.m_type == "bool" && (value == "true" || value == "false")) {
        bool on = value == "true";

        if (ImGui::Checkbox("##value", &on)) {
          write(param.m_name, on ? "true" : "false");
        }
      }
      else {
        std::string text = value;

        if (PanelsDetail::inputString("##value", text, ImGuiInputTextFlags_EnterReturnsTrue)) {
          write(param.m_name, text);
        }
      }

      if (!dragged.empty()) {
        a_session.m_liveParams[param.m_name] = dragged;
        a_session.m_live++;
      }

      if (ImGui::IsItemDeactivatedAfterEdit() && a_session.m_liveParams.count(param.m_name) > 0) {
        write(param.m_name, a_session.m_liveParams[param.m_name]);
      }

      ImGui::EndDisabled();

      if (!param.m_editable && ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
        ImGui::SetTooltip("Set in %s, or on the command line: not changed here", param.m_file.c_str());
      }

      // Where it is read; read nowhere, a button to remove it.
      ImGui::TableNextColumn();

      if (param.m_uses.empty()) {
        if (param.m_editable && ImGui::SmallButton("x")) {
          Build remove;

          remove.m_action = Build::Action::RemoveParam;
          remove.m_name   = param.m_name;

          build(remove);
        }

        if (ImGui::IsItemHovered()) {
          ImGui::SetTooltip("Read nowhere%s", param.m_editable ? ": remove it" : "");
        }
      }
      else {
        ImGui::TextDisabled("%zu use%s", param.m_uses.size(), param.m_uses.size() == 1U ? "" : "s");

        if (ImGui::IsItemHovered()) {
          std::string where;

          for (const auto& [file, line] : param.m_uses) {
            where += (where.empty() ? "" : "\n") + std::filesystem::path(file).filename().string() + ":" +
                     std::to_string(line);
          }

          ImGui::SetTooltip("Read at\n%s", where.c_str());
        }
      }

      ImGui::PopID();
    }

    ImGui::EndTable();
    ImGui::PopID();
  }

  return asked;
}

// The model's CSG tree: each node of the object, what it does, the names its text gives it and where it is written. The
// selected node and the nodes marked (Ctrl + click, Shift + click for the rows between) are marked; a_reveal opens the path to the selected one and scrolls
// to it. A node dragged onto a combination or an overlay goes into it, at its end; onto another node, before it, in the
// combination or overlay holding that node. Returns what was clicked or dragged.
inline TreeAction
treePane(const std::vector<TreeNode>& a_tree,
         const uint32_t               a_selected,
         const std::vector<uint32_t>& a_marked,
         const bool                   a_reveal,
         const bool                   a_scene = false)
{
  TreeAction action;

  if (a_tree.empty()) {
    ImGui::TextDisabled("No tree");

    return action;
  }

  // The children of each node, in order.
  std::vector<std::vector<uint32_t>> children(a_tree.size());
  std::vector<uint32_t>              roots;

  for (uint32_t n = 0; n < a_tree.size(); n++) {
    if (a_tree[n].m_parent == NoNode || a_tree[n].m_parent >= a_tree.size()) {
      roots.push_back(n);
    }
    else {
      children[a_tree[n].m_parent].push_back(n);
    }
  }

  // The selected node's ancestors, to open.
  std::vector<bool> onPath(a_tree.size(), false);

  if (a_reveal && a_selected < a_tree.size()) {
    for (uint32_t n = a_tree[a_selected].m_parent; n != NoNode && n < a_tree.size(); n = a_tree[n].m_parent) {
      onPath[n] = true;
    }
  }

  // Where a node dropped on another goes: into a combination or an overlay, at its end; else before the node, in the
  // nearest combination or overlay holding it.
  const auto dropOn = [&](const uint32_t a_moved, const uint32_t a_target) {
    action.m_moved = a_moved;

    if (a_tree[a_target].holdsShapes()) {
      action.m_into  = a_target;
      action.m_index = static_cast<uint32_t>(children[a_target].size());

      return;
    }

    uint32_t below = a_target;

    for (uint32_t n = a_tree[a_target].m_parent; n != NoNode && n < a_tree.size(); n = a_tree[n].m_parent) {
      if (a_tree[n].holdsShapes()) {
        const auto at  = std::find(children[n].begin(), children[n].end(), below);
        uint32_t   pos = static_cast<uint32_t>(at - children[n].begin());

        // A node of the same holder moved down lands before the target once it is taken out.
        const auto from = std::find(children[n].begin(), children[n].end(), a_moved);

        if (from < at) {
          pos--;
        }

        action.m_into  = n;
        action.m_index = pos;

        return;
      }

      below = n;
    }

    action.m_moved = NoNode;
  };

  const auto draw = [&](const auto& a_self, const uint32_t a_node) -> void {
    const TreeNode& node  = a_tree[a_node];
    const bool      scene = a_scene && a_node == 0U;
    std::string     label = node.m_operation;

    if (!node.m_names.empty()) {
      label += "  " + node.m_names;
    }

    // The scene: its bodies, not a node of its own.
    if (scene) {
      label = "Scene: " + std::to_string(children[0].size()) + (children[0].size() == 1U ? " body" : " bodies");
    }

    ImGuiTreeNodeFlags flags =
      ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_SpanAvailWidth;

    if (children[a_node].empty()) {
      flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    }

    if (scene) {
      flags |= ImGuiTreeNodeFlags_DefaultOpen;
    }
    else if (a_node == a_selected || std::find(a_marked.begin(), a_marked.end(), a_node) != a_marked.end()) {
      flags |= ImGuiTreeNodeFlags_Selected;
    }

    if (onPath[a_node]) {
      ImGui::SetNextItemOpen(true, ImGuiCond_Always);
    }

    const bool open =
      ImGui::TreeNodeEx(reinterpret_cast<void*>(static_cast<intptr_t>(a_node)), flags, "%s", label.c_str());

    if (!scene) {
      action.m_rows.push_back(a_node);
    }
    if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen() && !scene) {
      action.m_clicked = a_node;
      action.m_ctrl    = ImGui::GetIO().KeyCtrl;
      action.m_shift   = ImGui::GetIO().KeyShift;
    }
    if (ImGui::IsItemClicked(ImGuiMouseButton_Right) && !scene) {
      action.m_menu = a_node;
    }

    if (a_node != 0U && ImGui::BeginDragDropSource()) {
      ImGui::SetDragDropPayload("ebgstudio node", &a_node, sizeof(a_node));
      ImGui::Text("%s", label.c_str());
      ImGui::EndDragDropSource();
    }

    if (ImGui::BeginDragDropTarget()) {
      if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("ebgstudio node")) {
        uint32_t moved = NoNode;

        std::memcpy(&moved, payload->Data, sizeof(moved));

        dropOn(moved, a_node);
      }

      ImGui::EndDragDropTarget();
    }

    if (a_reveal && a_node == a_selected) {
      ImGui::SetScrollHereY(0.5F);
    }

    if (ImGui::IsItemHovered() && !scene) {
      ImGui::SetTooltip("%s%s%u %s",
                        node.m_file.c_str(),
                        node.m_line > 0U ? (":" + std::to_string(node.m_line) + "\n").c_str() : "\n",
                        node.m_numSurfaces,
                        node.m_numSurfaces == 1U ? "surface" : "surfaces");
    }

    if (open && !children[a_node].empty()) {
      for (const uint32_t child : children[a_node]) {
        a_self(a_self, child);
      }

      ImGui::TreePop();
    }
  };

  for (const uint32_t root : roots) {
    draw(draw, root);
  }

  return action;
}

// The values that are shapes the object does not use: each with a button adding it to the scene. A value clicked is
// ticked for Combine (or unticked). Returns the value whose button was pressed ("" for none).
inline std::string
partsPane(const std::vector<std::string>& a_parts, std::vector<std::string>& a_ticked)
{
  std::string added;

  if (a_parts.empty()) {
    return added;
  }

  PanelsDetail::heading("Unused");

  for (const std::string& part : a_parts) {
    const auto ticked = std::find(a_ticked.begin(), a_ticked.end(), part);

    ImGui::PushID(part.c_str());

    if (ImGui::SmallButton("Add to scene")) {
      added = part;
    }

    ImGui::SameLine();

    if (ImGui::Selectable(part.c_str(), ticked != a_ticked.end())) {
      if (ticked != a_ticked.end()) {
        a_ticked.erase(ticked);
      }
      else {
        a_ticked.push_back(part);
      }
    }

    if (ImGui::IsItemHovered()) {
      ImGui::SetTooltip("A value the object does not use: not drawn");
    }

    ImGui::PopID();
  }

  return added;
}

// A text file of the model, with line numbers: the lines from a_first to a_last (from 1; 0 for none) are marked, and
// a_reveal scrolls to them. Returns the byte clicked (the start of its line), or -1 for none.
inline int64_t
sourcePane(const SourceFile& a_file, const uint32_t a_first, const uint32_t a_last, const bool a_reveal)
{
  int64_t clicked = -1;

  const float  digits = ImGui::CalcTextSize("00000").x;
  const ImU32  marked = ImGui::GetColorU32(ImGuiCol_Header);
  ImDrawList*  draw   = ImGui::GetWindowDrawList();
  const float  height = ImGui::GetTextLineHeightWithSpacing();
  const ImVec4 dim    = ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled);

  if (a_reveal && a_first > 0U) {
    ImGui::SetScrollY(std::max(0.0F, float(a_first - 1U) * height - 0.3F * ImGui::GetWindowHeight()));
  }

  ImGuiListClipper clipper;

  clipper.Begin(static_cast<int>(a_file.m_lines.size()), height);

  while (clipper.Step()) {
    for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++) {
      const uint32_t line = static_cast<uint32_t>(i) + 1U;
      const ImVec2   at   = ImGui::GetCursorScreenPos();

      if (line >= a_first && line <= a_last && a_first > 0U) {
        draw->AddRectFilled(at, ImVec2(at.x + ImGui::GetContentRegionAvail().x, at.y + height), marked);
      }

      ImGui::PushID(i);

      if (ImGui::InvisibleButton("##line", ImVec2(std::max(ImGui::GetContentRegionAvail().x, 1.0F), height))) {
        clicked = a_file.m_starts[static_cast<std::size_t>(i)];
      }

      ImGui::PopID();
      ImGui::SetCursorScreenPos(at);
      ImGui::TextColored(dim, "%5u", line);
      ImGui::SameLine(digits + ImGui::GetStyle().ItemSpacing.x * 2.0F);
      ImGui::TextUnformatted(a_file.m_lines[static_cast<std::size_t>(i)].c_str());
    }
  }

  return clicked;
}

// The viewer's own panel (Render::Viewer::panel()): what is picked and how to add it to a surface group, the domains'
// subdomains, the surface groups, the probe, the pieces of surface; each line as text with its buttons.
template <class S>
void
pickingPane(EBGeometry::Render::Viewer<S>&  a_viewer,
            const std::vector<std::string>& a_leaveOut = {},
            const std::vector<std::string>& a_only     = {})
{
  using namespace EBGeometry;

  const std::vector<Render::PanelRow> rows = a_viewer.panel();

  // The sections left out (by their headings' first words): a heading is a line that does not start with a space.
  bool leftOut = false;

  for (std::size_t r = 0; r < rows.size(); r++) {
    const Render::PanelRow& row = rows[r];

    if (!row.m_text.empty() && row.m_text.front() != ' ') {
      leftOut = !a_only.empty();

      for (const std::string& heading : a_leaveOut) {
        leftOut = leftOut || row.m_text.rfind(heading, 0) == 0;
      }

      for (const std::string& heading : a_only) {
        leftOut = leftOut && row.m_text.rfind(heading, 0) != 0;
      }
    }

    if (leftOut) {
      continue;
    }

    ImGui::PushID(static_cast<int>(r));

    if (row.m_swatch != 0U) {
      ImGui::ColorButton(
        "##swatch", PanelsDetail::colorOf(row.m_swatch), ImGuiColorEditFlags_NoTooltip, ImVec2(12, 12));
      ImGui::SameLine();
    }

    // A line that acts anywhere on it.
    if (row.m_spans.size() == 1U && row.m_spans.front().m_begin == 0U &&
        row.m_spans.front().m_end >= row.m_text.size()) {
      if (ImGui::Selectable(row.m_text.c_str())) {
        PanelsDetail::act(a_viewer, row.m_spans.front().m_action, row.m_spans.front().m_value);
      }

      ImGui::PopID();

      continue;
    }

    // Text, and a button for each span, in the order of the line.
    std::vector<Render::PanelSpan> spans = row.m_spans;

    std::sort(spans.begin(), spans.end(), [](const Render::PanelSpan& a_first, const Render::PanelSpan& a_second) {
      return a_first.m_begin < a_second.m_begin;
    });

    std::size_t at    = 0;
    bool        first = true;

    const auto text = [&](const std::size_t a_end) {
      const std::size_t end = std::min(a_end, row.m_text.size());

      if (end > at) {
        std::string piece = row.m_text.substr(at, end - at);

        if (piece.find_first_not_of(' ') != std::string::npos) {
          if (!first) {
            ImGui::SameLine(0.0F, 0.0F);
          }

          ImGui::TextUnformatted(piece.c_str());

          first = false;
        }
        else if (first) {
          // Leading spaces: the line starts further in.
          ImGui::SetCursorPosX(ImGui::GetCursorPosX() + float(piece.size()) * ImGui::CalcTextSize(" ").x);
        }
      }
    };

    for (std::size_t i = 0; i < spans.size(); i++) {
      const Render::PanelSpan& span = spans[i];

      if (span.m_begin < at) {
        continue;
      }

      text(span.m_begin);

      const std::size_t end   = std::min(span.m_end, row.m_text.size());
      std::string       label = row.m_text.substr(span.m_begin, end - span.m_begin);

      // A button reads "[Label]"; a span of a name is clicked as it reads.
      if (label.size() >= 2U && label.front() == '[' && label.back() == ']') {
        label = label.substr(1, label.size() - 2U);
      }

      if (!first) {
        ImGui::SameLine();
      }

      ImGui::PushID(static_cast<int>(i));

      if (ImGui::SmallButton(label.c_str())) {
        PanelsDetail::act(a_viewer, span.m_action, span.m_value);
      }

      ImGui::PopID();

      first = false;
      at    = end;
    }

    text(row.m_text.size());

    if (first) {
      ImGui::Spacing();
    }

    ImGui::PopID();
  }
}

// A surface group's selector in words: what it holds.
inline std::string
selectorText(const EBGeometry::SurfaceSelector& a_selector, const EBGeometry::RegionNames& a_names)
{
  using EBGeometry::SurfaceSelector;

  if (a_selector.m_rest) {
    return "the remaining surfaces";
  }

  std::string text;

  const auto add = [&text](const std::string& a_part) { text += (text.empty() ? "" : ", ") + a_part; };

  if (a_selector.m_label != SurfaceSelector::Any) {
    add("label " + a_names.surfaceLabel(a_selector.m_label, false));
  }

  if (a_selector.m_surface != SurfaceSelector::Any) {
    add(a_names.surface(a_selector.m_surface, false) +
        (a_selector.m_numSurfaces > 1U ? " and " + std::to_string(a_selector.m_numSurfaces - 1U) + " more" : "") +
        (a_selector.m_part != SurfaceSelector::Any ? ", part " + std::to_string(a_selector.m_part) : ""));
  }

  if (a_selector.m_regionA != SurfaceSelector::Any) {
    add(a_selector.m_regionB != SurfaceSelector::Any ? "between " + a_names.region(a_selector.m_regionA, false) +
                                                         " and " + a_names.region(a_selector.m_regionB, false)
                                                     : "of " + a_names.region(a_selector.m_regionA, false));
  }

  if (a_selector.m_materialA != SurfaceSelector::Any) {
    add(a_selector.m_materialB != SurfaceSelector::Any ? "between " + a_names.material(a_selector.m_materialA, false) +
                                                           " and " + a_names.material(a_selector.m_materialB, false)
                                                       : "of " + a_names.material(a_selector.m_materialA, false));
  }

  return text.empty() ? std::string("every surface") : text;
}

// How the Domain mode shows something in the frame: the coloring (or the one there, kept), the key shown alone, the
// highlighted surface group and regions, and the regions seen through (every other surface faded).
struct DomainLook
{
  bool                       m_on           = false;
  bool                       m_keepColoring = true;
  EBGeometry::RegionColoring m_coloring     = EBGeometry::RegionColoring::Material;
  uint32_t                   m_only         = EBGeometry::RegionSettings::None;
  uint32_t                   m_group        = EBGeometry::RegionSettings::None;
  uint64_t                   m_regions      = 0U;
  uint64_t                   m_through      = 0U;
};

// What the Domain mode has chosen and shows (in the details): a subdomain, a surface group, or a boundary (a pair of
// regions with surfaces between them, by their indices, and a piece of it the viewer can pick); and what the frame
// shows for it, with what the frame showed before.
struct DomainView
{
  enum class Kind
  {
    None,
    Subdomain,
    Group,
    Boundary
  };

  Kind        m_kind = Kind::None;
  std::string m_name;
  uint32_t    m_first  = 0;
  uint32_t    m_second = 0;
  uint32_t    m_piece  = 0;
  bool        m_found  = false;

  // A step shown in the frame (at most one): the regions computed in, the boundaries, or the conditions.
  bool m_showRegions    = false;
  bool m_showBoundaries = false;
  bool m_showConditions = false;

  // What the frame shows for the Domain mode (m_on false: nothing of its own), and what it showed before.
  DomainLook m_applied;
  DomainLook m_saved;

  // A domain made here: its name while it is typed, and the name to select once the model is read with it.
  std::string m_newDomain;
  std::string m_select;

  // Choose something to show in the details.
  void
  choose(const Kind a_kind, const std::string& a_name)
  {
    m_kind = a_kind;
    m_name = a_name;
  }

  // Choose it, or choose nothing when it is chosen already (a second click on a row lets go of it).
  void
  toggle(const Kind a_kind, const std::string& a_name)
  {
    if (m_kind == a_kind && m_name == a_name) {
      choose(Kind::None, "");
    }
    else {
      choose(a_kind, a_name);
    }
  }
};

// Show a look in the frame, or (a_look.m_on false) give the frame back what it showed before the Domain mode changed
// it. A field something else changed since (the coloring chosen in the frame's combo, a surface group highlighted by
// the viewer) is left as it is.
template <class S>
void
domainLook(EBGeometry::Render::Viewer<S>& a_viewer, DomainView& a_view, const DomainLook& a_look)
{
  using namespace EBGeometry;

  Render::Settings<ShapePrecision<S>> settings = a_viewer.settings();
  RegionSettings&                     regions  = settings.m_regions;
  DomainLook&                         had      = a_view.m_applied;
  const DomainLook&                   saved    = a_view.m_saved;

  if (!a_look.m_on) {
    if (had.m_on) {
      regions.m_coloring =
        (!had.m_keepColoring && regions.m_coloring == had.m_coloring) ? saved.m_coloring : regions.m_coloring;
      regions.m_only           = (regions.m_only == had.m_only) ? saved.m_only : regions.m_only;
      regions.m_highlightGroup = (regions.m_highlightGroup == had.m_group) ? saved.m_group : regions.m_highlightGroup;
      regions.m_highlightRegions =
        (regions.m_highlightRegions == had.m_regions) ? saved.m_regions : regions.m_highlightRegions;
      regions.m_throughRegions =
        (regions.m_throughRegions == had.m_through) ? saved.m_through : regions.m_throughRegions;

      had.m_on = false;

      a_viewer.setSettings(settings);
    }

    return;
  }

  if (!had.m_on) {
    a_view.m_saved = DomainLook{true,
                                false,
                                regions.m_coloring,
                                regions.m_only,
                                regions.m_highlightGroup,
                                regions.m_highlightRegions,
                                regions.m_throughRegions};
  }

  // A look keeping the coloring keeps the one there, or goes back to the one before a look that set its own.
  const bool           forced   = had.m_on && !had.m_keepColoring && regions.m_coloring == had.m_coloring;
  const RegionColoring kept     = forced ? saved.m_coloring : regions.m_coloring;
  const RegionColoring coloring = a_look.m_keepColoring ? kept : a_look.m_coloring;
  const bool           same     = regions.m_coloring == coloring && regions.m_only == a_look.m_only &&
                    regions.m_highlightGroup == a_look.m_group && regions.m_highlightRegions == a_look.m_regions &&
                    regions.m_throughRegions == a_look.m_through;

  if (!same) {
    regions.m_coloring         = coloring;
    regions.m_only             = a_look.m_only;
    regions.m_highlightGroup   = a_look.m_group;
    regions.m_highlightRegions = a_look.m_regions;
    regions.m_throughRegions   = a_look.m_through;

    a_viewer.setSettings(settings);
  }

  had            = a_look;
  had.m_coloring = coloring;
}

// A boundary of the active domain: the surfaces between two regions (by index), in words, the surface group holding
// them ("" for none, "partly" or "several" when they are split), a piece of it to pick (the viewer's list index) and
// whether the viewer's rays found it.
struct Boundary
{
  uint32_t    m_first  = 0;
  uint32_t    m_second = 0;
  std::string m_words;
  std::string m_group;
  bool        m_covered = false;
  uint32_t    m_piece   = 0;
  bool        m_found   = false;
};

// The boundaries of the active domain, from the viewer's list of pieces of surface (Viewer::panel(), its rows
// "    <surface>, between <a> and <b>: <coverage>"), gathered by their two regions; the list is turned on here when it is
// hidden, and read from the viewer's next frame on (a_reading until then). The list holds a limited number of pieces, and says how many more there are ("    And <n>
// more"): a_unlisted, which a complete domain cannot have. The heading's row is read for its name only: the list's
// button is on a row of its own. Region, material and group names are the language's identifiers, with no spaces, colons or parentheses, so
// the words between the separators are read without ambiguity.
template <class S>
std::vector<Boundary>
boundariesOf(EBGeometry::Render::Viewer<S>& a_viewer,
             const uint32_t                 a_numRegions,
             uint32_t&                      a_unlisted,
             bool&                          a_reading)
{
  using namespace EBGeometry;

  const RegionNames& names = a_viewer.names();

  std::vector<Boundary> boundaries;

  bool inside = false;
  bool hidden = false;

  a_unlisted = 0U;

  // Each ordered pair of regions as a row names it, made once.
  std::vector<std::pair<std::string, std::pair<uint32_t, uint32_t>>> pairs;

  for (uint32_t a = 0; a < a_numRegions; a++) {
    for (uint32_t b = 0; b < a_numRegions; b++) {
      if (a != b) {
        pairs.push_back({names.region(a, false) + " and " + names.region(b, false), {a, b}});
      }
    }
  }

  for (const Render::PanelRow& row : a_viewer.panel()) {
    if (!row.m_text.empty() && row.m_text.front() != ' ') {
      inside = row.m_text.rfind("Pieces of surface", 0) == 0;

      continue;
    }

    if (!inside) {
      continue;
    }

    for (const Render::PanelSpan& span : row.m_spans) {
      if (span.m_action == Render::PanelAction::ListPieces) {
        hidden = row.m_text.find("Hide list") == std::string::npos;
      }
    }

    // The pieces past the list's length.
    if (row.m_text.rfind("    And ", 0) == 0 && row.m_text.size() > 13U &&
        row.m_text.compare(row.m_text.size() - 5U, 5U, " more") == 0) {
      a_unlisted = uint32_t(std::strtoul(row.m_text.c_str() + 8, nullptr, 10));

      continue;
    }

    const size_t between = row.m_text.find(", between ");
    const size_t colon   = row.m_text.rfind(": ");

    if (row.m_text.rfind("    ", 0) != 0 || between == std::string::npos || colon == std::string::npos ||
        colon < between) {
      continue;
    }

    // The two regions, by the names the list gives them.
    const std::string pair  = row.m_text.substr(between + 10U, colon - between - 10U);
    uint32_t          first = a_numRegions;
    uint32_t          other = a_numRegions;

    for (const auto& [words, regions] : pairs) {
      if (words == pair) {
        first = regions.first;
        other = regions.second;

        break;
      }
    }

    if (first == a_numRegions) {
      continue;
    }

    // Its coverage: none, partly, several surface groups, or a group's name; and whether the rays found it.
    std::string coverage = row.m_text.substr(colon + 2U);

    const size_t note = coverage.find(" (");

    coverage = coverage.substr(0, note);

    const bool     found   = !row.m_spans.empty() && row.m_spans.front().m_action == Render::PanelAction::PickPiece;
    const uint32_t piece   = found ? row.m_spans.front().m_value : 0U;
    const bool     none    = coverage == "none";
    const bool     partly  = coverage == "partly";
    const uint32_t low     = first < other ? first : other;
    const uint32_t high    = first < other ? other : first;
    Boundary*      already = nullptr;

    for (Boundary& b : boundaries) {
      already = (b.m_first == low && b.m_second == high) ? &b : already;
    }

    if (already == nullptr) {
      Boundary b;

      b.m_first   = low;
      b.m_second  = high;
      b.m_words   = (low == 0U) ? names.region(high, false) + "'s outer surface"
                                : "contact: " + names.region(low, false) + " and " + names.region(high, false);
      b.m_group   = (none || partly) ? std::string() : coverage;
      b.m_covered = !none && !partly;
      b.m_piece   = piece;
      b.m_found   = found;

      boundaries.push_back(b);
    }
    else {
      // Pieces of one boundary in different groups, or some in none: the boundary is split.
      if (already->m_covered && (none || partly || coverage != already->m_group)) {
        already->m_covered = false;
        already->m_group   = (none || partly) ? std::string("partly") : std::string("several");
      }

      if (!already->m_found && found) {
        already->m_piece = piece;
        already->m_found = true;
      }
    }
  }

  // The list was hidden: shown, and read with the viewer's next frame (a_reading meanwhile).
  a_reading = hidden;

  if (hidden) {
    a_viewer.act(Render::PanelAction::ListPieces);
  }

  return boundaries;
}

// A swatch of a color in linear RGB, as the frame draws it, a text line high.
inline void
swatch(const char* a_id, const EBGeometry::Vec3T<double>& a_linear)
{
  const float size = ImGui::GetTextLineHeight();

  ImGui::ColorButton(a_id,
                     ImVec4(float(PanelsDetail::displayOf(a_linear[0])),
                            float(PanelsDetail::displayOf(a_linear[1])),
                            float(PanelsDetail::displayOf(a_linear[2])),
                            1.0F),
                     ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoPicker | ImGuiColorEditFlags_NoBorder,
                     ImVec2(size, size));
}

// The color the frame draws a key in with a coloring: its name's color if the model gives one, else the palette's.
template <class S>
EBGeometry::Vec3T<double>
keyColor(const EBGeometry::Render::Viewer<S>& a_viewer,
         const EBGeometry::RegionColoring     a_coloring,
         const uint32_t                       a_key)
{
  using namespace EBGeometry;

  Vec3T<double> color;

  if (!a_viewer.names().colorOf(a_coloring, a_key, color)) {
    const auto palette = Render::RenderDetail::palette<ShapePrecision<S>>(a_key);

    color = Vec3T<double>(double(palette[0]), double(palette[1]), double(palette[2]));
  }

  return color;
}

// A step's heading: its number and title, its state as a colored dot (done, to do, waiting for an earlier step) with a
// few words, and, given a_show, a toggle coloring the frame for the step.
enum class StepState
{
  Done,
  ToDo,
  Waiting
};

inline bool
stepHeading(const int          a_number,
            const char*        a_title,
            const StepState    a_state,
            const std::string& a_status,
            bool*              a_show,
            const char*        a_tip = "")
{
  // A wide gap between steps, so that each reads as its own block.
  ImGui::Dummy(ImVec2(1.0F, 1.5F * ImGui::GetFontSize()));

  const ImVec4 colors[3] = {ImVec4(0.35F, 0.75F, 0.40F, 1.0F),
                            ImVec4(0.95F, 0.65F, 0.20F, 1.0F),
                            ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled)};
  const ImVec4 color     = colors[int(a_state)];
  const float  font      = ImGui::GetFontSize();
  const ImVec2 at        = ImGui::GetCursorScreenPos();

  // The number in a circle, the color of its state.
  ImDrawList* list = ImGui::GetWindowDrawList();

  list->AddCircleFilled(
    ImVec2(at.x + 0.6F * font, at.y + 0.5F * ImGui::GetTextLineHeight()), 0.6F * font, ImGui::GetColorU32(color));

  const std::string number = std::to_string(a_number);
  const ImVec2      wide   = ImGui::CalcTextSize(number.c_str());

  list->AddText(ImVec2(at.x + 0.6F * font - 0.5F * wide.x, at.y),
                ImGui::GetColorU32(ImVec4(0.1F, 0.1F, 0.1F, 1.0F)),
                number.c_str());

  ImGui::Dummy(ImVec2(1.4F * font, ImGui::GetTextLineHeight()));
  ImGui::SameLine();
  ImGui::TextUnformatted(a_title);
  ImGui::SameLine();
  ImGui::TextColored(color, "%s", a_status.c_str());

  bool changed = false;

  // The toggle on a line of its own, under the title, so that a narrow pane does not overlap them.
  if (a_show != nullptr) {
    ImGui::Indent(1.4F * font + ImGui::GetStyle().ItemSpacing.x);
    ImGui::BeginDisabled(a_state == StepState::Waiting);

    // Each step's toggle has an ID of its own: they share their label.
    ImGui::PushID(a_number);

    changed = ImGui::Checkbox("Show in frame", a_show);

    ImGui::PopID();
    ImGui::EndDisabled();

    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal | ImGuiHoveredFlags_AllowWhenDisabled)) {
      ImGui::SetTooltip("%s", a_tip);
    }

    ImGui::Unindent(1.4F * font + ImGui::GetStyle().ItemSpacing.x);
  }

  ImGui::Separator();

  return changed;
}

// A surface group made, named, and picked to be added to: the piece a_piece picked and every surface between its two
// regions added (an interface: no click in the frame needed). The viewer's own prompt for the name is given a_name.
// Returns the group's index.
template <class S>
uint32_t
newGroup(EBGeometry::Render::Viewer<S>& a_viewer, const std::string& a_name)
{
  using namespace EBGeometry;

  a_viewer.act(Render::PanelAction::NewGroup);
  a_viewer.text(a_name);
  a_viewer.key(Render::Key::Enter, Render::Modifiers());

  return a_viewer.selection().m_currentGroup;
}

// A name for a boundary's condition: its two regions' names, as the model writes them, joined (left_outside).
inline std::string
conditionName(const std::string& a_first, const std::string& a_second)
{
  return validName(a_first + "_" + a_second);
}

// The Domain mode: the active domain made in four steps, each with its state. (1) Where it computes: each region, in a
// subdomain or not (made one with a click). (2) Its boundaries: each pair of regions with surfaces between them that
// the domain touches, in words ("left's outer surface", "contact: left and right"), with the condition (surface group)
// holding them, or a click to give them one, new or existing. (3) Its conditions: the surface groups, each with its
// values. (4) What is left to do. A click on a row shows it in the details, where it is named and given values. Each
// row's swatch is the color the frame draws it in when the step is shown in the frame. Picking surfaces in the frame
// to add them, for groups that are not one boundary each, is folded under the conditions.
template <class S>
void
domainPane(EBGeometry::Render::Viewer<S>&           a_viewer,
           const ModelPanes&                        a_model,
           Session&                                 a_session,
           DomainView&                              a_view,
           const std::function<void(const Build&)>& a_build)
{
  using namespace EBGeometry;

  const auto            selection = a_viewer.selection();
  const RegionNames&    names     = a_viewer.names();
  const DomainSetup&    setup     = a_viewer.setup();
  const RegionSettings& regions   = a_viewer.settings().m_regions;

  const auto group = [&names](const uint32_t a_group) { return names.surfaceGroup(a_group, false); };

  const uint32_t numGroups  = setup.getNumSurfaceGroups();
  const uint32_t numRegions = a_model.m_numRegions;
  const bool     haveGroup  = selection.m_currentGroup < numGroups;

  // A hint, grayed and wrapped at the pane's edge.
  const auto hint = [](const char* a_text) {
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("%s", a_text);
    ImGui::PopStyleColor();
  };

  // A region's name as the model writes it (the outside's is outside), or "" for one the scene does not list.
  const auto regionName = [&a_model](const uint32_t a_region) {
    return a_region == 0U                         ? std::string("outside")
           : a_region <= a_model.m_regions.size() ? a_model.m_regions[a_region - 1U].first
                                                  : std::string();
  };

  // A region's name for a new condition's: the model's, or region<n> for one the scene does not list.
  const auto named = [&regionName](const uint32_t a_region) {
    const std::string name = regionName(a_region);

    return name.empty() ? "region" + std::to_string(a_region) : name;
  };

  // The domain: its name (typed, while the model has none), or chosen among several.
  const uint32_t    numDomains = names.getNumDomains();
  const uint32_t    active     = names.getActiveDomain();
  const std::string domainName = active < numDomains ? names.domainName(active) : std::string();

  const DomainPanes* written = nullptr;

  for (const DomainPanes& domain : a_model.m_domains) {
    written = (domain.m_name == domainName) ? &domain : written;
  }

  // An owner's properties in words, as the model writes them ("" when it writes none).
  const auto propertiesOf = [written](const bool a_group, const std::string& a_name) {
    const PropertyOwner* owner =
      written == nullptr ? nullptr : DomainPanes::find(a_group ? written->m_groups : written->m_subdomains, a_name);

    return owner != nullptr ? owner->text() : std::string();
  };

  // A domain made here, selected once the model is read with it.
  if (!a_view.m_select.empty()) {
    for (uint32_t d = 0; d < numDomains; d++) {
      if (names.domainName(d) == a_view.m_select) {
        a_viewer.act(Render::PanelAction::SelectDomain, d);
        a_view.choose(DomainView::Kind::None, "");
        a_view.m_select.clear();
      }
    }
  }

  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted("Domain");
  ImGui::SameLine();

  // The domains in a combo, and a button making another beside it, always: a model with none shows a stub, the name
  // its first subdomain writes it under.
  const float plus = ImGui::GetFrameHeight();

  ImGui::SetNextItemWidth(-(plus + ImGui::GetStyle().ItemSpacing.x));

  if (numDomains > 0U) {
    std::vector<std::string> domains;

    for (uint32_t d = 0; d < numDomains; d++) {
      domains.push_back(names.domainName(d));
    }

    int chosen = int(active);

    if (PanelsDetail::combo("##domain", chosen, domains)) {
      a_viewer.act(Render::PanelAction::SelectDomain, uint32_t(chosen));

      a_view.choose(DomainView::Kind::None, "");
    }
  }
  else {
    const std::string stub = validName(a_session.m_newDomain) + " (not written yet)";

    if (ImGui::BeginCombo("##domain", stub.c_str())) {
      ImGui::Selectable(stub.c_str(), true);
      ImGui::EndCombo();
    }

    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
      ImGui::SetTooltip("The model has no domain yet: it is written under this name with its first subdomain (step "
                        "1), or named and made empty with +");
    }
  }

  // Another domain: another computation on the same model (electrostatics beside flow), with its own subdomains,
  // boundaries and conditions.
  {
    ImGui::SameLine();

    if (ImGui::Button("+##new domain", ImVec2(plus, 0.0F))) {
      a_view.m_newDomain = numDomains > 0U ? "domain" + std::to_string(numDomains + 1U) : a_session.m_newDomain;

      ImGui::OpenPopup("new domain");
    }

    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
      ImGui::SetTooltip("Another domain: another computation on the same model (electrostatics, flow, heat), with "
                        "its own subdomains, boundaries and conditions");
    }

    if (ImGui::BeginPopup("new domain")) {
      ImGui::TextUnformatted("A new domain");
      hint("Another computation on the same model, e.g. electrostatics or flow. The combo above switches between "
           "them; each has its own four steps.");

      if (ImGui::IsWindowAppearing()) {
        ImGui::SetKeyboardFocusHere();
      }

      ImGui::SetNextItemWidth(16.0F * ImGui::GetFontSize());

      const bool entered =
        PanelsDetail::inputString("##domain name", a_view.m_newDomain, ImGuiInputTextFlags_EnterReturnsTrue);

      const std::string name  = validName(a_view.m_newDomain);
      bool              taken = false;

      for (uint32_t d = 0; d < numDomains; d++) {
        taken = taken || names.domainName(d) == name;
      }

      if (taken) {
        ImGui::TextColored(ImVec4(0.95F, 0.65F, 0.20F, 1.0F), "The model has a domain '%s'", name.c_str());
      }

      ImGui::BeginDisabled(name.empty() || taken);

      if ((ImGui::Button("Make") || entered) && !name.empty() && !taken) {
        Build build;

        build.m_action = Build::Action::AddDomain;
        build.m_name   = name;

        a_build(build);

        a_view.m_select = name;

        ImGui::CloseCurrentPopup();
      }

      ImGui::EndDisabled();
      ImGui::SameLine();

      if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
      }

      ImGui::EndPopup();
    }
  }

  hint("What one computation runs on: where it computes, its boundaries, and the conditions on them.");

  // The domain an edit of its subdomains goes into: the active one, or the one a model with none is given.
  const std::string domainOfEdits = numDomains > 0U ? domainName : a_session.m_newDomain;

  // A step's toggle turned on: the others off, and nothing chosen, so that the frame shows the step.
  const auto shown = [&a_view](const int a_step, const bool a_on) {
    if (a_on) {
      a_view.m_showRegions    = a_step == 1;
      a_view.m_showBoundaries = a_step == 2;
      a_view.m_showConditions = a_step == 3;

      a_view.choose(DomainView::Kind::None, "");
    }
  };

  // (1) Where it computes: the object's regions (the outside first), each in a subdomain or not.
  uint32_t computed = 0;

  for (uint32_t k = 1; k < numRegions; k++) {
    computed += setup.computesIn(k) ? 1U : 0U;
  }

  if (stepHeading(1,
                  "Where it computes",
                  computed > 0U ? StepState::Done : StepState::ToDo,
                  computed > 0U ? std::to_string(computed) + " of " + std::to_string(numRegions - 1U) + " regions"
                                : std::string("no region yet"),
                  &a_view.m_showRegions,
                  "Highlight the regions it computes in, the rest faded")) {
    shown(1, a_view.m_showRegions);
  }

  if (computed == 0U) {
    hint("A subdomain is a region (or several) the computation runs in. Make one for each region it computes in.");
  }

  for (uint32_t k = 0; k < numRegions; k++) {
    const std::string name      = regionName(k);
    const uint32_t    subdomain = setup.subdomainOf(k);
    const bool        in        = subdomain != Subdomains::None;

    // The outside is listed only when it is computed in (a flow around an object).
    if (k == 0U && !in) {
      continue;
    }

    ImGui::PushID(int(k));

    // The region's color as the Regions mode shows it: its own, else its material's (the palette's by material).
    const uint32_t material = names.materialOf(k);
    Vec3T<double>  color;

    if (!names.colorOf(RegionColoring::Region, k, color)) {
      color = material != RegionNames::None ? keyColor(a_viewer, RegionColoring::Material, material)
                                            : keyColor(a_viewer, RegionColoring::Region, k);
    }

    swatch("##region", color);
    ImGui::SameLine();

    const std::string label =
      names.region(k, false) + (in ? "   subdomain " + names.subdomain(subdomain, false) : std::string());
    const bool chosen =
      in && a_view.m_kind == DomainView::Kind::Subdomain && a_view.m_name == names.subdomain(subdomain, false);

    if (in) {
      if (ImGui::Selectable(label.c_str(), chosen)) {
        a_view.toggle(DomainView::Kind::Subdomain, names.subdomain(subdomain, false));
      }
    }
    else {
      // Not computed in: its name grayed, and the button that makes it a subdomain.
      ImGui::TextDisabled("%s", names.region(k, false).c_str());

      if (!name.empty()) {
        ImGui::SameLine();

        if (ImGui::SmallButton("+ Compute here")) {
          Build build;

          build.m_action = Build::Action::AddSubdomain;
          build.m_group  = domainOfEdits;
          build.m_name   = name;
          build.m_value  = name;

          a_build(build);
          a_view.choose(DomainView::Kind::Subdomain, name);
        }

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
          ImGui::SetTooltip("A subdomain of this region, named after it, in domain %s", domainOfEdits.c_str());
        }
      }
    }

    ImGui::PopID();
  }

  // (2) Its boundaries: the surfaces between two regions, at least one of them computed in.
  uint32_t                    unlisted   = 0;
  bool                        reading    = false;
  const std::vector<Boundary> boundaries = boundariesOf(a_viewer, numRegions, unlisted, reading);

  uint32_t open = 0;

  for (const Boundary& b : boundaries) {
    open += b.m_covered ? 0U : 1U;
  }

  const StepState   boundariesState  = computed == 0U                 ? StepState::Waiting
                                       : open == 0U && unlisted == 0U ? StepState::Done
                                                                      : StepState::ToDo;
  const std::string boundariesStatus = computed == 0U  ? std::string("after step 1")
                                       : open > 0U     ? std::to_string(open) + " without a condition"
                                       : unlisted > 0U ? std::to_string(unlisted) + " pieces not listed"
                                                       : std::string("each has a condition");

  if (stepHeading(2,
                  "Its boundaries",
                  boundariesState,
                  boundariesStatus,
                  &a_view.m_showBoundaries,
                  "Color the boundaries as the swatches here, the other surfaces faded")) {
    shown(2, a_view.m_showBoundaries);
  }

  if (computed == 0U) {
    hint("Its boundaries are the surfaces of the regions it computes in: they show once it computes somewhere.");
  }
  else {
    hint("Each surface where the computation meets something else, and the condition on it.");

    for (std::size_t i = 0; i < boundaries.size(); i++) {
      const Boundary& b = boundaries[i];

      ImGui::PushID(int(2000U + i));

      swatch("##boundary",
             keyColor(a_viewer, RegionColoring::Interface, RegionSettings::interfaceKey(b.m_first, b.m_second)));
      ImGui::SameLine();

      const bool chosen =
        a_view.m_kind == DomainView::Kind::Boundary && a_view.m_first == b.m_first && a_view.m_second == b.m_second;
      if (ImGui::Selectable(b.m_words.c_str(), chosen, ImGuiSelectableFlags_AllowOverlap)) {
        a_view.toggle(DomainView::Kind::Boundary, b.m_words);
        a_view.m_first  = b.m_first;
        a_view.m_second = b.m_second;
        a_view.m_piece  = b.m_piece;
        a_view.m_found  = b.m_found;
      }

      if (b.m_covered) {
        ImGui::Indent();
        ImGui::TextDisabled("condition: %s", b.m_group.c_str());
        ImGui::Unindent();
      }
      else {
        ImGui::Indent();

        if (!b.m_group.empty()) {
          ImGui::TextColored(ImVec4(0.95F, 0.65F, 0.20F, 1.0F), "split: %s of it in a condition", b.m_group.c_str());
        }

        if (b.m_found) {
          if (ImGui::SmallButton("+ New condition")) {
            a_viewer.act(Render::PanelAction::PickPiece, b.m_piece);

            const uint32_t made = newGroup(a_viewer,
                                           b.m_first == 0U ? conditionName(named(b.m_second), "outer")
                                                           : conditionName(named(b.m_first), named(b.m_second)));

            a_viewer.act(Render::PanelAction::AddInterface);
            a_view.choose(DomainView::Kind::Group, group(made));
          }

          if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
            ImGui::SetTooltip("A condition (surface group) of its own for these surfaces, named after the two regions; "
                              "give it values in the details");
          }

          if (numGroups > 0U) {
            ImGui::SameLine();
            ImGui::SetNextItemWidth(10.0F * ImGui::GetFontSize());

            if (ImGui::BeginCombo("##add to", "Add to ...")) {
              for (uint32_t g = 0; g < numGroups; g++) {
                if (ImGui::Selectable(group(g).c_str())) {
                  a_viewer.act(Render::PanelAction::CurrentGroup, g);
                  a_viewer.act(Render::PanelAction::PickPiece, b.m_piece);
                  a_viewer.act(Render::PanelAction::AddInterface);
                }
              }

              ImGui::EndCombo();
            }
          }
        }
        else {
          hint("possible, but not found by the rays: not seen in the object");
        }

        ImGui::Unindent();
      }

      ImGui::PopID();
    }

    if (boundaries.empty() && unlisted == 0U) {
      hint(reading ? "Reading them..." : "None found yet.");
    }

    if (unlisted > 0U) {
      const std::string more = std::to_string(unlisted) +
                               " more pieces of surface are not listed here, so their boundaries are not either: "
                               "ebgstudio check --all-domains tells whether each has a condition.";

      hint(more.c_str());
    }
  }

  // (3) Its conditions: the surface groups, each with its values; what changes them is done once they are drawn.
  std::vector<std::pair<Render::PanelAction, uint32_t>> later;

  const StepState conditionsState =
    numGroups == 0U ? (computed == 0U ? StepState::Waiting : StepState::ToDo) : StepState::Done;
  const std::string conditionsStatus = numGroups == 0U
                                         ? std::string("none yet")
                                         : std::to_string(numGroups) + (numGroups == 1U ? " condition" : " conditions");

  if (stepHeading(3,
                  "Its conditions",
                  conditionsState,
                  conditionsStatus,
                  &a_view.m_showConditions,
                  "Color the conditions' surfaces as the swatches here, the other surfaces faded")) {
    shown(3, a_view.m_showConditions);
  }

  hint("A condition (a surface group) names surfaces and carries the values a solver reads on them: click one to "
       "name it and give it values in the details.");

  for (uint32_t g = 0; g < numGroups; g++) {
    ImGui::PushID(int(3000U + g));

    swatch("##group", keyColor(a_viewer, RegionColoring::SurfaceGroup, g));
    ImGui::SameLine();

    const bool        chosen     = a_view.m_kind == DomainView::Kind::Group && a_view.m_name == group(g);
    const std::string properties = propertiesOf(true, group(g));
    const char*       state      = regions.isSurfaceGroupHidden(g)        ? "  (hidden)"
                                   : regions.isSurfaceGroupSeenThrough(g) ? "  (faded)"
                                                                          : "";

    if (ImGui::Selectable((group(g) + state).c_str(), chosen)) {
      a_view.toggle(DomainView::Kind::Group, group(g));

      if (g != selection.m_currentGroup) {
        a_viewer.act(Render::PanelAction::CurrentGroup, g);
      }
    }

    if (ImGui::BeginPopupContextItem("group menu")) {
      if (ImGui::MenuItem("Copy")) {
        later.emplace_back(Render::PanelAction::CopyGroup, g);
      }

      if (ImGui::MenuItem("Delete")) {
        later.emplace_back(Render::PanelAction::DeleteGroup, g);
      }

      ImGui::EndPopup();
    }

    ImGui::Indent();
    hint(properties.empty() ? "no values yet" : properties.c_str());
    ImGui::Unindent();
    ImGui::PopID();
  }

  for (const auto& [action, index] : later) {
    a_viewer.act(action, index);
  }

  // Groups made by pointing at surfaces in the frame (a group that is not one boundary).
  const bool picking =
    ImGui::TreeNodeEx("by picking", ImGuiTreeNodeFlags_SpanAvailWidth, "Add surfaces by picking them in the frame");

  if (picking) {
    if (ImGui::SmallButton("+ New condition")) {
      const uint32_t made = newGroup(a_viewer, "condition" + std::to_string(numGroups + 1U));

      a_view.choose(DomainView::Kind::Group, group(made));
    }

    if (!haveGroup) {
      hint("Click surfaces in the model to pick them; make a condition to add them to.");
    }
    else {

      if (selection.m_pieces.empty()) {
        hint("Click a surface in the model to pick it (Ctrl + click picks several; ] and [ step the last out to the "
             "levels above it and back)");
      }
      else {
        ImGui::Text("Picked: %zu", selection.m_pieces.size());

        for (std::size_t i = 0; i < selection.m_pieces.size(); i++) {
          const SurfaceRef<ShapePrecision<S>>& piece = selection.m_pieces[i].m_piece;

          ImGui::PushID("picked");
          ImGui::PushID(int(i));

          if (ImGui::SmallButton("x")) {
            a_viewer.act(Render::PanelAction::Unpick, uint32_t(i));
          }

          ImGui::SameLine();

          if (selection.m_pickRegions) {
            ImGui::TextWrapped(
              "%s", (names.region(selection.m_pieces[i].m_selector.m_regionA, false) + ", all its surfaces").c_str());
          }
          else {
            ImGui::TextWrapped("%s, part %u, between %s and %s",
                               names.surface(piece.m_surface, false).c_str(),
                               piece.m_part,
                               names.region(piece.m_ownerRegion, false).c_str(),
                               names.region(piece.m_neighborRegion, false).c_str());
          }

          ImGui::PopID();
          ImGui::PopID();
        }

        // What of it is added: the choice is kept between picks.
        static int way = 0;

        const std::vector<std::string> ways{
          "What is picked", "All its parts", "Whole surfaces", "Their regions", "The interfaces"};
        const Render::PanelAction actions[] = {Render::PanelAction::AddPicked,
                                               Render::PanelAction::AddPiece,
                                               Render::PanelAction::AddSurface,
                                               Render::PanelAction::AddRegion,
                                               Render::PanelAction::AddInterface};

        if (ImGui::Button("Add")) {
          a_viewer.act(actions[way]);
        }

        ImGui::SameLine();
        ImGui::SetNextItemWidth(ImGui::CalcTextSize("The interfaces").x + 2.0F * ImGui::GetFrameHeight());
        PanelsDetail::combo("##way", way, ways);
        ImGui::SameLine();
        ImGui::Text("to %s", group(selection.m_currentGroup).c_str());

        if (ImGui::SmallButton(("Remove them from " + group(selection.m_currentGroup)).c_str())) {
          a_viewer.act(Render::PanelAction::RemovePiece);
        }

        ImGui::SameLine();

        if (ImGui::SmallButton("Pick nothing")) {
          a_viewer.act(Render::PanelAction::UnpickAll);
        }
      }

      if (ImGui::SmallButton(("Add every surface in no group to " + group(selection.m_currentGroup)).c_str())) {
        a_viewer.act(Render::PanelAction::AddRest);
      }
    }

    ImGui::TreePop();
  }

  // What the frame shows: the row chosen, highlighted with every other surface faded (a boundary shown alone: the
  // viewer highlights no single interface), else the step shown, else nothing of the Domain mode's. Picking surfaces
  // shows the picked ones instead.
  {
    uint64_t all      = 0U;
    uint64_t computes = 0U;

    for (uint32_t k = 0; k < numRegions && k < 64U; k++) {
      all |= uint64_t(1) << k;
      computes |= (setup.subdomainOf(k) != Subdomains::None) ? (uint64_t(1) << k) : uint64_t(0);
    }

    DomainLook look;

    look.m_on = !picking;

    if (a_view.m_kind == DomainView::Kind::Subdomain) {
      uint64_t mask = 0U;

      for (uint32_t k = 0; k < numRegions && k < 64U; k++) {
        const uint32_t s = setup.subdomainOf(k);

        mask |=
          (s != Subdomains::None && names.subdomain(s, false) == a_view.m_name) ? (uint64_t(1) << k) : uint64_t(0);
      }

      look.m_regions = mask;
      look.m_through = all;
    }
    else if (a_view.m_kind == DomainView::Kind::Group) {
      for (uint32_t g = 0; g < numGroups; g++) {
        look.m_group = group(g) == a_view.m_name ? g : look.m_group;
      }

      look.m_keepColoring = false;
      look.m_coloring     = RegionColoring::SurfaceGroup;
      look.m_through      = all;
    }
    else if (a_view.m_kind == DomainView::Kind::Boundary) {
      look.m_keepColoring = false;
      look.m_coloring     = RegionColoring::Interface;
      look.m_only         = RegionSettings::interfaceKey(a_view.m_first, a_view.m_second);
    }
    else if (a_view.m_showRegions) {
      look.m_regions = computes;
      look.m_through = all;
    }
    else if (a_view.m_showBoundaries || a_view.m_showConditions) {
      look.m_keepColoring = false;
      look.m_coloring     = a_view.m_showBoundaries ? RegionColoring::Interface : RegionColoring::SurfaceGroup;
      look.m_through      = all & ~computes;
    }
    else {
      look.m_on = false;
    }

    domainLook(a_viewer, a_view, look);
  }

  // Starting over, after a warning: the conditions taken out, or the subdomains too.
  if (numDomains > 0U && (numGroups > 0U || computed > 0U)) {
    ImGui::Spacing();

    if (ImGui::SmallButton("Reset...")) {
      ImGui::OpenPopup("Reset the domain");
    }

    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
      ImGui::SetTooltip("Take out this domain's conditions, or everything in it, to start over");
    }

    ImGui::SetNextWindowSize(ImVec2(26.0F * ImGui::GetFontSize(), 0.0F));

    if (ImGui::BeginPopupModal("Reset the domain", nullptr, ImGuiWindowFlags_NoResize)) {
      ImGui::TextWrapped("Reset the domain '%s'?", domainName.c_str());
      ImGui::Spacing();
      ImGui::TextColored(ImVec4(0.95F, 0.65F, 0.20F, 1.0F),
                         "Its conditions are taken out of the model's text, with "
                         "their values.");
      ImGui::TextWrapped("With everything, its subdomains go too (and their values), leaving the domain empty. Edit > "
                         "Undo (Ctrl+Z) brings them back.");
      ImGui::Spacing();

      const auto reset = [&](const bool a_all) {
        Build build;

        build.m_action = Build::Action::ResetDomain;
        build.m_group  = domainName;
        build.m_value  = a_all ? "all" : "";

        a_build(build);

        a_view.choose(DomainView::Kind::None, "");

        ImGui::CloseCurrentPopup();
      };

      if (ImGui::Button("Reset the conditions")) {
        reset(false);
      }

      ImGui::SameLine();

      if (ImGui::Button("Reset everything")) {
        reset(true);
      }

      ImGui::SameLine();

      if (ImGui::Button("Cancel") || ImGui::IsKeyPressed(ImGuiKey_Escape)) {
        ImGui::CloseCurrentPopup();
      }

      ImGui::EndPopup();
    }
  }

  // (4) What is left to do.
  const bool        complete = computed > 0U && open == 0U && unlisted == 0U && !boundaries.empty();
  const std::string left     = computed == 0U ? std::string("make a subdomain (step 1)")
                               : open > 0U    ? std::to_string(open) + " boundaries without a condition (step 2)"
                               : unlisted > 0U
                                 ? std::to_string(unlisted) + " pieces of surface not listed (ebgstudio check tells)"
                                 : std::string();

  stepHeading(4, "Check", complete ? StepState::Done : StepState::ToDo, complete ? "complete" : "not yet", nullptr);

  if (complete) {
    hint("Every boundary of the regions it computes in has a condition. File > Save writes it; ebgstudio check "
         "confirms it.");
  }
  else {
    ImGui::TextWrapped("Left to do: %s", left.empty() ? "find the boundaries (none found yet)" : left.c_str());
  }

  // Couplings, when the model has any: domains joined.
  if (!a_model.m_couplings.empty() &&
      ImGui::TreeNodeEx(
        "couplings", ImGuiTreeNodeFlags_SpanAvailWidth, "Couplings (%zu)", a_model.m_couplings.size())) {
    for (const std::string& coupling : a_model.m_couplings) {
      ImGui::Bullet();
      ImGui::TextWrapped("%s", coupling.c_str());
    }

    ImGui::TreePop();
  }
}

// The words the studio uses, each explained in a sentence or two, in the order a model is made: the glossary of the
// Help menu. The same words, with more about each, are in the user guide's glossary.
inline void
glossaryPane()
{
  struct Term
  {
    const char* m_word;
    const char* m_meaning;
  };

  struct Section
  {
    const char*       m_title;
    std::vector<Term> m_terms;
  };

  static const std::vector<Section> sections{
    {"The model",
     {{"Model", "The .ebg file, and the files it includes: its geometry (the object), and what is computed on it."},
      {"Parameter", "A value of the model that can be changed without editing its shapes: a radius, a length."},
      {"Shape", "A sphere, a box, a mesh read from a file, ...: the building blocks of the object."},
      {"Body", "One shape or combination standing on its own in the scene; a click in Create picks one."},
      {"CSG tree", "How the object is made: shapes combined (union, difference, ...) and changed (moved, rounded)."}}},
    {"Regions",
     {{"Region",
       "One part of an object made of several (an overlay): the steel of a nozzle, the water in it. Every point is in "
       "exactly one region; later regions lie on top of earlier ones where they overlap."},
      {"Outside", "Region 0: the space beyond every shape of the object."},
      {"Material",
       "What a region is made of: a name (steel), with properties such as a conductivity. Two regions of one material "
       "are still two regions."}}},
    {"Surfaces",
     {{"Surface", "A shape's surface: a sphere's, a cylinder's, a mesh's."},
      {"Part", "A piece of one shape's surface that the shape tells apart: a box's faces, a cylinder's side and caps."},
      {"Label",
       "A name given to a surface or to one of its parts (inlet), so that a condition can select it by name, "
       "label(\"inlet\"). The Labels mode makes them: click a surface, then name it or the face clicked."},
      {"Piece",
       "A surface between two given regions: the part of the nozzle's wall between the steel and the water. It is what "
       "a click picks, and what a surface group holds."}}},
    {"The domain",
     {{"Domain",
       "What one computation runs on: its subdomains (where it computes) and its surface groups (the conditions on "
       "their surfaces). A model can have several, one per computation (a flow, the heat in the walls)."},
      {"Subdomain",
       "A set of regions a domain computes in, with properties of its own: the fluid, made of the water region. A "
       "region in no subdomain is excluded: the domain does not compute there."},
      {"Surface group",
       "A set of surfaces a domain gives one condition: an inlet, an outlet, a wall. A solver reads each group with "
       "its properties (velocity = ...). The Domain mode calls it a condition."},
      {"Boundary",
       "The surfaces between two regions, at least one of them computed in: a region's outer surface (it and the "
       "outside), or the contact between two regions. The Domain mode lists each, with its condition."},
      {"Entry",
       "One line of what a surface group holds: a label, the surfaces between two regions or materials, a piece, or "
       "the remaining surfaces (those no other entry holds)."},
      {"Current group",
       "The condition (surface group) what is picked is added to: the one clicked last in the Domain mode."},
      {"Check",
       "The Domain mode's last step: what the domain still lacks, the regions in no subdomain and the boundaries with "
       "no condition."},
      {"Coupling", "Two domains joined where they share a subdomain or a surface group (heat passing into a flow)."},
      {"Properties",
       "The keys and values a material, subdomain, surface group or coupling carries; their meaning is the solver's."}}},
    {"Picking",
     {{"Pick",
       "Choose what the model shows under the pointer. What a click picks follows the mode (a body in Create, a region in "
       "Regions, a surface in Labels, a piece in Domain); a right click in the frame picks something else there. Ctrl + click "
       "picks several."}}}};

  const ImGuiTableFlags flags = ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_SizingFixedFit;

  for (const Section& section : sections) {
    PanelsDetail::heading(section.m_title);

    if (ImGui::BeginTable(section.m_title, 2, flags)) {
      ImGui::TableSetupColumn("word", ImGuiTableColumnFlags_WidthFixed, 9.0F * ImGui::GetFontSize());
      ImGui::TableSetupColumn("meaning", ImGuiTableColumnFlags_WidthStretch);

      for (const Term& term : section.m_terms) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(term.m_word);
        ImGui::TableNextColumn();
        ImGui::TextWrapped("%s", term.m_meaning);
      }

      ImGui::EndTable();
    }
  }
}

// The key menus, as the viewer lists them.
template <class S>
void
keysPane(const EBGeometry::Render::Viewer<S>& a_viewer)
{
  using namespace EBGeometry;

  for (const Render::KeyGroup& group : a_viewer.menus()) {
    if (!PanelsDetail::section(group.m_title)) {
      continue;
    }

    for (const Render::KeyHelp& key : group.m_keys) {
      if (key.m_keys == nullptr) {
        PanelsDetail::heading(key.m_what);
      }
      else {
        ImGui::BulletText("%s: %s", key.m_keys, key.m_what);
      }
    }
  }
}

} // namespace Studio

#endif

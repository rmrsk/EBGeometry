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
#include <cstdint>
#include <string>
#include <vector>

#include "imgui.h"

#include "EBGeometry.hpp"

namespace Studio {

// No node.
constexpr uint32_t NoNode = EBGeometry::ExprIndex<float>::None;

// A node of the model's CSG tree, as the pane lists it: its parent (ExprIndex's numbering), what it does, the names
// the model's text gives it and where it is written (the file as the model names it, its bytes and first line; line 0
// for nowhere).
struct TreeNode
{
  uint32_t    m_parent = NoNode;
  std::string m_operation;
  std::string m_names;
  std::string m_file;
  uint32_t    m_begin       = 0;
  uint32_t    m_end         = 0;
  uint32_t    m_line        = 0;
  uint32_t    m_numSurfaces = 0;
};

// What the window shows of a model besides the viewer: its file's name (the window's title), its CSG tree, the text files it is read from (the meshes are
// left out), and its number of regions.
struct ModelPanes
{
  std::string              m_name;
  std::vector<TreeNode>    m_tree;
  std::vector<std::string> m_files;
  uint32_t                 m_numRegions = 0;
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

// A combo over a list of names; true when another was chosen.
inline bool
combo(const char* a_label, int& a_index, const std::vector<std::string>& a_names)
{
  bool chosen = false;

  if (ImGui::BeginCombo(a_label, (a_index >= 0 && a_index < int(a_names.size())) ? a_names[a_index].c_str() : "")) {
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
// when another was chosen.
template <class S>
bool
colorBy(EBGeometry::Render::Settings<EBGeometry::ShapePrecision<S>>& settings)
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

    if (combo("Color by", coloring, names)) {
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

    if (combo("Color by", coloring, {"One color", "Object", "Normal"})) {
      settings.m_colorBy = static_cast<Render::ColorBy>(coloring);
      return true;
    }
  }

  return false;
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
  Render::Camera<T>   camera   = a_viewer.camera();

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
  }

  int rays = static_cast<int>(settings.m_supersampling);

  if (ImGui::SliderInt("Rays per pixel (side)", &rays, 1, 8)) {
    settings.m_supersampling = static_cast<uint32_t>(rays);
    changed                  = true;
  }

  if (PanelsDetail::section("Light")) {
    changed = ImGui::Checkbox("Light follows the camera", &settings.m_lightFromCamera) || changed;
    changed = PanelsDetail::slider("Key light", settings.m_lightIntensity, 0.0F, 3.0F) || changed;
    changed = PanelsDetail::slider("Ambient", settings.m_ambient, 0.0F, 1.5F) || changed;
    changed = PanelsDetail::slider("Fill light", settings.m_fillIntensity, 0.0F, 1.5F) || changed;
    changed = PanelsDetail::slider("Highlights", settings.m_specular, 0.0F, 1.5F) || changed;
    changed = PanelsDetail::slider("Tightness", settings.m_shininess, 2.0F, 512.0F, "%.0f") || changed;
  }

  if (changed) {
    a_viewer.setSettings(settings);
  }

  if (PanelsDetail::section("Camera")) {
    // Where it is and what it looks at, typed or dragged: the eye and the target (the camera looking from one to the
    // other), or the angles and the distance around the target.
    Vec3T<T> eye    = camera.eye();
    Vec3T<T> target = camera.m_target;

    const bool placed = PanelsDetail::vector("Eye", eye) | PanelsDetail::vector("Target", target);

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
    moved = PanelsDetail::drag("Near clip", camera.m_nearClip, 0.01F) || moved;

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
  }

  // The device, when there is one.
  bool device = a_viewer.onDevice();

  if (ImGui::Checkbox("Render on the GPU (G)", &device)) {
    a_viewer.key(Render::Key::G, Render::Modifiers());
  }
}

// The section plane: where, which side, the other side drawn, the lines of equal distance, the fills.
template <class S>
void
sectionPane(EBGeometry::Render::Viewer<S>& a_viewer)
{
  using namespace EBGeometry;
  using T       = ShapePrecision<S>;
  using Section = Render::SectionState<T>;

  Section section = a_viewer.section();

  bool moved = false;

  int plane = static_cast<int>(section.m_plane);

  if (PanelsDetail::combo("Plane", plane, {"Off", "As given", "Across x", "Across y", "Across z"})) {
    section.m_plane = static_cast<typename Section::Plane>(plane);
    moved           = true;
  }

  if (section.m_plane != Section::Plane::Off) {
    moved = PanelsDetail::drag("Offset", section.m_offset, 0.005F) || moved;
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
    Render::Settings<T> settings = a_viewer.settings();

    bool changed = PanelsDetail::slider("Sheet opacity", settings.m_sheetOpacity, 0.0F, 1.0F);

    changed = PanelsDetail::slider("Cut face opacity", settings.m_cutOpacity, 0.0F, 1.0F) || changed;
    changed = PanelsDetail::slider("Fill", settings.m_sectionFill, 0.0F, 1.0F) || changed;
    changed = PanelsDetail::slider("Contour width", settings.m_contourWidth, 0.0F, 10.0F, "%.1f px") || changed;
    changed = ImGui::Checkbox("Fill outside the shape", &settings.m_sectionFillOutside) || changed;

    if (changed) {
      a_viewer.setSettings(settings);
    }

    if (ImGui::Button("Slice view (Z)")) {
      a_viewer.key(Render::Key::Z, Render::Modifiers());
    }

    ImGui::SameLine();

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
  }
  else if (ImGui::Button("Slice view (Z)")) {
    a_viewer.key(Render::Key::Z, Render::Modifiers());
  }
}

// The regions and materials of a view of regions: the active domain, each region shown, translucent or hidden, with its
// material and color, a highlight of its surfaces; the exploded view.
template <class S>
void
regionsPane(EBGeometry::Render::Viewer<S>& a_viewer, const uint32_t a_numRegions)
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

  // The exploded view: on or off, more or less.
  if (ImGui::Button("Exploded view (Ctrl + E)")) {
    a_viewer.act(Render::PanelAction::Explode);
  }

  ImGui::SameLine();

  if (ImGui::SmallButton("-")) {
    a_viewer.act(Render::PanelAction::ExplodeLess);
  }

  ImGui::SameLine();

  if (ImGui::SmallButton("+")) {
    a_viewer.act(Render::PanelAction::ExplodeMore);
  }

  // The regions: up to 64 can be hidden or made translucent (the settings' masks).
  Render::Settings<T> settings = a_viewer.settings();
  RegionSettings&     regions  = settings.m_regions;

  bool changed = false;

  const ImGuiTableFlags flags =
    ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_ScrollY | ImGuiTableFlags_SizingFixedFit;

  if (ImGui::BeginTable("regions", 5, flags, ImVec2(0.0F, 0.0F))) {
    ImGui::TableSetupColumn("");
    ImGui::TableSetupColumn("Shown");
    ImGui::TableSetupColumn("Translucent");
    ImGui::TableSetupColumn("Region", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("Material");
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

      ImGui::ColorButton(
        "##color", ImVec4(float(color[0]), float(color[1]), float(color[2]), 1.0F), ImGuiColorEditFlags_NoTooltip);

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

      if (ImGui::Selectable(names.region(k).c_str(), lit)) {
        a_viewer.act(Render::PanelAction::HighlightRegion, k);
      }

      ImGui::TableNextColumn();

      const uint32_t material = names.materialOf(k);

      ImGui::TextUnformatted((material != RegionNames::None) ? names.material(material, false).c_str() : "");

      ImGui::PopID();
    }

    ImGui::EndTable();
  }

  if (changed) {
    a_viewer.setSettings(settings);
  }
}

// The model's CSG tree: each node of the object, what it does, the names its text gives it and where it is written. The
// selected node is marked; a_reveal opens the path to it and scrolls to it. Returns the node clicked, NoNode for none.
inline uint32_t
treePane(const std::vector<TreeNode>& a_tree, const uint32_t a_selected, const bool a_reveal)
{
  if (a_tree.empty()) {
    ImGui::TextDisabled("No tree");

    return NoNode;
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

  uint32_t clicked = NoNode;

  const auto draw = [&](const auto& a_self, const uint32_t a_node) -> void {
    const TreeNode& node  = a_tree[a_node];
    std::string     label = node.m_operation;

    if (!node.m_names.empty()) {
      label += "  " + node.m_names;
    }

    ImGuiTreeNodeFlags flags =
      ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_SpanAvailWidth;

    if (children[a_node].empty()) {
      flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    }

    if (a_node == a_selected) {
      flags |= ImGuiTreeNodeFlags_Selected;
    }

    if (onPath[a_node]) {
      ImGui::SetNextItemOpen(true, ImGuiCond_Always);
    }

    const bool open =
      ImGui::TreeNodeEx(reinterpret_cast<void*>(static_cast<intptr_t>(a_node)), flags, "%s", label.c_str());

    if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen()) {
      clicked = a_node;
    }

    if (a_reveal && a_node == a_selected) {
      ImGui::SetScrollHereY(0.5F);
    }

    if (ImGui::IsItemHovered()) {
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

  return clicked;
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
pickingPane(EBGeometry::Render::Viewer<S>& a_viewer, const std::vector<std::string>& a_leaveOut = {})
{
  using namespace EBGeometry;

  const std::vector<Render::PanelRow> rows = a_viewer.panel();

  // The sections left out (by their headings' first words): a heading is a line that does not start with a space.
  bool leftOut = false;

  for (std::size_t r = 0; r < rows.size(); r++) {
    const Render::PanelRow& row = rows[r];

    if (!row.m_text.empty() && row.m_text.front() != ' ') {
      leftOut = false;

      for (const std::string& heading : a_leaveOut) {
        leftOut = leftOut || row.m_text.rfind(heading, 0) == 0;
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

// The surface groups of the active domain, and what goes into them: what a click picks (a part of a surface, or a
// region), what is picked and the ways to add it to the current group, the groups with their selectors, the coloring,
// the regions (as in the Regions tab), and the rest of the viewer's panel (the domains, the probe, the pieces).
template <class S>
void
surfaceGroupsPane(EBGeometry::Render::Viewer<S>& a_viewer, const uint32_t a_numRegions)
{
  using namespace EBGeometry;

  const auto         selection = a_viewer.selection();
  const RegionNames& names     = a_viewer.names();
  const DomainSetup& setup     = a_viewer.setup();

  const auto group = [&names](const uint32_t a_group) { return names.surfaceGroup(a_group, false); };

  // What a click picks.
  ImGui::SeparatorText("Pick");

  int mode = selection.m_pickRegions ? 1 : 0;

  if (PanelsDetail::combo("A click picks", mode, {"The part of a surface clicked", "The region clicked"})) {
    a_viewer.act(Render::PanelAction::PickMode, uint32_t(mode));
  }

  ImGui::TextDisabled("Ctrl + click picks several; ] and [ step the last out to the levels above it and back");

  // What is picked, and the ways to add it to the current group.
  if (selection.m_pieces.empty()) {
    ImGui::TextDisabled("Nothing picked: click a surface");
  }
  else {
    const ImGuiTableFlags flags =
      ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingFixedFit;

    if (ImGui::BeginTable("picked", 2, flags)) {
      ImGui::TableSetupColumn("Picked", ImGuiTableColumnFlags_WidthStretch);
      ImGui::TableSetupColumn("");
      ImGui::TableHeadersRow();

      for (std::size_t i = 0; i < selection.m_pieces.size(); i++) {
        const SurfaceRef<ShapePrecision<S>>& piece = selection.m_pieces[i].m_piece;

        ImGui::PushID(int(i));
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        if (selection.m_pickRegions) {
          ImGui::TextUnformatted(
            (names.region(selection.m_pieces[i].m_selector.m_regionA, false) + ", all its surfaces").c_str());
        }
        else {
          ImGui::Text("%s, part %u, between %s and %s",
                      names.surface(piece.m_surface, false).c_str(),
                      piece.m_part,
                      names.region(piece.m_ownerRegion, false).c_str(),
                      names.region(piece.m_neighborRegion, false).c_str());
        }

        ImGui::TableNextColumn();

        if (ImGui::SmallButton("Unpick")) {
          a_viewer.act(Render::PanelAction::Unpick, uint32_t(i));
        }

        ImGui::PopID();
      }

      ImGui::EndTable();
    }

    if (ImGui::SmallButton("Pick nothing")) {
      a_viewer.act(Render::PanelAction::UnpickAll);
    }

    ImGui::Text("Add to %s:", group(selection.m_currentGroup).c_str());

    const struct
    {
      const char*         m_label;
      Render::PanelAction m_action;
    } ways[] = {{"What is picked", Render::PanelAction::AddPicked},
                {"All its parts", Render::PanelAction::AddPiece},
                {"Whole surfaces", Render::PanelAction::AddSurface},
                {"Their regions", Render::PanelAction::AddRegion},
                {"The interfaces", Render::PanelAction::AddInterface}};

    for (const auto& way : ways) {
      if (ImGui::SmallButton(way.m_label)) {
        a_viewer.act(way.m_action);
      }

      ImGui::SameLine();
    }

    ImGui::NewLine();

    if (ImGui::SmallButton(("Remove from " + group(selection.m_currentGroup)).c_str())) {
      a_viewer.act(Render::PanelAction::RemovePiece);
    }
  }

  // The surface groups: the current one (added to) marked; each shown, translucent or hidden; renamed, copied,
  // deleted; with the selectors it holds.
  ImGui::SeparatorText("Surface groups");

  const RegionSettings& regions = a_viewer.settings().m_regions;

  for (uint32_t g = 0; g < setup.getNumSurfaceGroups(); g++) {
    ImGui::PushID(int(g));

    const bool current = g == selection.m_currentGroup;

    if (ImGui::Selectable(group(g).c_str(),
                          current,
                          ImGuiSelectableFlags_AllowOverlap,
                          ImVec2(0.4F * ImGui::GetContentRegionAvail().x, 0.0F))) {
      a_viewer.act(Render::PanelAction::CurrentGroup, g);
    }

    ImGui::SameLine();

    const char* state = regions.isSurfaceGroupHidden(g)        ? "Show"
                        : regions.isSurfaceGroupSeenThrough(g) ? "Hide"
                                                               : "Fade";

    if (ImGui::SmallButton(state)) {
      a_viewer.act(Render::PanelAction::HideGroup, g);
    }

    ImGui::SameLine();

    if (ImGui::SmallButton("Rename")) {
      PanelsDetail::act(a_viewer, Render::PanelAction::RenameGroup, g);
    }

    ImGui::SameLine();

    if (ImGui::SmallButton("Copy")) {
      a_viewer.act(Render::PanelAction::CopyGroup, g);
    }

    ImGui::SameLine();

    if (ImGui::SmallButton("Delete")) {
      a_viewer.act(Render::PanelAction::DeleteGroup, g);
    }

    for (uint32_t i = 0; i < setup.getNumSelectors(); i++) {
      if (setup.getSurfaceGroupOfSelector(i) != g) {
        continue;
      }

      ImGui::PushID(int(i));
      ImGui::Indent();
      ImGui::BulletText("%s", selectorText(setup.getSelector(i), names).c_str());
      ImGui::SameLine();

      if (ImGui::SmallButton("x")) {
        a_viewer.act(Render::PanelAction::RemoveSelector, i);
      }

      ImGui::Unindent();
      ImGui::PopID();
    }

    ImGui::PopID();
  }

  if (ImGui::SmallButton("+ New surface group")) {
    PanelsDetail::act(a_viewer, Render::PanelAction::NewGroup);
  }

  ImGui::SameLine();

  if (ImGui::SmallButton(("Add the remaining surfaces to " + group(selection.m_currentGroup)).c_str())) {
    a_viewer.act(Render::PanelAction::AddRest);
  }

  // The coloring.
  ImGui::SeparatorText("Color by");

  Render::Settings<ShapePrecision<S>> settings = a_viewer.settings();

  if (PanelsDetail::colorBy<S>(settings)) {
    a_viewer.setSettings(settings);
  }

  // The regions, as in the Regions tab.
  ImGui::SeparatorText("Regions");
  regionsPane(a_viewer, a_numRegions);

  // The rest of the viewer's panel: the domains, the probe, the pieces.
  ImGui::SeparatorText("More");
  pickingPane(a_viewer, {"Color by", "Pick", "Regions", "Surface groups"});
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
        ImGui::SeparatorText(key.m_what);
      }
      else {
        ImGui::BulletText("%s: %s", key.m_keys, key.m_what);
      }
    }
  }
}

} // namespace Studio

#endif

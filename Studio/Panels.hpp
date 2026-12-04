// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// The panels of ebgstudio's window, in Dear ImGui, over a Render::Viewer: the render settings, the section plane, the
// regions and materials, the CSG tree, and the viewer's own panel (picking, surface groups, the probe, the pieces).
// Each edits a copy of the viewer's state and gives it back (setSettings(), setSection(), setCamera(), act()), or
// presses the key the viewer binds to what it does, so that the panels and the keys stay one.

#ifndef EBGEOMETRY_STUDIO_PANELS_HPP
#define EBGEOMETRY_STUDIO_PANELS_HPP

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

#include "imgui.h"

#include "EBGeometry.hpp"

namespace Studio {

// A node of the model's CSG tree, as the panel lists it: its parent (ExprIndex's numbering), what it does, the names
// the model's text gives it and where it is written.
struct TreeNode
{
  uint32_t    m_parent = EBGeometry::ExprIndex<float>::None;
  std::string m_operation;
  std::string m_names;
  std::string m_where;
  uint32_t    m_numSurfaces = 0;
};

// Which panels are open.
struct PanelsShown
{
  bool m_render  = true;
  bool m_section = true;
  bool m_regions = true;
  bool m_tree    = true;
  bool m_viewer  = true;
  bool m_log     = false;
  bool m_keys    = false;
};

namespace PanelsDetail {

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

// A panel's place and size the first time it opens (later, where the user left it), as fractions of the window's
// width from the left (a negative one: from the right) and in pixels down from the top.
inline void
placeFirst(const float a_x, const float a_y, const float a_width, const float a_height)
{
  const ImGuiViewport* viewport = ImGui::GetMainViewport();
  const float          x =
    (a_x >= 0.0F) ? viewport->WorkPos.x + a_x : viewport->WorkPos.x + viewport->WorkSize.x + a_x - a_width;

  // Below the menu bar, whose height the viewport's work area leaves out only from the frame after it is first drawn.
  ImGui::SetNextWindowPos(ImVec2(x, viewport->Pos.y + ImGui::GetFrameHeight() + a_y), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(a_width, a_height), ImGuiCond_FirstUseEver);
}

} // namespace PanelsDetail

// The render settings: the view, the coloring, the look, the light and the camera's projection.
template <class S>
void
renderPanel(EBGeometry::Render::Viewer<S>& a_viewer, bool& a_open)
{
  using namespace EBGeometry;
  using T = ShapePrecision<S>;

  PanelsDetail::placeFirst(8.0F, 8.0F, 390.0F, 330.0F);

  if (!ImGui::Begin("Render", &a_open)) {
    ImGui::End();

    return;
  }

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

    if (PanelsDetail::combo("Color by", coloring, names)) {
      settings.m_colorBy = (coloring == 7)   ? Render::ColorBy::Normal
                           : (coloring == 8) ? Render::ColorBy::Uniform
                                             : Render::ColorBy::Primitive;

      if (coloring < 7) {
        settings.m_regions.setColoring(keys[coloring]);
      }

      changed = true;
    }
  }
  else {
    int coloring = static_cast<int>(settings.m_colorBy);

    if (PanelsDetail::combo("Color by", coloring, {"One color", "Object", "Normal"})) {
      settings.m_colorBy = static_cast<Render::ColorBy>(coloring);
      changed            = true;
    }
  }

  // The looks of the backdrop and the floor (B steps through them).
  std::vector<std::string> looks;

  for (uint8_t l = 0; l < Render::NumLooks; l++) {
    looks.emplace_back(Render::lookName(Render::Look(l)));
  }

  int look = -1;

  if (PanelsDetail::combo("Look", look, looks)) {
    Render::setLook(settings, Render::Look(look));

    changed = true;
  }

  changed = ImGui::Checkbox("Shadows", &settings.m_shadows) || changed;
  ImGui::SameLine();
  changed = ImGui::Checkbox("Ambient occlusion", &settings.m_occlusion) || changed;
  ImGui::SameLine();
  changed = ImGui::Checkbox("Floor", &settings.m_floor) || changed;

  int rays = static_cast<int>(settings.m_supersampling);

  if (ImGui::SliderInt("Rays per pixel (side)", &rays, 1, 8)) {
    settings.m_supersampling = static_cast<uint32_t>(rays);
    changed                  = true;
  }

  if (ImGui::CollapsingHeader("Light")) {
    changed = ImGui::Checkbox("Light follows the camera", &settings.m_lightFromCamera) || changed;
    changed = PanelsDetail::slider("Light", settings.m_lightIntensity, 0.0F, 3.0F) || changed;
    changed = PanelsDetail::slider("Ambient", settings.m_ambient, 0.0F, 1.5F) || changed;
    changed = PanelsDetail::slider("Fill light", settings.m_fillIntensity, 0.0F, 1.5F) || changed;
    changed = PanelsDetail::slider("Highlights", settings.m_specular, 0.0F, 1.5F) || changed;
    changed = PanelsDetail::slider("Tightness", settings.m_shininess, 2.0F, 512.0F, "%.0f") || changed;
  }

  if (changed) {
    a_viewer.setSettings(settings);
  }

  if (ImGui::CollapsingHeader("Camera")) {
    bool moved = ImGui::Checkbox("Orthographic", &camera.m_orthographic);

    moved = PanelsDetail::slider("Field of view", camera.m_fieldOfView, 10.0F, 120.0F, "%.0f deg") || moved;
    moved = PanelsDetail::drag("Near clip", camera.m_nearClip, 0.01F) || moved;

    if (moved) {
      camera.m_nearClip = Math::max(camera.m_nearClip, T(0));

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

  ImGui::End();
}

// The section plane: where, which side, the other side drawn, the lines of equal distance, the fills.
template <class S>
void
sectionPanel(EBGeometry::Render::Viewer<S>& a_viewer, bool& a_open)
{
  using namespace EBGeometry;
  using T       = ShapePrecision<S>;
  using Section = Render::SectionState<T>;

  PanelsDetail::placeFirst(8.0F, 346.0F, 390.0F, 270.0F);

  if (!ImGui::Begin("Section plane", &a_open)) {
    ImGui::End();

    return;
  }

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

    Render::Modifiers ctrl;

    ctrl.m_ctrl = true;

    if (ImGui::Button("Clean cutaway (Ctrl + N)")) {
      a_viewer.key(Render::Key::N, ctrl);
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

  ImGui::End();
}

// The regions and materials of a view of regions: the active domain, each region shown, translucent or hidden, with its
// material and color, a highlight of its surfaces; the exploded view.
template <class S>
void
regionsPanel(EBGeometry::Render::Viewer<S>& a_viewer, const uint32_t a_numRegions, bool& a_open)
{
  using namespace EBGeometry;
  using T = ShapePrecision<S>;

  PanelsDetail::placeFirst(-8.0F, 8.0F, 420.0F, 250.0F);

  if (!ImGui::Begin("Regions and materials", &a_open)) {
    ImGui::End();

    return;
  }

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

      // Its color: its own, or its material's, as the names give them; the palette's otherwise.
      ImGui::TableNextColumn();

      Vec3T<double> color;

      const bool named = names.colorOf(RegionColoring::Region, k, color) ||
                         (names.materialOf(k) != RegionNames::None &&
                          names.colorOf(RegionColoring::Material, names.materialOf(k), color));

      if (!named) {
        const Vec3T<T> palette = Render::RenderDetail::palette<T>(k);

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

  ImGui::End();
}

// The model's CSG tree: each node of the object, what it does, the names its text gives it and where it is written;
// the level picked last is open and marked.
template <class S>
void
treePanel(EBGeometry::Render::Viewer<S>& a_viewer, const std::vector<TreeNode>& a_tree, bool& a_open)
{
  using namespace EBGeometry;

  PanelsDetail::placeFirst(-8.0F, 266.0F, 420.0F, 200.0F);

  if (!ImGui::Begin("CSG tree", &a_open)) {
    ImGui::End();

    return;
  }

  if (a_tree.empty()) {
    ImGui::TextUnformatted("No tree");
    ImGui::End();

    return;
  }

  // The children of each node, in order.
  const uint32_t                     none = ExprIndex<float>::None;
  std::vector<std::vector<uint32_t>> children(a_tree.size());
  std::vector<uint32_t>              roots;

  for (uint32_t n = 0; n < a_tree.size(); n++) {
    if (a_tree[n].m_parent == none || a_tree[n].m_parent >= a_tree.size()) {
      roots.push_back(n);
    }
    else {
      children[a_tree[n].m_parent].push_back(n);
    }
  }

  // The node of the last pick's level, and its ancestors, to open.
  const auto     selection = a_viewer.selection();
  const uint32_t marked    = selection.m_pieces.empty() ? none : selection.m_pieces.back().m_node;

  std::vector<bool> onPath(a_tree.size(), false);

  for (uint32_t n = marked; n != none && n < a_tree.size(); n = a_tree[n].m_parent) {
    onPath[n] = true;
  }

  const auto draw = [&](const auto& a_self, const uint32_t a_node) -> void {
    const TreeNode& node  = a_tree[a_node];
    std::string     label = node.m_operation;

    if (!node.m_names.empty()) {
      label += "  " + node.m_names;
    }

    label += "  (" + std::to_string(node.m_numSurfaces) + (node.m_numSurfaces == 1U ? " surface)" : " surfaces)");

    ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;

    if (children[a_node].empty()) {
      flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    }

    if (a_node == marked) {
      flags |= ImGuiTreeNodeFlags_Selected;
    }

    if (onPath[a_node]) {
      ImGui::SetNextItemOpen(true, ImGuiCond_Always);
    }

    const bool open =
      ImGui::TreeNodeEx(reinterpret_cast<void*>(static_cast<intptr_t>(a_node)), flags, "%s", label.c_str());

    if (!node.m_where.empty() && ImGui::IsItemHovered()) {
      ImGui::SetTooltip("%s", node.m_where.c_str());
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

  ImGui::End();
}

// The viewer's own panel (Render::Viewer::panel()): what is picked and how to add it to a surface group, the domains'
// subdomains, the surface groups, the probe, the pieces of surface; each line as text with its buttons.
template <class S>
void
viewerPanel(EBGeometry::Render::Viewer<S>& a_viewer, bool& a_open)
{
  using namespace EBGeometry;

  PanelsDetail::placeFirst(-8.0F, 474.0F, 420.0F, 330.0F);

  if (!ImGui::Begin("Picking and surface groups", &a_open)) {
    ImGui::End();

    return;
  }

  const std::vector<Render::PanelRow> rows = a_viewer.panel();

  for (std::size_t r = 0; r < rows.size(); r++) {
    const Render::PanelRow& row = rows[r];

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
        a_viewer.act(row.m_spans.front().m_action, row.m_spans.front().m_value);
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
        a_viewer.act(span.m_action, span.m_value);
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

  ImGui::End();
}

// The key menus, as the viewer lists them.
template <class S>
void
keysPanel(const EBGeometry::Render::Viewer<S>& a_viewer, bool& a_open)
{
  using namespace EBGeometry;

  PanelsDetail::placeFirst(410.0F, 8.0F, 460.0F, 500.0F);

  if (!ImGui::Begin("Keys", &a_open)) {
    ImGui::End();

    return;
  }

  for (const Render::KeyGroup& group : a_viewer.menus()) {
    if (!ImGui::CollapsingHeader(group.m_title)) {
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

  ImGui::End();
}

} // namespace Studio

#endif

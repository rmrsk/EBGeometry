// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// ebgstudio's looks: its own two themes (neutral grays with one muted blue accent, used only for what is selected,
// active or dragged), Dear ImGui's three stock ones, and the shapes all of them share.

#ifndef EBGEOMETRY_STUDIO_THEME_HPP
#define EBGEOMETRY_STUDIO_THEME_HPP

#include <cstdint>

#include "imgui.h"

namespace Studio {

// The themes, in the order View > Theme lists them.
enum class Theme : int
{
  StudioDark,
  StudioLight,
  ImGuiDark,
  ImGuiLight,
  ImGuiClassic
};

constexpr int NumThemes = 5;

// A theme's name in the menu.
inline const char*
themeName(const Theme a_theme)
{
  switch (a_theme) {
  case Theme::StudioDark: {
    return "Studio dark";
  }
  case Theme::StudioLight: {
    return "Studio light";
  }
  case Theme::ImGuiDark: {
    return "Dear ImGui dark";
  }
  case Theme::ImGuiLight: {
    return "Dear ImGui light";
  }
  case Theme::ImGuiClassic: {
    return "Dear ImGui classic";
  }
  }

  return "";
}

namespace ThemeDetail {

// A color from 0xRRGGBB and an opacity.
inline ImVec4
rgb(const uint32_t a_rgb, const float a_alpha = 1.0F)
{
  return ImVec4(float((a_rgb >> 16U) & 0xFFU) / 255.0F,
                float((a_rgb >> 8U) & 0xFFU) / 255.0F,
                float(a_rgb & 0xFFU) / 255.0F,
                a_alpha);
}

// The few colors a studio theme is made of: the bars (menu, status), the panes, the fields and buttons at rest, hovered
// and pressed, the lines, the text, and the accent.
struct Palette
{
  uint32_t m_bar;
  uint32_t m_pane;
  uint32_t m_popup;
  uint32_t m_field;
  uint32_t m_fieldHovered;
  uint32_t m_fieldActive;
  uint32_t m_line;
  uint32_t m_text;
  uint32_t m_textDim;
  uint32_t m_accent;
  uint32_t m_accentHovered;
  uint32_t m_accentActive;
};

// A studio theme's colors from its palette.
inline void
paint(ImGuiStyle& a_style, const Palette& a_palette)
{
  ImVec4* c = a_style.Colors;

  const ImVec4 bar    = rgb(a_palette.m_bar);
  const ImVec4 pane   = rgb(a_palette.m_pane);
  const ImVec4 field  = rgb(a_palette.m_field);
  const ImVec4 hover  = rgb(a_palette.m_fieldHovered);
  const ImVec4 press  = rgb(a_palette.m_fieldActive);
  const ImVec4 line   = rgb(a_palette.m_line);
  const ImVec4 accent = rgb(a_palette.m_accent);

  c[ImGuiCol_Text]                      = rgb(a_palette.m_text);
  c[ImGuiCol_TextDisabled]              = rgb(a_palette.m_textDim);
  c[ImGuiCol_WindowBg]                  = pane;
  c[ImGuiCol_ChildBg]                   = pane;
  c[ImGuiCol_PopupBg]                   = rgb(a_palette.m_popup, 0.98F);
  c[ImGuiCol_Border]                    = line;
  c[ImGuiCol_BorderShadow]              = ImVec4(0.0F, 0.0F, 0.0F, 0.0F);
  c[ImGuiCol_FrameBg]                   = field;
  c[ImGuiCol_FrameBgHovered]            = hover;
  c[ImGuiCol_FrameBgActive]             = press;
  c[ImGuiCol_TitleBg]                   = bar;
  c[ImGuiCol_TitleBgActive]             = bar;
  c[ImGuiCol_TitleBgCollapsed]          = bar;
  c[ImGuiCol_MenuBarBg]                 = bar;
  c[ImGuiCol_ScrollbarBg]               = ImVec4(0.0F, 0.0F, 0.0F, 0.0F);
  c[ImGuiCol_ScrollbarGrab]             = hover;
  c[ImGuiCol_ScrollbarGrabHovered]      = press;
  c[ImGuiCol_ScrollbarGrabActive]       = accent;
  c[ImGuiCol_CheckMark]                 = accent;
  c[ImGuiCol_CheckboxSelectedBg]        = field;
  c[ImGuiCol_SliderGrab]                = accent;
  c[ImGuiCol_SliderGrabActive]          = rgb(a_palette.m_accentActive);
  c[ImGuiCol_Button]                    = field;
  c[ImGuiCol_ButtonHovered]             = hover;
  c[ImGuiCol_ButtonActive]              = press;
  c[ImGuiCol_Header]                    = rgb(a_palette.m_accent, 0.28F);
  c[ImGuiCol_HeaderHovered]             = rgb(a_palette.m_accent, 0.18F);
  c[ImGuiCol_HeaderActive]              = rgb(a_palette.m_accent, 0.40F);
  c[ImGuiCol_Separator]                 = line;
  c[ImGuiCol_SeparatorHovered]          = rgb(a_palette.m_accentHovered);
  c[ImGuiCol_SeparatorActive]           = accent;
  c[ImGuiCol_ResizeGrip]                = ImVec4(0.0F, 0.0F, 0.0F, 0.0F);
  c[ImGuiCol_ResizeGripHovered]         = rgb(a_palette.m_accentHovered);
  c[ImGuiCol_ResizeGripActive]          = accent;
  c[ImGuiCol_InputTextCursor]           = rgb(a_palette.m_text);
  c[ImGuiCol_TabHovered]                = hover;
  c[ImGuiCol_Tab]                       = pane;
  c[ImGuiCol_TabSelected]               = field;
  c[ImGuiCol_TabSelectedOverline]       = accent;
  c[ImGuiCol_TabDimmed]                 = pane;
  c[ImGuiCol_TabDimmedSelected]         = field;
  c[ImGuiCol_TabDimmedSelectedOverline] = accent;
  c[ImGuiCol_PlotLines]                 = accent;
  c[ImGuiCol_PlotLinesHovered]          = rgb(a_palette.m_accentHovered);
  c[ImGuiCol_PlotHistogram]             = accent;
  c[ImGuiCol_PlotHistogramHovered]      = rgb(a_palette.m_accentHovered);
  c[ImGuiCol_TableHeaderBg]             = bar;
  c[ImGuiCol_TableBorderStrong]         = line;
  c[ImGuiCol_TableBorderLight]          = line;
  c[ImGuiCol_TableRowBg]                = ImVec4(0.0F, 0.0F, 0.0F, 0.0F);
  c[ImGuiCol_TableRowBgAlt]             = rgb(a_palette.m_text, 0.03F);
  c[ImGuiCol_TextLink]                  = rgb(a_palette.m_accentHovered);
  c[ImGuiCol_TextSelectedBg]            = rgb(a_palette.m_accent, 0.35F);
  c[ImGuiCol_TreeLines]                 = line;
  c[ImGuiCol_DragDropTarget]            = accent;
  c[ImGuiCol_DragDropTargetBg]          = rgb(a_palette.m_accent, 0.15F);
  c[ImGuiCol_UnsavedMarker]             = rgb(a_palette.m_text);
  c[ImGuiCol_NavCursor]                 = accent;
  c[ImGuiCol_NavWindowingHighlight]     = rgb(a_palette.m_text, 0.70F);
  c[ImGuiCol_NavWindowingDimBg]         = ImVec4(0.0F, 0.0F, 0.0F, 0.35F);
  c[ImGuiCol_ModalWindowDimBg]          = ImVec4(0.0F, 0.0F, 0.0F, 0.35F);
}

} // namespace ThemeDetail

// Apply a theme: its colors, the shapes every theme shares (square panes, slightly rounded fields, thin borders), sized
// for the display's content scale. The text's size and scale are kept.
inline void
applyTheme(const Theme a_theme, const float a_scale)
{
  using ThemeDetail::Palette;

  ImGuiStyle& style = ImGui::GetStyle();

  const float fontSize  = style.FontSizeBase;
  const float fontScale = style.FontScaleMain;

  style = ImGuiStyle();

  switch (a_theme) {
  case Theme::StudioDark: {
    ImGui::StyleColorsDark(&style);
    ThemeDetail::paint(style,
                       Palette{0x1E1F22,
                               0x26282B,
                               0x2B2D31,
                               0x34363B,
                               0x3D4046,
                               0x474A51,
                               0x3A3C41,
                               0xDCDEE2,
                               0x80858D,
                               0x4C8BD0,
                               0x5F9BDC,
                               0x3B78BC});
    break;
  }
  case Theme::StudioLight: {
    ImGui::StyleColorsLight(&style);
    ThemeDetail::paint(style,
                       Palette{0xE6E8EB,
                               0xF6F7F8,
                               0xFFFFFF,
                               0xE3E6EA,
                               0xD8DCE1,
                               0xCBD0D6,
                               0xD0D4D9,
                               0x1F2328,
                               0x858B94,
                               0x2F6DB0,
                               0x3D7DC2,
                               0x245C99});
    break;
  }
  case Theme::ImGuiDark: {
    ImGui::StyleColorsDark(&style);

    break;
  }
  case Theme::ImGuiLight: {
    ImGui::StyleColorsLight(&style);

    break;
  }
  case Theme::ImGuiClassic: {
    ImGui::StyleColorsClassic(&style);

    break;
  }
  }

  style.WindowRounding          = 0.0F;
  style.ChildRounding           = 0.0F;
  style.PopupRounding           = 4.0F;
  style.FrameRounding           = 3.0F;
  style.GrabRounding            = 3.0F;
  style.TabRounding             = 3.0F;
  style.ScrollbarRounding       = 6.0F;
  style.ScrollbarSize           = 12.0F;
  style.WindowBorderSize        = 1.0F;
  style.ChildBorderSize         = 1.0F;
  style.PopupBorderSize         = 1.0F;
  style.FrameBorderSize         = 0.0F;
  style.WindowPadding           = ImVec2(8.0F, 8.0F);
  style.FramePadding            = ImVec2(6.0F, 4.0F);
  style.ItemSpacing             = ImVec2(8.0F, 6.0F);
  style.ItemInnerSpacing        = ImVec2(6.0F, 4.0F);
  style.IndentSpacing           = 16.0F;
  style.GrabMinSize             = 10.0F;
  style.SeparatorTextBorderSize = 1.0F;

  style.ScaleAllSizes(a_scale);

  style.FontScaleDpi  = a_scale;
  style.FontSizeBase  = fontSize;
  style.FontScaleMain = fontScale;
}

} // namespace Studio

#endif

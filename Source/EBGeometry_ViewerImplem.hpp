// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_ViewerImplem.hpp
 * @brief  Implementation of EBGeometry_Viewer.hpp
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_VIEWERIMPLEM_HPP
#define EBGEOMETRY_VIEWERIMPLEM_HPP

// Std includes
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#ifdef EBGEOMETRY_VIEWER_SDL2
// The program keeps its own main(); SDL must not replace it.
#ifndef SDL_MAIN_HANDLED
#define SDL_MAIN_HANDLED
#endif
#include <SDL.h>
#endif

// Our includes
#include "EBGeometry_Viewer.hpp"
#include "EBGeometry_ViewerCore.hpp"

#ifdef EBGEOMETRY_VIEWER_SDL2
#include "EBGeometry_ViewerFont.hpp"
#endif

namespace EBGeometry::Render {

namespace ViewerDetail {

/**
 * @brief Whether the program's arguments ask for no window.
 * @details Internal helper; not part of the public API.
 * @param[in] a_argc Argument count.
 * @param[in] a_argv Arguments.
 * @return True if one of them is "--no-view".
 */
inline bool
noViewRequested(const int a_argc, char** a_argv) noexcept
{
  for (int i = 1; i < a_argc && a_argv != nullptr; i++) {
    if (a_argv[i] != nullptr && std::strcmp(a_argv[i], "--no-view") == 0) {
      return true;
    }
  }

  return false;
}

/**
 * @brief Whether a window could open: on Linux and other X11/Wayland systems, whether a display is set.
 * @details Internal helper; not part of the public API.
 * @return True if a display is (or may be) available.
 */
inline bool
displayAvailable() noexcept
{
#if defined(__unix__) && !defined(__APPLE__)
  const char* x11     = std::getenv("DISPLAY");
  const char* wayland = std::getenv("WAYLAND_DISPLAY");

  return (x11 != nullptr && x11[0] != '\0') || (wayland != nullptr && wayland[0] != '\0');
#else
  return true;
#endif
}

/**
 * @brief What a program that reloads what the window shows hooks into it (ebgstudio, on a model file's change), beside
 * what it does for the viewer (ViewerHooks).
 * @details Internal helper; not part of the public API. The window asks m_reload between frames; when it answers true,
 * runWindow() returns true, leaving the window itself open (m_window, m_screen), so that the program reads the new
 * version, gives it to the viewer (Viewer::replace()) and runs the window again, which neither closes nor moves.
 * m_note is shown in the title (an error that kept the last good version, say). The program closes the window with
 * closeWindow() when it is done.
 * @tparam T Floating-point precision.
 */
template <class T>
struct Hooks : ViewerHooks<T>
{
  /**
   * @brief Asked between frames: whether to return so that the program reloads.
   */
  std::function<bool()> m_reload;

  /**
   * @brief Asked between frames: a note for the title ("" for none).
   */
  std::function<std::string()> m_note;

  /**
   * @brief The window kept between calls (an SDL_Window), or null before the first.
   */
  void* m_window = nullptr;

  /**
   * @brief Its renderer (an SDL_Renderer), or null.
   */
  void* m_screen = nullptr;

  /**
   * @brief How many times the window has started (the keys are printed the first time).
   */
  int m_starts = 0;
};

/**
 * @brief Close a window kept between calls (see Hooks).
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in,out] a_hooks The hooks holding it.
 */
template <class T>
inline void
closeWindow(Hooks<T>& a_hooks);

/**
 * @brief Whether a window can open, saying why not when it cannot: the arguments ask for none (--no-view), there is no
 * display, or the viewer was not built.
 * @details Internal helper; not part of the public API.
 * @param[in] a_argc Argument count.
 * @param[in] a_argv Arguments.
 * @return Whether it can.
 */
inline bool
canOpen(const int a_argc, char** a_argv)
{
  if (noViewRequested(a_argc, a_argv)) {
    std::printf("EBGeometry: --no-view was given, so the viewer does not open.\n");

    return false;
  }

#ifdef EBGEOMETRY_VIEWER_SDL2
  if (!displayAvailable()) {
    std::printf("EBGeometry: there is no display, so the viewer does not open.\n");

    return false;
  }

  return true;
#else
  std::printf("EBGeometry: built without the viewer; build with VIEWER=SDL2 (make) or -DEBGEOMETRY_VIEWER=SDL2 "
              "(CMake) to look at the shape.\n");

  return false;
#endif
}

#ifdef EBGEOMETRY_VIEWER_SDL2

/**
 * @brief Lines of text, light on a translucent dark panel, as RGBA pixels (0xRRGGBBAA, row by row).
 * @details Internal helper; not part of the public API. Each glyph pixel becomes a_scale x a_scale pixels.
 * Characters outside printable ASCII are left blank.
 * @param[in]  a_lines  Lines.
 * @param[in]  a_scale  Pixels per glyph pixel, along each axis.
 * @param[out] a_pixels The panel.
 * @param[out] a_width  Its width.
 * @param[out] a_height Its height.
 */
inline void
drawText(const std::vector<std::string>& a_lines,
         const int                       a_scale,
         std::vector<uint32_t>&          a_pixels,
         int&                            a_width,
         int&                            a_height)
{
  const int margin = 6 * a_scale;

  std::size_t columns = 0;

  for (const std::string& line : a_lines) {
    columns = Math::max(columns, line.size());
  }

  a_width  = static_cast<int>(columns) * GlyphWidth * a_scale + 2 * margin;
  a_height = static_cast<int>(a_lines.size()) * GlyphHeight * a_scale + 2 * margin;

  a_pixels.assign(std::size_t(a_width) * std::size_t(a_height), 0x101418C8U);

  for (std::size_t row = 0; row < a_lines.size(); row++) {
    for (std::size_t column = 0; column < a_lines[row].size(); column++) {
      const auto c = static_cast<unsigned char>(a_lines[row][column]);

      if (c < 32U || c > 126U) {
        continue;
      }

      const unsigned char* glyph = Glyphs[c - 32U];

      for (int y = 0; y < GlyphHeight * a_scale; y++) {
        for (int x = 0; x < GlyphWidth * a_scale; x++) {
          if (((glyph[y / a_scale] >> (GlyphWidth - 1 - x / a_scale)) & 1U) != 0U) {
            const int px = margin + static_cast<int>(column) * GlyphWidth * a_scale + x;
            const int py = margin + static_cast<int>(row) * GlyphHeight * a_scale + y;

            a_pixels[std::size_t(py) * std::size_t(a_width) + std::size_t(px)] = 0xF0F0F0FFU;
          }
        }
      }
    }
  }
}

/**
 * @brief A cost view's colorbar, on the overlay's dark panel: a title (the unit and the rays per second), the scale's
 * colors (costColor()) and labeled ticks at round costs (1, 2 and 5 times a power of ten), the ends reading "<=" the
 * cheapest and ">=" the dearest color's cost.
 * @details Internal helper; not part of the public API.
 * @param[in]  a_stats    The frame's Stats, from a cost view.
 * @param[in]  a_onDevice Whether the frame was rendered on a device.
 * @param[in]  a_scale    Pixels per glyph pixel.
 * @param[out] a_pixels   The colorbar, RGBA (0xRRGGBBAA, row by row).
 * @param[out] a_width    Its width.
 * @param[out] a_height   Its height.
 */
inline void
drawColorbar(const Stats&           a_stats,
             const bool             a_onDevice,
             const int              a_scale,
             std::vector<uint32_t>& a_pixels,
             int&                   a_width,
             int&                   a_height)
{
  // The strip and the ticks' labels span this many text columns.
  constexpr int Columns = 44;

  const std::string per = (a_stats.m_costUnit == CostUnit::Cycles) ? "Cycles per ray, waits included" : "Time per ray";

  const std::string rate = ", " + rateText(a_stats.m_raysPerSecond) + " on the " + (a_onDevice ? "GPU" : "CPU");

  // The labels, placed left to right where they fit: the two ends first, then the round costs between them.
  std::string         labels(Columns, ' ');
  std::vector<double> ticks;

  const auto columnOf = [&](const double a_cost) {
    return static_cast<int>(std::lround(costPlace(a_stats, a_cost) * double(Columns - 1)));
  };
  const auto fits = [&](const int a_from, const std::size_t a_length) {
    if (a_from < 0 || a_from + static_cast<int>(a_length) > Columns) {
      return false;
    }

    // Two blank columns on either side.
    for (int c = Math::max(0, a_from - 2); c < Math::min(Columns, a_from + static_cast<int>(a_length) + 2); c++) {
      if (labels[std::size_t(c)] != ' ') {
        return false;
      }
    }

    return true;
  };

  const std::string low  = "<=" + costText(a_stats.m_costLow, a_stats.m_costUnit, false);
  const std::string high = ">=" + costText(a_stats.m_costHigh, a_stats.m_costUnit, false);

  labels.replace(0, low.size(), low);

  // The two ends' labels are at most 10 characters each, so both fit in the strip's columns.
  if (fits(Columns - static_cast<int>(high.size()), high.size())) {
    labels.replace(std::size_t(Columns) - high.size(), high.size(), high);
  }

  if (a_stats.m_costLow > 0.0 && a_stats.m_costHigh > a_stats.m_costLow) {
    for (double decade = std::pow(10.0, std::floor(std::log10(a_stats.m_costLow))); decade <= a_stats.m_costHigh;
         decade *= 10.0) {

      for (const double step : {1.0, 2.0, 5.0}) {
        const double cost = step * decade;

        if (cost <= a_stats.m_costLow || cost >= a_stats.m_costHigh) {
          continue;
        }

        const std::string text   = costText(cost, a_stats.m_costUnit, false);
        const int         column = columnOf(cost);
        const int         from   = column - static_cast<int>(text.size()) / 2;

        if (fits(from, text.size())) {
          labels.replace(std::size_t(from), text.size(), text);
          ticks.push_back(cost);
        }
      }
    }
  }

  drawText({per + rate, std::string(Columns, ' '), labels}, a_scale, a_pixels, a_width, a_height);

  // The strip in the second line, a column of pixels per place on the scale, and a mark under it at each labeled tick.
  const int margin = 6 * a_scale;
  const int top    = margin + GlyphHeight * a_scale + a_scale;
  const int bottom = margin + 2 * GlyphHeight * a_scale - 3 * a_scale;
  const int width  = Columns * GlyphWidth * a_scale;

  for (int x = 0; x < width; x++) {
    const uint32_t color = costColor(double(x) / double(Math::max(1, width - 1)));

    for (int y = top; y < bottom; y++) {
      a_pixels[std::size_t(y) * std::size_t(a_width) + std::size_t(margin + x)] = color;
    }
  }

  // A mark at its cost's own place on the strip (its label is centered on the nearest text column).
  for (const double cost : ticks) {
    const int x = margin + static_cast<int>(std::lround(costPlace(a_stats, cost) * double(width - 1)));

    for (int y = bottom; y < bottom + 3 * a_scale; y++) {
      for (int dx = 0; dx < a_scale; dx++) {
        a_pixels[std::size_t(y) * std::size_t(a_width) + std::size_t(x + dx)] = 0xF0F0F0FFU;
      }
    }
  }
}

/**
 * @brief The scene's x, y and z axes as the camera sees them, drawn from a common origin on a transparent
 * square: x red, y green, z blue, each labeled at its tip, the axes furthest from the viewer drawn first.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in]  a_right   Unit right of the image, in the scene.
 * @param[in]  a_up      Unit up of the image, in the scene.
 * @param[in]  a_forward Unit direction the camera looks in.
 * @param[in]  a_scale   Pixels per glyph pixel (the square is 96 a_scale pixels wide).
 * @param[out] a_pixels  The square, RGBA (0xRRGGBBAA, row by row).
 * @param[out] a_size    Its side.
 */
template <class T>
inline void
drawAxes(const Vec3T<T>&        a_right,
         const Vec3T<T>&        a_up,
         const Vec3T<T>&        a_forward,
         const int              a_scale,
         std::vector<uint32_t>& a_pixels,
         int&                   a_size)
{
  a_size = 96 * a_scale;

  a_pixels.assign(std::size_t(a_size) * std::size_t(a_size), 0x00000000U);

  const T        center    = T(0.5) * T(a_size);
  const T        length    = T(30 * a_scale);
  const uint32_t colors[3] = {0xE64646FFU, 0x50BE50FFU, 0x5A82F0FFU};
  const char     labels[3] = {'X', 'Y', 'Z'};

  // Set a square of pixels, clipped to the image.
  const auto stamp = [&a_pixels, a_size](const int a_x, const int a_y, const int a_half, const uint32_t a_rgba) {
    for (int y = a_y - a_half; y <= a_y + a_half; y++) {
      for (int x = a_x - a_half; x <= a_x + a_half; x++) {
        if (x >= 0 && y >= 0 && x < a_size && y < a_size) {
          a_pixels[std::size_t(y) * std::size_t(a_size) + std::size_t(x)] = a_rgba;
        }
      }
    }
  };

  // The farthest axis first, so that a nearer one is drawn over it.
  int order[3] = {0, 1, 2};

  std::sort(order, order + 3, [&a_forward](const int a_a, const int a_b) { return a_forward[a_a] > a_forward[a_b]; });

  for (const int axis : order) {
    const T   dx    = a_right[axis];
    const T   dy    = -a_up[axis];
    const int steps = static_cast<int>(length) + 1;

    for (int i = 0; i <= steps; i++) {
      const T f = T(i) / T(steps);

      stamp(
        static_cast<int>(center + f * length * dx), static_cast<int>(center + f * length * dy), a_scale, colors[axis]);
    }

    // The label just past the tip, centered there.
    const int tipX = static_cast<int>(center + (length + T(9 * a_scale)) * dx) - GlyphWidth * a_scale / 2;
    const int tipY = static_cast<int>(center + (length + T(9 * a_scale)) * dy) - GlyphHeight * a_scale / 2;

    const unsigned char* glyph = Glyphs[labels[axis] - 32];

    for (int y = 0; y < GlyphHeight * a_scale; y++) {
      for (int x = 0; x < GlyphWidth * a_scale; x++) {
        if (((glyph[y / a_scale] >> (GlyphWidth - 1 - x / a_scale)) & 1U) != 0U) {
          stamp(tipX + x, tipY + y, 0, colors[axis]);
        }
      }
    }
  }
}

/**
 * @brief The viewer's key for an SDL key, if it has one.
 * @details Internal helper; not part of the public API. [ and ] are also the two keys right of P, wherever a layout
 * puts the brackets (behind AltGr, say); = is also plus, for a keyboard without a plus key.
 * @param[in]  a_key The SDL key.
 * @param[out] a_out The viewer's key.
 * @return Whether it has one.
 */
inline bool
keyOf(const SDL_Keysym& a_key, Key& a_out) noexcept
{
  if (a_key.scancode == SDL_SCANCODE_LEFTBRACKET || a_key.sym == SDLK_LEFTBRACKET) {
    a_out = Key::BracketLeft;

    return true;
  }

  if (a_key.scancode == SDL_SCANCODE_RIGHTBRACKET || a_key.sym == SDLK_RIGHTBRACKET) {
    a_out = Key::BracketRight;

    return true;
  }

  const SDL_Keycode sym = a_key.sym;

  if (sym >= SDLK_a && sym <= SDLK_z) {
    a_out = static_cast<Key>(static_cast<int>(Key::A) + (sym - SDLK_a));

    return true;
  }

  if (sym >= SDLK_1 && sym <= SDLK_3) {
    a_out = static_cast<Key>(static_cast<int>(Key::Digit1) + (sym - SDLK_1));

    return true;
  }

  if (sym >= SDLK_F1 && sym <= SDLK_F6) {
    a_out = static_cast<Key>(static_cast<int>(Key::F1) + (sym - SDLK_F1));

    return true;
  }

  switch (sym) {
  case SDLK_UP: {
    a_out = Key::Up;

    return true;
  }
  case SDLK_DOWN: {
    a_out = Key::Down;

    return true;
  }
  case SDLK_LEFT: {
    a_out = Key::Left;

    return true;
  }
  case SDLK_RIGHT: {
    a_out = Key::Right;

    return true;
  }
  case SDLK_HOME: {
    a_out = Key::Home;

    return true;
  }
  case SDLK_END: {
    a_out = Key::End;

    return true;
  }
  case SDLK_PAGEUP: {
    a_out = Key::PageUp;

    return true;
  }
  case SDLK_PAGEDOWN: {
    a_out = Key::PageDown;

    return true;
  }
  case SDLK_TAB: {
    a_out = Key::Tab;

    return true;
  }
  case SDLK_RETURN:
  case SDLK_KP_ENTER: {
    a_out = Key::Enter;

    return true;
  }
  case SDLK_BACKSPACE: {
    a_out = Key::Backspace;

    return true;
  }
  case SDLK_DELETE: {
    a_out = Key::Delete;

    return true;
  }
  case SDLK_ESCAPE: {
    a_out = Key::Escape;

    return true;
  }
  case SDLK_PLUS:
  case SDLK_KP_PLUS:
  case SDLK_EQUALS: {
    a_out = Key::Plus;

    return true;
  }
  case SDLK_MINUS:
  case SDLK_KP_MINUS: {
    a_out = Key::Minus;

    return true;
  }
  case SDLK_PERIOD:
  case SDLK_KP_PERIOD: {
    a_out = Key::Period;

    return true;
  }
  default: {
    return false;
  }
  }
}

/**
 * @brief The viewer's modifiers for SDL's.
 * @details Internal helper; not part of the public API.
 * @param[in] a_mod SDL's modifier state.
 * @return The modifiers.
 */
inline Modifiers
modifiersOf(const Uint16 a_mod) noexcept
{
  Modifiers mods;

  mods.m_shift = (a_mod & KMOD_SHIFT) != 0;
  mods.m_ctrl  = (a_mod & KMOD_CTRL) != 0;
  mods.m_alt   = (a_mod & KMOD_ALT) != 0;

  return mods;
}

/**
 * @brief The window: shows a viewer's frames with its marks, overlay, panel, axes and colorbar, and hands it the
 * window's events, until it is closed or the hooks ask to reload.
 * @details Internal helper; not part of the public API. Opens the window, or takes the one the hooks kept; when it
 * returns for a reload, the window stays open in the hooks for the next call, so that it neither closes nor moves.
 * Text the viewer has to say is printed to the terminal.
 * @tparam S Shape type.
 * @param[in,out] a_viewer The viewer.
 * @param[in,out] a_hooks  A reloading program's hooks, or null.
 * @return Whether it returned for a reload.
 */
template <class S>
inline bool
runWindow(Viewer<S>& a_viewer, Hooks<ShapePrecision<S>>* a_hooks)
{
  using T = ShapePrecision<S>;

  const bool kept = a_hooks != nullptr && a_hooks->m_window != nullptr;

  SDL_SetMainReady();

  if (!kept && SDL_Init(SDL_INIT_VIDEO) != 0) {
    std::printf("EBGeometry: the viewer could not start SDL (%s), so it does not open.\n", SDL_GetError());

    return false;
  }

  SDL_Window*   window = kept ? static_cast<SDL_Window*>(a_hooks->m_window)
                              : SDL_CreateWindow("EBGeometry",
                                               SDL_WINDOWPOS_CENTERED,
                                               SDL_WINDOWPOS_CENTERED,
                                               static_cast<int>(a_viewer.settings().m_width),
                                               static_cast<int>(a_viewer.settings().m_height),
                                               SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
  SDL_Renderer* screen = kept                  ? static_cast<SDL_Renderer*>(a_hooks->m_screen)
                         : (window != nullptr) ? SDL_CreateRenderer(window, -1, 0)
                                               : nullptr;

  if (window == nullptr || screen == nullptr) {
    std::printf("EBGeometry: the viewer could not open a window (%s).\n", SDL_GetError());

    if (window != nullptr) {
      SDL_DestroyWindow(window);
    }

    SDL_Quit();

    return false;
  }

  // Text input only while the viewer asks for text (some platforms start with it on).
  SDL_StopTextInput();

  bool textInput = false;

  if (a_hooks == nullptr || a_hooks->m_starts++ == 0) {
    std::printf("EBGeometry viewer keys\n");

    for (const KeyGroup& group : a_viewer.menus()) {
      std::printf("\n%s\n", group.m_title);

      for (const KeyHelp& key : group.m_keys) {
        if (key.m_keys == nullptr) {
          std::printf("  %s\n", key.m_what);
        }
        else {
          std::printf("    %-20s %s\n", key.m_keys, key.m_what);
        }
      }
    }

    std::printf("\n");
    std::fflush(stdout);
  }

  // The textures: the frame, the overlay of menus, the panel, the axes, the colorbar of a cost view.
  struct Texture
  {
    SDL_Texture*          m_texture = nullptr;
    int                   m_width   = 0;
    int                   m_height  = 0;
    std::vector<uint32_t> m_pixels;
  };

  Texture frame;
  Texture overlay;
  Texture panel;
  Texture axes;
  Texture colorbar;

  // A texture of the size given, filled with its pixels.
  const auto upload = [&screen](Texture& a_texture, const int a_width, const int a_height, const uint32_t* a_pixels) {
    if (a_texture.m_texture == nullptr || a_texture.m_width != a_width || a_texture.m_height != a_height) {
      if (a_texture.m_texture != nullptr) {
        SDL_DestroyTexture(a_texture.m_texture);
      }

      a_texture.m_texture =
        SDL_CreateTexture(screen, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, a_width, a_height);
      a_texture.m_width  = a_width;
      a_texture.m_height = a_height;

      SDL_SetTextureBlendMode(a_texture.m_texture, SDL_BLENDMODE_BLEND);
    }

    SDL_UpdateTexture(a_texture.m_texture, nullptr, a_pixels, 4 * a_width);
  };

  const auto drop = [](Texture& a_texture) {
    if (a_texture.m_texture != nullptr) {
      SDL_DestroyTexture(a_texture.m_texture);
    }

    a_texture.m_texture = nullptr;
  };

  // The window's size in pixels (more than its size in screen units on a high-DPI display), and in screen units.
  int outputWidth  = 1;
  int outputHeight = 1;
  int windowWidth  = 1;
  int windowHeight = 1;

  // Render at the window's size in pixels, so that a larger window gets a sharper image rather than a stretched one.
  const auto fitToWindow = [&]() {
    SDL_GetRendererOutputSize(screen, &outputWidth, &outputHeight);
    SDL_GetWindowSize(window, &windowWidth, &windowHeight);

    outputWidth  = Math::max(outputWidth, 1);
    outputHeight = Math::max(outputHeight, 1);
    windowWidth  = Math::max(windowWidth, 1);
    windowHeight = Math::max(windowHeight, 1);

    a_viewer.resize(uint32_t(outputWidth), uint32_t(outputHeight), float(outputHeight) / float(windowHeight));
  };

  fitToWindow();

  // A point of the window, in the frame's pixels.
  const auto toFrameX = [&](const int a_x) { return float(a_x) * float(outputWidth) / float(windowWidth); };
  const auto toFrameY = [&](const int a_y) { return float(a_y) * float(outputHeight) / float(windowHeight); };

  // The overlay's text, at a size that stays readable on a window with many pixels; the panel of a view of regions at
  // the same size, in the top left corner, with the overlay in the top right.
  int textScale = 1;

  // The panel's button under a point of the frame (PanelAction::None for none): only a button or a clickable line is
  // the panel's, so that a click elsewhere on it (it is translucent) picks the surface behind it.
  const auto panelAt = [&](const float a_x, const float a_y) {
    const std::vector<PanelRow>& rows = a_viewer.panel();

    const int x      = static_cast<int>(a_x);
    const int y      = static_cast<int>(a_y);
    const int left   = 8;
    const int row    = (y - 8 - 6 * textScale) / (GlyphHeight * textScale);
    const int column = (x - left - 6 * textScale) / (GlyphWidth * textScale);

    PanelSpan clicked;

    if (!rows.empty() && panel.m_texture != nullptr && x >= left + 6 * textScale && x < left + panel.m_width &&
        y >= 8 + 6 * textScale && y < 8 + panel.m_height && row >= 0 && std::size_t(row) < rows.size()) {
      for (const PanelSpan& span : rows[std::size_t(row)].m_spans) {
        if (std::size_t(column) >= span.m_begin && std::size_t(column) < span.m_end) {
          clicked = span;
        }
      }
    }

    return clicked;
  };

  // Draw the text, the axes and the colorbar again, from the viewer's state.
  const auto drawTextures = [&]() {
    textScale = Math::max(1, outputHeight / 900);

    int width  = 0;
    int height = 0;

    ViewerDetail::drawText(a_viewer.overlay(), textScale, overlay.m_pixels, width, height);
    upload(overlay, width, height, overlay.m_pixels.data());

    const std::vector<PanelRow>& rows = a_viewer.panel();

    if (rows.empty()) {
      drop(panel);
    }
    else {
      std::vector<std::string> lines;

      for (const PanelRow& row : rows) {
        lines.push_back(row.m_text);
      }

      ViewerDetail::drawText(lines, textScale, panel.m_pixels, width, height);

      // The swatches: a square in the first two columns of their lines.
      for (std::size_t row = 0; row < rows.size(); row++) {
        if (rows[row].m_swatch == 0U) {
          continue;
        }

        const int top  = 6 * textScale + static_cast<int>(row) * GlyphHeight * textScale;
        const int side = Math::min(2 * GlyphWidth, GlyphHeight) * textScale - 2 * textScale;

        for (int y = top + textScale; y < top + textScale + side; y++) {
          for (int x = 6 * textScale + textScale; x < 6 * textScale + textScale + side; x++) {
            panel.m_pixels[std::size_t(y) * std::size_t(width) + std::size_t(x)] = rows[row].m_swatch;
          }
        }
      }

      upload(panel, width, height, panel.m_pixels.data());
    }

    // The axes as the camera sees them.
    Vec3T<T> forward;
    Vec3T<T> right;
    Vec3T<T> up;

    a_viewer.camera().frame(forward, right, up);

    int size = 0;

    drawAxes(right, up, forward, textScale, axes.m_pixels, size);
    upload(axes, size, size, axes.m_pixels.data());

    // The colorbar of the frame shown, in a cost view.
    const ViewMode mode = a_viewer.settings().m_viewMode;

    if ((mode == ViewMode::CostHit || mode == ViewMode::CostCrossing) &&
        a_viewer.stats().m_costUnit != CostUnit::None) {
      drawColorbar(a_viewer.stats(), a_viewer.onDevice(), textScale, colorbar.m_pixels, width, height);
      upload(colorbar, width, height, colorbar.m_pixels.data());
    }
    else {
      drop(colorbar);
    }
  };

  // Draw the frame, the marks over it, then the panel, the overlay, the axes and the colorbar.
  const auto present = [&]() {
    SDL_RenderClear(screen);

    if (frame.m_texture != nullptr) {
      SDL_RenderCopy(screen, frame.m_texture, nullptr, nullptr);
    }

    SDL_SetRenderDrawBlendMode(screen, SDL_BLENDMODE_BLEND);

    for (const ViewerMark& mark : a_viewer.marks()) {
      SDL_SetRenderDrawColor(screen,
                             uint8_t(mark.m_color >> 24U),
                             uint8_t(mark.m_color >> 16U),
                             uint8_t(mark.m_color >> 8U),
                             uint8_t(mark.m_color));

      if (mark.m_marker) {
        const int      side = static_cast<int>(mark.m_width);
        const SDL_Rect square{
          static_cast<int>(mark.m_x0) - side / 2, static_cast<int>(mark.m_y0) - side / 2, side, side};

        SDL_RenderFillRect(screen, &square);

        continue;
      }

      // A wide line, as lines side by side across it.
      const int x0   = static_cast<int>(mark.m_x0);
      const int y0   = static_cast<int>(mark.m_y0);
      const int x1   = static_cast<int>(mark.m_x1);
      const int y1   = static_cast<int>(mark.m_y1);
      const int half = static_cast<int>(mark.m_width) / 2;

      for (int d = -half; d <= half; d++) {
        if (std::abs(x1 - x0) >= std::abs(y1 - y0)) {
          SDL_RenderDrawLine(screen, x0, y0 + d, x1, y1 + d);
        }
        else {
          SDL_RenderDrawLine(screen, x0 + d, y0, x1 + d, y1);
        }
      }
    }

    SDL_SetRenderDrawBlendMode(screen, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(screen, 0, 0, 0, 255);

    const bool withPanel = panel.m_texture != nullptr;

    if (overlay.m_texture != nullptr) {
      const SDL_Rect where{withPanel ? outputWidth - overlay.m_width - 8 : 8, 8, overlay.m_width, overlay.m_height};

      SDL_RenderCopy(screen, overlay.m_texture, nullptr, &where);
    }

    if (withPanel) {
      const SDL_Rect where{8, 8, panel.m_width, panel.m_height};

      SDL_RenderCopy(screen, panel.m_texture, nullptr, &where);
    }

    if (axes.m_texture != nullptr) {
      const SDL_Rect where{8, outputHeight - axes.m_height - 8, axes.m_width, axes.m_height};

      SDL_RenderCopy(screen, axes.m_texture, nullptr, &where);
    }

    // Left out of a window too narrow for it beside the axes.
    if (colorbar.m_texture != nullptr && colorbar.m_width + axes.m_width + 24 <= outputWidth) {
      const SDL_Rect where{
        outputWidth - colorbar.m_width - 8, outputHeight - colorbar.m_height - 8, colorbar.m_width, colorbar.m_height};

      SDL_RenderCopy(screen, colorbar.m_texture, nullptr, &where);
    }

    SDL_RenderPresent(screen);
  };

  // A left press on a button of the panel acts when released on it; it is not the viewer's.
  bool      onPanel = false;
  PanelSpan pressed;

  uint64_t    shownFrame = uint64_t(-1);
  std::string shownTitle;
  bool        closed = false;
  bool        reload = false;

  while (!closed && a_viewer.running()) {
    // A reloading program's new version: return, keeping the window.
    if (a_hooks != nullptr && a_hooks->m_reload && a_hooks->m_reload()) {
      reload = true;

      break;
    }

    // Wait a little for the first event, then take every one that is queued.
    SDL_Event event;

    bool got     = SDL_WaitEventTimeout(&event, 16) != 0;
    bool redraw  = false;
    bool resized = false;

    while (got) {
      switch (event.type) {
      case SDL_QUIT: {
        closed = true;

        break;
      }
      case SDL_MOUSEBUTTONDOWN:
      case SDL_MOUSEBUTTONUP: {
        const float     x      = toFrameX(event.button.x);
        const float     y      = toFrameY(event.button.y);
        const Modifiers mods   = modifiersOf(Uint16(SDL_GetModState()));
        const Button    button = (event.button.button == SDL_BUTTON_MIDDLE)  ? Button::Middle
                                 : (event.button.button == SDL_BUTTON_RIGHT) ? Button::Right
                                                                             : Button::Left;

        if (event.button.button != SDL_BUTTON_LEFT && event.button.button != SDL_BUTTON_MIDDLE &&
            event.button.button != SDL_BUTTON_RIGHT) {
          break;
        }

        if (event.type == SDL_MOUSEBUTTONDOWN) {
          pressed = (button == Button::Left) ? panelAt(x, y) : PanelSpan();
          onPanel = pressed.m_action != PanelAction::None;

          if (!onPanel) {
            a_viewer.pointerDown(x, y, button, mods);
          }
        }
        else if (button == Button::Left && onPanel) {
          const PanelSpan released = panelAt(x, y);

          if (released.m_action == pressed.m_action && released.m_value == pressed.m_value) {
            a_viewer.act(pressed.m_action, pressed.m_value);
          }

          onPanel = false;
        }
        else {
          a_viewer.pointerUp(x, y, button, mods, event.button.clicks);
        }

        break;
      }
      case SDL_MOUSEMOTION: {
        if (!onPanel) {
          a_viewer.pointerMove(
            toFrameX(event.motion.x), toFrameY(event.motion.y), modifiersOf(Uint16(SDL_GetModState())));
        }

        break;
      }
      case SDL_MOUSEWHEEL: {
        // A sideways scroll (y = 0) does nothing.
        if (event.wheel.y != 0) {
          int mouseX = 0;
          int mouseY = 0;

          SDL_GetMouseState(&mouseX, &mouseY);

          a_viewer.wheel(toFrameX(mouseX), toFrameY(mouseY), event.wheel.y, modifiersOf(Uint16(SDL_GetModState())));
        }

        break;
      }
      case SDL_WINDOWEVENT: {
        if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
          fitToWindow();

          resized = true;
        }

        redraw = true;

        break;
      }
      case SDL_TEXTINPUT: {
        a_viewer.text(event.text.text);

        break;
      }
      case SDL_KEYDOWN: {
        Key key = Key::A;

        if (keyOf(event.key.keysym, key)) {
          a_viewer.key(key, modifiersOf(event.key.keysym.mod));
        }

        break;
      }
      default: {
        break;
      }
      }

      got = SDL_PollEvent(&event) != 0;
    }

    if (closed || !a_viewer.running()) {
      break;
    }

    // Text input while the viewer asks for text.
    if (a_viewer.wantsText() != textInput) {
      textInput = !textInput;

      if (textInput) {
        SDL_StartTextInput();
      }
      else {
        SDL_StopTextInput();
      }
    }

    redraw = a_viewer.update() || redraw;

    for (const std::string& message : a_viewer.takeMessages()) {
      std::printf("EBGeometry viewer: %s\n", message.c_str());
    }

    std::fflush(stdout);

    if (a_viewer.frameNumber() != shownFrame) {
      const Image& image = a_viewer.frame();

      shownFrame = a_viewer.frameNumber();

      if (image.m_width > 0U && image.m_height > 0U) {
        upload(frame, static_cast<int>(image.m_width), static_cast<int>(image.m_height), image.m_pixels.data());

        SDL_SetTextureBlendMode(frame.m_texture, SDL_BLENDMODE_NONE);
      }

      redraw = true;
    }

    if (redraw || resized) {
      drawTextures();
      present();
    }

    // The title, with the program's note (an error that kept the last good version, say).
    const std::string note  = (a_hooks != nullptr && a_hooks->m_note) ? a_hooks->m_note() : std::string();
    const std::string title = a_viewer.title() + (note.empty() || !a_viewer.question().empty() ? "" : " | " + note);

    if (title != shownTitle) {
      shownTitle = title;

      SDL_SetWindowTitle(window, title.c_str());
    }
  }

  for (Texture* texture : {&frame, &overlay, &panel, &axes, &colorbar}) {
    drop(*texture);
  }

  if (textInput) {
    SDL_StopTextInput();
  }

  if (reload) {
    a_hooks->m_window = window;
    a_hooks->m_screen = screen;

    return true;
  }

  if (a_hooks != nullptr) {
    a_hooks->m_window = nullptr;
    a_hooks->m_screen = nullptr;
  }

  SDL_DestroyRenderer(screen);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return false;
}

#endif

template <class T>
inline void
closeWindow(Hooks<T>& a_hooks)
{
#ifdef EBGEOMETRY_VIEWER_SDL2
  if (a_hooks.m_window != nullptr) {
    SDL_DestroyRenderer(static_cast<SDL_Renderer*>(a_hooks.m_screen));
    SDL_DestroyWindow(static_cast<SDL_Window*>(a_hooks.m_window));
    SDL_Quit();
  }
#endif

  a_hooks.m_window = nullptr;
  a_hooks.m_screen = nullptr;
}

/**
 * @brief Open the window on a viewer of a shape, or say why not.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in] a_shape         Shape, valid on the host.
 * @param[in] a_deviceShape   Device view of it, or null.
 * @param[in] a_camera        Initial camera.
 * @param[in] a_settings      Settings.
 * @param[in] a_argc          Argument count.
 * @param[in] a_argv          Arguments.
 * @param[in] a_names         Names of the regions, materials, surfaces and groups, or null.
 * @param[in] a_domains       Each domain's own shape, or null.
 * @param[in] a_deviceDomains Device views of them, or null.
 */
template <class T, class S>
inline void
start(const S&                           a_shape,
      const S*                           a_deviceShape,
      const Camera<T>&                   a_camera,
      const Settings<T>&                 a_settings,
      const int                          a_argc,
      char**                             a_argv,
      const RegionNames*                 a_names         = nullptr,
      const std::vector<DomainShape<S>>* a_domains       = nullptr,
      const std::vector<DomainShape<S>>* a_deviceDomains = nullptr)
{
  static_assert(isShape<S>, "Render::view: the object to look at must be a shape (see isShape)");

  if (!canOpen(a_argc, a_argv)) {
    return;
  }

#ifdef EBGEOMETRY_VIEWER_SDL2
  const RegionNames                  names = (a_names != nullptr) ? *a_names : RegionNames();
  const std::vector<DomainShape<S>>  none;
  const std::vector<DomainShape<S>>& domains       = (a_domains != nullptr) ? *a_domains : none;
  const std::vector<DomainShape<S>>& deviceDomains = (a_deviceDomains != nullptr) ? *a_deviceDomains : none;

  Viewer<S> viewer = (a_deviceShape != nullptr)
                       ? Viewer<S>(a_shape, *a_deviceShape, a_camera, a_settings, names, domains, deviceDomains)
                       : Viewer<S>(a_shape, a_camera, a_settings, names, domains);

  (void)runWindow(viewer, static_cast<Hooks<T>*>(nullptr));
#else
  (void)a_shape;
  (void)a_deviceShape;
  (void)a_camera;
  (void)a_settings;
  (void)a_names;
  (void)a_domains;
  (void)a_deviceDomains;
#endif
}

/**
 * @brief The camera view() starts from: fitted to the shape's box if it is bounded, the default otherwise.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in] a_shape Shape.
 * @return The camera.
 */
template <class T, class S>
inline Camera<T>
initialCamera(const S& a_shape)
{
  const auto     box = a_shape.computeBoundingVolume();
  const Vec3T<T> lo  = box.getLowCorner();
  const Vec3T<T> hi  = box.getHighCorner();
  const T        d   = (hi - lo).length();

  if (std::isfinite(d) && lo[0] <= hi[0] && lo[1] <= hi[1] && lo[2] <= hi[2]) {
    return Camera<T>::fit(box);
  }

  return Camera<T>();
}

/**
 * @brief A shape's pool mirrored on the device, with the shape and its domains' shapes as views of the mirror: what a
 * viewer renders on the device. Empty in a build without a device, or with none present.
 * @details Internal helper; not part of the public API.
 * @tparam S Shape type, with rebasedView(const Pool&).
 */
template <class S>
struct DeviceMirror
{
  /**
   * @brief The mirror, or null.
   */
  std::unique_ptr<Pool> m_pool;

  /**
   * @brief The shape on the device, or null.
   */
  std::unique_ptr<S> m_shape;

  /**
   * @brief The domains' shapes on the device.
   */
  std::vector<DomainShape<S>> m_domains;
};

/**
 * @brief Mirror a shape's pool on the device, when there is one.
 * @details Internal helper; not part of the public API.
 * @tparam S Shape type, with rebasedView(const Pool&).
 * @param[in]     a_shape   The shape, valid on the host.
 * @param[in,out] a_pool    The pool it lives in (frozen when mirrored).
 * @param[in]     a_domains Each domain's own shape, in the same pool.
 * @return The mirror; empty without a device.
 */
template <class S>
inline DeviceMirror<S>
mirrorOf(const S& a_shape, Pool& a_pool, const std::vector<DomainShape<S>>& a_domains)
{
  DeviceMirror<S> mirror;

  if (GPU::enabled && GPU::deviceAvailable()) {
    a_pool.freeze();

    mirror.m_pool  = std::make_unique<Pool>(Pool::mirror(a_pool, GPU::memoryResource()));
    mirror.m_shape = std::make_unique<S>(a_shape.rebasedView(*mirror.m_pool));

    for (const DomainShape<S>& domain : a_domains) {
      mirror.m_domains.push_back(DomainShape<S>{domain.m_shape.rebasedView(*mirror.m_pool), domain.m_wholeRegion});
    }
  }

  return mirror;
}

/**
 * @brief Open the window on a shape that lives in a pool: on the GPU, through a mirror of the pool, in a GPU build with
 * a device and a window to open; on the host otherwise.
 * @details Internal helper; not part of the public API.
 * @tparam S Shape type, with rebasedView(const Pool&).
 * @param[in]     a_shape    The shape, valid on the host.
 * @param[in,out] a_pool     The pool it lives in (frozen when mirrored).
 * @param[in]     a_camera   Initial camera.
 * @param[in]     a_settings Settings.
 * @param[in]     a_argc     Argument count.
 * @param[in]     a_argv     Arguments.
 * @param[in]     a_names    Names of the regions, materials, surfaces and groups, or null.
 * @param[in]     a_domains  Each domain's own shape, in the same pool, or null.
 */
template <class S>
inline void
startInPool(const S&                           a_shape,
            Pool&                              a_pool,
            const Camera<ShapePrecision<S>>&   a_camera,
            const Settings<ShapePrecision<S>>& a_settings,
            int                                a_argc,
            char**                             a_argv,
            const RegionNames*                 a_names,
            const std::vector<DomainShape<S>>* a_domains = nullptr)
{
  using T = ShapePrecision<S>;

  // Mirror only when a window will open; the mirror lives as long as the window.
  if (!canOpen(a_argc, a_argv)) {
    return;
  }

  const DeviceMirror<S> mirror =
    mirrorOf(a_shape, a_pool, (a_domains != nullptr) ? *a_domains : std::vector<DomainShape<S>>());

  start<T, S>(a_shape,
              mirror.m_shape.get(),
              a_camera,
              a_settings,
              a_argc,
              a_argv,
              a_names,
              a_domains,
              (mirror.m_shape != nullptr && a_domains != nullptr) ? &mirror.m_domains : nullptr);
}

} // namespace ViewerDetail

template <class S>
inline void
view(const S& a_shape, int a_argc, char** a_argv)
{
  using T = ShapePrecision<S>;

  ViewerDetail::start<T, S>(a_shape, nullptr, ViewerDetail::initialCamera<T>(a_shape), Settings<T>(), a_argc, a_argv);
}

template <class S>
inline void
view(const S&                           a_shape,
     const Camera<ShapePrecision<S>>&   a_camera,
     const Settings<ShapePrecision<S>>& a_settings,
     int                                a_argc,
     char**                             a_argv)
{
  ViewerDetail::start<ShapePrecision<S>, S>(a_shape, nullptr, a_camera, a_settings, a_argc, a_argv);
}

template <class S>
inline void
view(const S& a_shape, const S& a_deviceShape, int a_argc, char** a_argv)
{
  using T = ShapePrecision<S>;

  ViewerDetail::start<T, S>(
    a_shape, &a_deviceShape, ViewerDetail::initialCamera<T>(a_shape), Settings<T>(), a_argc, a_argv);
}

template <class S>
inline void
view(const S&                           a_shape,
     const S&                           a_deviceShape,
     const Camera<ShapePrecision<S>>&   a_camera,
     const Settings<ShapePrecision<S>>& a_settings,
     int                                a_argc,
     char**                             a_argv)
{
  ViewerDetail::start<ShapePrecision<S>, S>(a_shape, &a_deviceShape, a_camera, a_settings, a_argc, a_argv);
}

template <class S>
inline void
view(const S& a_shape, Pool& a_pool, int a_argc, char** a_argv)
{
  using T = ShapePrecision<S>;

  view(a_shape, a_pool, ViewerDetail::initialCamera<T>(a_shape), Settings<T>(), a_argc, a_argv);
}

template <class S>
inline void
view(const S&                           a_shape,
     Pool&                              a_pool,
     const Camera<ShapePrecision<S>>&   a_camera,
     const Settings<ShapePrecision<S>>& a_settings,
     int                                a_argc,
     char**                             a_argv)
{
  ViewerDetail::startInPool(a_shape, a_pool, a_camera, a_settings, a_argc, a_argv, nullptr);
}

template <class S>
inline void
view(const S&                           a_shape,
     const Camera<ShapePrecision<S>>&   a_camera,
     const Settings<ShapePrecision<S>>& a_settings,
     const RegionNames&                 a_names,
     int                                a_argc,
     char**                             a_argv)
{
  ViewerDetail::start<ShapePrecision<S>, S>(a_shape, nullptr, a_camera, a_settings, a_argc, a_argv, &a_names);
}

template <class S>
inline void
view(const S&                           a_shape,
     Pool&                              a_pool,
     const Camera<ShapePrecision<S>>&   a_camera,
     const Settings<ShapePrecision<S>>& a_settings,
     const RegionNames&                 a_names,
     int                                a_argc,
     char**                             a_argv)
{
  ViewerDetail::startInPool(a_shape, a_pool, a_camera, a_settings, a_argc, a_argv, &a_names);
}

template <class S>
inline void
view(const S&                           a_shape,
     Pool&                              a_pool,
     const Camera<ShapePrecision<S>>&   a_camera,
     const Settings<ShapePrecision<S>>& a_settings,
     const RegionNames&                 a_names,
     const std::vector<DomainShape<S>>& a_domains,
     int                                a_argc,
     char**                             a_argv)
{
  ViewerDetail::startInPool(a_shape, a_pool, a_camera, a_settings, a_argc, a_argv, &a_names, &a_domains);
}

} // namespace EBGeometry::Render

#endif

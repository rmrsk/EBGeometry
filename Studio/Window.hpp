// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// ebgstudio's window: a Render::Viewer's frame filling an SDL2 window, its marks drawn over it, and the panels in Dear
// ImGui (Panels.hpp) over both, drawn through SDL2's renderer. Input goes to the panels when ImGui wants it, and to the
// viewer otherwise, through the library's own key bindings. The window lives across the model's reloads.

#ifndef EBGEOMETRY_STUDIO_WINDOW_HPP
#define EBGEOMETRY_STUDIO_WINDOW_HPP

#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include "EBGeometry.hpp"
#include "Panels.hpp"

namespace Studio {

// The window, its renderer and its ImGui context, open from construction to destruction.
class Window
{
public:
  // Open a window of a size, in screen units; ok() says whether it opened.
  Window(const int a_width, const int a_height)
  {
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
      std::printf("ebgstudio: the window could not start SDL (%s)\n", SDL_GetError());

      return;
    }

    m_window = SDL_CreateWindow("ebgstudio",
                                SDL_WINDOWPOS_CENTERED,
                                SDL_WINDOWPOS_CENTERED,
                                a_width,
                                a_height,
                                SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    m_screen = (m_window != nullptr) ? SDL_CreateRenderer(m_window, -1, SDL_RENDERER_ACCELERATED) : nullptr;

    if (m_screen == nullptr) {
      std::printf("ebgstudio: the window could not open (%s)\n", SDL_GetError());

      return;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();

    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // The panels' places and sizes are kept between runs, beside the binary's working directory.
    io.IniFilename = "ebgstudio-imgui.ini";

    ImGui::StyleColorsDark();

    // The display's content scale, as its DPI gives it: a monitor that reports no real size (1 mm across, say) gives an
    // absurd one, which would draw every panel far larger than the window, so only a plausible one is taken.
    const float reported = ImGui_ImplSDL2_GetContentScaleForDisplay(0);
    const float scale    = (reported >= 1.0F && reported <= 3.0F) ? reported : 1.0F;

    ImGui::GetStyle().ScaleAllSizes(scale);
    ImGui::GetStyle().FontScaleDpi = scale;

    ImGui_ImplSDL2_InitForSDLRenderer(m_window, m_screen);
    ImGui_ImplSDLRenderer2_Init(m_screen);

    m_ok = true;
  }

  Window(const Window&) = delete;
  Window&
  operator=(const Window&) = delete;

  ~Window()
  {
    if (m_ok) {
      ImGui_ImplSDLRenderer2_Shutdown();
      ImGui_ImplSDL2_Shutdown();
      ImGui::DestroyContext();
    }

    if (m_frame != nullptr) {
      SDL_DestroyTexture(m_frame);
    }

    if (m_screen != nullptr) {
      SDL_DestroyRenderer(m_screen);
    }

    if (m_window != nullptr) {
      SDL_DestroyWindow(m_window);
    }

    SDL_Quit();
  }

  // Whether the window opened.
  bool
  ok() const noexcept
  {
    return m_ok;
  }

  // Run a viewer in the window until it closes (false) or the hooks ask to reload (true).
  template <class S>
  bool
  run(EBGeometry::Render::Viewer<S>&                                          a_viewer,
      EBGeometry::Render::ViewerDetail::Hooks<EBGeometry::ShapePrecision<S>>& a_hooks,
      const std::vector<TreeNode>&                                            a_tree,
      const uint32_t                                                          a_numRegions)
  {
    using namespace EBGeometry;

    ImGuiIO& io = ImGui::GetIO();

    // The frame's size in pixels, and pixels per screen unit (2 on a high-DPI display).
    const auto fit = [&]() {
      int pixelsW = 1;
      int pixelsH = 1;
      int unitsW  = 1;
      int unitsH  = 1;

      SDL_GetRendererOutputSize(m_screen, &pixelsW, &pixelsH);
      SDL_GetWindowSize(m_window, &unitsW, &unitsH);

      m_scale = float(Math::max(pixelsH, 1)) / float(Math::max(unitsH, 1));

      a_viewer.resize(uint32_t(Math::max(pixelsW, 1)), uint32_t(Math::max(pixelsH, 1)), m_scale);
    };

    fit();

    // The viewer's frame number shown (a new viewer, or a reload, uploads its frame again).
    uint64_t shown = uint64_t(-1);

    // Whether a button's press went to the viewer, so that its release does too.
    bool pressed[3] = {false, false, false};

    while (a_viewer.running()) {
      if (a_hooks.m_reload && a_hooks.m_reload()) {
        return true;
      }

      // Wait a little for the first event, then take every one that is queued.
      SDL_Event event;

      bool got = SDL_WaitEventTimeout(&event, 16) != 0;

      while (got) {
        ImGui_ImplSDL2_ProcessEvent(&event);

        const Render::Modifiers mods = Render::ViewerDetail::modifiersOf(Uint16(SDL_GetModState()));

        switch (event.type) {
        case SDL_QUIT: {
          return false;
        }
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEBUTTONUP: {
          const int which = (event.button.button == SDL_BUTTON_LEFT)     ? 0
                            : (event.button.button == SDL_BUTTON_MIDDLE) ? 1
                            : (event.button.button == SDL_BUTTON_RIGHT)  ? 2
                                                                         : -1;

          if (which < 0) {
            break;
          }

          const Render::Button button = (which == 0)   ? Render::Button::Left
                                        : (which == 1) ? Render::Button::Middle
                                                       : Render::Button::Right;
          const float          x      = float(event.button.x) * m_scale;
          const float          y      = float(event.button.y) * m_scale;

          if (event.type == SDL_MOUSEBUTTONDOWN && !io.WantCaptureMouse) {
            a_viewer.pointerDown(x, y, button, mods);

            pressed[which] = true;
          }
          else if (event.type == SDL_MOUSEBUTTONUP && pressed[which]) {
            a_viewer.pointerUp(x, y, button, mods, event.button.clicks);

            pressed[which] = false;
          }

          break;
        }
        case SDL_MOUSEMOTION: {
          if (!io.WantCaptureMouse || pressed[0] || pressed[1] || pressed[2]) {
            a_viewer.pointerMove(float(event.motion.x) * m_scale, float(event.motion.y) * m_scale, mods);
          }

          break;
        }
        case SDL_MOUSEWHEEL: {
          if (!io.WantCaptureMouse && event.wheel.y != 0) {
            int mouseX = 0;
            int mouseY = 0;

            SDL_GetMouseState(&mouseX, &mouseY);

            a_viewer.wheel(float(mouseX) * m_scale, float(mouseY) * m_scale, event.wheel.y, mods);
          }

          break;
        }
        case SDL_WINDOWEVENT: {
          if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
            fit();
          }

          break;
        }
        case SDL_TEXTINPUT: {
          if (a_viewer.wantsText() && !io.WantTextInput) {
            a_viewer.text(event.text.text);
          }

          break;
        }
        case SDL_KEYDOWN: {
          Render::Key key = Render::Key::A;

          if (!io.WantCaptureKeyboard && Render::ViewerDetail::keyOf(event.key.keysym, key)) {
            a_viewer.key(key, Render::ViewerDetail::modifiersOf(event.key.keysym.mod));
          }

          break;
        }
        default: {
          break;
        }
        }

        got = SDL_PollEvent(&event) != 0;
      }

      if (!a_viewer.running()) {
        break;
      }

      (void)a_viewer.update();

      for (const std::string& message : a_viewer.takeMessages()) {
        std::printf("ebgstudio: %s\n", message.c_str());

        m_log.push_back(message);
      }

      std::fflush(stdout);

      // The frame, uploaded when it changed.
      if (a_viewer.frameNumber() != shown) {
        const Render::Image& image = a_viewer.frame();

        shown = a_viewer.frameNumber();

        if (image.m_width > 0U && image.m_height > 0U) {
          if (m_frame == nullptr || m_frameW != int(image.m_width) || m_frameH != int(image.m_height)) {
            if (m_frame != nullptr) {
              SDL_DestroyTexture(m_frame);
            }

            m_frameW = int(image.m_width);
            m_frameH = int(image.m_height);
            m_frame =
              SDL_CreateTexture(m_screen, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, m_frameW, m_frameH);
          }

          SDL_UpdateTexture(m_frame, nullptr, image.m_pixels.data(), 4 * m_frameW);
        }
      }

      ImGui_ImplSDLRenderer2_NewFrame();
      ImGui_ImplSDL2_NewFrame();
      ImGui::NewFrame();

      // The frame behind everything, then the marks over it, in screen units.
      ImDrawList* back = ImGui::GetBackgroundDrawList();

      if (m_frame != nullptr) {
        back->AddImage(ImTextureRef(ImTextureID(reinterpret_cast<intptr_t>(m_frame))), ImVec2(0, 0), io.DisplaySize);
      }

      for (const Render::ViewerMark& mark : a_viewer.marks()) {
        const ImU32 color = IM_COL32((mark.m_color >> 24U) & 0xFFU,
                                     (mark.m_color >> 16U) & 0xFFU,
                                     (mark.m_color >> 8U) & 0xFFU,
                                     mark.m_color & 0xFFU);
        const float side  = mark.m_width / m_scale;

        if (mark.m_marker) {
          const ImVec2 center(mark.m_x0 / m_scale, mark.m_y0 / m_scale);

          back->AddRectFilled(ImVec2(center.x - 0.5F * side, center.y - 0.5F * side),
                              ImVec2(center.x + 0.5F * side, center.y + 0.5F * side),
                              color);
        }
        else {
          back->AddLine(ImVec2(mark.m_x0 / m_scale, mark.m_y0 / m_scale),
                        ImVec2(mark.m_x1 / m_scale, mark.m_y1 / m_scale),
                        color,
                        side);
        }
      }

      // The menu bar, the panels, the status.
      if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("Panels")) {
          ImGui::MenuItem("Render", nullptr, &m_shown.m_render);
          ImGui::MenuItem("Section plane", nullptr, &m_shown.m_section);

          if constexpr (hasRegionVisibility<S>) {
            ImGui::MenuItem("Regions and materials", nullptr, &m_shown.m_regions);
            ImGui::MenuItem("Picking and surface groups", nullptr, &m_shown.m_viewer);
          }

          ImGui::MenuItem("CSG tree", nullptr, &m_shown.m_tree);
          ImGui::MenuItem("Messages", nullptr, &m_shown.m_log);
          ImGui::MenuItem("Keys", nullptr, &m_shown.m_keys);
          ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
      }

      if (m_shown.m_render) {
        renderPanel(a_viewer, m_shown.m_render);
      }

      if (m_shown.m_section) {
        sectionPanel(a_viewer, m_shown.m_section);
      }

      if constexpr (hasRegionVisibility<S>) {
        if (m_shown.m_regions) {
          regionsPanel(a_viewer, a_numRegions, m_shown.m_regions);
        }

        if (m_shown.m_viewer) {
          viewerPanel(a_viewer, m_shown.m_viewer);
        }
      }
      else {
        (void)a_numRegions;
      }

      if (m_shown.m_tree) {
        treePanel(a_viewer, a_tree, m_shown.m_tree);
      }

      if (m_shown.m_keys) {
        keysPanel(a_viewer, m_shown.m_keys);
      }

      if (m_shown.m_log) {
        if (ImGui::Begin("Messages", &m_shown.m_log)) {
          for (const std::string& line : m_log) {
            ImGui::TextUnformatted(line.c_str());
          }

          if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
            ImGui::SetScrollHereY(1.0F);
          }
        }

        ImGui::End();
      }

      // The status, and the question asked for typed text, at the bottom.
      {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();

        ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x, viewport->WorkPos.y + viewport->WorkSize.y),
                                ImGuiCond_Always,
                                ImVec2(0.0F, 1.0F));
        ImGui::SetNextWindowBgAlpha(0.6F);

        const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize |
                                       ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing |
                                       ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoMove;

        if (ImGui::Begin("Status", nullptr, flags)) {
          if (a_viewer.wantsText()) {
            ImGui::TextUnformatted(a_viewer.title().c_str());
          }

          for (const std::string& line : a_viewer.status()) {
            ImGui::TextUnformatted(line.c_str());
          }
        }

        ImGui::End();
      }

      ImGui::Render();

      SDL_RenderSetScale(m_screen, io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);
      SDL_SetRenderDrawColor(m_screen, 0, 0, 0, 255);
      SDL_RenderClear(m_screen);

      ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), m_screen);

      SDL_RenderPresent(m_screen);

      // The title, with the program's note.
      const std::string note  = a_hooks.m_note ? a_hooks.m_note() : std::string();
      const std::string title = a_viewer.title() + (note.empty() ? "" : " | " + note);

      if (title != m_title) {
        m_title = title;

        SDL_SetWindowTitle(m_window, title.c_str());
      }
    }

    return false;
  }

private:
  SDL_Window*              m_window = nullptr;
  SDL_Renderer*            m_screen = nullptr;
  SDL_Texture*             m_frame  = nullptr;
  int                      m_frameW = 0;
  int                      m_frameH = 0;
  float                    m_scale  = 1.0F;
  bool                     m_ok     = false;
  PanelsShown              m_shown;
  std::vector<std::string> m_log;
  std::string              m_title;
};

} // namespace Studio

#endif

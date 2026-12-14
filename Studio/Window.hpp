// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// ebgstudio's window: a menu bar, panes side by side and a status bar around a Render::Viewer's frame, in Dear ImGui
// drawn through SDL2's renderer. On the left the outliner (the CSG tree, the regions, the surface groups), on the right
// the inspector of what is selected over the render and section settings, under the frame the model's text and the
// messages. No pane covers the frame: the viewer renders at the size of the space left to it. Input over the frame goes
// to the viewer, through the library's own key bindings; the rest to the panes. The window lives across the model's
// reloads.

#ifndef EBGEOMETRY_STUDIO_WINDOW_HPP
#define EBGEOMETRY_STUDIO_WINDOW_HPP

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include "Creator.hpp"
#include "EBGeometry.hpp"
#include "Panels.hpp"
#include "Source/EBGeometry_LanguageEdit.hpp"
#include "Theme.hpp"
#include "portable-file-dialogs.h"

// The fonts, compiled into the binary (the GNUmakefile makes _deps/studio-fonts.cpp from the pinned font files): Inter
// for the panes, JetBrains Mono for the model's text and the messages.
extern const char StudioInter_compressed_data_base85[];
extern const char StudioMono_compressed_data_base85[];

namespace Studio {

// The window, its renderer and its ImGui context, open from construction to destruction.
class Window
{
public:
  // Open a window over most of the screen, or of a size in screen units when the screen's is unknown; ok() says
  // whether it opened.
  Window(const int a_width, const int a_height)
  {
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
      std::printf("ebgstudio: the window could not start SDL (%s)\n", SDL_GetError());

      return;
    }

    // The window opens over most of the screen it opens on (its usable part, without the desktop's bars), so that the
    // view keeps a good share of it beside the panes; the size asked for is taken when the screen's is unknown.
    int      width  = a_width;
    int      height = a_height;
    SDL_Rect usable{};

    if (SDL_GetDisplayUsableBounds(0, &usable) == 0 && usable.w > 0 && usable.h > 0) {
      width  = int(0.85F * float(usable.w));
      height = int(0.85F * float(usable.h));
    }

    m_window = SDL_CreateWindow("ebgstudio",
                                SDL_WINDOWPOS_CENTERED,
                                SDL_WINDOWPOS_CENTERED,
                                width,
                                height,
                                SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    m_screen = (m_window != nullptr) ? SDL_CreateRenderer(m_window, -1, SDL_RENDERER_ACCELERATED) : nullptr;

    if (m_screen == nullptr) {
      std::printf("ebgstudio: the window could not open (%s)\n", SDL_GetError());

      return;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();

    // The layout is the window's own (nothing is moved, or kept between runs), and keys go to the viewer unless a
    // pane's field is being typed in: ImGui's keyboard navigation would keep them whenever a pane has the focus.
    io.IniFilename                       = nullptr;
    io.ConfigWindowsMoveFromTitleBarOnly = true;

    ImGui::StyleColorsDark();

    // The display's content scale, as its DPI gives it: a monitor that reports no real size (1 mm across, say) gives an
    // absurd one, which would draw every pane far larger than the window, so only a plausible one is taken.
    const float reported = ImGui_ImplSDL2_GetContentScaleForDisplay(0);

    m_dpi = (reported >= 1.0F && reported <= 3.0F) ? reported : 1.0F;

    // The fonts, at the size the panes are laid out for; the user's text size scales them.
    m_sans = io.Fonts->AddFontFromMemoryCompressedBase85TTF(StudioInter_compressed_data_base85, FontSize);
    m_mono = io.Fonts->AddFontFromMemoryCompressedBase85TTF(StudioMono_compressed_data_base85, FontSize);

    ImGui::GetStyle().FontSizeBase = FontSize;

    // The user's choices from the last run, then the theme.
    loadSettings();

    ImGui::GetStyle().FontScaleMain = m_textScale;

    applyTheme(m_theme, m_dpi);

    m_left *= m_dpi;
    m_right *= m_dpi;
    m_bottom *= m_dpi;
    m_upper *= m_dpi;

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
      saveSettings();

      ImGui_ImplSDLRenderer2_Shutdown();
      ImGui_ImplSDL2_Shutdown();
      ImGui::DestroyContext();
    }

    if (m_frame != nullptr) {
      SDL_DestroyTexture(m_frame);
    }

    if (m_colorbar != nullptr) {
      SDL_DestroyTexture(m_colorbar);
    }

    if (m_screen != nullptr) {
      SDL_DestroyRenderer(m_screen);
    }

    if (m_window != nullptr) {
      SDL_DestroyWindow(m_window);
    }

    SDL_Quit();
  }

  // The user's choices of how to render, given to settings: this run's, starting from one ray per pixel, with shadows
  // and ambient occlusion. The library's defaults are for a finished picture; a model being edited is better served by
  // a frame that is ready at once. They are not kept between runs: every run starts from these.
  template <class T>
  void
  renderChoices(EBGeometry::Render::Settings<T>& a_settings) const
  {
    a_settings.m_shadows       = m_shadows;
    a_settings.m_occlusion     = m_occlusion;
    a_settings.m_supersampling = m_raysPerSide;
  }

  // The look of the backdrop and the floor that goes with the theme: a dark grid under a dark theme, a light grid
  // under a light one.
  EBGeometry::Render::Look
  themeLook() const noexcept
  {
    const bool dark = m_theme == Theme::StudioDark || m_theme == Theme::ImGuiDark;

    return dark ? EBGeometry::Render::Look::DarkGrid : EBGeometry::Render::Look::LightGrid;
  }

  // Whether the floor follows the theme when it changes: when the model's view block gives no look of its own.
  void
  followTheme(const bool a_follow) noexcept
  {
    m_lookFollows = a_follow;
  }

  // A note for the messages (and the terminal).
  void
  note(const std::string& a_note)
  {
    std::printf("ebgstudio: %s\n", a_note.c_str());

    m_log.push_back(a_note);
  }

  // The gallery of models: beside the program (Models/gallery/model.ebg in the folder it is in, as both builds of its own
  // put it), else in the Models folder the build names (a build in the project's tree); "" when there is none.
  static std::string
  galleryPath()
  {
    static const std::string path = [] {
      std::vector<std::filesystem::path> folders;

      if (char* base = SDL_GetBasePath()) {
        folders.emplace_back(std::filesystem::path(base) / "Models");

        SDL_free(base);
      }

#ifdef EBGEOMETRY_STUDIO_MODELS
      folders.emplace_back(EBGEOMETRY_STUDIO_MODELS);
#endif

      for (const std::filesystem::path& folder : folders) {
        const std::filesystem::path gallery = folder / "gallery" / "model.ebg";

        std::error_code ec;

        if (std::filesystem::is_regular_file(gallery, ec)) {
          return gallery.string();
        }
      }

      return std::string();
    }();

    return path;
  }

  // The window with no model: the menus (File > New, Open, Quit; the view's theme and text size), the messages, and a
  // word in the frame on how to begin. False when the window is closed; true when File > New or Open asks for a model
  // (the session's request).
  bool
  runEmpty(Session& a_session)
  {
    m_session = &a_session;

    a_session.m_request = Request::None;

    SDL_SetWindowTitle(m_window, "ebgstudio");

    m_title.clear();

    while (!m_quit) {
      SDL_Event event;

      bool got = SDL_WaitEventTimeout(&event, 50) != 0;

      while (got) {
        ImGui_ImplSDL2_ProcessEvent(&event);

        if (event.type == SDL_QUIT) {
          return false;
        }

        if (event.type == SDL_KEYDOWN && (event.key.keysym.mod & KMOD_CTRL) != 0) {
          if (event.key.keysym.sym == SDLK_o) {
            this->proceed(Then::Open);
          }
          else if (event.key.keysym.sym == SDLK_n) {
            this->proceed(Then::New);
          }
          else if (event.key.keysym.sym == SDLK_q) {
            return false;
          }
        }

        got = SDL_PollEvent(&event) != 0;
      }

      if (a_session.m_request != Request::None) {
        return true;
      }

      if (m_restyle) {
        m_restyle = false;

        ImGui::GetStyle().FontScaleMain = m_textScale;

        applyTheme(m_theme, m_dpi);
      }

      ImGui_ImplSDLRenderer2_NewFrame();
      ImGui_ImplSDL2_NewFrame();
      ImGui::NewFrame();

      if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
          if (ImGui::MenuItem("New", "Ctrl+N")) {
            this->proceed(Then::New);
          }

          if (ImGui::MenuItem("Open...", "Ctrl+O")) {
            this->proceed(Then::Open);
          }

          ImGui::Separator();

          if (ImGui::MenuItem("Quit", "Ctrl+Q")) {
            m_quit = true;
          }

          ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("View")) {
          this->styleMenus();
          ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
      }

      // The frame's place: a word on how to begin, and the messages under it.
      const ImGuiViewport* viewport = ImGui::GetMainViewport();
      const float          bar      = ImGui::GetFrameHeight();

      ImGui::SetNextWindowPos(ImVec2(viewport->Pos.x, viewport->Pos.y + bar));
      ImGui::SetNextWindowSize(ImVec2(viewport->Size.x, viewport->Size.y - bar));

      const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                     ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus;

      if (ImGui::Begin("##empty", nullptr, flags)) {
        const char* hint = "No model open: File > New starts one, File > Open (Ctrl+O) opens one.";
        const float wide = ImGui::CalcTextSize(hint).x;

        ImGui::SetCursorPos(
          ImVec2(std::max(0.5F * (ImGui::GetWindowWidth() - wide), 0.0F), 0.4F * ImGui::GetWindowHeight()));
        ImGui::TextDisabled("%s", hint);

        // A quiet way into the gallery of models, when it is beside the program.
        const std::string gallery = this->galleryPath();

        if (!gallery.empty()) {
          const char* link = "or browse the gallery";

          ImGui::SetCursorPosX(std::max(0.5F * (ImGui::GetWindowWidth() - ImGui::CalcTextSize(link).x), 0.0F));

          if (ImGui::TextLink(link)) {
            a_session.m_request     = Request::Open;
            a_session.m_requestPath = gallery;
          }
        }

        if (!m_log.empty()) {
          ImGui::SetCursorPosX(ImGui::GetStyle().WindowPadding.x);
          PanelsDetail::heading("Messages");
          ImGui::PushFont(m_mono, 0.0F);

          for (const std::string& line : m_log) {
            ImGui::TextUnformatted(line.c_str());
          }

          ImGui::PopFont();
        }
      }

      ImGui::End();

      ImGui::Render();

      const ImVec4 behind = ImGui::GetStyle().Colors[ImGuiCol_WindowBg];

      SDL_RenderSetScale(m_screen, ImGui::GetIO().DisplayFramebufferScale.x, ImGui::GetIO().DisplayFramebufferScale.y);
      SDL_SetRenderDrawColor(
        m_screen, Uint8(255.0F * behind.x), Uint8(255.0F * behind.y), Uint8(255.0F * behind.z), 255);
      SDL_RenderClear(m_screen);

      ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), m_screen);

      SDL_RenderPresent(m_screen);
    }

    return false;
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
      const ModelPanes&                                                       a_model,
      Session&                                                                a_session)
  {
    using namespace EBGeometry;

    m_session = &a_session;

    ImGuiIO& io = ImGui::GetIO();

    readSources(a_model.m_files);

    m_sourcesRead = a_session.m_document.generation();

    if (m_node >= a_model.m_tree.size()) {
      m_node = NoNode;
    }

    // The marks follow the model read: a mark whose node is no longer the one marked (the same call, names and place
    // in the text; the numbering moves after an edit) is dropped, and so is a ticked part no longer offered.
    const auto whatIs = [&](const uint32_t a_node) {
      const TreeNode& node = a_model.m_tree[a_node];

      return node.m_call + "|" + node.m_names + "|" + node.m_file + "|" + std::to_string(node.m_begin);
    };

    for (auto at = m_marked.begin(); at != m_marked.end();) {
      const auto seen = m_markedCalls.find(*at);

      if (*at >= a_model.m_tree.size() || (seen != m_markedCalls.end() && seen->second != whatIs(*at))) {
        at = m_marked.erase(at);
      }
      else {
        ++at;
      }
    }

    for (auto at = m_markedCalls.begin(); at != m_markedCalls.end();) {
      at = std::find(m_marked.begin(), m_marked.end(), at->first) == m_marked.end() ? m_markedCalls.erase(at) : ++at;
    }

    m_ticked.erase(std::remove_if(m_ticked.begin(),
                                  m_ticked.end(),
                                  [&](const std::string& a_part) {
                                    return std::find(a_model.m_parts.begin(), a_model.m_parts.end(), a_part) ==
                                           a_model.m_parts.end();
                                  }),
                   m_ticked.end());

    m_picked = NoNode;
    m_anchor = NoNode;

    // A shape just dropped into the frame: selected, so that the Tree mode shows its arguments to fine-tune.
    if (!m_selectNamed.empty()) {
      for (uint32_t n = 0; n < a_model.m_tree.size(); n++) {
        if ((", " + a_model.m_tree[n].m_names + ",").find(", " + m_selectNamed + ",") != std::string::npos) {
          m_marked.clear();
          select(a_model.m_tree, n);

          break;
        }
      }

      m_selectNamed.clear();
    }

    m_fitW = 0;
    m_fitH = 0;

    // The viewer's frame number shown (a new viewer, or a reload, uploads its frame again).
    uint64_t shown = uint64_t(-1);

    // Whether a button's press went to the viewer, so that its release does too.
    bool pressed[3] = {false, false, false};

    while (a_viewer.running() && !m_quit) {
      // A new mark is known by what its node is in the model it was made in (an unmarked node is forgotten).
      for (auto at = m_markedCalls.begin(); at != m_markedCalls.end();) {
        at = std::find(m_marked.begin(), m_marked.end(), at->first) == m_marked.end() ? m_markedCalls.erase(at) : ++at;
      }

      for (const uint32_t node : m_marked) {
        if (node < a_model.m_tree.size() && m_markedCalls.count(node) == 0) {
          m_markedCalls[node] = whatIs(node);
        }
      }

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
          this->quit();

          break;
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
          const ImVec2         at     = inFrame(float(event.button.x), float(event.button.y));

          // A right click opens the frame's menu (what to pick there; in Create, first the body there is picked, and
          // the menu is its); a right drag is still the viewer's zoom: the press waits until the pointer moves or is
          // released.
          if (which == 2 && event.type == SDL_MOUSEBUTTONDOWN && m_overFrame && !a_viewer.wantsText()) {
            m_rightHeld = true;
            m_rightAt   = at;
            m_rightFrom = ImVec2(float(event.button.x), float(event.button.y));

            break;
          }
          if (which == 2 && event.type == SDL_MOUSEBUTTONUP && m_rightHeld) {
            m_rightHeld = false;

            // In Create and Tree the body is picked first, as a click (with Ctrl, added) would; the menu's pick of
            // the same kind then does not pick again (a second Ctrl pick would take it back out).
            m_frameMenuPicked = m_mode == Mode::Create || m_mode == Mode::Tree;

            if (m_frameMenuPicked) {
              this->pickAt(a_viewer, at, mods);
            }

            m_frameMenu     = true;
            m_frameMenuAt   = at;
            m_frameMenuMods = mods;

            break;
          }

          if (event.type == SDL_MOUSEBUTTONDOWN && m_overFrame) {
            a_viewer.pointerDown(at.x, at.y, button, mods);

            pressed[which] = true;
          }
          else if (event.type == SDL_MOUSEBUTTONUP && pressed[which]) {
            const auto before = a_viewer.selection().m_pieces;

            a_viewer.pointerUp(at.x, at.y, button, mods, event.button.clicks);

            pressed[which] = false;

            if (which == 0) {
              this->wholeSurface(a_viewer, before);
            }
          }

          break;
        }
        case SDL_MOUSEMOTION: {
          // A right press held back that moves: the viewer's drag after all, from where it was pressed.
          if (m_rightHeld && std::hypot(float(event.motion.x) - m_rightFrom.x, float(event.motion.y) - m_rightFrom.y) >
                               4.0F * ImGui::GetStyle().FontScaleDpi) {
            m_rightHeld = false;

            a_viewer.pointerDown(m_rightAt.x, m_rightAt.y, Render::Button::Right, mods);

            pressed[2] = true;
          }
          if (m_overFrame || pressed[0] || pressed[1] || pressed[2]) {
            const ImVec2 at = inFrame(float(event.motion.x), float(event.motion.y));

            a_viewer.pointerMove(at.x, at.y, mods);
          }

          break;
        }
        case SDL_MOUSEWHEEL: {
          if (m_overFrame && event.wheel.y != 0) {
            int mouseX = 0;
            int mouseY = 0;

            SDL_GetMouseState(&mouseX, &mouseY);

            const ImVec2 at = inFrame(float(mouseX), float(mouseY));

            a_viewer.wheel(at.x, at.y, event.wheel.y, mods);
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

          if (!Render::ViewerDetail::keyOf(event.key.keysym, key)) {
            break;
          }

          const Render::Modifiers held = Render::ViewerDetail::modifiersOf(event.key.keysym.mod);

          // The file's shortcuts work while a field is typed in too (the text being edited is saved with Ctrl + S);
          // other keys then go to the field.
          const bool fileKey = held.m_ctrl && (key == Render::Key::S || key == Render::Key::O ||
                                               key == Render::Key::Q || key == Render::Key::N);

          if (io.WantCaptureKeyboard && !fileKey) {
            break;
          }

          // The studio closes only from File > Quit, Ctrl + Q or the window's own close: the viewer's Q and Escape
          // do not close it (Escape still leaves a question the viewer asks).
          if (key == Render::Key::Q && held.m_ctrl) {
            this->quit();
          }
          else if (key == Render::Key::S && held.m_ctrl) {
            held.m_shift ? this->saveAs() : this->save();
          }
          else if (key == Render::Key::O && held.m_ctrl) {
            this->open();
          }
          else if (key == Render::Key::N && held.m_ctrl) {
            this->newModel();
          }
          else if (key == Render::Key::Q || (key == Render::Key::Escape && !a_viewer.wantsText())) {
            break;
          }
          else if (held.m_ctrl &&
                   (key == Render::Key::Digit1 || key == Render::Key::Digit2 || key == Render::Key::Digit3)) {
            // Ctrl + a digit chooses the left panel's mode (the activity bar): not the viewer's views.
            break;
          }
          else if (key == Render::Key::Delete && !a_viewer.wantsText()) {
            // Delete takes out what the mode open has selected (see deleteKey()), not the viewer's surface group.
            break;
          }
          else {
            a_viewer.key(key, held);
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

      // The choices of how to render, kept for the models opened later in this run.
      m_shadows     = a_viewer.settings().m_shadows;
      m_occlusion   = a_viewer.settings().m_occlusion;
      m_raysPerSide = a_viewer.settings().m_supersampling;

      // Typing that has paused is given to the document, which the model is then read from again.
      if (m_editPending && std::chrono::steady_clock::now() - m_editTyped > std::chrono::milliseconds(400)) {
        this->flushEdit();
      }

      if (a_session.m_document.generation() != m_sourcesRead) {
        readSources(a_model.m_files);

        m_sourcesRead = a_session.m_document.generation();
      }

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

      // A node clicked in the tree is picked in the frame, its surfaces highlighted: the level it is, the outermost
      // node covering the same surfaces (a moved shape's move). The pick's node is then the one already selected, so
      // the tree does not follow it below.
      if (m_treeClicked < a_model.m_tree.size() && (m_mode == Mode::Create || m_mode == Mode::Tree)) {
        uint32_t level = m_treeClicked;

        while (a_model.m_tree[level].m_parent < a_model.m_tree.size() &&
               a_model.m_tree[a_model.m_tree[level].m_parent].m_numSurfaces == a_model.m_tree[level].m_numSurfaces) {
          level = a_model.m_tree[level].m_parent;
        }

        a_viewer.act(EBGeometry::Render::PanelAction::PickNode, level);

        const auto shown = a_viewer.selection();

        m_picked = shown.m_pieces.empty() ? NoNode : shown.m_pieces.back().m_node;
      }

      m_treeClicked = NoNode;

      // A new pick selects its level's node in the tree and in the text.
      const auto selection = a_viewer.selection();
      uint32_t   picked    = selection.m_pieces.empty() ? NoNode : selection.m_pieces.back().m_node;

      // The part clicked has no level node: its shape's node, from its leaf.
      if (!selection.m_pieces.empty() && picked >= a_model.m_tree.size()) {
        const uint32_t leaf = selection.m_pieces.back().m_piece.m_leaf;

        picked = leaf < a_model.m_leafNodes.size() ? a_model.m_leafNodes[leaf] : NoNode;
      }

      if (picked != m_picked) {
        m_picked = picked;

        // In the creator and the tree a click picks a whole body (Ctrl + click marks several, to combine); in Pick,
        // the shape clicked.
        if (picked < a_model.m_tree.size() && m_mode != Mode::Labels && m_mode != Mode::Domain) {
          const uint32_t body = this->bodyOf(a_model, picked);

          if (io.KeyCtrl) {
            if (m_marked.empty() && m_node < a_model.m_tree.size() && m_node != body) {
              m_marked.push_back(m_node);
            }

            const auto at = std::find(m_marked.begin(), m_marked.end(), body);

            if (at != m_marked.end()) {
              m_marked.erase(at);
            }
            else {
              m_marked.push_back(body);
            }
          }
          else {
            m_marked.clear();

            select(a_model.m_tree, body);
          }

          m_anchor = body;
        }
        else if (picked < a_model.m_tree.size()) {
          select(a_model.m_tree, picked);
        }
      }

      // A theme or a text size chosen last frame (the style changes between frames only).
      if (m_restyle) {
        m_restyle = false;

        ImGui::GetStyle().FontScaleMain = m_textScale;

        applyTheme(m_theme, m_dpi);

        // The floor goes with the theme, unless the model gives its own look.
        if (m_lookFollows) {
          Render::Settings<ShapePrecision<S>> settings = a_viewer.settings();

          Render::setLook(settings, this->themeLook());
          a_viewer.setSettings(settings);
        }
      }

      // What was asked to be shown last frame (a node clicked in a pane drawn before another) is shown this one.
      m_reveal  = m_pending;
      m_pending = false;

      ImGui_ImplSDLRenderer2_NewFrame();
      ImGui_ImplSDL2_NewFrame();
      ImGui::NewFrame();

      m_panes = &a_model;

      menuBar(a_viewer);
      layout(a_viewer, a_model);
      statusBar(a_viewer);
      question(a_viewer);
      dialogs();
      createDialog();
      paramDialog();
      combineDialog();

      if (m_showKeys) {
        ImGui::SetNextWindowSize(ImVec2(460.0F, 500.0F), ImGuiCond_FirstUseEver);

        if (ImGui::Begin("Keys", &m_showKeys)) {
          keysPane(a_viewer);
        }

        ImGui::End();
      }

      if (m_showGlossary) {
        ImGui::SetNextWindowSize(ImVec2(36.0F * ImGui::GetFontSize(), 32.0F * ImGui::GetFontSize()),
                                 ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_FirstUseEver, ImVec2(0.5F, 0.5F));

        if (ImGui::Begin("Glossary", &m_showGlossary)) {
          glossaryPane();
        }

        ImGui::End();
      }

      // The viewer's picking, from Model > Picking: the pieces picked, the probe, how a click picks.
      if (m_showPicking) {
        ImGui::SetNextWindowSize(ImVec2(30.0F * ImGui::GetFontSize(), 24.0F * ImGui::GetFontSize()),
                                 ImGuiCond_FirstUseEver);

        if (ImGui::Begin("Picking", &m_showPicking)) {
          pickingPane(a_viewer, {"Color by", "Pick", "Regions", "Surface groups"});
        }

        ImGui::End();
      }

      ImGui::Render();

      // The viewer renders at the size of the space the panes leave the frame.
      fit(a_viewer);

      SDL_RenderSetScale(m_screen, io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);
      const ImVec4 behind = ImGui::GetStyle().Colors[ImGuiCol_WindowBg];

      SDL_SetRenderDrawColor(
        m_screen, Uint8(255.0F * behind.x), Uint8(255.0F * behind.y), Uint8(255.0F * behind.z), 255);
      SDL_RenderClear(m_screen);

      ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), m_screen);

      SDL_RenderPresent(m_screen);

      // The title: the model's name. The program's notes (what was written, why not) go to the messages.
      const std::string note = a_hooks.m_note ? a_hooks.m_note() : std::string();

      if (note != m_note) {
        m_note = note;

        if (!note.empty()) {
          std::printf("ebgstudio: %s\n", note.c_str());

          m_log.push_back(note);
        }
      }

      const std::string title =
        std::string(a_session.m_document.modified() ? "* " : "") + a_model.m_name + " - ebgstudio";

      if (title != m_title) {
        m_title = title;

        SDL_SetWindowTitle(m_window, title.c_str());
      }
    }

    return false;
  }

private:
  // The text's size at a text scale of 1, in screen units.
  static constexpr float FontSize = 15.0F;

  // Where the user's choices are kept between runs: $XDG_CONFIG_HOME/ebgstudio/studio.conf, or ~/.config/... (on
  // Windows, %APPDATA%\ebgstudio\studio.conf); empty for nowhere.
  static std::filesystem::path
  settingsPath()
  {
#if defined(_WIN32)
    const char* appData = std::getenv("APPDATA");

    if (appData != nullptr && *appData != '\0') {
      return std::filesystem::path(appData) / "ebgstudio" / "studio.conf";
    }

    return {};
#else
    const char* config = std::getenv("XDG_CONFIG_HOME");
    const char* home   = std::getenv("HOME");

    if (config != nullptr && *config != '\0') {
      return std::filesystem::path(config) / "ebgstudio" / "studio.conf";
    }

    if (home != nullptr && *home != '\0') {
      return std::filesystem::path(home) / ".config" / "ebgstudio" / "studio.conf";
    }

    return {};
#endif
  }

  // Read the user's choices (the theme, the text's scale, the panes shown and their sizes, the grid lines); a missing
  // or unreadable file leaves the defaults. How to render is not among them, and keys the file no longer holds are
  // ignored.
  void
  loadSettings()
  {
    const std::filesystem::path path = settingsPath();

    std::ifstream in(path);
    std::string   key;
    std::string   equals;
    float         value = 0.0F;

    while (in >> key >> equals >> value) {
      if (key == "theme" && value >= 0.0F && int(value) < NumThemes) {
        m_theme = Theme(int(value));
      }
      else if (key == "text_scale") {
        m_textScale = std::clamp(value, MinTextScale, MaxTextScale);
      }
      else if (key == "outliner_width") {
        m_left = value;
      }
      else if (key == "inspector_width") {
        m_right = value;
      }
      else if (key == "source_height") {
        m_bottom = value;
      }
      else if (key == "upper_height") {
        m_upper = value;
      }
      else if (key == "outliner") {
        m_showOutliner = value != 0.0F;
      }
      else if (key == "inspector") {
        m_showInspector = value != 0.0F;
      }
      else if (key == "source") {
        m_showSource = value != 0.0F;
      }
      else if (key == "grid_lines") {
        m_grid.m_on = value != 0.0F;
      }
      else if (key == "grid_red" || key == "grid_green" || key == "grid_blue" || key == "grid_opacity") {
        const int c = (key == "grid_red") ? 0 : (key == "grid_green") ? 1 : (key == "grid_blue") ? 2 : 3;

        m_grid.m_color[c] = std::clamp(value, 0.0F, 1.0F);
      }
      else if (key == "grid_width") {
        m_grid.m_width = std::clamp(value, 0.5F, 4.0F);
      }
    }
  }

  // Write the user's choices, the panes' sizes independent of the display's scale.
  void
  saveSettings() const
  {
    const std::filesystem::path path = settingsPath();

    if (path.empty()) {
      return;
    }

    std::error_code made;

    std::filesystem::create_directories(path.parent_path(), made);

    std::ofstream out(path);

    out << "theme = " << int(m_theme) << "\n"
        << "text_scale = " << m_textScale << "\n"
        << "outliner_width = " << m_left / m_dpi << "\n"
        << "inspector_width = " << m_right / m_dpi << "\n"
        << "source_height = " << m_bottom / m_dpi << "\n"
        << "upper_height = " << m_upper / m_dpi << "\n"
        << "outliner = " << int(m_showOutliner) << "\n"
        << "inspector = " << int(m_showInspector) << "\n"
        << "source = " << int(m_showSource) << "\n"
        << "grid_lines = " << int(m_grid.m_on) << "\n"
        << "grid_red = " << m_grid.m_color[0] << "\n"
        << "grid_green = " << m_grid.m_color[1] << "\n"
        << "grid_blue = " << m_grid.m_color[2] << "\n"
        << "grid_opacity = " << m_grid.m_color[3] << "\n"
        << "grid_width = " << m_grid.m_width << "\n";
  }

  // A point of the window (screen units) in the frame's pixels.
  ImVec2
  inFrame(const float a_x, const float a_y) const
  {
    return ImVec2((a_x - m_frameAt.x) * m_scale, (a_y - m_frameAt.y) * m_scale);
  }

  // Give the viewer the frame's size in pixels, when it changed, with the pixels per screen unit (2 on a high-DPI
  // display).
  template <class S>
  void
  fit(EBGeometry::Render::Viewer<S>& a_viewer)
  {
    int pixelsW = 1;
    int pixelsH = 1;
    int unitsW  = 1;
    int unitsH  = 1;

    SDL_GetRendererOutputSize(m_screen, &pixelsW, &pixelsH);
    SDL_GetWindowSize(m_window, &unitsW, &unitsH);

    m_scale = float(std::max(pixelsH, 1)) / float(std::max(unitsH, 1));

    const uint32_t width  = uint32_t(std::max(m_frameSize.x * m_scale, 1.0F));
    const uint32_t height = uint32_t(std::max(m_frameSize.y * m_scale, 1.0F));

    if (width != m_fitW || height != m_fitH) {
      m_fitW = width;
      m_fitH = height;

      a_viewer.resize(width, height, m_scale);
    }
  }

  static bool
  endsWith(const std::string& a_text, const std::string& a_end)
  {
    return a_text.size() >= a_end.size() && a_text.compare(a_text.size() - a_end.size(), a_end.size(), a_end) == 0;
  }

  // Read the model's text files for the source pane (the meshes among the files read are left out), keeping the tab
  // shown.
  void
  readSources(const std::vector<std::string>& a_files)
  {
    const std::string shown = (m_file < m_sources.size()) ? m_sources[m_file].m_path : std::string();

    m_sources.clear();

    for (const std::string& path : a_files) {
      if (endsWith(path, ".stl") || endsWith(path, ".obj") || endsWith(path, ".ply") || endsWith(path, ".vtk") ||
          endsWith(path, ".STL") || endsWith(path, ".OBJ") || endsWith(path, ".PLY") || endsWith(path, ".VTK")) {
        continue;
      }

      // The document's own file as it is in memory; the others as they are on disk.
      const std::optional<std::string> read = (m_session != nullptr && m_session->m_document.isFile(path))
                                                ? std::optional<std::string>(m_session->m_document.text())
                                                : Document::readText(path);

      if (!read.has_value()) {
        continue;
      }

      const std::string& bytes = *read;

      if (bytes.find('\0') != std::string::npos) {
        continue;
      }

      SourceFile file;

      const std::size_t slash = path.find_last_of("/\\");

      file.m_path  = path;
      file.m_label = (slash == std::string::npos) ? path : path.substr(slash + 1U);

      std::size_t at = 0;

      while (at <= bytes.size()) {
        const std::size_t end = std::min(bytes.find('\n', at), bytes.size());

        file.m_starts.push_back(uint32_t(at));
        file.m_lines.push_back(bytes.substr(at, end - at));

        at = end + 1U;
      }

      m_sources.push_back(std::move(file));
    }

    m_file = 0;

    for (std::size_t f = 0; f < m_sources.size(); f++) {
      m_file = (m_sources[f].m_path == shown) ? f : m_file;
    }
  }

  // The source file a node is written in, or the number of files for none.
  std::size_t
  sourceOf(const TreeNode& a_node) const
  {
    for (std::size_t f = 0; f < m_sources.size(); f++) {
      if (a_node.m_line > 0U && m_sources[f].m_path == a_node.m_file) {
        return f;
      }
    }

    return m_sources.size();
  }

  // Select a node: the tree opens to it and the text shows it.
  void
  select(const std::vector<TreeNode>& a_tree, const uint32_t a_node)
  {
    m_node    = a_node;
    m_pending = true;

    const std::size_t f = sourceOf(a_tree[a_node]);

    if (f < m_sources.size()) {
      m_file    = f;
      m_pickTab = true;
    }
  }

  // The node whose text holds a byte of a file most closely (the shortest span holding it), else the first written on
  // its line; NoNode for none.
  uint32_t
  nodeAt(const std::vector<TreeNode>& a_tree, const std::size_t a_file, const uint32_t a_byte) const
  {
    const SourceFile& file   = m_sources[a_file];
    const uint32_t    line   = file.lineOf(a_byte);
    uint32_t          best   = NoNode;
    uint32_t          length = uint32_t(-1);

    for (uint32_t n = 0; n < a_tree.size(); n++) {
      const TreeNode& node = a_tree[n];

      if (node.m_line == 0U || node.m_file != file.m_path) {
        continue;
      }

      // The line's text is in the node's, and the node's is shorter than the best's.
      const uint32_t lineEnd = (line < file.m_starts.size()) ? file.m_starts[line] : uint32_t(-1);

      if (node.m_begin < lineEnd && node.m_end > a_byte && node.m_end - node.m_begin < length) {
        best   = n;
        length = node.m_end - node.m_begin;
      }
    }

    return best;
  }

  // The View menu's theme and text size.
  void
  styleMenus()
  {
    if (ImGui::BeginMenu("Theme")) {
      for (int t = 0; t < NumThemes; t++) {
        if (ImGui::MenuItem(themeName(Theme(t)), nullptr, m_theme == Theme(t))) {
          m_theme   = Theme(t);
          m_restyle = true;
        }

        if (t == int(Theme::StudioLight)) {
          ImGui::Separator();
        }
      }

      ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Text size")) {
      if (ImGui::MenuItem("Larger", nullptr, false, m_textScale < MaxTextScale)) {
        m_textScale = std::min(m_textScale + 0.1F, MaxTextScale);
        m_restyle   = true;
      }

      if (ImGui::MenuItem("Smaller", nullptr, false, m_textScale > MinTextScale)) {
        m_textScale = std::max(m_textScale - 0.1F, MinTextScale);
        m_restyle   = true;
      }

      if (ImGui::MenuItem("Default", nullptr, false, m_textScale != 1.0F)) {
        m_textScale = 1.0F;
        m_restyle   = true;
      }

      ImGui::EndMenu();
    }
  }

  // Where new shapes go and how big they are made: the middle of the scene's box (the origin for no box, or one too
  // large to be the scene's) and size 1, the same for every new shape whatever the scene holds; for a shape dropped
  // into the frame, where it was dropped and the size chosen there.
  void
  sceneScale(double a_center[3], double& a_size) const
  {
    // A shape dropped into the frame: where it was dropped, as big as the view there makes sensible.
    if (m_placing) {
      for (int k = 0; k < 3; k++) {
        a_center[k] = m_placeAt[k];
      }

      a_size = m_placeSize;

      return;
    }

    a_size = 1.0;

    for (int k = 0; k < 3; k++) {
      a_center[k] = 0.0;
    }

    if (m_panes == nullptr) {
      return;
    }

    double largest = 0.0;

    for (int k = 0; k < 3; k++) {
      largest = std::max(largest, m_panes->m_boxHigh[k] - m_panes->m_boxLow[k]);
    }

    if (!(largest > 0.0) || largest > 1e12) {
      return;
    }

    for (int k = 0; k < 3; k++) {
      a_center[k] = 0.5 * (m_panes->m_boxLow[k] + m_panes->m_boxHigh[k]);
    }
  }

  // An argument's value in a new call (defaultArgument()), at the scene's middle or where a shape was dropped.
  std::string
  defaultValue(const EBGeometry::Language::BuiltinSpec& a_spec, const EBGeometry::Language::ArgSpec& a_arg) const
  {
    double c[3];
    double s = 1.0;

    this->sceneScale(c, s);

    return defaultArgument(a_spec, a_arg, c, s);
  }

  // A name for a new shape that nothing in the model is named: its built-in's name with the first free number. A name
  // is taken by a node of the tree, a value the object does not use (one taken out of it keeps its definition), a
  // region or a param.
  std::string
  freeName(const std::string& a_base) const
  {
    for (int k = 1;; k++) {
      const std::string name  = a_base + std::to_string(k);
      bool              taken = false;

      if (m_panes != nullptr) {
        for (const TreeNode& node : m_panes->m_tree) {
          taken = taken || (", " + node.m_names + ",").find(", " + name + ",") != std::string::npos;
        }

        for (const std::string& part : m_panes->m_parts) {
          taken = taken || part == name;
        }

        for (const auto& region : m_panes->m_regions) {
          taken = taken || region.first == name;
        }

        for (const ParamItem& param : m_panes->m_params) {
          taken = taken || param.m_name == name;
        }
      }

      if (!taken) {
        return name;
      }
    }
  }

  // Open the Create dialog for a call: a new shape, or an operation on the selected node.
  void
  startForm(const EBGeometry::Language::BuiltinSpec& a_spec, const bool a_wrap)
  {
    m_form        = Form();
    m_form.m_spec = &a_spec;
    m_form.m_wrap = a_wrap;
    m_form.m_into = (m_panes != nullptr && m_node < m_panes->m_tree.size()) ? m_node : NoNode;
    m_form.m_name = a_wrap ? std::string() : this->freeName(a_spec.m_name);
    m_form.m_open = true;

    for (const EBGeometry::Language::ArgSpec& arg : a_spec.m_args) {
      m_form.m_values.push_back(this->defaultValue(a_spec, arg));
    }
  }

  // Whether an argument of the form is the selected node itself (the first operand of an operation it is wrapped in).
  bool
  isOperand(const size_t a_arg) const
  {
    using EBGeometry::Language::ArgKind;

    return m_form.m_wrap && a_arg == 0 && m_form.m_spec->m_args[0].m_kind == ArgKind::Shape;
  }

  // The form's arguments as a call gives them: in order by position up to the first one left out, or a list of shapes,
  // and by key after it; nothing, with the reason, when one needed is empty.
  std::optional<std::vector<std::pair<std::string, std::string>>>
  formArguments(std::string& a_error) const
  {
    using EBGeometry::Language::ArgKind;

    std::vector<std::pair<std::string, std::string>> arguments;

    bool keyed = false;

    for (size_t i = 0; i < m_form.m_spec->m_args.size(); i++) {
      const EBGeometry::Language::ArgSpec& arg   = m_form.m_spec->m_args[i];
      const std::string&                   value = m_form.m_values[i];

      if (this->isOperand(i)) {
        continue;
      }
      if (value.find_first_not_of(" \t") == std::string::npos) {
        if (!arg.m_optional) {
          a_error = std::string("'") + arg.m_name + "' is needed";

          return std::nullopt;
        }

        keyed = true;

        continue;
      }

      arguments.emplace_back((keyed || arg.m_optional) ? std::string(arg.m_name) : std::string(), value);

      keyed = keyed || arg.m_optional || arg.m_kind == ArgKind::Shapes;
    }

    return arguments;
  }

  // The Create menu: shapes by family (each a new body in the scene), a mesh from a file, a param. Combining and the
  // operations on a node are in the creator, the Node menu and the tree's menu (a right click).
  void
  createMenu()
  {
    using namespace EBGeometry::Language;

    const bool empty = m_panes == nullptr || m_panes->m_empty;

    ImGui::TextDisabled("%s", empty ? "The model's object" : "A new body in the scene");

    if (ImGui::BeginMenu("Shape")) {
      for (const Family& family : families()) {
        if (family.m_operation || !ImGui::BeginMenu(family.m_title)) {
          continue;
        }

        for (const char* name : family.m_names) {
          const BuiltinSpec* spec = builtin(name);

          if (spec != nullptr && spec->m_kind == BuiltinKind::Shape && ImGui::MenuItem(tileName(name).c_str())) {
            this->startForm(*spec, false);
          }
        }

        ImGui::EndMenu();
      }

      ImGui::EndMenu();
    }

    if (ImGui::MenuItem("Mesh from a file...")) {
      this->startMeshForm();
    }

    if (ImGui::MenuItem("Parameter...")) {
      this->startParamForm(NoNode, "", "1");
    }
  }

  // The operations a selected node can be wrapped in, by kind, and its removal.
  void
  operationMenus(const bool a_selected)
  {
    using namespace EBGeometry::Language;

    const std::pair<const char*, BuiltinKind> kinds[] = {
      {"Move", BuiltinKind::Transform}, {"Change", BuiltinKind::Modifier}, {"Combine", BuiltinKind::Combination}};

    for (const auto& [title, kind] : kinds) {
      if (ImGui::BeginMenu(title, a_selected)) {
        for (const BuiltinSpec& spec : builtins()) {
          if (spec.m_kind == kind && ImGui::MenuItem(spec.m_name)) {
            this->startForm(spec, true);
          }
        }

        ImGui::EndMenu();
      }
    }

    if (ImGui::MenuItem("Remove operation (keep its shapes)", nullptr, false, a_selected)) {
      Build build;

      build.m_action = Build::Action::Unwrap;
      build.m_node   = m_node;

      this->build(build);
    }

    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
      ImGui::SetTooltip("A move or a modifier gives way to its shape; a combination's shapes take its place");
    }

    const std::vector<uint32_t> deleted = this->toDelete();
    const std::string           label =
      deleted.size() > 1U ? "Delete the " + std::to_string(deleted.size()) + " marked" : std::string("Delete");

    if (ImGui::MenuItem(label.c_str(), "Del", false, a_selected && !deleted.empty())) {
      this->deleteNodes();
    }
  }

  // What Delete takes out: the nodes marked when the selected node is one of them, else the selected node. The object's
  // top, node 0, only when it is a single body: the combination or overlay the scene's bodies make up is not taken out
  // whole by one key; the model left without a body is empty, as a new one.
  std::vector<uint32_t>
  toDelete() const
  {
    const size_t count = m_panes != nullptr ? m_panes->m_tree.size() : 0U;
    const bool   top   = count > 0U && !m_panes->m_tree[0].holdsShapes();

    std::vector<uint32_t> nodes;

    if (m_node < count && std::find(m_marked.begin(), m_marked.end(), m_node) != m_marked.end()) {
      for (const uint32_t node : m_marked) {
        if (node < count && (node != 0U || top)) {
          nodes.push_back(node);
        }
      }
    }
    else if (m_node < count && (m_node != 0U || top)) {
      nodes.push_back(m_node);
    }

    return nodes;
  }

  // Take out what Delete takes out, as one change; why not, in the messages.
  void
  deleteNodes()
  {
    const std::vector<uint32_t> nodes = this->toDelete();

    if (nodes.empty()) {
      return;
    }

    Build build;

    build.m_action = Build::Action::Remove;
    build.m_node   = nodes.front();
    build.m_nodes  = nodes;

    const std::string error = m_session->m_build ? m_session->m_build(build) : std::string("no model to change");

    if (!error.empty()) {
      this->note(error);

      return;
    }

    m_marked.clear();

    m_node   = NoNode;
    m_anchor = NoNode;
  }

  // What a click picks in a mode: a region in Regions, a whole surface in Labels, else the part of a surface clicked
  // (in Create, the body it belongs to is selected from it).
  static PickWhat
  pickOf(const Mode a_mode)
  {
    return (a_mode == Mode::Regions) ? PickWhat::Region : (a_mode == Mode::Labels) ? PickWhat::Surface : PickWhat::Part;
  }

  // Set what a click picks: the viewer picks a part of a surface or a region; a whole surface is the part stepped out
  // to its surface once picked (wholeSurface()).
  template <class S>
  void
  setPick(EBGeometry::Render::Viewer<S>& a_viewer, const PickWhat a_what)
  {
    m_pickWhat = a_what;

    if constexpr (EBGeometry::hasRegionVisibility<S>) {
      a_viewer.act(EBGeometry::Render::PanelAction::PickMode, a_what == PickWhat::Region ? 1U : 0U);
    }
  }

  // A click at a point of the frame, as the viewer takes one (Ctrl: added to what is picked), and stepped out to the
  // whole surface when that is what is picked.
  template <class S>
  void
  pickAt(EBGeometry::Render::Viewer<S>& a_viewer, const ImVec2 a_at, const EBGeometry::Render::Modifiers a_mods)
  {
    const auto before = a_viewer.selection().m_pieces;

    a_viewer.pointerDown(a_at.x, a_at.y, EBGeometry::Render::Button::Left, a_mods);
    a_viewer.pointerUp(a_at.x, a_at.y, EBGeometry::Render::Button::Left, a_mods, 1);

    this->wholeSurface(a_viewer, before);
  }

  // After a click: when whole surfaces are picked and the click picked a new part, step it out to its surface (the
  // viewer's ]). A click that picked nothing new (a drag of the camera) leaves the pick as it was.
  template <class S>
  void
  wholeSurface(EBGeometry::Render::Viewer<S>&                                                     a_viewer,
               const std::vector<EBGeometry::Render::PickedPiece<EBGeometry::ShapePrecision<S>>>& a_before)
  {
    using namespace EBGeometry;

    if (m_pickWhat != PickWhat::Surface) {
      return;
    }

    const auto after = a_viewer.selection().m_pieces;

    // A Ctrl click that took a piece out leaves fewer: none was picked, and the last one left is not the click's.
    if (after.empty() || after.back().m_level != 0U || after.size() < a_before.size()) {
      return;
    }

    const auto& was  = a_before.empty() ? after.back().m_piece : a_before.back().m_piece;
    const auto& now  = after.back().m_piece;
    const bool  same = !a_before.empty() && a_before.size() == after.size() && a_before.back().m_level == 0U &&
                      was.m_surface == now.m_surface && was.m_part == now.m_part &&
                      was.m_ownerRegion == now.m_ownerRegion && was.m_neighborRegion == now.m_neighborRegion;

    if (!same) {
      a_viewer.key(Render::Key::BracketRight, Render::Modifiers());
    }
  }

  // The Delete key: in Create and Tree, what the node menu's Delete takes out; in Domain, the surface group added to.
  template <class S>
  void
  deleteKey(EBGeometry::Render::Viewer<S>& a_viewer)
  {
    if (m_mode == Mode::Create || m_mode == Mode::Tree) {
      this->deleteNodes();
    }
    else if (m_mode == Mode::Domain) {
      const uint32_t group = a_viewer.selection().m_currentGroup;

      if (group < a_viewer.setup().getNumSurfaceGroups()) {
        a_viewer.act(EBGeometry::Render::PanelAction::DeleteGroup, group);
      }
    }
  }

  // Ask the program to build a change into the text; why not, in the messages.
  void
  build(const Build& a_build)
  {
    const std::string error = m_session->m_build ? m_session->m_build(a_build) : std::string("no model to change");

    if (!error.empty()) {
      this->note(error);
    }
  }

  // A name no param, value or node of the tree has: the base, or the base with the first free number.
  std::string
  freeParamName(const std::string& a_base) const
  {
    const auto taken = [&](const std::string& a_name) {
      if (m_panes == nullptr) {
        return false;
      }

      for (const ParamItem& param : m_panes->m_params) {
        if (param.m_name == a_name) {
          return true;
        }
      }

      for (const TreeNode& node : m_panes->m_tree) {
        if ((", " + node.m_names + ",").find(", " + a_name + ",") != std::string::npos) {
          return true;
        }
      }

      return false;
    };

    if (!taken(a_base)) {
      return a_base;
    }

    for (int k = 2;; k++) {
      if (!taken(a_base + std::to_string(k))) {
        return a_base + std::to_string(k);
      }
    }
  }

  // Open the Parameter dialog: a new param, or (a_node and a_argument given) one made of an argument's value.
  void
  startParamForm(const uint32_t a_node, const std::string& a_argument, const std::string& a_value)
  {
    m_paramForm            = ParamForm();
    m_paramForm.m_node     = a_node;
    m_paramForm.m_argument = a_argument;
    m_paramForm.m_value    = a_value;
    m_paramForm.m_open     = true;

    // Named after the value the node is, and the argument: ball_radius; else the argument; else param.
    std::string base = a_argument.empty() ? "param" : a_argument;

    if (m_panes != nullptr && a_node < m_panes->m_tree.size() && !m_panes->m_tree[a_node].m_names.empty()) {
      const std::string& names = m_panes->m_tree[a_node].m_names;

      base = names.substr(0, names.find(',')) + "_" + base;
    }

    m_paramForm.m_name = this->freeParamName(base);
  }

  // Open the Parameter dialog on a param of the model, to change its name, value, group and description.
  void
  startParamEdit(const std::string& a_name)
  {
    if (m_panes == nullptr) {
      return;
    }

    for (const ParamItem& param : m_panes->m_params) {
      if (param.m_name == a_name) {
        m_paramForm               = ParamForm();
        m_paramForm.m_edit        = a_name;
        m_paramForm.m_name        = a_name;
        m_paramForm.m_value       = param.m_value;
        m_paramForm.m_group       = param.m_group;
        m_paramForm.m_description = param.m_description;
        m_paramForm.m_open        = true;
      }
    }
  }

  // The Parameter dialog: the param's name, value and group (one of the model's, or a new one), and Add or Cancel.
  void
  paramDialog()
  {
    const char* id = "Parameter##param";

    // An inline form the details panel no longer shows (another mode, or the panel hidden) is left, not kept unseen.
    if (m_paramForm.m_inline && !(this->detailsShown() && m_mode == Mode::Params)) {
      m_paramForm = ParamForm();
    }
    if (m_paramForm.m_inline) {
      return;
    }
    if (m_paramForm.m_open && !ImGui::IsPopupOpen(id)) {
      ImGui::OpenPopup(id);
    }

    ImGui::SetNextWindowSize(ImVec2(26.0F * ImGui::GetFontSize(), 0.0F));

    if (!ImGui::BeginPopupModal(id, nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
      return;
    }

    if (this->paramBody()) {
      m_paramForm.m_open = false;

      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }

  // The Parameter form's fields and buttons, in the dialog or in the details panel (m_paramForm.m_inline). Returns
  // whether the form is done (written, or left).
  bool
  paramBody()
  {
    const bool made = m_paramForm.m_node != NoNode;

    const bool edited = !m_paramForm.m_edit.empty();

    if (made) {
      ImGui::TextWrapped("A param of the value of '%s', which the argument then reads", m_paramForm.m_argument.c_str());
    }
    else if (edited) {
      ImGui::Text("The param '%s'", m_paramForm.m_edit.c_str());
    }
    else {
      ImGui::TextUnformatted("A new param");
    }

    bool entered = false;

    if (ImGui::BeginTable("param", 2, ImGuiTableFlags_SizingStretchProp)) {
      ImGui::TableSetupColumn("label", ImGuiTableColumnFlags_WidthFixed);
      ImGui::TableSetupColumn("field", ImGuiTableColumnFlags_WidthStretch);

      const auto row = [&](const char* a_label, std::string& a_text, const bool a_focus) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(a_label);
        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-1.0F);

        if (a_focus && (m_paramForm.m_inline ? m_paramForm.m_focus : ImGui::IsWindowAppearing())) {
          ImGui::SetKeyboardFocusHere();

          m_paramForm.m_focus = false;
        }

        ImGui::PushID(a_label);

        entered = PanelsDetail::inputString("##field", a_text, ImGuiInputTextFlags_EnterReturnsTrue) || entered;

        ImGui::PopID();
      };

      row("name", m_paramForm.m_name, true);
      row("value", m_paramForm.m_value, false);
      row("group", m_paramForm.m_group, false);

      if (edited) {
        row("description", m_paramForm.m_description, false);
      }

      ImGui::EndTable();
    }

    // The model's groups, to pick one.
    std::vector<std::string> groups;

    if (m_panes != nullptr) {
      for (const ParamItem& param : m_panes->m_params) {
        if (!param.m_group.empty() && std::find(groups.begin(), groups.end(), param.m_group) == groups.end()) {
          groups.push_back(param.m_group);
        }
      }
    }

    if (!groups.empty()) {
      ImGui::TextDisabled("Groups:");

      for (const std::string& group : groups) {
        ImGui::SameLine();

        if (ImGui::SmallButton(group.c_str())) {
          m_paramForm.m_group = group;
        }
      }
    }

    if (!m_paramForm.m_error.empty()) {
      ImGui::TextWrapped("%s", m_paramForm.m_error.c_str());
    }

    // Where an edited param is read.
    if (edited && m_panes != nullptr) {
      for (const ParamItem& param : m_panes->m_params) {
        if (param.m_name != m_paramForm.m_edit) {
          continue;
        }

        ImGui::TextDisabled("%s", param.m_uses.empty() ? "Read nowhere" : "Read at:");

        for (const auto& [file, line] : param.m_uses) {
          ImGui::BulletText("%s:%u", std::filesystem::path(file).filename().string().c_str(), line);
        }
      }
    }

    const bool add = ImGui::Button(edited ? "Apply" : "Add") || entered;

    ImGui::SameLine();

    const bool cancel = ImGui::Button(m_paramForm.m_inline ? "Close" : "Cancel") ||
                        (!m_paramForm.m_inline && ImGui::IsKeyPressed(ImGuiKey_Escape));

    bool done = false;

    if (add) {
      Build build;

      build.m_action = edited ? Build::Action::EditParam : made ? Build::Action::MakeParam : Build::Action::AddParam;
      build.m_node   = m_paramForm.m_node;
      build.m_name   = edited ? m_paramForm.m_edit : made ? m_paramForm.m_argument : m_paramForm.m_name;
      build.m_param  = m_paramForm.m_name;
      build.m_value  = m_paramForm.m_value;
      build.m_group  = m_paramForm.m_group;
      build.m_description = m_paramForm.m_description;

      const std::string error = m_session->m_build ? m_session->m_build(build) : std::string("no model to change");

      if (error.empty()) {
        done = true;
      }
      else {
        m_paramForm.m_error = error;
      }
    }
    else if (cancel) {
      done = true;
    }

    return done;
  }

  // The combinations a Combine dialog offers.
  static std::vector<const EBGeometry::Language::BuiltinSpec*>
  combinations()
  {
    std::vector<const EBGeometry::Language::BuiltinSpec*> found;

    for (const EBGeometry::Language::BuiltinSpec& spec : EBGeometry::Language::builtins()) {
      if (spec.m_kind == EBGeometry::Language::BuiltinKind::Combination) {
        found.push_back(&spec);
      }
    }

    return found;
  }

  // A node as the tree labels it.
  std::string
  nodeLabel(const uint32_t a_node) const
  {
    const TreeNode& node = m_panes->m_tree[a_node];

    return node.m_names.empty() ? node.m_operation : node.m_operation + "  " + node.m_names;
  }

  // Open the Combine dialog: the nodes marked in the tree (else the selected one) and the parts ticked, ticked; the
  // object's top level and the other parts offered.
  void
  startCombine()
  {
    if (m_panes == nullptr) {
      return;
    }

    m_combine        = CombineForm();
    m_combine.m_open = true;

    const auto offer = [&](const uint32_t a_node, const bool a_ticked) {
      for (const auto& [node, ticked] : m_combine.m_nodes) {
        if (node == a_node) {
          return;
        }
      }

      if (a_node < m_panes->m_tree.size()) {
        m_combine.m_nodes.emplace_back(a_node, a_ticked);
      }
    };

    for (const uint32_t node : m_marked) {
      offer(node, true);
    }

    if (m_marked.empty() && m_node < m_panes->m_tree.size()) {
      offer(m_node, true);
    }

    if (!m_panes->m_tree.empty() && m_panes->m_tree[0].holdsShapes()) {
      for (uint32_t n = 1; n < m_panes->m_tree.size(); n++) {
        if (m_panes->m_tree[n].m_parent == 0U) {
          offer(n, false);
        }
      }
    }
    else if (!m_panes->m_tree.empty()) {
      offer(0U, false);
    }

    for (const std::string& part : m_panes->m_parts) {
      m_combine.m_parts.emplace_back(part, std::find(m_ticked.begin(), m_ticked.end(), part) != m_ticked.end());
    }

    this->resetCombineValues();
  }

  // The fields of the operation's arguments other than its shapes.
  void
  resetCombineValues()
  {
    const auto specs = combinations();

    m_combine.m_values.assign(specs[static_cast<size_t>(m_combine.m_operation)]->m_args.size(), std::string());
  }

  // The Combine dialog: the operation, the shapes to combine (ticked: nodes of the object, in the order given, then
  // parts), its name and its other arguments, and Combine or Cancel. The combination goes where the first node ticked
  // is; with none, it is a new part.
  void
  combineDialog()
  {
    const char* id = "Combine##shapes";

    if (m_combine.m_inline) {
      return;
    }
    if (m_combine.m_open && !ImGui::IsPopupOpen(id)) {
      ImGui::OpenPopup(id);
    }

    ImGui::SetNextWindowSize(ImVec2(30.0F * ImGui::GetFontSize(), 0.0F));

    if (!ImGui::BeginPopupModal(id, nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
      return;
    }

    if (this->combineBody()) {
      m_combine.m_open = false;

      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }

  // The Combine form's fields and buttons, in the dialog or in the creator panel (m_combine.m_inline). Returns whether
  // the form is done (combined, or left).
  bool
  combineBody()
  {
    using EBGeometry::Language::ArgKind;

    const auto specs = combinations();

    std::vector<std::string> names;

    for (const auto* spec : specs) {
      names.emplace_back(spec->m_name);
    }

    ImGui::SetNextItemWidth(-1.0F);

    if (PanelsDetail::combo("##operation", m_combine.m_operation, names)) {
      this->resetCombineValues();
    }

    const EBGeometry::Language::BuiltinSpec& spec = *specs[static_cast<size_t>(m_combine.m_operation)];

    ImGui::TextDisabled("Where the first shape ticked is%s",
                        spec.m_args[0].m_kind == ArgKind::Shape ? "; the others are taken from it" : "");

    const auto shapes = [&]() {
      std::string ticked;

      for (const auto& [node, on] : m_combine.m_nodes) {
        ticked += on ? (ticked.empty() ? "" : ", ") + this->nodeLabel(node) : std::string();
      }
      for (const auto& [part, on] : m_combine.m_parts) {
        ticked += on ? (ticked.empty() ? "" : ", ") + part : std::string();
      }

      return ticked.empty() ? std::string("(none)") : ticked;
    };

    ImGui::SetNextItemWidth(-1.0F);

    if (ImGui::BeginCombo("##shapes", shapes().c_str(), ImGuiComboFlags_HeightLarge)) {
      for (size_t i = 0; i < m_combine.m_nodes.size(); i++) {
        ImGui::PushID(static_cast<int>(i));
        ImGui::Checkbox(this->nodeLabel(m_combine.m_nodes[i].first).c_str(), &m_combine.m_nodes[i].second);
        ImGui::PopID();
      }

      if (!m_combine.m_parts.empty()) {
        PanelsDetail::heading("Parts");
      }

      for (size_t i = 0; i < m_combine.m_parts.size(); i++) {
        ImGui::PushID(static_cast<int>(1000 + i));

        bool on = m_combine.m_parts[i].second;

        if (ImGui::Checkbox(m_combine.m_parts[i].first.c_str(), &on)) {
          m_combine.m_parts[i].second = on;
        }

        ImGui::PopID();
      }

      ImGui::EndCombo();
    }

    bool entered = false;

    if (ImGui::BeginTable("combine", 2, ImGuiTableFlags_SizingStretchProp)) {
      ImGui::TableSetupColumn("label", ImGuiTableColumnFlags_WidthFixed);
      ImGui::TableSetupColumn("field", ImGuiTableColumnFlags_WidthStretch);

      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      ImGui::TextDisabled("name");
      ImGui::TableNextColumn();
      ImGui::SetNextItemWidth(-1.0F);

      entered = PanelsDetail::inputString("##name", m_combine.m_name, ImGuiInputTextFlags_EnterReturnsTrue) || entered;

      if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
        ImGui::SetTooltip("May be left empty: given, the combination is a value of that name");
      }

      for (size_t i = 0; i < spec.m_args.size(); i++) {
        const EBGeometry::Language::ArgSpec& arg = spec.m_args[i];

        if (arg.m_kind == ArgKind::Shape || arg.m_kind == ArgKind::Shapes) {
          continue;
        }

        ImGui::PushID(static_cast<int>(i));
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        if (arg.m_optional) {
          ImGui::TextDisabled("%s", arg.m_name);
        }
        else {
          ImGui::TextUnformatted(arg.m_name);
        }

        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-1.0F);

        entered =
          PanelsDetail::inputString("##value", m_combine.m_values[i], ImGuiInputTextFlags_EnterReturnsTrue) || entered;

        ImGui::PopID();
      }

      ImGui::EndTable();
    }

    if (!m_combine.m_error.empty()) {
      ImGui::TextWrapped("%s", m_combine.m_error.c_str());
    }

    const bool combine = ImGui::Button("Combine") || entered;

    ImGui::SameLine();

    const bool cancel = ImGui::Button(m_combine.m_inline ? "Close" : "Cancel") ||
                        (!m_combine.m_inline && ImGui::IsKeyPressed(ImGuiKey_Escape));

    bool done = false;

    if (combine) {
      Build build;

      build.m_action = Build::Action::Combine;
      build.m_name   = spec.m_name;
      build.m_param  = m_combine.m_name;

      for (const auto& [node, on] : m_combine.m_nodes) {
        if (on) {
          build.m_nodes.push_back(node);
        }
      }
      for (const auto& [part, on] : m_combine.m_parts) {
        if (on) {
          build.m_parts.push_back(part);
        }
      }

      m_combine.m_error.clear();

      for (size_t i = 0; i < spec.m_args.size(); i++) {
        const bool        shape = spec.m_args[i].m_kind == ArgKind::Shape || spec.m_args[i].m_kind == ArgKind::Shapes;
        const std::string value = m_combine.m_values[i];

        if (shape) {
          continue;
        }
        if (value.find_first_not_of(" \t") == std::string::npos) {
          if (!spec.m_args[i].m_optional) {
            m_combine.m_error = std::string("'") + spec.m_args[i].m_name + "' is needed";
          }

          continue;
        }

        build.m_arguments.emplace_back(spec.m_args[i].m_name, value);
      }

      const std::string error = !m_combine.m_error.empty() ? m_combine.m_error
                                : m_session->m_build       ? m_session->m_build(build)
                                                           : std::string("no model to change");

      if (error.empty()) {
        done = true;

        m_marked.clear();
        m_ticked.clear();
      }
      else {
        m_combine.m_error = error;
      }
    }
    else if (cancel) {
      done = true;
    }

    return done;
  }

  // The Create dialog: the call's name, each argument's field (filled for the scene), and Create or Cancel. Shapes go
  // where the menu said (the selected node, or the object); an operation wraps the selected node.
  void
  createDialog()
  {
    const char* id = "Create##call";

    if (m_form.m_inline) {
      return;
    }
    if (m_form.m_open && !ImGui::IsPopupOpen(id)) {
      ImGui::OpenPopup(id);
    }

    ImGui::SetNextWindowSize(ImVec2(30.0F * ImGui::GetFontSize(), 0.0F));

    if (!ImGui::BeginPopupModal(id, nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
      return;
    }

    if (this->createBody()) {
      m_form.m_open = false;

      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }

  // The Create form's fields and buttons, in the dialog or in the creator panel (m_form.m_inline, where it follows the
  // selection and stays open to add more). Returns whether the form is done (made, or left).
  bool
  createBody()
  {
    using EBGeometry::Language::ArgKind;

    const EBGeometry::Language::BuiltinSpec& spec = *m_form.m_spec;

    if (m_form.m_inline) {
      m_form.m_into = (m_panes != nullptr && m_node < m_panes->m_tree.size()) ? m_node : NoNode;
    }

    if (m_form.m_wrap) {
      ImGui::Text("%s the selected node", spec.m_name);
    }
    else {
      ImGui::Text("A new %s", spec.m_name);
    }

    if (m_form.m_inline) {
      const bool        node  = m_panes != nullptr && m_form.m_into < m_panes->m_tree.size();
      const std::string label = node ? this->nodeLabel(m_form.m_into) : std::string();

      if (m_form.m_wrap) {
        ImGui::TextDisabled("%s", node ? ("wraps: " + label).c_str() : "select a node to wrap");
      }
      else if (m_panes != nullptr && m_panes->m_empty) {
        ImGui::TextDisabled("becomes the model's object");
      }
      else {
        ImGui::TextDisabled("a new body in the scene");
      }
    }

    bool entered = false;

    if (ImGui::BeginTable("arguments", 2, ImGuiTableFlags_SizingStretchProp)) {
      ImGui::TableSetupColumn("name", ImGuiTableColumnFlags_WidthFixed);
      ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch);

      if (!m_form.m_wrap) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted("name");
        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-1.0F);

        if (m_form.m_inline ? m_form.m_focus : ImGui::IsWindowAppearing()) {
          ImGui::SetKeyboardFocusHere();

          m_form.m_focus = false;
        }

        entered = PanelsDetail::inputString("##name", m_form.m_name, ImGuiInputTextFlags_EnterReturnsTrue) || entered;
      }

      for (size_t i = 0; i < spec.m_args.size(); i++) {
        if (this->isOperand(i)) {
          continue;
        }

        const EBGeometry::Language::ArgSpec& arg = spec.m_args[i];

        ImGui::PushID(static_cast<int>(i));
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        // The list of shapes an operation combines the node with: the names of values, or calls.
        const char* label = (arg.m_kind == ArgKind::Shapes) ? (m_form.m_wrap ? "with" : "shapes") : arg.m_name;

        if (arg.m_optional) {
          ImGui::TextDisabled("%s", label);
        }
        else {
          ImGui::TextUnformatted(label);
        }

        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-1.0F);

        entered =
          PanelsDetail::inputString("##value", m_form.m_values[i], ImGuiInputTextFlags_EnterReturnsTrue) || entered;

        if (arg.m_optional && ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
          ImGui::SetTooltip("May be left empty");
        }

        ImGui::PopID();
      }

      ImGui::EndTable();
    }

    if (!m_form.m_error.empty()) {
      ImGui::TextWrapped("%s", m_form.m_error.c_str());
    }

    const bool node  = m_panes != nullptr && m_form.m_into < m_panes->m_tree.size();
    const bool ready = !m_form.m_inline || !m_form.m_wrap || node;

    ImGui::BeginDisabled(!ready);

    bool create = ImGui::Button(m_form.m_wrap ? "Apply" : m_form.m_inline ? "Add" : "Create") || (entered && ready);
    bool keep   = false;

    if (m_form.m_inline && !m_form.m_wrap) {
      ImGui::SameLine();

      keep   = ImGui::Button("Add & keep");
      create = create || keep;

      if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
        ImGui::SetTooltip("Add it and keep the form, with the next free name, to add another");
      }
    }

    ImGui::EndDisabled();
    ImGui::SameLine();

    const bool cancel =
      ImGui::Button(m_form.m_inline ? "Close" : "Cancel") || (!m_form.m_inline && ImGui::IsKeyPressed(ImGuiKey_Escape));

    bool done = false;

    if (create) {
      const auto arguments = this->formArguments(m_form.m_error);

      if (arguments.has_value()) {
        Build build;

        build.m_node = m_form.m_into;

        if (m_form.m_wrap) {
          build.m_action    = Build::Action::Wrap;
          build.m_name      = spec.m_name;
          build.m_arguments = *arguments;
        }
        else {
          build.m_action = Build::Action::AddBody;
          build.m_name   = m_form.m_name;
          build.m_value  = EBGeometry::Language::callText(spec, *arguments);
        }

        const std::string error = m_session->m_build ? m_session->m_build(build) : std::string("no model to change");

        if (error.empty() && keep) {
          m_form.m_name = this->nextName(m_form.m_name);
          m_form.m_error.clear();
          m_form.m_focus = true;
        }
        else if (error.empty()) {
          done = true;
        }
        else {
          m_form.m_error = error;
        }
      }
    }
    else if (cancel) {
      done = true;
    }

    return done;
  }

  // The name after one just used: its number one up, or the first free one after it (the tree is read again only once
  // the change is built, so the name just used still looks free).
  std::string
  nextName(const std::string& a_name) const
  {
    size_t digits = a_name.size();

    while (digits > 0 && std::isdigit(static_cast<unsigned char>(a_name[digits - 1])) != 0) {
      digits--;
    }

    const std::string base  = a_name.substr(0, digits);
    const int         after = digits < a_name.size() ? std::atoi(a_name.c_str() + digits) : 0;
    const std::string free  = this->freeName(base);
    const int         first = std::atoi(free.c_str() + base.size());

    return base + std::to_string(first > after ? first : after + 1);
  }

  // The menu bar: the file, editing, what is shown, what can be made, the model, help.
  template <class S>
  void
  menuBar(EBGeometry::Render::Viewer<S>& a_viewer)
  {
    using namespace EBGeometry;

    if (!ImGui::BeginMainMenuBar()) {
      return;
    }

    Render::Modifiers none;
    Render::Modifiers ctrl;

    ctrl.m_ctrl = true;

    const bool picked = !a_viewer.selection().m_pieces.empty();

    if (ImGui::BeginMenu("File")) {
      if (ImGui::MenuItem("New", "Ctrl+N")) {
        this->newModel();
      }

      if (ImGui::MenuItem("Open...", "Ctrl+O")) {
        this->open();
      }

      if (ImGui::MenuItem("Save", "Ctrl+S")) {
        this->save();
      }

      if (ImGui::MenuItem("Save as...", "Ctrl+Shift+S")) {
        this->saveAs();
      }

      if (ImGui::MenuItem("Close model")) {
        this->then(Then::Close);
      }

      ImGui::Separator();

      if (ImGui::MenuItem("Save the frame as an image", "W")) {
        a_viewer.key(Render::Key::W, none);
      }

      if (ImGui::MenuItem("Print the view as a view block", "C")) {
        a_viewer.key(Render::Key::C, none);
      }

      ImGui::Separator();

      if (ImGui::MenuItem("Quit", "Ctrl+Q")) {
        this->quit();
      }

      ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Edit")) {
      if (ImGui::MenuItem("Undo", "Ctrl+Z")) {
        a_viewer.key(Render::Key::Z, ctrl);
      }

      if (ImGui::MenuItem("Redo", "Ctrl+Y")) {
        a_viewer.key(Render::Key::Y, ctrl);
      }

      ImGui::Separator();

      if (ImGui::MenuItem("Pick nothing", nullptr, false, picked)) {
        a_viewer.act(Render::PanelAction::UnpickAll);
      }

      ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("View")) {
      ImGui::MenuItem("Outliner", nullptr, &m_showOutliner);
      ImGui::MenuItem("Inspector and settings", nullptr, &m_showInspector);
      ImGui::MenuItem("Source and messages", nullptr, &m_showSource);
      ImGui::MenuItem("Grid lines on the section plane", nullptr, &m_grid.m_on);

      this->styleMenus();

      ImGui::Separator();

      if (ImGui::MenuItem("Front", "1")) {
        a_viewer.key(Render::Key::Digit1, none);
      }

      if (ImGui::MenuItem("Side", "2")) {
        a_viewer.key(Render::Key::Digit2, none);
      }

      if (ImGui::MenuItem("Top", "3")) {
        a_viewer.key(Render::Key::Digit3, none);
      }

      if (ImGui::MenuItem("Reset the camera", "R")) {
        a_viewer.key(Render::Key::R, none);
      }

      ImGui::Separator();

      if (ImGui::MenuItem("Slice view", "Z")) {
        a_viewer.key(Render::Key::Z, none);
      }

      if constexpr (hasRegionVisibility<S>) {
        if (ImGui::MenuItem("Exploded view", "Ctrl+E")) {
          a_viewer.act(Render::PanelAction::Explode);
        }

        if (ImGui::MenuItem("Details")) {
          a_viewer.act(Render::PanelAction::Details);
        }
      }

      ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Create")) {
      this->createMenu();

      if constexpr (hasRegionVisibility<S>) {
        PanelsDetail::heading("Surface groups");

        if (ImGui::MenuItem("Surface group")) {
          m_mode         = Mode::Domain;
          m_showOutliner = true;

          const uint32_t made =
            newGroup(a_viewer, "condition" + std::to_string(a_viewer.setup().getNumSurfaceGroups() + 1U));

          m_domainView.choose(DomainView::Kind::Group, a_viewer.names().surfaceGroup(made, false));
        }

        PanelsDetail::heading("Into the current surface group");

        if (ImGui::MenuItem("What is picked", nullptr, false, picked)) {
          a_viewer.act(Render::PanelAction::AddPicked);
        }

        if (ImGui::MenuItem("The picked pieces' whole surfaces", nullptr, false, picked)) {
          a_viewer.act(Render::PanelAction::AddSurface);
        }

        if (ImGui::MenuItem("The picked pieces' regions", nullptr, false, picked)) {
          a_viewer.act(Render::PanelAction::AddRegion);
        }

        if (ImGui::MenuItem("The surfaces in no group")) {
          a_viewer.act(Render::PanelAction::AddRest);
        }
      }

      ImGui::EndMenu();
    }

    // The selected node's menu, as a right click on it in the tree or the frame gives, and where to see it.
    if (ImGui::BeginMenu("Node")) {
      const bool selected = m_panes != nullptr && m_node < m_panes->m_tree.size();

      if (!selected) {
        ImGui::TextDisabled("Select a node in the tree or a body in the frame");
      }

      this->operationMenus(selected);

      ImGui::Separator();

      if (ImGui::MenuItem("Edit in the tree", "Ctrl+3", false, selected)) {
        m_mode         = Mode::Tree;
        m_showOutliner = true;
      }

      if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled | ImGuiHoveredFlags_DelayNormal)) {
        ImGui::SetTooltip("The Tree mode, with the node's arguments in the details");
      }

      if (ImGui::MenuItem("Show in the text", nullptr, false, selected && m_panes->m_tree[m_node].m_line > 0U)) {
        select(m_panes->m_tree, m_node);
      }

      ImGui::EndMenu();
    }

    if constexpr (hasRegionVisibility<S>) {
      if (ImGui::BeginMenu("Model")) {
        const bool regions = m_panes != nullptr && !m_panes->m_empty && !m_panes->m_tree.empty() &&
                             m_panes->m_tree[0].m_operation != "Overlay";

        if (ImGui::MenuItem("Make regions", nullptr, false, regions)) {
          Build build;

          build.m_action = Build::Action::MakeRegions;

          this->build(build);
        }

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled | ImGuiHoveredFlags_DelayNormal)) {
          ImGui::SetTooltip("The object's top level as regions of an overlay, one for each shape of its union");
        }

        if (ImGui::MenuItem("Tidy parameters", nullptr, false, m_panes != nullptr && !m_panes->m_params.empty())) {
          Build build;

          build.m_action = Build::Action::TidyParams;

          this->build(build);
        }

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled | ImGuiHoveredFlags_DelayNormal)) {
          ImGui::SetTooltip("The params gathered into one block per group, after the groups whose params they read");
        }

        ImGui::Separator();

        // What a click picks, until another mode is chosen (as the frame's right-click menu sets it).
        const char* const picks[3] = {"Pick parts of surfaces", "Pick whole surfaces", "Pick regions"};

        for (int i = 0; i < 3; i++) {
          if (ImGui::MenuItem(picks[i], nullptr, int(m_pickWhat) == i)) {
            this->setPick(a_viewer, PickWhat(i));
          }
        }

        ImGui::MenuItem("Picking...", nullptr, &m_showPicking);

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
          ImGui::SetTooltip("The viewer's picking: the pieces picked, the probe, and how a click picks");
        }

        if (ImGui::MenuItem("Pick the next piece in no group")) {
          a_viewer.act(Render::PanelAction::NextUnassigned);
        }

        ImGui::Separator();

        if (ImGui::MenuItem("Show every region")) {
          a_viewer.act(Render::PanelAction::ShowAllRegions);
        }

        if (a_viewer.names().getNumDomains() > 0U && ImGui::MenuItem("Show only the active domain")) {
          a_viewer.act(Render::PanelAction::OnlyDomain);
        }

        if (ImGui::MenuItem("Make every surface opaque")) {
          a_viewer.act(Render::PanelAction::MakeOpaque);
        }

        ImGui::EndMenu();
      }
    }

    if (ImGui::BeginMenu("Help")) {
      ImGui::MenuItem("Glossary", nullptr, &m_showGlossary);
      ImGui::MenuItem("Keys", nullptr, &m_showKeys);
      ImGui::EndMenu();
    }

    this->tabs();

    ImGui::EndMainMenuBar();
  }

  // The models open, as tabs after the menus (with more than one): a click shows one, a star marks unsaved changes.
  void
  tabs()
  {
    const std::vector<std::pair<std::string, bool>>& tabs = m_session->m_tabs;

    if (tabs.size() < 2U) {
      return;
    }

    ImGui::TextDisabled("|");

    for (size_t i = 0; i < tabs.size(); i++) {
      const bool        shown    = i == m_session->m_tab;
      const bool        modified = shown ? m_session->m_document.modified() : tabs[i].second;
      const std::string name =
        std::string(modified ? "* " : "") + (shown ? m_session->m_document.name() : tabs[i].first);
      const std::string label = name + "##tab" + std::to_string(i);

      ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyle().Colors[shown ? ImGuiCol_Text : ImGuiCol_TextDisabled]);

      if (ImGui::Selectable(label.c_str(), shown, 0, ImVec2(ImGui::CalcTextSize(name.c_str()).x, 0.0F)) && !shown) {
        this->showTab(i);
      }

      ImGui::PopStyleColor();

      if (ImGui::IsItemHovered() && !shown) {
        ImGui::SetTooltip("Show %s (its model is read again)", tabs[i].first.c_str());
      }
    }
  }

  // Show another tab's model: the typing not yet given to the shown document given first.
  void
  showTab(const size_t a_tab)
  {
    // The text typed so far goes to this tab's document, and the text field lets go of it for the next.
    this->flushEdit();

    ImGui::SetWindowFocus(nullptr);

    m_editActive = false;
    m_editFrom   = uint64_t(-1);

    m_session->m_request    = Request::Switch;
    m_session->m_requestTab = a_tab;
  }

  // A bar to drag between two panes: across (a vertical bar, moved by the mouse's x) or down. a_sign is +1 when the
  // extent grows as the mouse moves right or down, -1 the other way.
  static void
  splitter(const char* a_id, const bool a_across, const ImVec2 a_size, float& a_extent, const float a_sign)
  {
    ImGui::InvisibleButton(a_id, a_size);

    const bool active = ImGui::IsItemActive();

    if (active || ImGui::IsItemHovered()) {
      ImGui::SetMouseCursor(a_across ? ImGuiMouseCursor_ResizeEW : ImGuiMouseCursor_ResizeNS);
    }

    if (active) {
      a_extent += a_sign * (a_across ? ImGui::GetIO().MouseDelta.x : ImGui::GetIO().MouseDelta.y);
    }

    ImGui::GetWindowDrawList()->AddRectFilled(
      ImGui::GetItemRectMin(),
      ImGui::GetItemRectMax(),
      ImGui::GetColorU32(active ? ImGuiCol_SeparatorActive : ImGuiCol_Separator));
  }

  // The activity bar's width: one button's.
  static float
  activityWidth()
  {
    return 2.4F * ImGui::GetFontSize();
  }

  // The activity bar: a button for each mode of the left panel (Ctrl + 1 to 8). Choosing the mode shown hides the panel;
  // choosing any mode shows it.
  void
  activityBar(const float a_height)
  {
    static const char* const titles[] = {
      "Parameters (Ctrl+1): the model's parameters",
      "Create (Ctrl+2): new shapes and combinations, and operations applied to the selected node; a click picks a body",
      "Tree (Ctrl+3): the CSG tree, and the selected node's arguments and operations, where a shape is edited; a click "
      "picks a body",
      "Regions (Ctrl+4): the regions and their materials, over the CSG tree; a click picks a region",
      "Domain (Ctrl+5): the subdomains, the surface groups and the couplings, and what is not covered yet; a click picks "
      "a part of a surface",
      "Labels (Ctrl+6): names for surfaces and their faces (an inlet), which conditions select; a click picks a "
      "surface to label",
      "View (Ctrl+7): how the frame is rendered (the look, the light, the camera) and the exploded view",
      "Analyze (Ctrl+8): the section plane and the field on it, the grid lines and rulers, and the probe"};

    const float side = activityWidth();

    const auto choose = [&](const Mode a_mode) {
      m_showOutliner = !(m_showOutliner && m_mode == a_mode);
      m_mode         = a_mode;
    };

    if (!ImGui::GetIO().WantTextInput && ImGui::GetIO().KeyCtrl) {
      for (int i = 0; i < int(Mode::Count); i++) {
        if (ImGui::IsKeyPressed(ImGuiKey(int(ImGuiKey_1) + i), false)) {
          m_mode         = Mode(i);
          m_showOutliner = true;
        }
      }
    }

    ImGui::BeginChild("activity", ImVec2(side, a_height), ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar);

    ImDrawList* list = ImGui::GetWindowDrawList();

    for (int i = 0; i < int(Mode::Count); i++) {
      const Mode   mode = Mode(i);
      const ImVec2 lo   = ImGui::GetCursorScreenPos();

      ImGui::PushID(i);

      if (ImGui::InvisibleButton("mode", ImVec2(side, side))) {
        choose(mode);
      }

      const bool   hovered = ImGui::IsItemHovered();
      const bool   on      = m_showOutliner && m_mode == mode;
      const ImVec2 hi(lo.x + side, lo.y + side);

      if (on || hovered) {
        list->AddRectFilled(lo, hi, ImGui::GetColorU32(on ? ImGuiCol_Header : ImGuiCol_HeaderHovered));
      }
      if (on) {
        list->AddRectFilled(lo, ImVec2(lo.x + 3.0F, hi.y), ImGui::GetColorU32(ImGuiCol_CheckMark));
      }

      drawModeIcon(list,
                   ImVec2(0.5F * (lo.x + hi.x), 0.5F * (lo.y + hi.y)),
                   0.3F * side,
                   mode,
                   ImGui::GetColorU32(on ? ImGuiCol_Text : ImGuiCol_TextDisabled));

      if (hovered) {
        ImGui::SetTooltip("%s", titles[i]);
      }

      ImGui::PopID();
    }

    ImGui::EndChild();
  }

  // The left panel, by the mode chosen: the creator, the CSG tree, the regions over the CSG tree, the params, the view's
  // settings.
  template <class S>
  void
  leftPanel(EBGeometry::Render::Viewer<S>& a_viewer, const ModelPanes& a_model)
  {
    using namespace EBGeometry;

    const float gap   = 5.0F * ImGui::GetStyle().FontScaleDpi;
    const float total = ImGui::GetContentRegionAvail().y;

    // Unset, the upper part takes two thirds.
    m_upper = m_upper > 0.0F ? m_upper : 0.67F * total;
    m_upper = std::clamp(
      m_upper, 4.0F * ImGui::GetFontSize(), std::max(4.0F * ImGui::GetFontSize(), total - 6.0F * ImGui::GetFontSize()));

    // The Domain mode's highlights and fading are its own: another mode gets the frame back as it was.
    if constexpr (hasRegionVisibility<S>) {
      if (m_mode != Mode::Domain) {
        domainLook(a_viewer, m_domainView, DomainLook{});
      }
    }

    switch (m_mode) {
    case Mode::Create: {
      ImGui::BeginChild("creator");
      this->creatorPane();
      ImGui::EndChild();

      break;
    }
    case Mode::Tree: {
      PanelsDetail::heading("CSG tree");
      ImGui::BeginChild("tree");
      this->treeTab(a_model);
      ImGui::EndChild();

      break;
    }
    case Mode::Regions: {
      ImGui::BeginChild("upper", ImVec2(0.0F, m_upper));

      if constexpr (hasRegionVisibility<S>) {
        // The regions, each with its material chosen in its row; then the materials and their properties.
        regionsPane(a_viewer, a_model.m_numRegions, *m_session, m_fileNote, [&](const uint32_t a_region) {
          if (a_model.m_overlay && a_region >= 1U && a_region <= a_model.m_regions.size()) {
            this->materialChoice(a_model, a_model.m_regions[a_region - 1U].first);
          }
        });

        this->materialsPane(a_model);
      }
      else {
        ImGui::TextDisabled("This model has no regions");
      }

      ImGui::EndChild();
      splitter("##leftupper", false, ImVec2(ImGui::GetContentRegionAvail().x, gap), m_upper, 1.0F);
      PanelsDetail::heading("CSG tree");
      ImGui::BeginChild("tree");
      this->treeTab(a_model);
      ImGui::EndChild();

      break;
    }
    case Mode::Domain: {
      ImGui::BeginChild("domain");

      if constexpr (hasRegionVisibility<S>) {
        domainPane(a_viewer, a_model, *m_session, m_domainView, [this](const Build& a_build) { this->build(a_build); });
      }
      else {
        ImGui::TextDisabled("This model has no regions, so no domain");
      }

      ImGui::EndChild();

      break;
    }
    case Mode::Labels: {
      ImGui::BeginChild("labels");

      if constexpr (hasRegionVisibility<S>) {
        this->labelsPane(a_viewer, a_model);
      }

      ImGui::EndChild();

      break;
    }
    case Mode::Params: {
      ImGui::BeginChild("params");
      ImGui::PushItemWidth(0.55F * ImGui::GetContentRegionAvail().x);
      std::string edit;

      // In the details panel, beside the list.
      if (paramsPane(a_model.m_params, *m_session, m_fileNote, edit)) {
        this->startParamForm(NoNode, "", "1");

        m_paramForm.m_inline = this->detailsShown();
        m_paramForm.m_focus  = true;
      }
      if (!edit.empty()) {
        this->startParamEdit(edit);

        m_paramForm.m_inline = this->detailsShown();
        m_paramForm.m_focus  = true;
      }

      ImGui::PopItemWidth();
      ImGui::EndChild();

      break;
    }
    case Mode::View:
    default: {
      // The render settings, and the exploded view under them.
      ImGui::BeginChild("view");
      ImGui::PushItemWidth(0.55F * ImGui::GetContentRegionAvail().x);
      PanelsDetail::heading("Render");
      renderPane(a_viewer);

      if constexpr (hasRegionVisibility<S>) {
        PanelsDetail::heading("Exploded view");
        explodePane(a_viewer);
      }

      ImGui::PopItemWidth();
      ImGui::EndChild();

      break;
    }
    case Mode::Analyze: {
      // The section plane and the field on it, the grid lines and rulers, and the probe's readout.
      ImGui::BeginChild("analyze");
      ImGui::PushItemWidth(0.55F * ImGui::GetContentRegionAvail().x);
      PanelsDetail::heading("Section plane");
      sectionPane(a_viewer);
      PanelsDetail::heading("Measure");
      gridPane(m_grid);
      ImGui::Spacing();

      if constexpr (hasRegionVisibility<S>) {
        bool probed = false;

        for (const EBGeometry::Render::PanelRow& row : a_viewer.panel()) {
          probed = probed || row.m_text.rfind("Probe", 0) == 0;
        }

        if (probed) {
          pickingPane(a_viewer, {}, {"Probe"});
        }
        else {
          PanelsDetail::hint("Probe: right click a point of the frame, then Probe here, for where it is, its region, "
                             "and the domain's functions there. Shift + click measures between two points.");
        }
      }
      else {
        PanelsDetail::hint("Probe: right click a point of the frame, then Probe here. Shift + click measures between "
                           "two points.");
      }

      ImGui::PopItemWidth();
      ImGui::EndChild();

      break;
    }
    }
  }

  // The CSG tree, with its clicks (Ctrl marks, Shift marks a range), its drags, and the parts under it.
  void
  treeTab(const ModelPanes& a_model)
  {
    const TreeAction action = treePane(a_model.m_tree, m_node, m_marked, m_reveal, a_model.m_scene);

    // A node right-clicked: selected, with its menu.
    if (action.m_menu != NoNode) {
      select(a_model.m_tree, action.m_menu);
      ImGui::OpenPopup("node menu");

      m_treeClicked = action.m_menu;
    }

    // A node clicked, however (marked or not), is the one the frame highlights.
    if (action.m_clicked != NoNode) {
      m_treeClicked = action.m_clicked;
    }

    if (ImGui::BeginPopup("node menu")) {
      this->operationMenus(m_node < a_model.m_tree.size());
      ImGui::EndPopup();
    }

    const auto rowOf = [&](const uint32_t a_node) {
      return std::find(action.m_rows.begin(), action.m_rows.end(), a_node) - action.m_rows.begin();
    };

    const bool ranged = action.m_clicked != NoNode && action.m_shift && m_anchor < a_model.m_tree.size() &&
                        rowOf(m_anchor) < std::ptrdiff_t(action.m_rows.size());

    if (ranged) {
      // Marked with Shift: the rows shown from the last node clicked to this one, in that order (with Ctrl, added to
      // the marks); the node clicked is selected, and the next Shift + click starts from the same node again.
      const std::ptrdiff_t from = rowOf(m_anchor);
      const std::ptrdiff_t to   = rowOf(action.m_clicked);
      const std::ptrdiff_t step = to >= from ? 1 : -1;

      if (!action.m_ctrl) {
        m_marked.clear();
      }

      for (std::ptrdiff_t r = from;; r += step) {
        const uint32_t node = action.m_rows[size_t(r)];

        if (std::find(m_marked.begin(), m_marked.end(), node) == m_marked.end()) {
          m_marked.push_back(node);
        }
        if (r == to) {
          break;
        }
      }

      select(a_model.m_tree, action.m_clicked);
    }
    else if (action.m_clicked != NoNode && action.m_ctrl) {
      // Marked with Ctrl: the selected node first, then each node clicked (clicked again, unmarked).
      if (m_marked.empty() && m_node < a_model.m_tree.size() && m_node != action.m_clicked) {
        m_marked.push_back(m_node);
      }

      const auto at = std::find(m_marked.begin(), m_marked.end(), action.m_clicked);

      if (at != m_marked.end()) {
        m_marked.erase(at);
      }
      else {
        m_marked.push_back(action.m_clicked);
      }

      m_anchor = action.m_clicked;
    }
    else if (action.m_clicked != NoNode) {
      m_marked.clear();

      select(a_model.m_tree, action.m_clicked);

      m_anchor = action.m_clicked;
    }

    if (action.m_moved != NoNode) {
      Build build;

      build.m_action = Build::Action::MoveNode;
      build.m_node   = action.m_moved;
      build.m_into   = action.m_into;
      build.m_index  = action.m_index;

      m_marked.clear();

      this->build(build);
    }

    const std::string added = partsPane(a_model.m_parts, m_ticked);

    if (!added.empty()) {
      Build build;

      build.m_action = Build::Action::AddToScene;
      build.m_name   = added;

      this->build(build);
    }
  }

  // Open the Create form for a mesh read from a file chosen, named after the file. Returns whether one was chosen.
  bool
  startMeshForm()
  {
    const std::vector<std::string> chosen =
      pfd::open_file("A mesh", this->folder(), {"Meshes", "*.stl *.ply *.obj *.vtk", "All files", "*"}).result();

    if (chosen.empty()) {
      return false;
    }

    std::error_code   ec;
    const std::string relative = std::filesystem::relative(chosen.front(), this->folder(), ec).generic_string();
    std::string       stem     = std::filesystem::path(chosen.front()).stem().string();

    for (char& c : stem) {
      c = (std::isalnum(static_cast<unsigned char>(c)) != 0) ? c : '_';
    }

    if (stem.empty() || std::isdigit(static_cast<unsigned char>(stem[0])) != 0) {
      stem = "mesh_" + stem;
    }

    this->startForm(*EBGeometry::Language::builtin("mesh"), false);

    m_form.m_name      = stem;
    m_form.m_values[0] = "\"" + (ec || relative.empty() ? chosen.front() : relative) + "\"";

    return true;
  }

  // Whether a built-in needs an argument besides its shapes (a smooth union's radius): a form asks for it.
  static bool
  needsArguments(const EBGeometry::Language::BuiltinSpec& a_spec)
  {
    using EBGeometry::Language::ArgKind;

    for (const EBGeometry::Language::ArgSpec& arg : a_spec.m_args) {
      if (!arg.m_optional && arg.m_kind != ArgKind::Shape && arg.m_kind != ArgKind::Shapes) {
        return true;
      }
    }

    return false;
  }

  // Combine the marked bodies (in the order marked: a difference takes the others from the first) and the ticked
  // unused values into one body, a value named after the operation; one that is a combination of it already takes the
  // others.
  void
  combineMarked(const std::string& a_operation)
  {
    Build build;

    build.m_action = Build::Action::Combine;
    build.m_name   = a_operation;
    build.m_param  = this->freeName(a_operation);
    build.m_nodes  = m_marked;
    build.m_parts  = m_ticked;

    const std::string error = m_session->m_build ? m_session->m_build(build) : std::string("no model to change");

    if (error.empty()) {
      m_marked.clear();
      m_ticked.clear();
    }
    else {
      this->note("Not combined: " + error);
    }
  }

  // The body a node is part of: the operand of the scene (the object's union or overlay) holding it, or the object
  // itself when it is one body.
  uint32_t
  bodyOf(const ModelPanes& a_model, uint32_t a_node) const
  {
    if (a_node >= a_model.m_tree.size() || !a_model.m_scene) {
      return a_node < a_model.m_tree.size() ? 0U : NoNode;
    }

    for (size_t depth = 0; depth < a_model.m_tree.size() && a_node != 0U; depth++) {
      const uint32_t parent = a_model.m_tree[a_node].m_parent;

      if (parent == 0U || parent >= a_model.m_tree.size()) {
        return a_node;
      }

      a_node = parent;
    }

    return a_node;
  }

  // The region a node is in: the region of the object's overlay holding it ("" when the object is no overlay).
  std::string
  regionOf(const ModelPanes& a_model, const uint32_t a_node) const
  {
    if (!a_model.m_overlay || a_node == 0U || a_node >= a_model.m_tree.size()) {
      return "";
    }

    const uint32_t body = this->bodyOf(a_model, a_node);
    size_t         k    = 0;

    for (uint32_t n = 1; n < a_model.m_tree.size() && n < body; n++) {
      k += a_model.m_tree[n].m_parent == 0U ? 1 : 0;
    }

    return k < a_model.m_regions.size() ? a_model.m_regions[k].first : "";
  }

  // The levels of the shape clicked last, from its body down to it: a click on one selects it, so that the details edit
  // the level wanted (the union holding a sphere, not the sphere). Shown when the shape clicked is inside its body.
  void
  levels(const ModelPanes& a_model)
  {
    if (m_picked >= a_model.m_tree.size() || m_picked == this->bodyOf(a_model, m_picked)) {
      return;
    }

    PanelsDetail::heading("Levels of the shape clicked");

    std::vector<uint32_t> path;

    for (uint32_t n = m_picked; n < a_model.m_tree.size(); n = a_model.m_tree[n].m_parent) {
      path.insert(path.begin(), n);

      if (n == 0U) {
        break;
      }
    }

    float depth = 0.0F;

    for (const uint32_t n : path) {
      if (a_model.m_scene && n == 0U) {
        continue;
      }

      ImGui::PushID(static_cast<int>(n));
      ImGui::Indent(0.8F * ImGui::GetFontSize() * depth + 1.0F);

      if (ImGui::Selectable(this->nodeLabel(n).c_str(), n == m_node)) {
        select(a_model.m_tree, n);
      }

      ImGui::Unindent(0.8F * ImGui::GetFontSize() * depth + 1.0F);
      ImGui::PopID();

      depth += 1.0F;
    }
  }

  // A built-in's call as a tooltip shows it: its name and its arguments, the optional ones in brackets.
  static std::string
  signature(const EBGeometry::Language::BuiltinSpec& a_spec)
  {
    std::string text = std::string(a_spec.m_name) + "(";

    for (size_t i = 0; i < a_spec.m_args.size(); i++) {
      const EBGeometry::Language::ArgSpec& arg = a_spec.m_args[i];

      text += (i > 0 ? ", " : "") + std::string(arg.m_optional ? "[" : "") + arg.m_name + (arg.m_optional ? "]" : "");
    }

    return text + ")";
  }

  // The creator: the palette's families of tiles (filtered by the search), and under it the form of the tile clicked.
  // A shape's tile makes a new shape where the form says; Combine combines the marked nodes and the ticked parts; Move
  // and Modify wrap the selected node.
  void
  creatorPane()
  {
    using namespace EBGeometry::Language;

    const bool   selected = m_panes != nullptr && m_node < m_panes->m_tree.size();
    const bool   empty    = m_panes == nullptr || m_panes->m_empty;
    const size_t marked   = m_marked.size() + m_ticked.size();
    const float  font     = ImGui::GetFontSize();
    const float  side     = 4.6F * font;
    const float  space    = ImGui::GetStyle().ItemSpacing.x;

    ImGui::SetNextItemWidth(-1.0F);
    PanelsDetail::inputString("##search", m_search);

    if (m_search.empty() && !ImGui::IsItemActive()) {
      ImGui::GetWindowDrawList()->AddText(ImVec2(ImGui::GetItemRectMin().x + ImGui::GetStyle().FramePadding.x,
                                                 ImGui::GetItemRectMin().y + ImGui::GetStyle().FramePadding.y),
                                          ImGui::GetColorU32(ImGuiCol_TextDisabled),
                                          "Search");
    }

    std::string search = m_search;

    for (char& c : search) {
      c = char(std::tolower(static_cast<unsigned char>(c)));
    }

    // The palette takes the panel's height, but for the form when the details panel is hidden.
    const float formHeight = this->detailsShown() ? 0.0F : 12.0F * font;

    ImGui::BeginChild("palette", ImVec2(0.0F, std::max(ImGui::GetContentRegionAvail().y - formHeight, 4.0F * font)));

    // Every family, and "Other": the built-ins no family names, but spheres, which the studio's tape does not list (a
    // model holding a cloud of spheres would not compile).
    std::vector<Family> all = families();
    Family              other{"Other", {}, false};

    for (const BuiltinSpec& spec : builtins()) {
      const bool kind = spec.m_kind == BuiltinKind::Shape || spec.m_kind == BuiltinKind::Mesh ||
                        spec.m_kind == BuiltinKind::Combination || spec.m_kind == BuiltinKind::Transform ||
                        spec.m_kind == BuiltinKind::Modifier;

      bool named = false;

      for (const Family& family : all) {
        for (const char* name : family.m_names) {
          named = named || std::string(name) == spec.m_name;
        }
      }

      if (kind && !named && std::string(spec.m_name) != "spheres") {
        other.m_names.push_back(spec.m_name);
      }
    }

    if (!other.m_names.empty()) {
      all.push_back(other);
    }

    for (const Family& family : all) {
      std::vector<const BuiltinSpec*> shown;

      for (const char* name : family.m_names) {
        const BuiltinSpec* spec = builtin(name);

        if (spec != nullptr && (search.empty() || tileName(name).find(search) != std::string::npos ||
                                std::string(name).find(search) != std::string::npos)) {
          shown.push_back(spec);
        }
      }

      if (shown.empty()) {
        continue;
      }
      if (!search.empty()) {
        ImGui::SetNextItemOpen(true);
      }
      if (!ImGui::CollapsingHeader(family.m_title, ImGuiTreeNodeFlags_DefaultOpen)) {
        continue;
      }

      const int perRow = std::max(1, int((ImGui::GetContentRegionAvail().x + space) / (side + space)));

      for (size_t i = 0; i < shown.size(); i++) {
        const BuiltinSpec& spec    = *shown[i];
        const bool         combine = spec.m_kind == BuiltinKind::Combination;
        const bool wraps = !combine && (spec.m_kind == BuiltinKind::Transform || spec.m_kind == BuiltinKind::Modifier);

        bool        enabled = true;
        std::string why;

        if (combine && marked < 2) {
          enabled = false;
          why     = "Ctrl + click two or more bodies, in the frame or the Tree mode, to combine them";
        }
        else if (wraps && !selected) {
          enabled = false;
          why     = "Select a body in the frame, or a node in the Tree mode, to " + std::string(spec.m_name) + " it";
        }

        if (i % size_t(perRow) != 0) {
          ImGui::SameLine(0.0F, space);
        }
        if (tile(spec.m_name, enabled, side, droppable(spec) ? "ebgstudio shape" : nullptr)) {
          // mesh: a file chosen first; the others (meshes, with its pattern) through their form.
          if (spec.m_kind == BuiltinKind::Mesh && std::string(spec.m_name) == "mesh") {
            if (this->startMeshForm()) {
              m_form.m_inline = true;
              m_form.m_focus  = true;
              m_combine       = CombineForm();
            }
          }
          else if (combine && !this->needsArguments(spec)) {
            this->combineMarked(spec.m_name);
          }
          else if (combine) {
            const auto specs = combinations();

            this->startCombine();

            for (size_t k = 0; k < specs.size(); k++) {
              m_combine.m_operation = specs[k] == &spec ? int(k) : m_combine.m_operation;
            }

            this->resetCombineValues();

            const BuiltinSpec& chosen = *specs[static_cast<size_t>(m_combine.m_operation)];

            for (size_t k = 0; k < chosen.m_args.size(); k++) {
              m_combine.m_values[k] = this->defaultValue(chosen, chosen.m_args[k]);
            }

            m_combine.m_name   = this->freeName(chosen.m_name);
            m_combine.m_inline = true;
            m_form             = Form();
          }
          else {
            this->startForm(spec, wraps);

            m_form.m_inline = true;
            m_form.m_focus  = !wraps;
            m_combine       = CombineForm();
          }
        }

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled | ImGuiHoveredFlags_DelayNormal)) {
          const std::string where = !enabled  ? why
                                    : combine ? "Combines the marked bodies into one"
                                    : wraps   ? "Wraps the selected node"
                                    : empty   ? "Becomes the model's object"
                                              : "Becomes a new body in the scene";

          ImGui::SetTooltip("%s\n%s", signature(spec).c_str(), where.c_str());
        }
      }
    }

    ImGui::EndChild();

    // The form of the tile clicked is in the details panel; without it shown, here.
    if (!this->detailsShown()) {
      ImGui::Separator();
      this->creatorForm();
    }
  }

  // The form of the creator's tile clicked (a shape, an operation, a combination), or how to get one.
  void
  creatorForm()
  {
    if (m_form.m_open && m_form.m_inline) {
      if (this->createBody()) {
        m_form = Form();
      }
    }
    else if (m_combine.m_open && m_combine.m_inline) {
      if (this->combineBody()) {
        m_combine = CombineForm();
      }
    }
    else {
      ImGui::TextDisabled("Click a tile to make it here");
    }
  }

  // The panes, side by side under the menu bar and over the status bar, around the frame.
  template <class S>
  void
  layout(EBGeometry::Render::Viewer<S>& a_viewer, const ModelPanes& a_model)
  {
    using namespace EBGeometry;

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    const float          bar      = ImGui::GetFrameHeight();
    const float          status   = ImGui::GetFrameHeightWithSpacing();
    const float          gap      = 5.0F * ImGui::GetStyle().FontScaleDpi;
    const ImVec2         at(viewport->Pos.x, viewport->Pos.y + bar);
    const ImVec2         size(viewport->Size.x, std::max(viewport->Size.y - bar - status, 1.0F));

    // Each pane keeps a sensible size whatever the window's.
    const float least = 120.0F * ImGui::GetStyle().FontScaleDpi;

    // Delete: what the mode open has selected, unless a field is typed in or a menu or a dialog is open.
    if (ImGui::IsKeyPressed(ImGuiKey_Delete, false) && !ImGui::GetIO().WantTextInput && !a_viewer.wantsText() &&
        !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel)) {
      this->deleteKey(a_viewer);
    }

    m_left  = std::clamp(m_left, least, std::max(least, 0.4F * size.x));
    m_right = std::clamp(m_right, least, std::max(least, 0.4F * size.x));

    // The view keeps at least half the window's width: the panes shown share the other half, each in proportion to
    // its width (a pane's width from the last run, on a larger screen, could otherwise leave the view a sliver).
    const float panes = (m_showOutliner ? m_left : 0.0F) + (m_showInspector ? m_right : 0.0F);

    if (panes > 0.5F * size.x) {
      const float shrink = 0.5F * size.x / panes;

      m_left  = std::max(least, shrink * m_left);
      m_right = std::max(least, shrink * m_right);
    }

    m_bottom = std::clamp(m_bottom, 0.5F * least, std::max(0.5F * least, 0.7F * size.y));

    const float left   = this->activityWidth() + (m_showOutliner ? m_left + gap : 0.0F);
    const float right  = this->detailsShown() ? m_right + gap : 0.0F;
    const float middle = std::max(size.x - left - right, 1.0F);

    ImGui::SetNextWindowPos(at);
    ImGui::SetNextWindowSize(size);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0F, 0.0F));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0F);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0F);

    const ImGuiWindowFlags host = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                  ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus |
                                  ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoBackground;

    ImGui::Begin("##panes", nullptr, host);
    ImGui::PopStyleVar(3);

    // The activity bar, and the left panel of the mode chosen on it.
    this->activityBar(size.y);
    ImGui::SameLine(0.0F, 0.0F);

    if (m_showOutliner) {
      ImGui::BeginChild("outliner", ImVec2(m_left, size.y), ImGuiChildFlags_Borders);
      this->leftPanel(a_viewer, a_model);
      ImGui::EndChild();
      ImGui::SameLine(0.0F, 0.0F);
      splitter("##left", true, ImVec2(gap, size.y), m_left, 1.0F);
      ImGui::SameLine(0.0F, 0.0F);
    }

    // The frame, and the model's text and the messages under it.
    ImGui::BeginChild("middle", ImVec2(middle, size.y), ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar);

    frame(a_viewer,
          ImVec2(middle, m_showSource ? std::max(size.y - m_bottom - gap, 1.0F) : size.y),
          a_model.m_units,
          a_model);

    if (m_showSource) {
      splitter("##bottom", false, ImVec2(middle, gap), m_bottom, -1.0F);
      ImGui::BeginChild("source", ImVec2(middle, 0.0F), ImGuiChildFlags_Borders);
      sources(a_model);
      ImGui::EndChild();
    }

    ImGui::EndChild();

    // The inspector, over the render and section settings.
    if (this->detailsShown()) {
      ImGui::SameLine(0.0F, 0.0F);
      splitter("##right", true, ImVec2(gap, size.y), m_right, -1.0F);
      ImGui::SameLine(0.0F, 0.0F);
      ImGui::BeginGroup();
      ImGui::BeginChild("inspector", ImVec2(m_right, size.y), ImGuiChildFlags_Borders);
      this->detailsPanel(a_viewer, a_model);
      ImGui::EndChild();
      ImGui::EndGroup();
    }

    ImGui::End();
  }

  // The frame and the viewer's marks in a space of a size, with the camera's buttons in its corner; input over it (not
  // over its buttons) goes to the viewer.
  template <class S>
  void
  frame(EBGeometry::Render::Viewer<S>& a_viewer,
        const ImVec2                   a_size,
        const std::string&             a_units,
        const ModelPanes&              a_model)
  {
    using namespace EBGeometry;

    // A mode chosen sets what a click picks.
    if (m_pickFor != m_mode) {
      m_pickFor = m_mode;

      this->setPick(a_viewer, pickOf(m_mode));
    }

    const ImGuiWindowFlags flags =
      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoBackground;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0F, 0.0F));
    ImGui::BeginChild("frame", a_size, ImGuiChildFlags_None, flags);
    ImGui::PopStyleVar();

    m_frameAt   = ImGui::GetWindowPos();
    m_frameSize = a_size;

    ImDrawList* draw = ImGui::GetWindowDrawList();

    if (m_frame != nullptr) {
      draw->AddImage(ImTextureRef(ImTextureID(reinterpret_cast<intptr_t>(m_frame))),
                     m_frameAt,
                     ImVec2(m_frameAt.x + a_size.x, m_frameAt.y + a_size.y));
    }

    for (const Render::ViewerMark& mark : a_viewer.marks()) {
      const ImU32 color = IM_COL32((mark.m_color >> 24U) & 0xFFU,
                                   (mark.m_color >> 16U) & 0xFFU,
                                   (mark.m_color >> 8U) & 0xFFU,
                                   mark.m_color & 0xFFU);
      const float side  = mark.m_width / m_scale;

      const ImVec2 from(m_frameAt.x + mark.m_x0 / m_scale, m_frameAt.y + mark.m_y0 / m_scale);
      const ImVec2 to(m_frameAt.x + mark.m_x1 / m_scale, m_frameAt.y + mark.m_y1 / m_scale);

      if (mark.m_marker) {
        draw->AddRectFilled(ImVec2(from.x - 0.5F * side, from.y - 0.5F * side),
                            ImVec2(from.x + 0.5F * side, from.y + 0.5F * side),
                            color);
      }
      else {
        draw->AddLine(from, to, color, side);
      }
    }

    // An empty model: how to begin, in the middle of the frame.
    if (a_model.m_empty) {
      const char*  hint = "An empty model: a shape's tile in the creator (or Create > Shape) makes its first body";
      const ImVec2 wide = ImGui::CalcTextSize(hint);

      draw->AddText(ImVec2(m_frameAt.x + 0.5F * (a_size.x - wide.x), m_frameAt.y + 0.45F * a_size.y),
                    ImGui::GetColorU32(ImGuiCol_TextDisabled),
                    hint);
    }

    // The grid lines on the section plane's cut, and the rulers, which the frame's buttons and axes stay clear of.
    const ImVec2 margin = gridLines(a_viewer, draw, a_size, a_units, a_model);

    // The axes as the camera sees them, in the frame's lower left corner: x red, y green, z blue, each labeled past its
    // tip, the farthest drawn first.
    {
      using T = ShapePrecision<S>;

      Vec3T<T> forward;
      Vec3T<T> right;
      Vec3T<T> up;

      a_viewer.camera().frame(forward, right, up);

      const float  unit   = ImGui::GetFontSize();
      const float  length = 2.0F * unit;
      const ImVec2 center(m_frameAt.x + margin.x + 3.0F * unit, m_frameAt.y + a_size.y - 3.0F * unit);
      const ImU32  colors[3] = {IM_COL32(230, 70, 70, 255), IM_COL32(80, 190, 80, 255), IM_COL32(90, 130, 240, 255)};
      const char*  labels[3] = {"X", "Y", "Z"};

      int order[3] = {0, 1, 2};

      std::sort(order, order + 3, [&forward](const int a_a, const int a_b) { return forward[a_a] > forward[a_b]; });

      for (const int axis : order) {
        const float  dx = float(right[axis]);
        const float  dy = -float(up[axis]);
        const ImVec2 tip(center.x + length * dx, center.y + length * dy);
        const ImVec2 text = ImGui::CalcTextSize(labels[axis]);

        draw->AddLine(center, tip, colors[axis], 2.0F * ImGui::GetStyle().FontScaleDpi);
        draw->AddText(ImVec2(center.x + (length + 0.7F * unit) * dx - 0.5F * text.x,
                             center.y + (length + 0.7F * unit) * dy - 0.5F * text.y),
                      colors[axis],
                      labels[axis]);
      }
    }

    // The colorbar of a cost view, in the lower right corner, made again for each frame.
    const Render::ViewMode mode = a_viewer.settings().m_viewMode;

    if ((mode == Render::ViewMode::CostHit || mode == Render::ViewMode::CostCrossing) &&
        a_viewer.stats().m_costUnit != Render::CostUnit::None) {
      if (m_colorbarFrame != a_viewer.frameNumber() || m_colorbar == nullptr) {
        std::vector<uint32_t> pixels;

        int width  = 0;
        int height = 0;

        Render::ViewerDetail::drawColorbar(
          a_viewer.stats(), a_viewer.onDevice(), std::max(1, int(m_scale + 0.5F)), pixels, width, height);

        if (m_colorbar != nullptr) {
          SDL_DestroyTexture(m_colorbar);
        }

        m_colorbar = SDL_CreateTexture(m_screen, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STATIC, width, height);

        SDL_SetTextureBlendMode(m_colorbar, SDL_BLENDMODE_BLEND);
        SDL_UpdateTexture(m_colorbar, nullptr, pixels.data(), 4 * width);

        m_colorbarW     = float(width) / m_scale;
        m_colorbarH     = float(height) / m_scale;
        m_colorbarFrame = a_viewer.frameNumber();
      }

      const ImVec2 corner(m_frameAt.x + a_size.x - m_colorbarW - 8.0F, m_frameAt.y + a_size.y - m_colorbarH - 8.0F);

      if (corner.x > m_frameAt.x + 6.0F * ImGui::GetFontSize()) {
        draw->AddImage(ImTextureRef(ImTextureID(reinterpret_cast<intptr_t>(m_colorbar))),
                       corner,
                       ImVec2(corner.x + m_colorbarW, corner.y + m_colorbarH));
      }
    }

    // The camera's buttons.
    const Render::Modifiers none;

    const struct
    {
      const char* m_label;
      Render::Key m_key;
    } buttons[] = {{"Front", Render::Key::Digit1},
                   {"Side", Render::Key::Digit2},
                   {"Top", Render::Key::Digit3},
                   {"Reset", Render::Key::R},
                   {"Slice", Render::Key::Z}};

    const float rowStart = margin.x + ImGui::GetStyle().ItemSpacing.x;

    ImGui::SetCursorPos(ImVec2(rowStart, margin.y + ImGui::GetStyle().ItemSpacing.y));

    // A button that does not fit beside the last starts a row of its own; where the first row ends, and how many rows.
    float firstEnd = 0.0F;
    int   rows     = 1;

    const auto wrap = [&](const char* a_label) {
      const float wide = ImGui::CalcTextSize(a_label).x + 2.0F * ImGui::GetStyle().FramePadding.x;

      if (ImGui::GetCursorPosX() > rowStart + 1.0F && ImGui::GetCursorPosX() + wide > a_size.x) {
        firstEnd = (rows == 1) ? ImGui::GetCursorPosX() : firstEnd;
        rows++;

        ImGui::NewLine();
        ImGui::SetCursorPosX(rowStart);
      }
    };

    for (const auto& button : buttons) {
      wrap(button.m_label);

      if (ImGui::SmallButton(button.m_label)) {
        a_viewer.key(button.m_key, none);
      }

      ImGui::SameLine();
    }

    // The section plane: a button (lit while the plane cuts) dropping down its controls over the frame, as the View
    // mode has them.
    {
      using Plane = typename Render::SectionState<ShapePrecision<S>>::Plane;

      const bool cuts = a_viewer.section().m_plane != Plane::Off;

      if (cuts) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
      }

      wrap("Section    ");

      if (ImGui::SmallButton("Section    ")) {
        ImGui::OpenPopup("section plane");
      }

      if (cuts) {
        ImGui::PopStyleColor();
      }

      // A small triangle in the button's room on the right: it drops down.
      const ImVec2 lo   = ImGui::GetItemRectMin();
      const ImVec2 hi   = ImGui::GetItemRectMax();
      const float  side = 0.3F * ImGui::GetFontSize();
      const ImVec2 tip(hi.x - 0.9F * side - ImGui::GetStyle().FramePadding.x, 0.5F * (lo.y + hi.y) + 0.45F * side);

      draw->AddTriangleFilled(ImVec2(tip.x - side, tip.y - 0.9F * side),
                              ImVec2(tip.x + side, tip.y - 0.9F * side),
                              tip,
                              ImGui::GetColorU32(ImGuiCol_Text));

      if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
        ImGui::SetTooltip("The section plane: across x, y or z, at an angle, through a point; its grid lines");
      }

      // Under the button, however it was opened.
      ImGui::SetNextWindowPos(ImVec2(lo.x, hi.y + 2.0F), ImGuiCond_Appearing);
      ImGui::SetNextWindowSize(ImVec2(26.0F * ImGui::GetFontSize(), 0.0F));

      if (ImGui::BeginPopup("section plane")) {
        ImGui::PushItemWidth(0.55F * ImGui::GetContentRegionAvail().x);
        sectionPane(a_viewer);
        ImGui::Separator();
        gridPane(m_grid);
        ImGui::PopItemWidth();
        ImGui::EndPopup();
      }

      ImGui::SameLine();
    }

    // The exploded view of a view of regions: a button (lit while exploded) dropping down its controls, as the section
    // plane's.
    if constexpr (hasRegionVisibility<S>) {
      const bool exploded = a_viewer.explode() > ShapePrecision<S>(0);

      if (exploded) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
      }

      wrap("Explode    ");

      if (ImGui::SmallButton("Explode    ")) {
        ImGui::OpenPopup("exploded view");
      }

      if (exploded) {
        ImGui::PopStyleColor();
      }

      const ImVec2 lo   = ImGui::GetItemRectMin();
      const ImVec2 hi   = ImGui::GetItemRectMax();
      const float  side = 0.3F * ImGui::GetFontSize();
      const ImVec2 tip(hi.x - 0.9F * side - ImGui::GetStyle().FramePadding.x, 0.5F * (lo.y + hi.y) + 0.45F * side);

      draw->AddTriangleFilled(ImVec2(tip.x - side, tip.y - 0.9F * side),
                              ImVec2(tip.x + side, tip.y - 0.9F * side),
                              tip,
                              ImGui::GetColorU32(ImGuiCol_Text));

      if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
        ImGui::SetTooltip("The exploded view: the regions moved apart from the middle, and how far");
      }

      ImGui::SetNextWindowPos(ImVec2(lo.x, hi.y + 2.0F), ImGuiCond_Appearing);
      ImGui::SetNextWindowSize(ImVec2(20.0F * ImGui::GetFontSize(), 0.0F));

      if (ImGui::BeginPopup("exploded view")) {
        ImGui::PushItemWidth(0.55F * ImGui::GetContentRegionAvail().x);
        explodePane(a_viewer);
        ImGui::PopItemWidth();
        ImGui::EndPopup();
      }

      ImGui::SameLine();
    }

    // Where the first row of buttons ends: the menus in the upper right corner keep to the right of it, or go under the
    // rows of buttons.
    const float buttonsEnd = (rows == 1) ? ImGui::GetCursorPosX() : firstEnd;

    ImGui::NewLine();

    // Where the camera is, when it is inside the object: which region, under the buttons. Inside a bounded region (a
    // part zoomed into) the view is seldom meant, so it says so in amber, with a way out; inside an unbounded one (the
    // air around a part, a complement) it is the usual view of it.
    if (m_session->m_unread.empty() && a_model.m_regionAt && a_viewer.stats().m_cameraInside) {
      using T = ShapePrecision<S>;

      const Vec3T<T>    eye   = a_viewer.camera().eye();
      const PointRegion where = a_model.m_regionAt(Vec3T<double>(double(eye[0]), double(eye[1]), double(eye[2])));

      if (where.m_region != 0U) {
        const float  rowHigh = ImGui::GetFrameHeight() + ImGui::GetStyle().ItemSpacing.y;
        const ImVec2 at(rowStart, margin.y + ImGui::GetStyle().ItemSpacing.y + float(rows) * rowHigh);

        ImGui::SetCursorPos(at);
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImGui::GetStyleColorVec4(ImGuiCol_PopupBg));

        if (ImGui::BeginChild("inside",
                              ImVec2(0.0F, 0.0F),
                              ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY |
                                ImGuiChildFlags_AlwaysUseWindowPadding)) {
          const std::string text = "Inside " + where.m_name;

          ImGui::AlignTextToFramePadding();

          if (where.m_bounded) {
            ImGui::TextColored(ImVec4(0.95F, 0.6F, 0.2F, 1.0F), "%s", text.c_str());
          }
          else {
            ImGui::TextUnformatted(text.c_str());
          }

          if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
            ImGui::SetTooltip("The camera is inside %s: the surfaces in view are seen from inside it",
                              where.m_name.c_str());
          }

          if (where.m_bounded) {
            ImGui::SameLine();

            if (ImGui::SmallButton("Step outside")) {
              this->stepOutside(a_viewer, a_model, where.m_region);
            }

            if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
              ImGui::SetTooltip("Backs the camera away along its line of sight until it is out of %s",
                                where.m_name.c_str());
            }
          }
        }

        ImGui::EndChild();
        ImGui::PopStyleColor();
      }
    }

    // Text that does not read: why, and the ways on (the builder waits meanwhile).
    if (!m_session->m_unread.empty()) {
      const float  pad = ImGui::GetStyle().WindowPadding.x;
      const ImVec2 at(margin.x + pad, margin.y + ImGui::GetFrameHeightWithSpacing() + pad);
      const float  wide = std::max(a_size.x - at.x - pad, 10.0F * ImGui::GetFontSize());

      ImGui::SetCursorPos(at);
      ImGui::PushStyleColor(ImGuiCol_ChildBg, ImGui::GetStyleColorVec4(ImGuiCol_PopupBg));

      if (ImGui::BeginChild("unread",
                            ImVec2(wide, 0.0F),
                            ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY |
                              ImGuiChildFlags_AlwaysUseWindowPadding)) {
        ImGui::TextColored(ImVec4(0.95F, 0.6F, 0.2F, 1.0F), "The text does not read");
        ImGui::TextWrapped("%s", m_session->m_unread.c_str());
        ImGui::TextDisabled(
          "The model shown is the last that read; changes from the panels wait until the text reads.");

        if (ImGui::SmallButton("Show the text")) {
          m_showSource   = true;
          m_file         = 0;
          m_pickTab      = true;
          m_pickMessages = false;
        }

        ImGui::SameLine();

        if (ImGui::SmallButton("Back to the last text that read")) {
          m_session->m_request = Request::Revert;
        }

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
          ImGui::SetTooltip("Puts back the text the model shown was read from; Ctrl + Z undoes it");
        }
      }

      ImGui::EndChild();
      ImGui::PopStyleColor();
    }

    // The view, in the upper right corner: what the frame shows, and a choice of the others.
    {
      using T = ShapePrecision<S>;

      static const char* const views[] = {
        "Shaded view", "Depth view", "X-ray view", "Cost of firstHit()", "Cost of firstCrossing()"};

      Render::Settings<T> settings = a_viewer.settings();

      const int   current = static_cast<int>(settings.m_viewMode);
      const float spacing = ImGui::GetStyle().ItemSpacing.x;

      float wide = 0.0F;

      for (const char* view : views) {
        wide = std::max(wide, ImGui::CalcTextSize(view).x);
      }

      wide += ImGui::GetFrameHeight() + 2.0F * ImGui::GetStyle().FramePadding.x;

      const float top = margin.y + ImGui::GetStyle().ItemSpacing.y;
      const float pad = ImGui::GetFrameHeight() + 2.0F * ImGui::GetStyle().FramePadding.x;

      // The first row is the buttons' too: a menu there keeps to the right of them, else it goes under their rows.
      const float below = top + float(rows) * (ImGui::GetFrameHeight() + ImGui::GetStyle().ItemSpacing.y);

      float row  = top;
      float left = a_size.x - wide - spacing;

      if (left < buttonsEnd) {
        row = below;
      }

      ImGui::SetCursorPos(ImVec2(left, row));
      ImGui::SetNextItemWidth(wide);

      if (ImGui::BeginCombo("##view", views[current >= 0 && current < 5 ? current : 0])) {
        for (int k = 0; k < 5; k++) {
          if (ImGui::Selectable(views[k], k == current)) {
            settings.m_viewMode = static_cast<Render::ViewMode>(k);
            a_viewer.setSettings(settings);
          }
        }

        ImGui::EndCombo();
      }

      // The next menu to the left of the last, or, when the room there is too narrow for it, at the right end of a row
      // below.
      const auto place = [&](const float a_wide) {
        left -= a_wide + spacing;

        if (left < ((row == top) ? buttonsEnd : spacing)) {
          row += ImGui::GetFrameHeight() + ImGui::GetStyle().ItemSpacing.y;
          left = a_size.x - a_wide - spacing;
        }

        ImGui::SetCursorPos(ImVec2(left, row));
        ImGui::SetNextItemWidth(a_wide);
      };

      // The coloring, beside it: only the shaded view has one.
      if (settings.m_viewMode == Render::ViewMode::Shaded) {
        place(ImGui::CalcTextSize("Color: Surface label").x + pad);

        if (PanelsDetail::colorBy<S>(settings, "##color by", "Color: ")) {
          a_viewer.setSettings(settings);
        }
      }
    }

    // The marked bodies, combined into one: in the creator and the tree, along the frame's foot.
    if ((m_mode == Mode::Create || m_mode == Mode::Tree) && m_marked.size() + m_ticked.size() >= 2U) {
      const std::string count     = std::to_string(m_marked.size() + m_ticked.size()) + " bodies:";
      const char*       ops[3][2] = {{"Union", "union"}, {"Subtract", "difference"}, {"Intersect", "intersection"}};
      const float       spacing   = ImGui::GetStyle().ItemSpacing.x;

      float wide = ImGui::CalcTextSize(count.c_str()).x + spacing;

      for (const auto& op : ops) {
        wide += ImGui::CalcTextSize(op[0]).x + 2.0F * ImGui::GetStyle().FramePadding.x + spacing;
      }

      wide += ImGui::CalcTextSize("Clear").x + 2.0F * ImGui::GetStyle().FramePadding.x;

      const ImVec2 at(0.5F * (a_size.x - wide), a_size.y - 2.5F * ImGui::GetFrameHeight());
      const ImVec2 pad = ImGui::GetStyle().WindowPadding;

      draw->AddRectFilled(
        ImVec2(m_frameAt.x + at.x - pad.x, m_frameAt.y + at.y - 0.5F * pad.y),
        ImVec2(m_frameAt.x + at.x + wide + pad.x, m_frameAt.y + at.y + ImGui::GetFrameHeight() + 0.5F * pad.y),
        ImGui::GetColorU32(ImGuiCol_PopupBg),
        ImGui::GetStyle().FrameRounding);

      ImGui::SetCursorPos(ImVec2(at.x, at.y + ImGui::GetStyle().FramePadding.y));
      ImGui::TextUnformatted(count.c_str());

      for (const auto& op : ops) {
        ImGui::SameLine();
        ImGui::SetCursorPosY(at.y);

        if (ImGui::Button(op[0])) {
          this->combineMarked(op[1]);
        }

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
          ImGui::SetTooltip("%s",
                            op[1] == std::string("difference") ? "The others taken away from the first body marked"
                                                               : "The marked bodies made one");
        }
      }

      ImGui::SameLine();
      ImGui::SetCursorPosY(at.y);

      if (ImGui::Button("Clear")) {
        m_marked.clear();
        m_ticked.clear();
      }
    }

    // A right click: in Create and Tree, the menu of the body it picked; in every mode, what to pick at that point (and from
    // then on, until the mode changes), and the viewer's probe there.
    if (m_frameMenu) {
      m_frameMenu = false;

      ImGui::OpenPopup("frame menu");
    }

    if (ImGui::BeginPopup("frame menu")) {
      if ((m_mode == Mode::Create || m_mode == Mode::Tree) && !a_viewer.selection().m_pieces.empty()) {
        this->operationMenus(m_node < a_model.m_tree.size());
        ImGui::Separator();
      }

      if constexpr (hasRegionVisibility<S>) {
        const char* const picks[3][2] = {{"Pick the part of the surface", "the part of a surface clicked"},
                                         {"Pick the surface", "the whole surface clicked"},
                                         {"Pick the region", "the region clicked"}};
        const bool        adding      = m_frameMenuMods.m_ctrl;

        for (int i = 0; i < 3; i++) {
          const std::string label = std::string(picks[i][0]) + (adding ? ", adding it" : "");

          if (ImGui::MenuItem(label.c_str(), nullptr, int(m_pickWhat) == i)) {
            const bool picked = m_frameMenuPicked && int(m_pickWhat) == i;

            this->setPick(a_viewer, PickWhat(i));

            if (!picked) {
              this->pickAt(a_viewer, m_frameMenuAt, m_frameMenuMods);
            }
          }

          if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
            ImGui::SetTooltip("Pick %s here, and with every click after, until another mode is chosen%s",
                              picks[i][1],
                              adding ? " (Ctrl held: added to what is picked)" : "");
          }
        }

        ImGui::Separator();
      }

      if (ImGui::MenuItem("Probe here")) {
        a_viewer.pointerDown(m_frameMenuAt.x, m_frameMenuAt.y, Render::Button::Right, Render::Modifiers());
        a_viewer.pointerUp(m_frameMenuAt.x, m_frameMenuAt.y, Render::Button::Right, Render::Modifiers(), 1);
      }

      ImGui::EndPopup();
    }

    // A shape dragged from the palette and dropped here: an item over the whole frame, with no id, takes the drop
    // without being hovered as an item (the viewer still gets the pointer).
    if (m_mode == Mode::Create && ImGui::GetDragDropPayload() != nullptr) {
      ImGui::SetCursorScreenPos(m_frameAt);
      ImGui::Dummy(a_size);

      if (ImGui::BeginDragDropTarget()) {
        if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("ebgstudio shape")) {
          this->dropShape(a_viewer, static_cast<const char*>(payload->Data), ImGui::GetMousePos());
        }

        ImGui::EndDragDropTarget();
      }
    }

    m_overFrame = ImGui::IsWindowHovered() && !ImGui::IsAnyItemHovered() && !ImGui::IsAnyItemActive();

    ImGui::EndChild();
  }

  // Whether a built-in can be dragged from the palette into the frame: an analytic shape whose arguments all have
  // values made up from where it is dropped (no shapes to take, no file to read).
  static bool
  droppable(const EBGeometry::Language::BuiltinSpec& a_spec)
  {
    using namespace EBGeometry::Language;

    if (a_spec.m_kind != BuiltinKind::Shape) {
      return false;
    }

    for (const ArgSpec& arg : a_spec.m_args) {
      if (arg.m_kind == ArgKind::Shape || arg.m_kind == ArgKind::Shapes) {
        return false;
      }
    }

    return true;
  }

  // A shape dropped into the frame at a point of the screen: added as a body where the pointer is, on the level plane
  // through the point the camera looks at, sized to the view there (an eighth of its height, rounded
  // to 1, 2 or 5 times a power of ten), and selected once read, for its arguments to be fine-tuned.
  template <class S>
  void
  dropShape(EBGeometry::Render::Viewer<S>& a_viewer, const char* a_name, const ImVec2 a_at)
  {
    using namespace EBGeometry;
    using T = ShapePrecision<S>;

    const Language::BuiltinSpec* spec = Language::builtin(a_name);

    if (spec == nullptr || !droppable(*spec)) {
      return;
    }

    const Render::Camera<T>& camera = a_viewer.camera();

    // The pointer's ray met with the level plane through the point the camera looks at (across the up axis), or,
    // seen edge on, with the plane across the view.
    Vec3T<T> from;
    Vec3T<T> along;
    Vec3T<T> ahead;

    a_viewer.ray(0.5F * m_frameSize.x * m_scale, 0.5F * m_frameSize.y * m_scale, from, ahead);
    a_viewer.ray((a_at.x - m_frameAt.x) * m_scale, (a_at.y - m_frameAt.y) * m_scale, from, along);

    const T        upLength = camera.m_up.length();
    const Vec3T<T> level    = upLength > T(0) ? camera.m_up / upLength : ahead;
    const bool     onLevel  = std::abs(dot(along, level)) > T(0.1);
    const Vec3T<T> normal   = onLevel ? level : ahead;
    const T        rate     = dot(along, normal);
    const T        t        = std::abs(rate) > T(1e-6) ? dot(camera.m_target - from, normal) / rate : T(-1);

    // Behind the eye (the plane seen from below its horizon): the plane across the view instead.
    const T across = dot(along, ahead);
    const T reach = (t > T(0)) ? t : (std::abs(across) > T(1e-6) ? dot(camera.m_target - from, ahead) / across : T(-1));
    const Vec3T<T> point = from + reach * along;

    if (!(reach > T(0))) {
      return;
    }

    // An eighth of the view's height there, rounded down to 1, 2 or 5 times a power of ten.
    const double height =
      2.0 * double(camera.m_distance) * std::tan(0.5 * double(camera.m_fieldOfView) * 3.14159265358979323846 / 180.0);
    const double wanted = height / 8.0;

    if (!(wanted > 0.0) || !std::isfinite(wanted)) {
      return;
    }

    const double power = std::pow(10.0, std::floor(std::log10(wanted)));
    const double size  = wanted >= 5.0 * power ? 5.0 * power : (wanted >= 2.0 * power ? 2.0 * power : power);

    // The point on a grid a tenth of the size, so that its coordinates read short.
    for (int k = 0; k < 3; k++) {
      m_placeAt[k] = std::round(double(point[k]) / (0.1 * size)) * (0.1 * size);
    }

    m_placeSize = size;
    m_placing   = true;

    std::vector<std::pair<std::string, std::string>> arguments;

    for (const Language::ArgSpec& arg : spec->m_args) {
      const std::string value = this->defaultValue(*spec, arg);

      if (!value.empty()) {
        arguments.emplace_back(arg.m_name, value);
      }
    }

    m_placing = false;

    Build build;

    build.m_action = Build::Action::AddBody;
    build.m_name   = this->freeName(spec->m_name);
    build.m_value  = Language::callText(*spec, arguments);

    const std::string error = m_session->m_build ? m_session->m_build(build) : std::string("no model to change");

    if (!error.empty()) {
      this->note(error);

      return;
    }

    m_selectNamed = build.m_name;
  }

  // Give the renderer the grid: its spacing (0 for none), and its color, opacity and width as chosen; only when they
  // changed, since a change renders the frame again.
  template <class S>
  void
  gridToRenderer(EBGeometry::Render::Viewer<S>& a_viewer, const double a_spacing)
  {
    using namespace EBGeometry;
    using T = ShapePrecision<S>;

    Render::Settings<T> settings = a_viewer.settings();

    const Vec3T<T> color(T(PanelsDetail::linearOf(double(m_grid.m_color[0]))),
                         T(PanelsDetail::linearOf(double(m_grid.m_color[1]))),
                         T(PanelsDetail::linearOf(double(m_grid.m_color[2]))));
    const T        spacing = T(a_spacing);
    const T        opacity = T(m_grid.m_color[3]);
    const T        width   = T(m_grid.m_width * m_scale);

    const bool same = settings.m_gridSpacing == spacing &&
                      (spacing == T(0) || (settings.m_gridColor == color && settings.m_gridOpacity == opacity &&
                                           settings.m_gridWidth == width));

    if (same) {
      return;
    }

    settings.m_gridSpacing = spacing;
    settings.m_gridColor   = color;
    settings.m_gridOpacity = opacity;
    settings.m_gridWidth   = width;

    a_viewer.setSettings(settings);
  }

  // A number on a ruler or in the readout: as short as reads well.
  static std::string
  shortNumber(const double a_value)
  {
    char text[32];

    std::snprintf(text, sizeof(text), "%.4g", std::abs(a_value) < 1e-12 ? 0.0 : a_value);

    return text;
  }

  // An axis's name when a direction is one ("x", "-z"), else "".
  template <class T>
  static std::string
  axisName(const EBGeometry::Vec3T<T>& a_direction)
  {
    for (int k = 0; k < 3; k++) {
      if (std::abs(std::abs(double(a_direction[k])) - 1.0) < 1e-6) {
        return std::string(a_direction[k] < T(0) ? "-" : "") + "xyz"[k];
      }
    }

    return "";
  }

  // Grid lines on the section plane, drawn by the renderer: lines every step (a power of ten, the finest at least a few screen units
  // apart), every fifth one darker and every tenth darker still, at whole multiples of the step in the plane's own
  // coordinates. Those are the scene's coordinates along the plane's two directions, which are the scene's axes for a
  // plane across one (a plane at an angle takes two directions square to its normal, from the axes). Rulers along the
  // frame's top and left edges number the darkest lines, and the point under the cursor is read out in the scene's
  // coordinates, with the units the view block names. Drawn over the frame wherever the plane crosses the scene's box,
  // seen at any angle; returns the room the rulers take at the frame's top left.
  template <class S>
  ImVec2
  gridLines(EBGeometry::Render::Viewer<S>& a_viewer,
            ImDrawList*                    a_draw,
            const ImVec2                   a_size,
            const std::string&             a_units,
            const ModelPanes&              a_model)
  {
    using namespace EBGeometry;
    using T = ShapePrecision<S>;

    Vec3T<T> point;
    Vec3T<T> normal;

    if (!m_grid.m_on || !a_viewer.sectionPlane(point, normal)) {
      this->gridToRenderer(a_viewer, 0.0);

      return ImVec2(0.0F, 0.0F);
    }

    // The plane's directions: the renderer's (sectionAxes()), so that the rulers number the lines it draws, turned to
    // read left to right and bottom to top on screen.
    Vec3T<T> forward;
    Vec3T<T> right;
    Vec3T<T> up;

    a_viewer.camera().frame(forward, right, up);

    Vec3T<T> u;
    Vec3T<T> v;

    Render::sectionAxes(normal, u, v);

    u = (dot(u, right) < T(0)) ? -u : u;
    v = (dot(v, up) < T(0)) ? -v : v;

    // The plane's origin: the scene's origin moved onto it, so that a plane across an axis reads the scene's
    // coordinates.
    const Vec3T<T> origin = dot(point, normal) * normal;

    // Screen units from a point of the plane, its coordinates (a, b), and back.
    const auto onScreen = [&](const double a_a, const double a_b, ImVec2& a_at) {
      float x = 0.0F;
      float y = 0.0F;

      if (!a_viewer.project(origin + T(a_a) * u + T(a_b) * v, x, y)) {
        return false;
      }

      a_at = ImVec2(m_frameAt.x + x / m_scale, m_frameAt.y + y / m_scale);

      return true;
    };

    const auto onPlane = [&](const ImVec2 a_at, double& a_a, double& a_b) {
      Vec3T<T> from;
      Vec3T<T> along;

      a_viewer.ray((a_at.x - m_frameAt.x) * m_scale, (a_at.y - m_frameAt.y) * m_scale, from, along);

      const T rate = dot(along, normal);

      if (std::abs(rate) < T(1e-6)) {
        return false;
      }

      const T t = dot(point - from, normal) / rate;

      if (!a_viewer.camera().m_orthographic && t < T(0)) {
        return false;
      }

      const Vec3T<T> hit = from + t * along;

      a_a = double(dot(hit - origin, u));
      a_b = double(dot(hit - origin, v));

      return true;
    };

    // The part of the plane inside the scene's box, which the lines cover: the box's edges met with the plane, in the
    // plane's coordinates; no grid when the plane misses the box. Seen at any angle, as far as the box goes.
    const Vec3T<T> boxLow(T(a_model.m_boxLow[0]), T(a_model.m_boxLow[1]), T(a_model.m_boxLow[2]));
    const Vec3T<T> boxHigh(T(a_model.m_boxHigh[0]), T(a_model.m_boxHigh[1]), T(a_model.m_boxHigh[2]));

    double aLow  = 1e300;
    double aHigh = -1e300;
    double bLow  = 1e300;
    double bHigh = -1e300;

    const auto corner = [&](const int a_bits) {
      return Vec3T<T>((a_bits & 1) ? boxHigh[0] : boxLow[0],
                      (a_bits & 2) ? boxHigh[1] : boxLow[1],
                      (a_bits & 4) ? boxHigh[2] : boxLow[2]);
    };

    for (int from = 0; from < 8; from++) {
      for (int axis = 0; axis < 3; axis++) {
        const int to = from | (1 << axis);

        if (to == from) {
          continue;
        }

        const Vec3T<T> p0 = corner(from);
        const Vec3T<T> p1 = corner(to);
        const double   d0 = double(dot(p0 - point, normal));
        const double   d1 = double(dot(p1 - point, normal));

        if (d0 * d1 > 0.0 || d0 == d1) {
          continue;
        }

        const Vec3T<T> hit = p0 + T(d0 / (d0 - d1)) * (p1 - p0);
        const double   a   = double(dot(hit - origin, u));
        const double   b   = double(dot(hit - origin, v));

        aLow  = std::min(aLow, a);
        aHigh = std::max(aHigh, a);
        bLow  = std::min(bLow, b);
        bHigh = std::max(bHigh, b);
      }
    }

    if (!(aLow < aHigh) || !(bLow < bHigh)) {
      return ImVec2(0.0F, 0.0F);
    }

    // The step: a power of ten, the finest lines at least six screen units apart where the frame's middle shows the
    // plane (else where the plane's part in the box has its middle); a step given by hand, unless its lines would be
    // closer than two screen units there (then tenfold).
    double middleA = 0.5 * (aLow + aHigh);
    double middleB = 0.5 * (bLow + bHigh);

    (void)onPlane(ImVec2(m_frameAt.x + 0.5F * a_size.x, m_frameAt.y + 0.5F * a_size.y), middleA, middleB);

    const double nudge = 1e-3 * std::max(aHigh - aLow, bHigh - bLow);

    ImVec2 here;
    ImVec2 there;

    // The plane's middle not on the screen (behind the camera): no rulers, and no lines in the frame either.
    if (!onScreen(middleA, middleB, here) || !onScreen(middleA + nudge, middleB, there)) {
      this->gridToRenderer(a_viewer, 0.0);

      return ImVec2(0.0F, 0.0F);
    }

    const double perUnit   = std::max(double(std::hypot(there.x - here.x, there.y - here.y)) / nudge, 1e-300);
    const double finest    = 6.0 * double(ImGui::GetStyle().FontScaleDpi);
    const double automatic = std::pow(10.0, std::ceil(std::log10(finest / perUnit)));

    double step = m_grid.m_auto ? automatic : std::max(m_grid.m_spacing, 1e-12);

    while (step * perUnit < 2.0) {
      step *= 10.0;
    }

    m_grid.m_used = step;

    // The renderer draws the lines, on the plane where it is drawn and hidden where the scene is in front of it.
    this->gridToRenderer(a_viewer, step);

    const float width = ImGui::GetStyle().FontScaleDpi;

    const auto classOf = [](const long a_index) { return (a_index % 10 == 0) ? 2 : (a_index % 5 == 0) ? 1 : 0; };

    // The rulers: a band along the top numbering the lines across it, one along the left numbering the others.
    const float  unit = ImGui::GetFontSize();
    const float  high = 1.4F * unit;
    const float  wide = ImGui::CalcTextSize("-00000").x + 0.6F * unit;
    const ImU32  band = ImGui::GetColorU32(ImGuiCol_WindowBg, 0.92F);
    const ImU32  ink  = ImGui::GetColorU32(ImGuiCol_Text);
    const ImU32  mark = ImGui::GetColorU32(ImGuiCol_SliderGrab);
    const ImVec2 inner(m_frameAt.x + wide, m_frameAt.y + high);

    a_draw->AddRectFilled(m_frameAt, ImVec2(m_frameAt.x + a_size.x, inner.y), band);
    a_draw->AddRectFilled(ImVec2(m_frameAt.x, inner.y), ImVec2(inner.x, m_frameAt.y + a_size.y), band);

    // A ruler marks where the grid's lines, carried on over the whole plane, meet its edge: the plane's coordinate is
    // read under each screen unit along the edge, and a mark put where it passes a multiple of the step. So the rulers
    // follow the view wherever the plane is, whether the scene's box reaches the edge or not.
    const auto ruler = [&](const bool a_top) {
      const float from = a_top ? inner.x : inner.y;
      const float to   = a_top ? m_frameAt.x + a_size.x : m_frameAt.y + a_size.y;

      bool   had     = false;
      double last    = 0.0;
      float  labeled = -1e30F;

      for (float at = from; at <= to; at += 1.0F) {
        double a = 0.0;
        double b = 0.0;

        if (!onPlane(a_top ? ImVec2(at, inner.y) : ImVec2(inner.x, at), a, b)) {
          had = false;

          continue;
        }

        const double value = a_top ? a : b;
        const double k0    = std::floor(last / step);
        const double k1    = std::floor(value / step);

        if (had && k0 != k1) {
          const long   index    = long(std::max(k0, k1));
          const double crossing = double(index) * step;
          const float  place    = at - 1.0F + float((crossing - last) / (value - last));
          const int    kind     = classOf(index);

          if (a_top) {
            const float length = high * ((kind == 2) ? 0.55F : (kind == 1) ? 0.35F : 0.2F);

            a_draw->AddLine(ImVec2(place, inner.y), ImVec2(place, inner.y - length), ink, width);
          }
          else {
            const float length = wide * ((kind == 2) ? 0.3F : (kind == 1) ? 0.2F : 0.12F);

            a_draw->AddLine(ImVec2(inner.x, place), ImVec2(inner.x - length, place), ink, width);
          }

          // Every tenth line numbered, and every fifth where there is room since the last number.
          const std::string text = shortNumber(crossing);
          const float       room = a_top ? ImGui::CalcTextSize(text.c_str()).x + 0.8F * unit : 2.2F * unit;

          if (kind == 2 || (kind == 1 && place - labeled > room)) {
            const ImVec2 put =
              a_top ? ImVec2(place + 0.15F * unit, m_frameAt.y) : ImVec2(m_frameAt.x + 0.15F * unit, place - unit);

            a_draw->AddText(put, ink, text.c_str());

            labeled = place;
          }
        }

        had  = true;
        last = value;
      }
    };

    ruler(true);
    ruler(false);

    // The corner: the plane's two directions and the units.
    const std::string uName = axisName(u);
    const std::string vName = axisName(v);
    const std::string head  = (uName.empty() ? "u" : uName) + "  " + (vName.empty() ? "v" : vName);

    a_draw->AddText(ImVec2(m_frameAt.x + 0.15F * unit, m_frameAt.y), mark, head.c_str());

    if (!a_units.empty()) {
      a_draw->AddText(ImVec2(m_frameAt.x + 0.15F * unit, m_frameAt.y + high), mark, a_units.c_str());
    }

    // The point under the cursor: a cross through it, its places on the rulers, and its coordinates beside it.
    const ImVec2 mouse = ImGui::GetIO().MousePos;
    double       a     = 0.0;
    double       b     = 0.0;

    // Only where the plane is inside the scene's box, as the grid.
    const auto inBox = [&](const double a_a, const double a_b) {
      const Vec3T<T> p     = origin + T(a_a) * u + T(a_b) * v;
      const T        slack = T(1e-6) * (boxHigh - boxLow).length();

      for (int k = 0; k < 3; k++) {
        if (p[k] < boxLow[k] - slack || p[k] > boxHigh[k] + slack) {
          return false;
        }
      }

      return true;
    };

    if (m_overFrame && mouse.x > inner.x && mouse.y > inner.y && onPlane(mouse, a, b) && inBox(a, b)) {
      // The cross: the plane's two lines through the point, each straight on screen, drawn across the frame.
      const ImVec2 low(inner.x, inner.y);
      const ImVec2 high(m_frameAt.x + a_size.x, m_frameAt.y + a_size.y);

      for (const bool acrossA : {true, false}) {
        ImVec2 next;

        if (!onScreen(acrossA ? a + step : a, acrossA ? b : b + step, next) &&
            !onScreen(acrossA ? a - step : a, acrossA ? b : b - step, next)) {
          continue;
        }

        const ImVec2 d(next.x - mouse.x, next.y - mouse.y);
        float        t0 = -1e30F;
        float        t1 = 1e30F;

        for (int k = 0; k < 2; k++) {
          const float dk = (k == 0) ? d.x : d.y;
          const float mk = (k == 0) ? mouse.x : mouse.y;
          const float lo = (k == 0) ? low.x : low.y;
          const float hi = (k == 0) ? high.x : high.y;

          if (std::abs(dk) < 1e-6F) {
            continue;
          }

          const float ta = (lo - mk) / dk;
          const float tb = (hi - mk) / dk;

          t0 = std::max(t0, std::min(ta, tb));
          t1 = std::min(t1, std::max(ta, tb));
        }

        if (t0 < t1 && t0 > -1e29F) {
          a_draw->AddLine(ImVec2(mouse.x + t0 * d.x, mouse.y + t0 * d.y),
                          ImVec2(mouse.x + t1 * d.x, mouse.y + t1 * d.y),
                          mark,
                          width);
        }
      }

      a_draw->AddTriangleFilled(ImVec2(mouse.x, inner.y),
                                ImVec2(mouse.x - 0.3F * unit, inner.y - 0.45F * unit),
                                ImVec2(mouse.x + 0.3F * unit, inner.y - 0.45F * unit),
                                mark);
      a_draw->AddTriangleFilled(ImVec2(inner.x, mouse.y),
                                ImVec2(inner.x - 0.45F * unit, mouse.y - 0.3F * unit),
                                ImVec2(inner.x - 0.45F * unit, mouse.y + 0.3F * unit),
                                mark);

      const Vec3T<T> at = origin + T(a) * u + T(b) * v;

      std::string text = "x " + shortNumber(double(at[0])) + "   y " + shortNumber(double(at[1])) + "   z " +
                         shortNumber(double(at[2])) + (a_units.empty() ? "" : "  " + a_units);

      if (uName.empty() || vName.empty()) {
        text += "\n(u, v) = (" + shortNumber(a) + ", " + shortNumber(b) + ")";
      }

      ImGui::PushFont(m_mono, 0.0F);

      const ImVec2 size = ImGui::CalcTextSize(text.c_str());
      const ImVec2 at0(std::min(mouse.x + 0.8F * unit, m_frameAt.x + a_size.x - size.x - 0.6F * unit),
                       std::min(mouse.y + 0.8F * unit, m_frameAt.y + a_size.y - size.y - 0.6F * unit));

      a_draw->AddRectFilled(ImVec2(at0.x - 0.3F * unit, at0.y - 0.2F * unit),
                            ImVec2(at0.x + size.x + 0.3F * unit, at0.y + size.y + 0.2F * unit),
                            band,
                            0.2F * unit);
      a_draw->AddText(at0, ink, text.c_str());

      ImGui::PopFont();
    }

    return ImVec2(wide, high);
  }

  // The messages, pinned first, and the model's text files, a tab each.
  void
  sources(const ModelPanes& a_model)
  {
    if (!ImGui::BeginTabBar("source tabs")) {
      return;
    }

    if (ImGui::BeginTabItem("Messages",
                            nullptr,
                            ImGuiTabItemFlags_Leading | ImGuiTabItemFlags_NoReorder |
                              (m_pickMessages ? ImGuiTabItemFlags_SetSelected : 0))) {
      // The messages as one read-only text, so that any part of it can be selected and copied (Ctrl + C), as tall as
      // its lines so that the pane scrolls it and follows the newest; and buttons copying all of it and clearing it.
      if (ImGui::SmallButton("Copy all")) {
        ImGui::SetClipboardText(this->logText().c_str());
      }

      ImGui::SameLine();

      if (ImGui::SmallButton("Clear")) {
        m_log.clear();

        m_logShown = 0;
      }

      ImGui::BeginChild("log");
      ImGui::PushFont(m_mono, 0.0F);

      std::string text = this->logText();

      const float lines  = float(std::count(text.begin(), text.end(), '\n') + 1);
      const float height = lines * ImGui::GetTextLineHeight() + 2.0F * ImGui::GetStyle().FramePadding.y;

      ImGui::InputTextMultiline("##messages",
                                text.data(),
                                text.size() + 1U,
                                ImVec2(-1.0F, std::max(height, ImGui::GetContentRegionAvail().y)),
                                ImGuiInputTextFlags_ReadOnly | ImGuiInputTextFlags_NoHorizontalScroll);

      if (m_log.size() != m_logShown) {
        m_logShown = m_log.size();

        ImGui::SetScrollHereY(1.0F);
      }

      ImGui::PopFont();
      ImGui::EndChild();
      ImGui::EndTabItem();
    }

    for (std::size_t f = 0; f < m_sources.size(); f++) {
      const SourceFile&       file  = m_sources[f];
      const ImGuiTabItemFlags flags = (m_pickTab && f == m_file) ? ImGuiTabItemFlags_SetSelected : 0;
      const std::string       label = file.m_label + "##" + file.m_path;

      if (!ImGui::BeginTabItem(label.c_str(), nullptr, flags)) {
        continue;
      }

      if (!m_pickTab) {
        m_file = f;
      }

      // The selected node's lines, when it is written here.
      uint32_t first = 0;
      uint32_t last  = 0;

      if (m_node < a_model.m_tree.size() && sourceOf(a_model.m_tree[m_node]) == f) {
        const TreeNode& node = a_model.m_tree[m_node];

        first = node.m_line;
        last  = std::max(first, file.lineOf(node.m_end > node.m_begin ? node.m_end - 1U : node.m_begin));
      }

      // The document's own file can be edited here: typed text changes the document, read again once typing pauses.
      const bool ours = m_session != nullptr && m_session->m_document.isFile(file.m_path);

      if (ours) {
        ImGui::Checkbox("Edit", &m_editing);
        ImGui::SameLine();
        ImGui::TextDisabled(m_editing ? "the model is read again when typing pauses; Ctrl+S saves"
                                      : "click a line to select what it makes");
      }

      if (ours && m_editing) {
        this->editor();
        ImGui::EndTabItem();

        continue;
      }

      ImGui::BeginChild("text", ImVec2(0.0F, 0.0F), ImGuiChildFlags_None, ImGuiWindowFlags_HorizontalScrollbar);
      ImGui::PushFont(m_mono, 0.0F);

      const int64_t clicked = sourcePane(file, first, last, m_reveal && f == m_file);

      ImGui::PopFont();

      if (clicked >= 0) {
        const uint32_t at = nodeAt(a_model.m_tree, f, uint32_t(clicked));

        if (at != NoNode) {
          m_node    = at;
          m_pending = true;
        }
      }

      ImGui::EndChild();
      ImGui::EndTabItem();
    }

    m_pickTab      = false;
    m_pickMessages = false;

    ImGui::EndTabBar();
  }

  // The arguments of the call making the selected node, a field each (a shape it operates on is a node of its own, below
  // it in the tree): its text as written, typed over and written into the model's text when the field is left; an
  // argument left out shows empty, and is added by key when typed.
  void
  arguments(const TreeNode& a_node)
  {
    using EBGeometry::Language::ArgKind;

    if (a_node.m_call.empty()) {
      return;
    }

    PanelsDetail::heading(a_node.m_call.c_str());

    if (!ImGui::BeginTable("call", 2, ImGuiTableFlags_SizingStretchProp)) {
      return;
    }

    ImGui::TableSetupColumn("name", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch);

    for (const ArgField& arg : a_node.m_args) {
      if (arg.m_kind == ArgKind::Shape || arg.m_kind == ArgKind::Shapes) {
        continue;
      }

      const std::string key = std::to_string(m_node) + "/" + a_node.m_call + "/" + arg.m_name;

      ImGui::PushID(arg.m_name.c_str());
      ImGui::TableNextRow();
      ImGui::TableNextColumn();

      if (arg.m_optional) {
        ImGui::TextDisabled("%s", arg.m_name.c_str());
      }
      else {
        ImGui::TextUnformatted(arg.m_name.c_str());
      }

      ImGui::TableNextColumn();
      ImGui::SetNextItemWidth(-1.0F);

      std::string shown = (m_argEditing == key) ? m_argText : arg.m_value;

      PanelsDetail::inputString("##value", shown);

      if (ImGui::IsItemActive()) {
        m_argEditing = key;
        m_argText    = shown;
      }

      // Right-clicked, its value made a param that the argument reads.
      if (ImGui::BeginPopupContextItem("argument")) {
        if (ImGui::MenuItem("Make a parameter...", nullptr, false, !arg.m_value.empty())) {
          this->startParamForm(m_node, arg.m_name, arg.m_value);
        }

        ImGui::EndPopup();
      }

      if (ImGui::IsItemDeactivatedAfterEdit() && m_argEditing == key) {
        m_argEditing.clear();

        if (shown != arg.m_value && shown.find_first_not_of(" \t") != std::string::npos) {
          Build build;

          build.m_action = Build::Action::SetArgument;
          build.m_node   = m_node;
          build.m_name   = arg.m_name;
          build.m_value  = shown;

          this->build(build);
        }
      }
      else if (ImGui::IsItemDeactivated() && m_argEditing == key) {
        m_argEditing.clear();
      }

      ImGui::PopID();
    }

    ImGui::EndTable();
  }

  // What is selected: the node of the CSG tree, and what the viewer has picked.
  template <class S>
  void
  inspector(EBGeometry::Render::Viewer<S>& a_viewer, const ModelPanes& a_model)
  {
    using namespace EBGeometry;

    this->selectedNode(a_model, false);

    PanelsDetail::heading("Picked");

    const auto selection = a_viewer.selection();

    if (selection.m_pieces.empty()) {
      ImGui::TextDisabled("Nothing picked");
    }
    else {
      ImGui::Text("%zu piece%s picked", selection.m_pieces.size(), selection.m_pieces.size() == 1U ? "" : "s");

      if (selection.m_picked) {
        const auto& point = selection.m_hit.m_point;

        ImGui::Text("At (%.4g, %.4g, %.4g)", double(point[0]), double(point[1]), double(point[2]));
      }

      if (ImGui::SmallButton("Pick nothing")) {
        a_viewer.act(Render::PanelAction::UnpickAll);
      }

      this->surfaceAndRegion(
        a_viewer, a_model, selection.m_pieces.back().m_selector, selection.m_pieces.back().m_piece);
    }
  }

  // Whether the details panel is shown: when asked for (View > Inspector and settings), in every mode but View.
  bool
  detailsShown() const
  {
    return m_showInspector && m_mode != Mode::View && m_mode != Mode::Analyze;
  }

  // What can be done to the selected node, in the Tree mode's details: a tile for each move and modifier, which opens
  // its form there to wrap the node, its removal and the operation's. Combining needs several bodies marked: it is in
  // the node's menus and the creator.
  void
  operationTiles()
  {
    using namespace EBGeometry::Language;

    const float side  = 3.8F * ImGui::GetFontSize();
    const float space = ImGui::GetStyle().ItemSpacing.x;
    const int   row   = std::max(1, int((ImGui::GetContentRegionAvail().x + space) / (side + space)));

    for (const Family& family : families()) {
      if (!family.m_operation || std::string(family.m_title) == "Combine") {
        continue;
      }

      PanelsDetail::heading(family.m_title);

      int shown = 0;

      for (const char* name : family.m_names) {
        const BuiltinSpec* spec = builtin(name);

        if (spec == nullptr) {
          continue;
        }
        if (shown++ % row != 0) {
          ImGui::SameLine(0.0F, space);
        }
        if (tile(spec->m_name, true, side)) {
          this->startForm(*spec, true);

          m_form.m_inline = true;
          m_combine       = CombineForm();
        }

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
          ImGui::SetTooltip("%s\nWraps the selected node", signature(*spec).c_str());
        }
      }
    }

    ImGui::Spacing();

    // Only an operation is removed: a node with a node under it.
    bool operation = false;

    if (m_panes != nullptr) {
      for (const TreeNode& node : m_panes->m_tree) {
        operation = operation || node.m_parent == m_node;
      }
    }

    ImGui::BeginDisabled(!operation);

    if (ImGui::Button("Remove operation")) {
      Build build;

      build.m_action = Build::Action::Unwrap;
      build.m_node   = m_node;

      this->build(build);
    }

    if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled | ImGuiHoveredFlags_DelayNormal)) {
      ImGui::SetTooltip(
        "Keeps its shapes: a move or a modifier gives way to its shape; a combination's shapes take its "
        "place");
    }

    ImGui::EndDisabled();

    const std::vector<uint32_t> deleted = this->toDelete();
    const std::string           label =
      deleted.size() > 1U ? "Delete the " + std::to_string(deleted.size()) + " marked" : std::string("Delete");

    ImGui::SameLine();
    ImGui::BeginDisabled(deleted.empty());

    if (ImGui::Button(label.c_str())) {
      this->deleteNodes();
    }

    ImGui::EndDisabled();
  }

  // The selected node: what it does, its names, where it is written, and with a_edit (the Tree mode, where shapes are
  // edited), its call's arguments and its operations.
  void
  selectedNode(const ModelPanes& a_model, const bool a_edit = true)
  {
    PanelsDetail::heading("Selected node");

    if (m_node < a_model.m_tree.size()) {
      const TreeNode& node = a_model.m_tree[m_node];

      ImGui::Text("Operation: %s", node.m_operation.c_str());

      if (!node.m_names.empty()) {
        ImGui::Text("Named: %s", node.m_names.c_str());
      }

      ImGui::Text("Surfaces: %u", node.m_numSurfaces);

      if (node.m_line > 0U) {
        ImGui::Text("Written at %s:%u", node.m_file.c_str(), node.m_line);
        ImGui::SameLine();

        if (ImGui::SmallButton("Show")) {
          select(a_model.m_tree, m_node);
        }
      }

      if (!a_edit) {
        return;
      }

      this->arguments(node);
      this->operationTiles();
    }
    else {
      ImGui::TextDisabled("Click a node of the tree, a line of the text, or the model");
    }
  }

  // The details panel: what is selected in the mode shown. Create, the tile's form; Tree, the selected node, edited;
  // Regions, the
  // material or the region chosen; Domain and Labels, the selected node and what is picked; Parameters, the param's
  // form.
  template <class S>
  void
  detailsPanel(EBGeometry::Render::Viewer<S>& a_viewer, const ModelPanes& a_model)
  {
    switch (m_mode) {
    case Mode::Create: {
      // Only what the tile clicked makes or applies: the selected node's own arguments are edited in the Tree mode, so
      // that a value is changed in one place only. With no form open, what an operation would wrap.
      const bool form = (m_form.m_open && m_form.m_inline) || (m_combine.m_open && m_combine.m_inline);

      PanelsDetail::heading("Make");
      this->creatorForm();

      if (!form) {
        this->selectedNode(a_model, false);
      }

      break;
    }
    case Mode::Tree: {
      // An operation's tile clicked: its form alone, in place of the node's arguments until it is applied or closed.
      if (m_form.m_open && m_form.m_inline && m_form.m_wrap) {
        PanelsDetail::heading("Apply");
        this->creatorForm();
      }
      else {
        this->selectedNode(a_model);
        this->levels(a_model);
      }

      break;
    }
    case Mode::Regions: {
      this->materialDetails(a_viewer, a_model);

      break;
    }
    case Mode::Domain: {
      if constexpr (hasRegionVisibility<S>) {
        this->domainDetails(a_viewer, a_model);
      }

      this->inspector(a_viewer, a_model);

      break;
    }
    case Mode::Labels: {
      if constexpr (hasRegionVisibility<S>) {
        this->labelDetails(a_viewer, a_model);
      }

      break;
    }
    case Mode::Params: {
      PanelsDetail::heading("Parameter");

      if (m_paramForm.m_open && m_paramForm.m_inline) {
        if (this->paramBody()) {
          m_paramForm = ParamForm();
        }
      }
      else {
        ImGui::TextDisabled("Double-click a parameter to edit it here, or + New parameter");
      }

      break;
    }
    case Mode::View:
    default: {
      break;
    }
    }
  }

  // The Domain mode's details: what is chosen in its steps. A subdomain: its regions and its properties (its own, over
  // its regions' materials'), and taking it out. A condition (surface group): its name, how it shows in the frame, the
  // surfaces it holds (each taken out), its values. A boundary: its two regions, and the condition on it, or a new or
  // existing one to give it.
  template <class S>
  void
  domainDetails(EBGeometry::Render::Viewer<S>& a_viewer, const ModelPanes& a_model)
  {
    using namespace EBGeometry;

    DomainView&        view   = m_domainView;
    const RegionNames& names  = a_viewer.names();
    const DomainSetup& setup  = a_viewer.setup();
    const uint32_t     active = names.getActiveDomain();
    const std::string  domain = active < names.getNumDomains() ? names.domainName(active) : std::string();

    const auto group = [&names](const uint32_t a_group) { return names.surfaceGroup(a_group, false); };

    if (view.m_kind == DomainView::Kind::None) {
      PanelsDetail::heading("Domain");
      ImGui::TextWrapped("Click a region's subdomain, a boundary or a condition in the steps for its details: its "
                         "name, what it holds and its values.");

      return;
    }

    const DomainPanes* written = nullptr;

    for (const DomainPanes& d : a_model.m_domains) {
      written = (d.m_name == domain) ? &d : written;
    }

    // A boundary: its regions, and its condition.
    if (view.m_kind == DomainView::Kind::Boundary) {
      PanelsDetail::heading(("Boundary: " + view.m_name).c_str());
      ImGui::TextWrapped("The surfaces between %s and %s",
                         names.region(view.m_first, false).c_str(),
                         names.region(view.m_second, false).c_str());
      ImGui::TextDisabled("Its condition is chosen in step 2, beside it");

      return;
    }

    // A subdomain: its regions, its properties, and taking it out.
    if (view.m_kind == DomainView::Kind::Subdomain) {
      PanelsDetail::heading(("Subdomain " + view.m_name).c_str());

      uint32_t index = Subdomains::None;

      for (uint32_t d = 0; d < setup.getNumSubdomains(); d++) {
        index = names.subdomain(d, false) == view.m_name ? d : index;
      }

      if (index != Subdomains::None) {
        std::string list;

        for (const uint32_t k : setup.getRegions(index)) {
          list += (list.empty() ? "" : ", ") + names.region(k, false);
        }

        ImGui::TextWrapped("Computes in: %s", list.c_str());
      }

      const PropertyOwner* owner = written != nullptr ? DomainPanes::find(written->m_subdomains, view.m_name) : nullptr;

      if (owner != nullptr) {
        PanelsDetail::heading("Values");
        ImGui::TextDisabled("Its own, over its regions' materials'");

        this->propertiesEditor(domain + "/subdomain/" + owner->m_name,
                               &owner->m_own,
                               owner->m_inherited,
                               [&](const std::string& a_key, const std::string& a_value) {
                                 Build build;

                                 build.m_action = Build::Action::SetProperty;
                                 build.m_of     = Build::Of::Subdomain;
                                 build.m_group  = domain;
                                 build.m_name   = owner->m_name;
                                 build.m_param  = a_key;
                                 build.m_value  = a_value;

                                 this->build(build);
                               });

        ImGui::Spacing();

        if (ImGui::Button("Stop computing here")) {
          Build build;

          build.m_action = Build::Action::RemoveSubdomain;
          build.m_group  = domain;
          build.m_name   = owner->m_name;

          this->build(build);
          view.choose(DomainView::Kind::None, "");
        }

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
          ImGui::SetTooltip("Take the subdomain out of the domain");
        }
      }

      return;
    }

    // A condition (surface group).
    uint32_t g = setup.getNumSurfaceGroups();

    for (uint32_t i = 0; i < setup.getNumSurfaceGroups(); i++) {
      g = (group(i) == view.m_name || validName(group(i)) == view.m_name) ? i : g;
    }

    PanelsDetail::heading(("Condition " + view.m_name).c_str());

    if (g == setup.getNumSurfaceGroups()) {
      ImGui::TextDisabled("Not in the domain any more");

      return;
    }

    // Its name, renamed by typing a new one.
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Name");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-1.0F);

    if (const auto renamed = this->editField("condition name/" + std::to_string(g), group(g))) {
      if (!renamed->empty() && *renamed != group(g)) {
        a_viewer.act(Render::PanelAction::RenameGroup, g);
        a_viewer.text(*renamed);
        a_viewer.key(Render::Key::Enter, Render::Modifiers());

        // The name the condition has now: the new one, or the old one when the viewer refused it (a name taken).
        view.m_name = validName(group(g));
      }
    }

    // How it shows in the frame.
    const RegionSettings& regions = a_viewer.settings().m_regions;

    int shown = regions.isSurfaceGroupHidden(g) ? 2 : regions.isSurfaceGroupSeenThrough(g) ? 1 : 0;

    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("In the frame");
    ImGui::SameLine();

    if (ImGui::RadioButton("shown", shown == 0) && shown != 0) {
      for (int step = shown; step % 3 != 0; step++) {
        a_viewer.act(Render::PanelAction::HideGroup, g);
      }
    }

    ImGui::SameLine();

    if (ImGui::RadioButton("faded", shown == 1) && shown != 1) {
      for (int step = shown; step % 3 != 1; step++) {
        a_viewer.act(Render::PanelAction::HideGroup, g);
      }
    }

    ImGui::SameLine();

    if (ImGui::RadioButton("hidden", shown == 2) && shown != 2) {
      for (int step = shown; step % 3 != 2; step++) {
        a_viewer.act(Render::PanelAction::HideGroup, g);
      }
    }

    // The surfaces it holds; one taken out once they are drawn.
    PanelsDetail::heading("Holds");

    uint32_t remove = SurfaceSelector::Any;
    bool     holds  = false;

    for (uint32_t i = 0; i < setup.getNumSelectors(); i++) {
      if (setup.getSurfaceGroupOfSelector(i) != g) {
        continue;
      }

      holds = true;

      ImGui::PushID(int(i));

      if (ImGui::SmallButton("x")) {
        remove = i;
      }

      if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
        ImGui::SetTooltip("Take these surfaces out of the condition");
      }

      ImGui::SameLine();
      ImGui::TextWrapped("%s", selectorText(setup.getSelector(i), names).c_str());
      ImGui::PopID();
    }

    if (!holds) {
      ImGui::TextDisabled("Nothing yet: give a boundary this condition in step 2, or add labeled surfaces");
    }

    if (remove != SurfaceSelector::Any) {
      a_viewer.act(Render::PanelAction::RemoveSelector, remove);
    }

    // The surfaces of a label (an inlet named in the Labels mode), added: label("inlet") written into it.
    if (!a_model.m_labelNames.empty() && !domain.empty()) {
      ImGui::SetNextItemWidth(-1.0F);

      if (ImGui::BeginCombo("##add label", "Add the surfaces labeled ...")) {
        for (const std::string& label : a_model.m_labelNames) {
          if (ImGui::Selectable(label.c_str())) {
            Build build;

            build.m_action = Build::Action::AddLabelSelector;
            build.m_group  = domain;
            build.m_name   = validName(view.m_name);
            build.m_value  = label;

            this->build(build);
          }
        }

        ImGui::EndCombo();
      }

      if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
        ImGui::SetTooltip("Every surface with this label, wherever it is: label(\"inlet\") in the condition's line");
      }
    }

    // Its values.
    PanelsDetail::heading("Values");

    const PropertyOwner* owner = written != nullptr ? DomainPanes::find(written->m_groups, view.m_name) : nullptr;

    if (owner == nullptr) {
      ImGui::TextWrapped("Not written yet: a condition is written once it holds a surface, and given values then.");
    }
    else {
      ImGui::TextDisabled("What a solver reads on its surfaces, a key and a value each");

      this->propertiesEditor(domain + "/group/" + owner->m_name,
                             &owner->m_own,
                             owner->m_inherited,
                             [&](const std::string& a_key, const std::string& a_value) {
                               Build build;

                               build.m_action = Build::Action::SetProperty;
                               build.m_of     = Build::Of::SurfaceGroup;
                               build.m_group  = domain;
                               build.m_name   = owner->m_name;
                               build.m_param  = a_key;
                               build.m_value  = a_value;

                               this->build(build);
                             });
    }

    ImGui::Spacing();

    if (ImGui::Button("Copy")) {
      a_viewer.act(Render::PanelAction::CopyGroup, g);
    }

    ImGui::SameLine();

    if (ImGui::Button("Delete")) {
      a_viewer.act(Render::PanelAction::DeleteGroup, g);
      view.choose(DomainView::Kind::None, "");
    }
  }

  // The Materials mode's details: the material chosen in the list (its name and properties), else the region whose name
  // was clicked (its material, chosen or made, and the material's properties).
  template <class S>
  void
  materialDetails(EBGeometry::Render::Viewer<S>& a_viewer, const ModelPanes& a_model)
  {
    // A material chosen in the list clears the highlight, so that a click on any region's name shows it again.
    if (m_clearHighlight) {
      m_clearHighlight = false;

      if (a_viewer.settings().m_regions.m_highlightRegions != 0U) {
        a_viewer.act(EBGeometry::Render::PanelAction::HighlightRegion, 64U);
      }
    }

    // A region clicked (highlighted) since: it is shown instead of the material.
    const uint64_t highlight = a_viewer.settings().m_regions.m_highlightRegions;

    if (highlight != m_lastHighlight) {
      m_lastHighlight = highlight;

      if (highlight != 0U) {
        m_detailMaterial.clear();
      }
    }

    std::string region;

    for (uint32_t k = 1; k < 64U && k <= a_model.m_regions.size(); k++) {
      region = highlight == (uint64_t(1) << k) ? a_model.m_regions[k - 1U].first : region;
    }

    // A material shown that the model no longer has (renamed or taken out in the text) is let go.
    const std::vector<std::string> materials = materialNames(a_model);

    if (!m_detailMaterial.empty() &&
        std::find(materials.begin(), materials.end(), m_detailMaterial) == materials.end()) {
      m_detailMaterial.clear();
    }

    if (!m_detailMaterial.empty()) {
      PanelsDetail::heading(("Material " + m_detailMaterial).c_str());

      ImGui::AlignTextToFramePadding();
      ImGui::TextDisabled("name");
      ImGui::SameLine();
      ImGui::SetNextItemWidth(-1.0F);

      if (const auto renamed = this->editField("material name/" + m_detailMaterial, m_detailMaterial)) {
        Build build;

        build.m_action = Build::Action::Rename;
        build.m_rename = Build::Renamed::Material;
        build.m_name   = m_detailMaterial;
        build.m_value  = *renamed;

        // Shown under its new name only once renamed.
        const std::string error = m_session->m_build ? m_session->m_build(build) : std::string("no model to change");

        if (error.empty()) {
          m_detailMaterial = *renamed;
        }
        else {
          this->note(error);
        }
      }

      this->materialEditor(a_model, m_detailMaterial);
    }
    else if (!region.empty()) {
      PanelsDetail::heading(("Region " + region).c_str());
      ImGui::TextDisabled("Its material");
      this->materialChoice(a_model, region);
      this->materialEditor(a_model, materialOfRegion(a_model, region));
    }
    else {
      PanelsDetail::heading("Details");
      ImGui::TextDisabled("Click a region's name, or a material, to see it here");
    }
  }

  // A field holding a value, edited in place: its text as typed while it is active, the value otherwise. Returns the
  // text once an edit is done (Enter, or focus elsewhere) and it differs from the value.
  std::optional<std::string>
  editField(const std::string& a_key, const std::string& a_value)
  {
    std::string shown = (m_argEditing == a_key) ? m_argText : a_value;

    PanelsDetail::inputString("##field", shown);

    if (ImGui::IsItemActive()) {
      m_argEditing = a_key;
      m_argText    = shown;
    }

    if (ImGui::IsItemDeactivatedAfterEdit() && m_argEditing == a_key) {
      m_argEditing.clear();

      if (shown != a_value) {
        return shown;
      }
    }
    else if (ImGui::IsItemDeactivated() && m_argEditing == a_key) {
      m_argEditing.clear();
    }

    return std::nullopt;
  }

  // What is picked, beyond its shape: its surface (its label, renamed here) and its region (its material, chosen or
  // made, and the material's properties, changed, added and taken out).
  template <class S>
  void
  surfaceAndRegion(EBGeometry::Render::Viewer<S>&                               a_viewer,
                   const ModelPanes&                                            a_model,
                   const EBGeometry::SurfaceSelector&                           a_selector,
                   const EBGeometry::SurfaceRef<EBGeometry::ShapePrecision<S>>& a_piece)
  {
    using EBGeometry::SurfaceSelector;

    // The surface.
    PanelsDetail::heading("Surface");

    // Its label: the one picked by, else the surface's own.
    const uint32_t labelId = a_selector.m_label != SurfaceSelector::Any ? a_selector.m_label
                             : a_piece.m_surfaceLabel.isNone()          ? SurfaceSelector::Any
                                                                        : a_piece.m_surfaceLabel.value();

    if (labelId != SurfaceSelector::Any && m_mode != Mode::Labels) {
      ImGui::Text("Label: %s", a_viewer.names().surfaceLabel(labelId, false).c_str());
    }
    else if (labelId != SurfaceSelector::Any) {
      const std::string label = a_viewer.names().surfaceLabel(labelId, false);

      ImGui::AlignTextToFramePadding();
      ImGui::TextUnformatted("Label");
      ImGui::SameLine();
      ImGui::SetNextItemWidth(-1.0F);

      if (const auto renamed = this->editField("label/" + label, label)) {
        Build build;

        build.m_action = Build::Action::Rename;
        build.m_rename = Build::Renamed::Label;
        build.m_name   = label;
        build.m_value  = *renamed;

        this->build(build);
      }
    }
    else {
      ImGui::TextDisabled("No label");
    }

    // The region and its material.
    PanelsDetail::heading("Region");

    if (!a_model.m_overlay) {
      ImGui::TextDisabled("The object has no regions: the Regions mode makes them");

      return;
    }

    // The region picked (the side the surface is reported from; region 0 is the background, region k the overlay's
    // k-th), else the one holding the shape picked.
    const uint32_t    owner  = a_piece.m_ownerRegion;
    const std::string region = (owner >= 1U && owner <= a_model.m_regions.size())
                                 ? a_model.m_regions[owner - 1U].first
                                 : this->regionOf(a_model, m_picked < a_model.m_tree.size() ? m_picked : m_node);

    if (region.empty()) {
      ImGui::TextDisabled("No region found for the shape picked");

      return;
    }

    // Shown, not edited: a region and its material are edited in the Regions mode only.
    const std::string material = this->materialOfRegion(a_model, region);

    ImGui::Text("Region: %s", region.c_str());
    ImGui::Text("Material: %s", material.empty() ? "none" : material.c_str());

    if (ImGui::SmallButton("Edit in Regions")) {
      m_mode         = Mode::Regions;
      m_showOutliner = true;

      // The region shown in the Regions mode's details, as a click on its name there shows it.
      for (uint32_t k = 1; k <= a_model.m_regions.size() && k < 64U; k++) {
        if (a_model.m_regions[k - 1U].first == region &&
            a_viewer.settings().m_regions.m_highlightRegions != (uint64_t(1) << k)) {
          a_viewer.act(EBGeometry::Render::PanelAction::HighlightRegion, k);
        }
      }
    }

    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
      ImGui::SetTooltip("The Regions mode is where a region's name, material and values are edited");
    }
  }

  // A region's material ("" for none), as the object's overlay gives it.
  static std::string
  materialOfRegion(const ModelPanes& a_model, const std::string& a_region)
  {
    std::string material;

    for (const auto& [name, of] : a_model.m_regions) {
      material = name == a_region ? of : material;
    }

    return material;
  }

  // The materials a region can be given: those declared, and those regions name.
  static std::vector<std::string>
  materialNames(const ModelPanes& a_model)
  {
    std::vector<std::string> names;

    for (const MaterialItem& item : a_model.m_materials) {
      names.push_back(item.m_name);
    }

    for (const auto& [name, of] : a_model.m_regions) {
      if (!of.empty() && std::find(names.begin(), names.end(), of) == names.end()) {
        names.push_back(of);
      }
    }

    return names;
  }

  // A region's material, chosen: none, one of the model's, or a new one (named in a popup, made and given to it).
  void
  materialChoice(const ModelPanes& a_model, const std::string& a_region)
  {
    const std::string              material = materialOfRegion(a_model, a_region);
    const std::vector<std::string> choices  = materialNames(a_model);

    ImGui::PushID(a_region.c_str());
    ImGui::SetNextItemWidth(-1.0F);

    if (ImGui::BeginCombo("##material", material.empty() ? "(no material)" : material.c_str())) {
      const auto give = [&](const std::string& a_material) {
        Build build;

        build.m_action = Build::Action::SetMaterial;
        build.m_name   = a_region;
        build.m_value  = a_material;

        this->build(build);
      };

      if (ImGui::Selectable("(no material)", material.empty()) && !material.empty()) {
        give("");
      }

      for (const std::string& choice : choices) {
        if (ImGui::Selectable(choice.c_str(), choice == material) && choice != material) {
          give(choice);
        }
      }

      ImGui::Separator();

      if (ImGui::Selectable("New material...")) {
        this->startNewMaterial(a_model, a_region);
      }

      ImGui::EndCombo();
    }

    ImGui::PopID();
    this->newMaterialPopup();
  }

  // Open the popup naming a new material, given to a region ("" for none) once made.
  void
  startNewMaterial(const ModelPanes& a_model, const std::string& a_region)
  {
    const std::vector<std::string> taken = materialNames(a_model);

    m_newMaterial = "material1";

    for (int k = 2; std::find(taken.begin(), taken.end(), m_newMaterial) != taken.end(); k++) {
      m_newMaterial = "material" + std::to_string(k);
    }

    m_newMaterialRegion = a_region;
    m_newMaterialOpen   = true;
  }

  // The popup naming a new material: Create makes it (and gives it to the region it was asked for).
  void
  newMaterialPopup()
  {
    if (m_newMaterialOpen) {
      ImGui::OpenPopup("new material");

      m_newMaterialOpen = false;
    }

    if (!ImGui::BeginPopup("new material")) {
      return;
    }

    ImGui::TextUnformatted(m_newMaterialRegion.empty() ? "A new material"
                                                       : ("A new material, given to " + m_newMaterialRegion).c_str());
    ImGui::SetNextItemWidth(14.0F * ImGui::GetFontSize());

    if (ImGui::IsWindowAppearing()) {
      ImGui::SetKeyboardFocusHere();
    }

    const bool entered = PanelsDetail::inputString("##name", m_newMaterial, ImGuiInputTextFlags_EnterReturnsTrue);

    if (ImGui::Button("Create") || entered) {
      Build build;

      build.m_action = Build::Action::AddMaterial;
      build.m_name   = m_newMaterial;
      build.m_value  = m_newMaterialRegion;

      this->build(build);
      ImGui::CloseCurrentPopup();
    }

    ImGui::SameLine();

    if (ImGui::Button("Cancel")) {
      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }

  // A material's properties: each changed in place or taken out (x), and one added by its name and value. A material a
  // region names but the model does not declare is declared by the first property added.
  void
  materialEditor(const ModelPanes& a_model, const std::string& a_material)
  {
    if (a_material.empty()) {
      return;
    }

    const MaterialItem* item = nullptr;

    for (const MaterialItem& declared : a_model.m_materials) {
      item = declared.m_name == a_material ? &declared : item;
    }

    if (item == nullptr) {
      ImGui::TextWrapped("'%s' is not declared: a property added declares it", a_material.c_str());
    }

    const auto setProperty = [&](const std::string& a_key, const std::string& a_value) {
      Build build;

      build.m_action = item != nullptr ? Build::Action::SetProperty : Build::Action::AddMaterial;
      build.m_of     = Build::Of::Material;
      build.m_name   = a_material;
      build.m_param  = a_key;
      build.m_value  = a_value;

      if (item == nullptr) {
        build.m_value     = "";
        build.m_arguments = {{a_key, a_value}};
      }

      this->build(build);
    };

    this->propertiesEditor(a_material, item != nullptr ? &item->m_properties : nullptr, {}, setProperty);
  }

  // An owner's properties (a material's, a subdomain's, a surface group's), known by a_id: each of its own changed in
  // place or taken out (x), those it takes from elsewhere shown, and one added by its name and value. a_set sets a key
  // ("" takes it out).
  void
  propertiesEditor(const std::string&                                                 a_id,
                   const std::vector<std::pair<std::string, std::string>>*            a_own,
                   const std::vector<std::pair<std::string, std::string>>&            a_inherited,
                   const std::function<void(const std::string&, const std::string&)>& a_set)
  {
    ImGui::PushID(a_id.c_str());

    if (a_own != nullptr && ImGui::BeginTable("properties", 3, ImGuiTableFlags_SizingStretchProp)) {
      ImGui::TableSetupColumn("key", ImGuiTableColumnFlags_WidthFixed);
      ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch);
      ImGui::TableSetupColumn("out", ImGuiTableColumnFlags_WidthFixed);

      for (const auto& [key, value] : *a_own) {
        ImGui::PushID(key.c_str());
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(key.c_str());
        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(-1.0F);

        if (const auto edited = this->editField("property/" + a_id + "/" + key, value)) {
          if (edited->find_first_not_of(" \t") != std::string::npos) {
            a_set(key, *edited);
          }
        }

        ImGui::TableNextColumn();

        if (ImGui::SmallButton("x")) {
          a_set(key, "");
        }

        if (ImGui::IsItemHovered()) {
          ImGui::SetTooltip("Take the property out");
        }

        ImGui::PopID();
      }

      ImGui::EndTable();
    }

    // What the owner takes from elsewhere (a subdomain's regions' materials): shown, and set as its own by typing
    // it in below.
    for (const auto& [key, value] : a_inherited) {
      ImGui::TextDisabled("%s = %s (from its material)", key.c_str(), value.c_str());
    }

    // A property added: its name and value (the fields kept per owner).
    std::string& key   = m_newKeys[a_id];
    std::string& value = m_newValues[a_id];

    const float half = 0.5F * (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x);

    const auto hint = [](const char* a_hint) {
      ImGui::GetWindowDrawList()->AddText(ImVec2(ImGui::GetItemRectMin().x + ImGui::GetStyle().FramePadding.x,
                                                 ImGui::GetItemRectMin().y + ImGui::GetStyle().FramePadding.y),
                                          ImGui::GetColorU32(ImGuiCol_TextDisabled),
                                          a_hint);
    };

    ImGui::SetNextItemWidth(half);
    PanelsDetail::inputString("##key", key);

    if (key.empty() && !ImGui::IsItemActive()) {
      hint("property");
    }

    ImGui::SameLine();
    ImGui::SetNextItemWidth(half);

    const bool entered = PanelsDetail::inputString("##value", value, ImGuiInputTextFlags_EnterReturnsTrue);

    if (value.empty() && !ImGui::IsItemActive()) {
      hint("value");
    }

    if ((ImGui::SmallButton("+ Add property") || entered) && !key.empty() && !value.empty()) {
      a_set(key, value);

      key.clear();
      value.clear();
    }

    ImGui::PopID();
  }

  // A shape of the text in words: the value naming it, if any, and its call, with where it is written ("duct: box,
  // model.ebg:2").
  std::string
  shapeWords(const ModelPanes& a_model, const ModelPanes::ShapeItem& a_shape) const
  {
    const std::string names = a_shape.m_node < a_model.m_tree.size() ? a_model.m_tree[a_shape.m_node].m_names : "";
    const std::string value = names.substr(0, names.find(','));

    return (value.empty() ? std::string() : value + ": ") + a_shape.m_shape + ", " + a_shape.m_file + ":" +
           std::to_string(a_shape.m_line);
  }

  // A label written on a shape, or on one of its parts ("" for the whole surface), and a change of it: made a_label,
  // "" taking it out.
  void
  labelShape(const uint32_t a_shape, const std::string& a_part, const std::string& a_label)
  {
    Build build;

    build.m_action = Build::Action::LabelSurface;
    build.m_index  = a_shape;
    build.m_param  = a_part;
    build.m_value  = a_label;

    this->build(build);
  }

  // The Labels mode: what a label is for; the frame colored by label, or not; each label with its swatch (the color
  // the frame draws it in), renamed in place, and the surfaces and parts it is on, each taken off with x or selected
  // with a click; and how many shapes have no label. A surface is labeled from the details, once clicked.
  template <class S>
  void
  labelsPane(EBGeometry::Render::Viewer<S>& a_viewer, const ModelPanes& a_model)
  {
    using namespace EBGeometry;

    PanelsDetail::hint("A label names a surface, or one face of it (an inlet, an outlet), so that a condition can "
                       "select it in the Domain mode. Click a surface in the frame to label it, or the face "
                       "clicked.");

    if (a_model.m_shapes.empty()) {
      ImGui::TextDisabled("No shapes to label: the model is empty");

      return;
    }

    // The frame colored by label, or back to its coloring.
    if (ImGui::Checkbox("Show in frame", &m_labelsShown)) {
      Render::Settings<ShapePrecision<S>> settings = a_viewer.settings();

      if (m_labelsShown) {
        m_labelsBefore = settings.m_regions.m_coloring;
      }

      settings.m_regions.m_coloring = m_labelsShown ? RegionColoring::SurfaceLabel : m_labelsBefore;

      a_viewer.setSettings(settings);
    }

    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
      ImGui::SetTooltip("Color the frame by label, each in its swatch's color");
    }

    PanelsDetail::heading("Labels");

    uint32_t unlabeled = 0;

    for (const ModelPanes::ShapeItem& shape : a_model.m_shapes) {
      bool any = !shape.m_label.empty();

      for (const std::string& label : shape.m_partLabels) {
        any = any || !label.empty();
      }

      unlabeled += any ? 0U : 1U;
    }

    if (a_model.m_labelNames.empty()) {
      ImGui::TextDisabled("None yet");
    }

    for (uint32_t l = 0; l < a_model.m_labelNames.size(); l++) {
      const std::string& label = a_model.m_labelNames[l];

      ImGui::PushID(static_cast<int>(l));

      swatch("##swatch", keyColor(a_viewer, RegionColoring::SurfaceLabel, l));
      ImGui::SameLine();
      ImGui::SetNextItemWidth(-1.0F);

      if (const auto renamed = this->editField("surface label/" + label, label)) {
        Build build;

        build.m_action = Build::Action::Rename;
        build.m_rename = Build::Renamed::Label;
        build.m_name   = label;
        build.m_value  = *renamed;

        this->build(build);
      }

      if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
        ImGui::SetTooltip("The label: type a new one to rename it wherever the model's files use it");
      }

      // Where it is: each shape whose surface it labels, and each part it labels.
      ImGui::Indent();

      for (uint32_t s = 0; s < a_model.m_shapes.size(); s++) {
        const ModelPanes::ShapeItem& shape = a_model.m_shapes[s];

        const auto row = [&](const std::string& a_part) {
          ImGui::PushID(static_cast<int>(s));
          ImGui::PushID(a_part.c_str());

          if (ImGui::SmallButton("x")) {
            this->labelShape(s, a_part, "");
          }

          if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
            ImGui::SetTooltip("Take the label off");
          }

          ImGui::SameLine();

          const std::string words = (a_part.empty() ? "" : a_part + " of ") + this->shapeWords(a_model, shape);

          if (ImGui::Selectable(words.c_str(), shape.m_node == m_node) && shape.m_node < a_model.m_tree.size()) {
            select(a_model.m_tree, shape.m_node);
          }

          ImGui::PopID();
          ImGui::PopID();
        };

        if (shape.m_label == label) {
          row("");
        }

        for (size_t p = 0; p < shape.m_parts.size() && p < shape.m_partLabels.size(); p++) {
          if (shape.m_partLabels[p] == label) {
            row(shape.m_parts[p]);
          }
        }
      }

      ImGui::Unindent();
      ImGui::PopID();
    }

    if (unlabeled > 0U) {
      ImGui::Spacing();
      ImGui::TextDisabled("%u shape%s without a label", unlabeled, unlabeled == 1U ? "" : "s");
    }
  }

  // The Labels mode's details: the surface picked, its shape, and its labels, typed to set or change: the whole
  // surface's, and the face's clicked, each taken off with x. A mesh's faces are labeled by
  // its face parts instead.
  template <class S>
  void
  labelDetails(EBGeometry::Render::Viewer<S>& a_viewer, const ModelPanes& a_model)
  {
    using namespace EBGeometry;

    PanelsDetail::heading("Label");

    const auto selection = a_viewer.selection();

    if (selection.m_pieces.empty()) {
      ImGui::TextDisabled("Click a surface in the frame to label it, or the face clicked");

      return;
    }

    const auto&    piece = selection.m_pieces.back().m_piece;
    const uint32_t leaf  = piece.m_leaf;
    const uint32_t index = leaf < a_model.m_leafShapes.size() ? a_model.m_leafShapes[leaf] : NoNode;

    if (index >= a_model.m_shapes.size()) {
      ImGui::TextWrapped("This surface is not built by a call the text writes, so it cannot be labeled here.");

      return;
    }

    const ModelPanes::ShapeItem& shape = a_model.m_shapes[index];

    ImGui::TextWrapped("%s", this->shapeWords(a_model, shape).c_str());

    // A label field: the label given, typed to change it (or set it), with x taking it off.
    const auto field = [&](const char* a_title, const std::string& a_part, const std::string& a_label) {
      ImGui::PushID(a_part.c_str());
      ImGui::AlignTextToFramePadding();
      ImGui::TextUnformatted(a_title);
      ImGui::SameLine();
      ImGui::SetNextItemWidth(a_label.empty() ? -1.0F : -(ImGui::GetFrameHeight() + ImGui::GetStyle().ItemSpacing.x));

      if (const auto typed = this->editField("label/" + std::to_string(index) + "/" + a_part, a_label)) {
        this->labelShape(index, a_part, *typed);
      }

      if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
        ImGui::SetTooltip("Type a label and press Enter: it is written on the shape, wherever the shape is used");
      }

      if (!a_label.empty()) {
        ImGui::SameLine();

        if (ImGui::Button("x", ImVec2(ImGui::GetFrameHeight(), 0.0F))) {
          this->labelShape(index, a_part, "");
        }
      }

      ImGui::PopID();
    };

    field("Whole surface", "", shape.m_label);

    if (shape.m_mesh) {
      PanelsDetail::hint("A mesh's faces are labeled by its face parts: Ctrl+F in the frame fills a part.");
    }
    else if (piece.m_part < shape.m_parts.size()) {
      const std::string& part  = shape.m_parts[piece.m_part];
      const std::string  title = "Its " + part + " face";
      const std::string  label = piece.m_part < shape.m_partLabels.size() ? shape.m_partLabels[piece.m_part] : "";

      field(title.c_str(), part, label);
    }

    if (!shape.m_parts.empty() && !shape.m_mesh) {
      PanelsDetail::hint("A face's label is over the whole surface's there.");
    }

    ImGui::Spacing();

    if (ImGui::SmallButton("Pick nothing")) {
      a_viewer.act(Render::PanelAction::UnpickAll);
    }
  }

  // The materials, under the regions: each with its name (renamed in place) and its properties, and a new one; an
  // object with no regions offers to make them first.
  void
  materialsPane(const ModelPanes& a_model)
  {
    if (!a_model.m_overlay) {
      ImGui::TextWrapped("The object has no regions, so no materials yet: make the scene's bodies regions to give them "
                         "materials.");

      if (ImGui::Button("Make regions")) {
        Build build;

        build.m_action = Build::Action::MakeRegions;

        this->build(build);
      }
    }

    PanelsDetail::heading("Materials");

    if (ImGui::SmallButton("+ New material")) {
      this->startNewMaterial(a_model, "");
    }

    this->newMaterialPopup();

    for (const std::string& material : materialNames(a_model)) {
      ImGui::PushID(material.c_str());

      // With the details panel, a list: a material clicked is shown there.
      if (this->detailsShown()) {
        if (ImGui::Selectable(material.c_str(), material == m_detailMaterial)) {
          m_detailMaterial = material;
          m_clearHighlight = true;
        }

        ImGui::PopID();

        continue;
      }

      if (ImGui::CollapsingHeader(material.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::AlignTextToFramePadding();
        ImGui::TextDisabled("name");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1.0F);

        if (const auto renamed = this->editField("material name/" + material, material)) {
          Build build;

          build.m_action = Build::Action::Rename;
          build.m_rename = Build::Renamed::Material;
          build.m_name   = material;
          build.m_value  = *renamed;

          this->build(build);
        }

        this->materialEditor(a_model, material);
      }

      ImGui::PopID();
    }
  }

  // The document's text, edited in place: the text as typed is kept apart and given to the document once typing has
  // paused for a moment (or before a save), so that the model is read again only then. While the field is not being
  // typed in, it follows the document (an edit the studio writes, an undo, a file taken from disk).
  void
  editor()
  {
    Document& document = m_session->m_document;

    if (!m_editActive && m_editFrom != document.generation()) {
      m_editText = document.text();
      m_editFrom = document.generation();
    }

    const auto grow = [](ImGuiInputTextCallbackData* a_data) {
      if (a_data->EventFlag == ImGuiInputTextFlags_CallbackResize) {
        std::string* text = static_cast<std::string*>(a_data->UserData);

        text->resize(size_t(a_data->BufTextLen));

        a_data->Buf = text->data();
      }

      return 0;
    };

    ImGui::PushFont(m_mono, 0.0F);

    const bool typed = ImGui::InputTextMultiline("##ebg",
                                                 m_editText.data(),
                                                 m_editText.capacity() + 1U,
                                                 ImVec2(-1.0F, -1.0F),
                                                 ImGuiInputTextFlags_AllowTabInput | ImGuiInputTextFlags_CallbackResize,
                                                 grow,
                                                 &m_editText);

    m_editActive = ImGui::IsItemActive();

    ImGui::PopFont();

    if (typed) {
      m_editPending = true;
      m_editTyped   = std::chrono::steady_clock::now();
    }
  }

  // Give the text typed so far to the document.
  void
  flushEdit()
  {
    if (!m_editPending || m_session == nullptr) {
      return;
    }

    m_editPending = false;

    m_session->m_document.setText(m_editText);

    m_editFrom = m_session->m_document.generation();
  }

  // The messages, a line each.
  std::string
  logText() const
  {
    std::string text;

    for (const std::string& line : m_log) {
      text += (text.empty() ? "" : "\n") + line;
    }

    return text;
  }

  // What to do once unsaved changes are saved or discarded.
  enum class Then
  {
    Nothing,
    Quit,
    New,
    Open,
    Close
  };

  // Do it, or first ask what to do with unsaved changes (the text typed so far counting).
  void
  then(const Then a_then)
  {
    this->flushEdit();

    if (m_session->m_document.modified()) {
      m_then = a_then;

      return;
    }

    this->proceed(a_then);
  }

  void
  proceed(const Then a_then)
  {
    // Another document comes: the text field lets go of this one's text and follows the next.
    if (a_then != Then::Quit && a_then != Then::Nothing) {
      this->flushEdit();

      ImGui::SetWindowFocus(nullptr);

      m_editActive = false;
      m_editFrom   = uint64_t(-1);
    }

    switch (a_then) {
    case Then::Quit: {
      // Unsaved changes in another tab: asked about once more.
      bool others = false;

      for (size_t i = 0; i < m_session->m_tabs.size(); i++) {
        others = others || (i != m_session->m_tab && m_session->m_tabs[i].second);
      }

      m_quit       = !others;
      m_quitOthers = others;

      break;
    }
    case Then::New: {
      m_session->m_request = Request::New;

      break;
    }
    case Then::Close: {
      m_session->m_request = Request::Close;

      break;
    }
    case Then::Open: {
      const std::vector<std::string> chosen =
        pfd::open_file("Open a model", this->folder(), {"EBGeometry models (.ebg)", "*.ebg", "All files", "*"})
          .result();

      if (!chosen.empty()) {
        m_session->m_request     = Request::Open;
        m_session->m_requestPath = chosen.front();
      }

      break;
    }
    case Then::Nothing: {
      break;
    }
    }
  }

  void
  quit()
  {
    this->then(Then::Quit);
  }

  // A new model, or a file opened, in a tab of its own: the shown model stays open in its tab.
  void
  newModel()
  {
    this->proceed(Then::New);
  }

  void
  open()
  {
    this->proceed(Then::Open);
  }

  // The folder file dialogs start in: the document's.
  std::string
  folder() const
  {
    const std::string parent = std::filesystem::path(m_session->m_document.path()).parent_path().string();

    return parent.empty() ? std::string(".") : parent;
  }

  // Save the document (a new one: Save as); whether it was saved.
  bool
  save()
  {
    this->flushEdit();

    if (m_session->m_document.untitled()) {
      return this->saveAs();
    }

    std::string error;

    if (!m_session->m_document.save(error)) {
      m_fileNote = error;

      return false;
    }

    m_fileNote = "saved " + m_session->m_document.path();

    return true;
  }

  // Save the document under a name chosen in a dialog; whether it was saved.
  bool
  saveAs()
  {
    this->flushEdit();

    const std::string path = pfd::save_file("Save the model as",
                                            m_session->m_document.path(),
                                            {"EBGeometry models (.ebg)", "*.ebg", "All files", "*"})
                               .result();

    if (path.empty()) {
      return false;
    }

    std::string error;

    if (!m_session->m_document.saveAs(path, error)) {
      m_fileNote = error;

      return false;
    }

    m_fileNote = "saved " + path;

    return true;
  }

  // The dialogs about the document: unsaved changes before quitting or opening another model, the file changed on
  // disk under unsaved changes, a backup left by an earlier run. One at a time, each a modal; the file's notes go to the
  // messages.
  void
  dialogs()
  {
    Document& document = m_session->m_document;

    const auto modal = [](const char* a_id, const bool a_wanted) {
      if (a_wanted && !ImGui::IsPopupOpen(a_id)) {
        ImGui::OpenPopup(a_id);
      }

      return ImGui::BeginPopupModal(
        a_id, nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings);
    };

    if (modal("Unsaved changes", m_then != Then::Nothing)) {
      ImGui::Text("Save the changes to %s?", document.name().c_str());

      if (ImGui::Button("Save")) {
        const Then next = m_then;

        m_then = Then::Nothing;

        ImGui::CloseCurrentPopup();

        if (this->save()) {
          this->proceed(next);
        }
      }

      ImGui::SameLine();

      if (ImGui::Button("Discard")) {
        const Then next = m_then;

        m_then = Then::Nothing;

        document.dropBackup();

        ImGui::CloseCurrentPopup();

        this->proceed(next);
      }

      ImGui::SameLine();

      if (ImGui::Button("Cancel") || ImGui::IsKeyPressed(ImGuiKey_Escape)) {
        m_then = Then::Nothing;

        ImGui::CloseCurrentPopup();
      }

      ImGui::EndPopup();
    }
    else if (modal("Unsaved models", m_quitOthers)) {
      ImGui::Text("Other models open have unsaved changes:");

      for (size_t i = 0; i < m_session->m_tabs.size(); i++) {
        if (i != m_session->m_tab && m_session->m_tabs[i].second) {
          ImGui::BulletText("%s", m_session->m_tabs[i].first.c_str());
        }
      }

      ImGui::TextDisabled("A saved file's changes are kept in its backup, offered back when it is opened again.");

      if (ImGui::Button("Show them")) {
        m_quitOthers = false;

        for (size_t i = 0; i < m_session->m_tabs.size(); i++) {
          if (i != m_session->m_tab && m_session->m_tabs[i].second) {
            this->showTab(i);

            break;
          }
        }

        ImGui::CloseCurrentPopup();
      }

      ImGui::SameLine();

      if (ImGui::Button("Quit anyway")) {
        m_quitOthers = false;
        m_quit       = true;

        ImGui::CloseCurrentPopup();
      }

      ImGui::SameLine();

      if (ImGui::Button("Cancel") || ImGui::IsKeyPressed(ImGuiKey_Escape)) {
        m_quitOthers = false;

        ImGui::CloseCurrentPopup();
      }

      ImGui::EndPopup();
    }
    else if (modal("Changed on disk", m_session->m_conflict)) {
      ImGui::Text("%s changed on disk, and has unsaved changes here.", document.name().c_str());

      if (ImGui::Button("Keep the changes here")) {
        document.keep();

        m_session->m_conflict = false;

        ImGui::CloseCurrentPopup();
      }

      ImGui::SameLine();

      if (ImGui::Button("Take the file on disk")) {
        document.revert();

        m_session->m_conflict = false;

        ImGui::CloseCurrentPopup();
      }

      ImGui::EndPopup();
    }
    else if (modal("Unsaved changes found", m_session->m_backup.has_value())) {
      ImGui::Text("Unsaved changes to %s from an earlier session were found.", document.name().c_str());

      if (ImGui::Button("Restore them")) {
        document.setText(*m_session->m_backup);

        m_session->m_backup.reset();

        ImGui::CloseCurrentPopup();
      }

      ImGui::SameLine();

      if (ImGui::Button("Discard them")) {
        document.dropBackup();

        m_session->m_backup.reset();

        ImGui::CloseCurrentPopup();
      }

      ImGui::EndPopup();
    }

    // The file's notes, in the messages.
    if (!m_fileNote.empty()) {
      std::printf("ebgstudio: %s\n", m_fileNote.c_str());

      m_log.push_back(m_fileNote);
      m_fileNote.clear();
    }
  }

  // The viewer's question (a surface group's name, a part's, the exploded view's factor), asked in a dialog: the
  // answer typed there, given to the viewer with Enter (or OK); Escape (or Cancel) gives none.
  template <class S>
  void
  question(EBGeometry::Render::Viewer<S>& a_viewer)
  {
    using namespace EBGeometry;

    const char* id = "Question##viewer";

    if (a_viewer.wantsText() && !ImGui::IsPopupOpen(id)) {
      m_answer[0] = '\0';

      ImGui::OpenPopup(id);
    }

    ImGui::SetNextWindowSize(ImVec2(28.0F * ImGui::GetFontSize(), 0.0F));

    if (!ImGui::BeginPopupModal(id, nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
      return;
    }

    if (!a_viewer.wantsText()) {
      ImGui::CloseCurrentPopup();
      ImGui::EndPopup();

      return;
    }

    // The program's question, else what the action that started the typing asks for (a name, a factor).
    const std::string& prompt = a_viewer.question().empty() ? PanelsDetail::typingPrompt() : a_viewer.question();

    ImGui::TextWrapped("%s", prompt.c_str());

    if (ImGui::IsWindowAppearing()) {
      ImGui::SetKeyboardFocusHere();
    }

    ImGui::SetNextItemWidth(-1.0F);

    const bool entered = ImGui::InputText("##answer", m_answer, sizeof(m_answer), ImGuiInputTextFlags_EnterReturnsTrue);
    const bool ok      = ImGui::Button("OK");

    ImGui::SameLine();

    const bool cancel = ImGui::Button("Cancel") || ImGui::IsKeyPressed(ImGuiKey_Escape);

    if (entered || ok) {
      a_viewer.text(m_answer);
      a_viewer.key(Render::Key::Enter, Render::Modifiers());

      // A next question (a second name the edit needs) opens the dialog again, empty.
      m_answer[0] = '\0';

      ImGui::CloseCurrentPopup();
    }
    else if (cancel) {
      a_viewer.key(Render::Key::Escape, Render::Modifiers());

      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }

  // The camera backed away along its line of sight, its target and direction kept, out of a region, and as far again
  // and half that, so that the region is seen rather than its face up close; left where it is when forty steps (each
  // a quarter farther) do not get it out.
  template <class S>
  void
  stepOutside(EBGeometry::Render::Viewer<S>& a_viewer, const ModelPanes& a_model, const uint32_t a_region)
  {
    using T = EBGeometry::ShapePrecision<S>;

    EBGeometry::Render::Camera<T> camera = a_viewer.camera();

    if (!(camera.m_distance > T(0)) || !std::isfinite(double(camera.m_distance))) {
      this->note("the camera stays: it has no distance from its target to back away along");

      return;
    }

    for (int k = 0; k < 40; k++) {
      camera.m_distance *= T(1.25);

      const EBGeometry::Vec3T<T> eye = camera.eye();

      if (a_model.m_regionAt(EBGeometry::Vec3T<double>(double(eye[0]), double(eye[1]), double(eye[2]))).m_region !=
          a_region) {
        camera.m_distance *= T(2.5);

        a_viewer.setCamera(camera);

        return;
      }
    }

    this->note("the camera stays: backing away did not leave the region");
  }

  // The status bar: the viewer's status (or the question it asks), and the messages' count.
  template <class S>
  void
  statusBar(EBGeometry::Render::Viewer<S>& a_viewer)
  {
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    const float          height   = ImGui::GetFrameHeightWithSpacing();

    ImGui::SetNextWindowPos(ImVec2(viewport->Pos.x, viewport->Pos.y + viewport->Size.y - height));
    ImGui::SetNextWindowSize(ImVec2(viewport->Size.x, height));

    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing |
                                   ImGuiWindowFlags_NoNav;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(ImGui::GetStyle().WindowPadding.x, 2.0F));
    ImGui::Begin("##status", nullptr, flags);
    ImGui::PopStyleVar();

    std::string line;

    for (const std::string& part : a_viewer.status()) {
      line += (line.empty() ? "" : "   ") + part;
    }

    const std::string count = "Messages (" + std::to_string(m_log.size()) + ")";
    const float       wide  = ImGui::CalcTextSize(count.c_str()).x + 2.0F * ImGui::GetStyle().FramePadding.x;

    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(line.c_str());
    ImGui::SameLine(std::max(ImGui::GetWindowWidth() - wide - ImGui::GetStyle().WindowPadding.x, 0.0F));

    if (ImGui::SmallButton(count.c_str())) {
      m_showSource   = true;
      m_pickMessages = true;
    }

    ImGui::End();
  }

  SDL_Window*              m_window = nullptr;
  SDL_Renderer*            m_screen = nullptr;
  SDL_Texture*             m_frame  = nullptr;
  int                      m_frameW = 0;
  int                      m_frameH = 0;
  float                    m_scale  = 1.0F;
  bool                     m_ok     = false;
  bool                     m_quit   = false;
  std::vector<std::string> m_log;
  std::size_t              m_logShown = 0;
  std::string              m_title;
  std::string              m_note;

  // The session (the document, and what the program and the window share), what to do once unsaved changes are saved
  // or discarded, a note of a file's action for the messages, and the document's text the source pane last read.
  Session* m_session = nullptr;
  Then     m_then    = Then::Nothing;

  // Quitting asked about the other tabs' unsaved changes.
  bool        m_quitOthers = false;
  std::string m_fileNote;
  uint64_t    m_sourcesRead = 0;

  // The document's text as typed in the source pane: whether it is edited there, the text, the document's version it
  // follows, whether typing awaits being given to the document and when it last changed, and whether it is typed in.
  bool                                  m_editing = false;
  std::string                           m_editText;
  uint64_t                              m_editFrom    = uint64_t(-1);
  bool                                  m_editPending = false;
  std::chrono::steady_clock::time_point m_editTyped;
  bool                                  m_editActive = false;

  // The answer being typed to the viewer's question.
  char m_answer[256] = {};

  // The colorbar of a cost view, its size (screen units) and the frame it was made for.
  SDL_Texture* m_colorbar      = nullptr;
  float        m_colorbarW     = 0.0F;
  float        m_colorbarH     = 0.0F;
  uint64_t     m_colorbarFrame = uint64_t(-1);

  // Where the frame is drawn and its size (screen units), the size the viewer was given (pixels), and whether the mouse
  // is over the frame.
  ImVec2   m_frameAt   = ImVec2(0.0F, 0.0F);
  ImVec2   m_frameSize = ImVec2(0.0F, 0.0F);
  uint32_t m_fitW      = 0;
  uint32_t m_fitH      = 0;
  bool     m_overFrame = false;

  // Whether the floor follows the theme.
  bool m_lookFollows = true;

  // The grid lines on the section plane, with rulers and the cursor's coordinates: whether and how they are drawn.
  GridStyle m_grid;

  // How to render: shadows, ambient occlusion, rays per pixel's side; by default shadows and ambient occlusion, and one
  // ray per pixel.
  bool     m_shadows     = true;
  bool     m_occlusion   = true;
  uint32_t m_raysPerSide = 1;

  // The panes shown, and their sizes (screen units): the outliner's and the inspector's widths, the source pane's height
  // and the inspector's.
  bool  m_showOutliner  = true;
  bool  m_showInspector = true;
  bool  m_showSource    = true;
  bool  m_showKeys      = false;
  bool  m_showGlossary  = false;
  bool  m_showPicking   = false;
  float m_left          = 300.0F;
  float m_right         = 360.0F;
  float m_bottom        = 220.0F;
  float m_upper         = 0.0F;

  // A material being made (its name, the region given it, and whether its popup opens this frame), and the property
  // being added to each material (its name and value).
  std::string m_newMaterial;
  std::string m_newMaterialRegion;
  bool        m_newMaterialOpen = false;
  // What the Domain mode has chosen, which the details show, and what it shows in the frame.
  DomainView m_domainView;

  std::map<std::string, std::string> m_newKeys;
  std::map<std::string, std::string> m_newValues;

  // A shape being labeled from All surfaces: its value, and the label typed.
  // The frame colored by label from the Labels mode, and the coloring to go back to.
  bool                       m_labelsShown  = false;
  EBGeometry::RegionColoring m_labelsBefore = EBGeometry::RegionColoring::Material;

  // The left panel's mode, and the creator's search.
  Mode        m_mode = Mode::Create;
  std::string m_search;

  // The material the Materials mode's details show ("" for the region highlighted), and the highlight last seen (a new
  // one shows its region instead).
  std::string m_detailMaterial;
  uint64_t    m_lastHighlight  = 0;
  bool        m_clearHighlight = false;

  // The fonts, the theme, the text's scale (of the font's size), the display's content scale, and whether the style
  // changes before the next frame.
  static constexpr float MinTextScale = 0.7F;
  static constexpr float MaxTextScale = 1.6F;

  ImFont* m_sans      = nullptr;
  ImFont* m_mono      = nullptr;
  Theme   m_theme     = Theme::StudioDark;
  float   m_textScale = 1.0F;
  float   m_dpi       = 1.0F;
  bool    m_restyle   = false;

  // The selected node of the CSG tree, the node of the last pick, and whether the panes go to the selected node (this
  // frame, and the next).
  uint32_t m_node = NoNode;

  // The model's panes as last drawn: the tree the Create menu and the inspector act on, and the box new shapes are
  // sized by.
  const ModelPanes* m_panes = nullptr;

  // A call being made in the Create dialog: a new shape (its name, put into the node m_into), or an operation the
  // node m_into is wrapped in; each argument's text, "" for one left out.
  struct Form
  {
    const EBGeometry::Language::BuiltinSpec* m_spec = nullptr;
    bool                                     m_wrap = false;
    uint32_t                                 m_into = NoNode;
    std::string                              m_name;
    std::vector<std::string>                 m_values;
    std::string                              m_error;
    bool                                     m_open   = false;
    bool                                     m_inline = false;
    bool                                     m_focus  = false;
  };

  Form m_form;

  // A param being made in the Parameter dialog: its name, value and group; for one made of an argument's value, the node
  // and the argument that read it.
  struct ParamForm
  {
    std::string m_name;
    std::string m_value;
    std::string m_group;
    uint32_t    m_node = NoNode;
    std::string m_argument;
    std::string m_error;
    bool        m_open = false;

    // A param edited: its name as it is ("" for a new one), and its description.
    std::string m_edit;
    std::string m_description;

    // Whether it is drawn in the details panel rather than the dialog, and its name field is focused next frame.
    bool m_inline = false;
    bool m_focus  = false;
  };

  ParamForm m_paramForm;

  // The nodes marked in the CSG tree (Ctrl + click) and the parts ticked: what Combine starts with.
  std::vector<uint32_t>    m_marked;
  std::vector<std::string> m_ticked;

  // What each mark was when it was marked, to know it again after the model is read anew.
  std::map<uint32_t, std::string> m_markedCalls;

  // The node a Shift + click in the tree marks the rows from: the last one clicked.
  uint32_t m_anchor = NoNode;

  // The node last clicked in the tree, not yet shown in the frame (see treeTab()); NoNode for none.
  uint32_t m_treeClicked = NoNode;

  // A right press over the frame, held back from the viewer until it moves (a drag, the viewer's zoom) or is released
  // (a click, the frame's menu): where, in the frame's pixels and on the screen.
  bool   m_rightHeld = false;
  ImVec2 m_rightAt   = ImVec2(0.0F, 0.0F);
  ImVec2 m_rightFrom = ImVec2(0.0F, 0.0F);

  // The frame's menu to open next frame, the point it was asked at (to pick or probe there), and the modifiers held
  // (Ctrl: a pick there adds to what is picked).
  bool                          m_frameMenu   = false;
  ImVec2                        m_frameMenuAt = ImVec2(0.0F, 0.0F);
  EBGeometry::Render::Modifiers m_frameMenuMods;

  // Whether the right click that opened the frame's menu picked already (in Create and Tree).
  bool m_frameMenuPicked = false;

  // What a click in the frame picks, and the mode it was set for: a mode chosen sets its own (pickOf()), and the
  // frame's menu another until the mode changes.
  PickWhat m_pickWhat = PickWhat::Part;
  Mode     m_pickFor  = Mode::Count;

  // A shape dropped from the palette: where new shapes go and how big (instead of the scene's middle and size) while
  // its call is made, and its name, to select once the model is read with it.
  bool        m_placing    = false;
  double      m_placeAt[3] = {0.0, 0.0, 0.0};
  double      m_placeSize  = 1.0;
  std::string m_selectNamed;

  // Shapes being combined in the Combine dialog: the operation, each node and part offered and whether it is ticked
  // (in the order the combination takes them), the value it is named ("" for none), the operation's other arguments.
  struct CombineForm
  {
    int                                       m_operation = 0;
    std::vector<std::pair<uint32_t, bool>>    m_nodes;
    std::vector<std::pair<std::string, bool>> m_parts;
    std::string                               m_name;
    std::vector<std::string>                  m_values;
    std::string                               m_error;
    bool                                      m_open   = false;
    bool                                      m_inline = false;
  };

  CombineForm m_combine;

  // The inspector's argument being typed in (its node and name), and its text.
  std::string m_argEditing;
  std::string m_argText;
  uint32_t    m_picked  = NoNode;
  bool        m_reveal  = false;
  bool        m_pending = false;

  // The model's text files, the one shown, and whether the window chooses the source pane's tab this frame.
  std::vector<SourceFile> m_sources;
  std::size_t             m_file         = 0;
  bool                    m_pickTab      = false;
  bool                    m_pickMessages = true;
};

} // namespace Studio

#endif

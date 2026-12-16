// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_ViewerCore.hpp
 * @brief  An interactive view of a shape without a window (Render::Viewer): the camera, the settings, picking, the
 * section plane, the regions' panel, driven by input events and drawn into frames a host program shows.
 * Render::view() (EBGeometry_Viewer.hpp) is a window around one.
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_VIEWERCORE_HPP
#define EBGEOMETRY_VIEWERCORE_HPP

// Std includes
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

// Our includes
#include "EBGeometry_ExplodedView.hpp"
#include "EBGeometry_RegionNames.hpp"
#include "EBGeometry_RegionView.hpp"
#include "EBGeometry_Render.hpp"

namespace EBGeometry::Render {

/**
 * @brief One domain's own shape, for the viewer's cost views of the domain shown alone (see view(const S&, Pool&,
 * const Camera&, const Settings&, const RegionNames&, const std::vector<DomainShape<S>>&, int, char**)).
 * @tparam S Shape type: a view of regions (RegionView) of the domain's own tape.
 */
template <class S>
struct DomainShape
{
  /**
   * @brief The shape: a RegionView of a tape compiled from the domain's own object (Language::DomainObject, or
   * regionNeighborhood()), in the same pool as the whole shape.
   */
  S m_shape;

  /**
   * @brief The whole shape's region of each of its regions (RegionNeighborhood::wholeRegion()).
   */
  std::vector<uint32_t> m_wholeRegion;
};

/**
 * @brief The keys the viewer has bindings for, independent of any window library. A host maps its own key codes to
 * these, so that every front end has the same bindings (the user guide's table lists them).
 * @details The keypad's plus and the = key are Plus, the keypad's minus is Minus, the keypad's Enter is Enter. The
 * brackets are the two keys right of P, wherever a keyboard layout puts the characters.
 */
enum class Key : uint8_t
{
  A,
  B,
  C,
  D,
  E,
  F,
  G,
  H,
  I,
  J,
  K,
  L,
  M,
  N,
  O,
  P,
  Q,
  R,
  S,
  T,
  U,
  V,
  W,
  X,
  Y,
  Z,
  Digit1,
  Digit2,
  Digit3,
  F1,
  F2,
  F3,
  F4,
  F5,
  F6,
  Up,
  Down,
  Left,
  Right,
  Home,
  End,
  PageUp,
  PageDown,
  Tab,
  Enter,
  Backspace,
  Delete,
  Escape,
  Plus,
  Minus,
  BracketLeft,
  BracketRight,
  Period
};

/**
 * @brief The modifier keys held with an input event.
 */
struct Modifiers
{
  /**
   * @brief Shift.
   */
  bool m_shift = false;

  /**
   * @brief Ctrl (whether Cmd on macOS counts as Ctrl is the host's choice).
   */
  bool m_ctrl = false;

  /**
   * @brief Alt.
   */
  bool m_alt = false;
};

/**
 * @brief A mouse button.
 */
enum class Button : uint8_t
{
  Left,   ///< The left button: orbit, pick.
  Middle, ///< The middle button (the wheel pressed): pan.
  Right   ///< The right button: zoom to a rectangle (with Ctrl: move the light), probe.
};

/**
 * @brief A key of the viewer, and what it does, as the key menus list it.
 */
struct KeyHelp
{
  /**
   * @brief The key or keys, as written for a reader; null for a heading over the keys after it (m_what).
   */
  const char* m_keys;

  /**
   * @brief What they do.
   */
  const char* m_what;
};

/**
 * @brief A menu of the viewer's keys, under a title: the camera and the light, rendering, the section, picking, the
 * regions, the window.
 */
struct KeyGroup
{
  /**
   * @brief The title.
   */
  const char* m_title;

  /**
   * @brief The title in the row of menus, short.
   */
  const char* m_short;

  /**
   * @brief The keys, in the order they are listed, with headings (see KeyHelp::m_keys).
   */
  std::vector<KeyHelp> m_keys;
};

/**
 * @brief What a button of the viewer's panel (the picked pieces, the domains, the regions, the surface groups) does;
 * Viewer::act() does it.
 */
enum class PanelAction : uint8_t
{
  None,           ///< Nothing.
  AddPicked,      ///< Add what is picked (a part of a surface, or a region's surfaces) to the current surface group.
  AddPiece,       ///< Add the picked pieces, all their parts.
  AddSurface,     ///< Add the picked pieces' whole surfaces.
  AddInterface,   ///< Add the interfaces between the picked pieces' two regions.
  AddRegion,      ///< Add every surface of the picked pieces' regions (the one inside).
  AddRest,        ///< Add the remaining surfaces (those no other entry holds) to the current surface group.
  RemovePiece,    ///< Remove what holds the picked pieces from the current surface group.
  Unpick,         ///< Take one (the index) out of what is picked.
  UnpickAll,      ///< Pick nothing.
  MakeOpaque,     ///< Undo what else hides or fades surfaces: keys seen through, one shown alone, groups' states.
  PickMode,       ///< Pick the part of a surface clicked (index 0), or the region there (1).
  ToggleRegion,   ///< Cycle a region (the index): shown, translucent, hidden.
  CurrentGroup,   ///< Make a surface group the one added to, and highlight it (again: stop highlighting).
  DeleteGroup,    ///< Delete a surface group.
  RemoveSelector, ///< Remove a selector (the index among the active domain's).
  NewGroup,       ///< Start a surface group, and type its name.
  NextUnassigned, ///< Pick the next piece in no surface group.
  ListPieces,     ///< Show or hide the list of pieces.
  PickPiece,      ///< Pick a piece of the list (the index among the possible pieces).
  ColorBy,        ///< Color by a kind of key, the normal, or one color (the index, in the panel's order).
  RenameGroup,    ///< Type a surface group's name.
  Details,        ///< Show or hide details (numbers, coordinates, statistics).
  HideGroup,      ///< Cycle a surface group's surfaces: shown, translucent, hidden, shown again.
  CopyGroup,      ///< Copy a surface group: a new one with the same selectors.
  SelectDomain,   ///< Make a registered domain the active one and highlight it, or stop highlighting it.
  HighlightSubdomain, ///< Highlight a subdomain's surfaces, or stop.
  HideSubdomain,      ///< Hide a subdomain's regions, or show them again.
  OnlySubdomain,      ///< Show only a subdomain's regions.
  HideDomain,         ///< Hide the active domain's regions, or show them again.
  OnlyDomain,         ///< Show only the active domain's regions.
  ShowAllRegions,     ///< Show every region again.
  HighlightRegion,    ///< Highlight a region's surfaces (those with it on either side), or stop.
  Explode,            ///< Turn the exploded view on or off.
  ExplodeLess,        ///< Explode less.
  ExplodeMore,        ///< Explode more.
  ExplodeType,        ///< Type the exploded view's factor.
  PickNode ///< Pick the surfaces of an expression node (the index, as ExprIndex and the levels number nodes), as
           ///< stepping out to it from one of its surfaces would: it replaces what is picked, [ and ] step from it,
           ///< and it is highlighted as a pick is. An index no level holds picks nothing and drops what was
           ///< picked. When picking regions (PickMode), it changes nothing and says so.
};

/**
 * @brief A clickable span of a line of the viewer's panel: columns [m_begin, m_end) and what a click there does.
 */
struct PanelSpan
{
  /**
   * @brief The first column.
   */
  std::size_t m_begin = 0;

  /**
   * @brief One past the last column (std::size_t(-1): to the end of the line).
   */
  std::size_t m_end = 0;

  /**
   * @brief What a click does.
   */
  PanelAction m_action = PanelAction::None;

  /**
   * @brief Its index: a region, a surface group, a selector, a domain, a subdomain, a piece.
   */
  uint32_t m_value = 0;
};

/**
 * @brief A line of the viewer's panel: its text, its buttons, and the color it shows a swatch of.
 */
struct PanelRow
{
  /**
   * @brief The text (a button reads "[Label]" in it).
   */
  std::string m_text;

  /**
   * @brief Its buttons and clickable spans.
   */
  std::vector<PanelSpan> m_spans;

  /**
   * @brief The color of a key the line names, as an RGBA pixel (0xRRGGBBAA); 0 for none.
   */
  uint32_t m_swatch = 0;
};

/**
 * @brief Where the section plane is, as the keys (X, N, Page Up, I) and Viewer::setSection() leave it.
 * @tparam T Floating-point precision.
 */
template <class T>
struct SectionState
{
  /**
   * @brief Which plane.
   */
  enum class Plane : uint8_t
  {
    Off,     ///< No plane.
    AsGiven, ///< As the settings give it (only when they turn it on).
    AcrossX, ///< Across the x axis, through the middle of the shape's box.
    AcrossY, ///< Across the y axis.
    AcrossZ  ///< Across the z axis.
  };

  /**
   * @brief Lines of equal distance on the plane.
   */
  enum class Lines : uint8_t
  {
    Off,     ///< None.
    AsGiven, ///< At the spacing the settings give (only when they give one).
    Coarse, ///< Every 1/20 of the view's height where the plane is looked at, rounded to 1, 2 or 5 times a power of 10.
    Fine,   ///< Every 1/50.
    Finer   ///< Every 1/100.
  };

  /**
   * @brief The plane.
   */
  Plane m_plane = Plane::Off;

  /**
   * @brief How far it is moved along its normal.
   */
  T m_offset = T(0);

  /**
   * @brief Whether the other side is kept (the normal reversed).
   */
  bool m_reversed = false;

  /**
   * @brief Whether the removed side is drawn too: ghosted (translucent), or solid with m_solid.
   */
  bool m_ghost = false;

  /**
   * @brief With m_ghost, whether both sides are solid.
   */
  bool m_solid = false;

  /**
   * @brief With m_ghost, whether the removed side's opacity is swapped (Shift + X).
   */
  bool m_swapped = false;

  /**
   * @brief The lines of equal distance.
   */
  Lines m_lines = Lines::Off;

  /**
   * @brief The plane as given (Plane::AsGiven): a point on it, before the offset. The other planes go through the
   * middle of the shape's box.
   */
  Vec3T<T> m_point = Vec3T<T>::zeros();

  /**
   * @brief The plane as given (Plane::AsGiven): its normal, any length but zero (a zero one keeps the normal there
   * was), pointing into the removed side before m_reversed.
   */
  Vec3T<T> m_normal = Vec3T<T>(T(0), T(0), T(1));
};

/**
 * @brief A piece of surface picked in a view of regions, at a level of the expression.
 * @tparam T Floating-point precision.
 */
template <class T>
struct PickedPiece
{
  /**
   * @brief The piece clicked.
   */
  SurfaceRef<T> m_piece;

  /**
   * @brief What is picked of it: the part clicked, the region, or a level above the part.
   */
  SurfaceSelector m_selector;

  /**
   * @brief The level: 0 the part clicked, then each level of its surface up to the whole object.
   */
  uint32_t m_level = 0;

  /**
   * @brief The level's node of the expression (SurfaceLevel::None at the part clicked and a collection's member).
   */
  uint32_t m_node = SurfaceLevel::None;
};

/**
 * @brief What is picked in the viewer.
 * @tparam T Floating-point precision.
 */
template <class T>
struct Selection
{
  /**
   * @brief The pieces picked together (a view of regions), in the order picked.
   */
  std::vector<PickedPiece<T>> m_pieces;

  /**
   * @brief Whether a point is picked (m_hit).
   */
  bool m_picked = false;

  /**
   * @brief The last point picked, with its normal and the key of what is there.
   */
  HitT<T> m_hit;

  /**
   * @brief The surface group added to (a view of regions).
   */
  uint32_t m_currentGroup = 0;

  /**
   * @brief Whether a click picks the region there (a view of regions), else the part of the surface clicked
   * (PanelAction::PickMode sets it).
   */
  bool m_pickRegions = false;
};

/**
 * @brief A line or a marker the viewer draws over its frame (a measurement, the axis planes' grid, the probe's cross),
 * in the frame's pixels; the host draws it, after the frame, in the order given.
 */
struct ViewerMark
{
  /**
   * @brief From, in frame pixels (a marker: its center).
   */
  float m_x0 = 0;

  /**
   * @brief From, in frame pixels.
   */
  float m_y0 = 0;

  /**
   * @brief To, in frame pixels (a marker: unused).
   */
  float m_x1 = 0;

  /**
   * @brief To, in frame pixels.
   */
  float m_y1 = 0;

  /**
   * @brief A line's width, or a marker's side, in frame pixels.
   */
  float m_width = 1;

  /**
   * @brief Its color, as RGBA (0xRRGGBBAA; an alpha under 255 blends).
   */
  uint32_t m_color = 0xFFFFFFFFU;

  /**
   * @brief Whether it is a filled square around (m_x0, m_y0) rather than a line.
   */
  bool m_marker = false;
};

namespace ViewerDetail {
template <class T>
struct MeshFaces;
} // namespace ViewerDetail

/**
 * @brief What the program a viewer runs in does for it, all optional: writing the edits of surface groups and face
 * parts, undo and redo of those writes, names of levels, a view in the program's own words, the regions' boxes.
 * @tparam T Floating-point precision.
 */
template <class T>
struct ViewerHooks
{
  /**
   * @brief Told after the domains were edited (a surface group added, renamed or removed, a selector added or removed),
   * with the names and the active domain's surface groups as edited: answers "" when the program wrote the edit, or a
   * question for a name it needs first (a surface without a label), which the viewer asks (see Viewer::question()).
   */
  std::function<std::string(const RegionNames&, const DomainSetup&)> m_edited;

  /**
   * @brief Told the name typed for m_edited's question ("" when cancelled): answers "" or the next question.
   */
  std::function<std::string(const std::string&)> m_named;

  /**
   * @brief Ctrl + Z: undo the program's last write; answers whether there was one.
   */
  std::function<bool()> m_undo;

  /**
   * @brief Ctrl + Y: redo the last write undone; answers whether there was one.
   */
  std::function<bool()> m_redo;

  /**
   * @brief A mesh's faces, for picking them one by one (Ctrl + F), by the leaf the mesh is (SurfaceRef::m_leaf): its
   * faces' normals, centers and neighbors (see ViewerDetail::meshFacesOf()); null when the leaf is no mesh the program
   * can read. Without this hook and m_faceParts, faces cannot be picked.
   */
  std::function<std::shared_ptr<const ViewerDetail::MeshFaces<T>>(uint32_t)> m_meshFaces;

  /**
   * @brief Told the faces picked on a mesh (by its leaf) and the part name typed for them: answers "" when the program
   * wrote them as that part (in the mesh's parts file), or why it did not.
   */
  std::function<std::string(uint32_t, const std::vector<uint32_t>&, const std::string&)> m_faceParts;

  /**
   * @brief The name a picked level is known by in the program (a model's value making the node, see
   * SurfaceLevel::m_node); "" for none.
   */
  std::function<std::string(uint32_t)> m_levelName;

  /**
   * @brief C: the current view in the program's own words (a model's view block), printed after the C++; "" for none.
   */
  std::function<std::string(const Camera<T>&, const Settings<T>&)> m_viewText;

  /**
   * @brief Each region's box, by region number (ViewerDetail::regionBoxes() of the expression), for the exploded view;
   * asked when the exploded view first needs them after the viewer starts or replace(). Without it, or when it answers
   * none, the viewer finds them on a grid (a region thinner than a cell of that grid can then lose part of its surface
   * in the exploded view).
   */
  std::function<std::vector<RegionNeighborhoodDetail::Box<T>>()> m_regionBoxes;
};

namespace ViewerDetail {
template <class S>
class Core;
} // namespace ViewerDetail

/**
 * @brief An interactive view of a shape without a window: the camera, the render settings, a view of regions' domains
 * and surface groups, the section plane, picking and the exploded view, driven by input events and drawn into frames
 * that the host shows. Render::view() is a window around one; a front end of a program (ebgstudio) is another.
 * @details The host owns the window and the event loop. In each pass of its loop it hands the viewer the events, calls
 * update(), and shows frame() when frameNumber() moved, with marks() over it. A preview renders inside update(), at a
 * resolution adapted to keep it at a few tens of milliseconds; once nothing has moved for a moment, the frame is
 * refined on a background thread the viewer owns, and the next change cancels it, so that the host's loop never waits.
 * Input coordinates are in the frame's pixels (the host scales them from its window). Not thread-safe: one thread
 * calls every member.
 * @tparam S Shape type (see isShape); a view of regions (RegionView) enables the domains, the surface groups and the
 * panel.
 */
template <class S>
class Viewer
{
public:
  /**
   * @brief Precision.
   */
  using T = ShapePrecision<S>;

  /**
   * @brief A viewer of a shape on the host.
   * @param[in] a_shape    The shape; it, and the pool it lives in, must outlive the viewer (or the next replace()).
   * @param[in] a_camera   The camera it starts from (R returns to it).
   * @param[in] a_settings The settings; their size is the frame's until resize().
   * @param[in] a_names    Names of the regions, materials, surfaces and groups, and the domains (empty: numbers).
   * @param[in] a_hooks    What the program does for the viewer.
   */
  Viewer(const S&           a_shape,
         const Camera<T>&   a_camera,
         const Settings<T>& a_settings,
         const RegionNames& a_names = RegionNames(),
         ViewerHooks<T>     a_hooks = ViewerHooks<T>());

  /**
   * @brief A viewer of a view of regions on the host, with each domain's own shape for the cost views of a domain shown
   * alone.
   * @param[in] a_shape    The shape; it, and the pool it lives in, must outlive the viewer (or the next replace()).
   * @param[in] a_camera   The camera it starts from.
   * @param[in] a_settings The settings.
   * @param[in] a_names    Names, and the domains.
   * @param[in] a_domains  Each domain's own shape (may be empty), in the shape's pool.
   * @param[in] a_hooks    What the program does for the viewer.
   */
  Viewer(const S&                           a_shape,
         const Camera<T>&                   a_camera,
         const Settings<T>&                 a_settings,
         const RegionNames&                 a_names,
         const std::vector<DomainShape<S>>& a_domains,
         ViewerHooks<T>                     a_hooks = ViewerHooks<T>());

  /**
   * @brief A viewer that renders on the device through a_deviceShape when a device is present (G switches to the host
   * and back), with each domain's own shape for the cost views of a domain shown alone.
   * @param[in] a_shape         The shape, valid on the host.
   * @param[in] a_deviceShape   The same shape, valid on the device (a rebasedView() of a mirror of its pool); it and its
   *                            pool's mirror must outlive the viewer (or the next replace()).
   * @param[in] a_camera        The camera it starts from.
   * @param[in] a_settings      The settings.
   * @param[in] a_names         Names, and the domains.
   * @param[in] a_domains       Each domain's own shape on the host (may be empty), in the shape's pool.
   * @param[in] a_deviceDomains The same, valid on the device (empty, or one per domain).
   * @param[in] a_hooks         What the program does for the viewer.
   */
  Viewer(const S&                           a_shape,
         const S&                           a_deviceShape,
         const Camera<T>&                   a_camera,
         const Settings<T>&                 a_settings,
         const RegionNames&                 a_names,
         const std::vector<DomainShape<S>>& a_domains,
         const std::vector<DomainShape<S>>& a_deviceDomains,
         ViewerHooks<T>                     a_hooks = ViewerHooks<T>());

  /**
   * @brief Stops the background render, if one runs.
   */
  ~Viewer() noexcept;

  Viewer(const Viewer&) = delete;
  Viewer&
  operator=(const Viewer&) = delete;
  /**
   * @brief Moves a viewer: the background render, if one runs, goes with it.
   * @param[in,out] a_other The viewer moved from; only its destructor may be called after.
   */
  Viewer(Viewer&& a_other) noexcept;

  /**
   * @brief Moves a viewer into this one, whose background render is stopped first.
   * @param[in,out] a_other The viewer moved from; only its destructor may be called after.
   * @return This viewer.
   */
  Viewer&
  operator=(Viewer&& a_other) noexcept;

  /**
   * @brief Replaces the shape (a program reloading its model) and keeps what still applies: the camera, the settings,
   * the section plane, the look, the exploded view, and the hidden regions and the active domain where their names
   * still match. What is picked, probed and measured is cleared, and the surface groups shown are the new names' active
   * domain's. The background render is stopped first, so the old shape's pool may be freed once this returns.
   * @param[in] a_shape         The new shape on the host.
   * @param[in] a_deviceShape   The new shape on the device, or null (rendered on the host).
   * @param[in] a_names         The new names and domains.
   * @param[in] a_domains       The domains' own shapes on the host (may be empty).
   * @param[in] a_deviceDomains The same on the device (empty with no device shape).
   * @param[in] a_home          The camera R now returns to (the new model's own).
   */
  void
  replace(const S&                           a_shape,
          const S*                           a_deviceShape,
          const RegionNames&                 a_names,
          const std::vector<DomainShape<S>>& a_domains,
          const std::vector<DomainShape<S>>& a_deviceDomains,
          const Camera<T>&                   a_home);

  /**
   * @brief A mouse button pressed: a drag orbits (Ctrl, or the middle button: pans; the right button: draws a rectangle
   * the view zooms to, with Ctrl held moves the light).
   * @param[in] a_x       Column, in frame pixels.
   * @param[in] a_y       Row, in frame pixels.
   * @param[in] a_button  The button.
   * @param[in] a_mods    The modifiers held.
   */
  void
  pointerDown(float a_x, float a_y, Button a_button, Modifiers a_mods);

  /**
   * @brief A mouse button released: a click (the pointer did not move) picks, measures (Shift) or probes (right).
   * @param[in] a_x      Column, in frame pixels.
   * @param[in] a_y      Row, in frame pixels.
   * @param[in] a_button The button.
   * @param[in] a_mods   The modifiers held.
   * @param[in] a_clicks 2 for a double-click (it also centers the camera on the point).
   */
  void
  pointerUp(float a_x, float a_y, Button a_button, Modifiers a_mods, int a_clicks = 1);

  /**
   * @brief The pointer moved: a drag orbits, pans, moves the light or paints faces; over the section plane, the point
   * under the cursor is read.
   * @param[in] a_x    Column, in frame pixels.
   * @param[in] a_y    Row, in frame pixels.
   * @param[in] a_mods The modifiers held.
   */
  void
  pointerMove(float a_x, float a_y, Modifiers a_mods);

  /**
   * @brief The wheel: zooms towards the point under the cursor; with Shift, steps through the surfaces there; with
   * Ctrl, moves the section plane; with Alt, the near clip; with Ctrl and Shift, explodes more or less.
   * @param[in] a_x     Column of the cursor, in frame pixels.
   * @param[in] a_y     Row, in frame pixels.
   * @param[in] a_steps Steps rolled: positive up (away from the user).
   * @param[in] a_mods  The modifiers held.
   */
  void
  wheel(float a_x, float a_y, int a_steps, Modifiers a_mods);

  /**
   * @brief A key pressed: its binding, as the key menus (menus()) list them; while wantsText(), it edits the text typed
   * (Enter keeps it, Escape cancels, Backspace erases).
   * @param[in] a_key  The key.
   * @param[in] a_mods The modifiers held.
   */
  void
  key(Key a_key, Modifiers a_mods);

  /**
   * @brief Text typed, while wantsText(): a surface group's name, the exploded view's factor, an answer to question().
   * @param[in] a_utf8 The text; characters outside printable ASCII are left out.
   */
  void
  text(const std::string& a_utf8);

  /**
   * @brief The frame's size: the full frame's, which the previews scale down from.
   * @param[in] a_width          Width in pixels.
   * @param[in] a_height         Height in pixels.
   * @param[in] a_pixelsPerPoint Frame pixels per unit of the host's pointer motion (2 on a high-DPI display with a
   *                             window measured in points), so that a drag turns the camera as far on every display.
   */
  void
  resize(uint32_t a_width, uint32_t a_height, float a_pixelsPerPoint = 1);

  /**
   * @brief New settings, from a front end's widgets editing a copy of settings(); rendered again.
   * @param[in] a_settings The settings. The viewer keeps its own frame size, recorded primitives and surface groups
   * (see setup()).
   */
  void
  setSettings(const Settings<T>& a_settings);

  /**
   * @brief Moves the camera; rendered again.
   * @param[in] a_camera The camera.
   */
  void
  setCamera(const Camera<T>& a_camera);

  /**
   * @brief A panel button's action (see panel()).
   * @param[in] a_action The action.
   * @param[in] a_index  Its index (see PanelAction); an index out of range does nothing.
   */
  void
  act(PanelAction a_action, uint32_t a_index = 0);

  /**
   * @brief Places the section plane.
   * @param[in] a_section Where.
   */
  void
  setSection(const SectionState<T>& a_section);

  /**
   * @brief The exploded view of a view of regions: each region moved away from the middle (see ExplodedView).
   * @param[in] a_factor How far, 0 to 10 (0: off).
   */
  void
  setExplode(T a_factor);

  /**
   * @brief The exploded view's factor, as setExplode(), the panel, Ctrl + E and the wheel leave it.
   * @return The factor, 0 to 10 (0: not exploded).
   */
  T
  explode() const noexcept;

  /**
   * @brief Whether a drag orbits about the point of the surface it grabs (the point under the cursor where it starts)
   * rather than about the pivot. The eye and the target turn about that point together, so the view does not jump,
   * and the point becomes the pivot (see setPivot()). A drag that starts over the background, or a click, leaves the
   * pivot as it was. Off unless set.
   * @param[in] a_on Whether a drag orbits about the point it grabs.
   */
  void
  setOrbitAboutGrab(bool a_on) noexcept;

  /**
   * @brief Whether a drag orbits about the point it grabs (see setOrbitAboutGrab()).
   * @return Whether it does.
   */
  bool
  orbitsAboutGrab() const noexcept;

  /**
   * @brief Sets the point a drag orbits about, without moving the view: the eye and the camera's target turn about
   * it together. The viewer marks it over the frame while it is set. Anything that places the camera (setCamera(),
   * R, 1, 2 and 3, a double-click, the zoom to a rectangle, the slice view) sets it back to the target, as
   * resetPivot() does; the key . sets it to the point under the cursor.
   * @param[in] a_point The pivot.
   */
  void
  setPivot(const Vec3T<T>& a_point) noexcept;

  /**
   * @brief Sets the point a drag orbits about back to the camera's target.
   */
  void
  resetPivot() noexcept;

  /**
   * @brief The point a drag orbits about.
   * @return The pivot set (setPivot(), the key ., a drag that orbits about the point it grabs), or else the camera's
   * target.
   */
  Vec3T<T>
  pivot() const noexcept;

  /**
   * @brief Whether a pivot other than the camera's target is set.
   * @return Whether one is.
   */
  bool
  pivoted() const noexcept;

  /**
   * @brief The middle of the shape's bounding box (the camera's target when the shape is unbounded), which the slice
   * view centers on.
   * @return The middle.
   */
  Vec3T<T>
  center() const noexcept;

  /**
   * @brief Renders the full frame now, at the frame's size, and writes it as a binary PPM image.
   * @param[in] a_path The file.
   * @return Whether it was written.
   */
  bool
  writeImage(const std::string& a_path);

  /**
   * @brief Renders what changed: a preview at once, or starts, polls or finishes the refinement on the background
   * thread; asks the hooks about edits. Call once per pass of the host's loop.
   * @return Whether the frame, the marks or the text changed (the host draws again).
   */
  bool
  update();

  /**
   * @brief The latest frame (RGBA, row by row), with what is picked outlined.
   * @return The frame: a preview is smaller than the frame's size.
   */
  const Image&
  frame() const noexcept;

  /**
   * @brief A number that moves each time frame() changes.
   * @return The number.
   */
  uint64_t
  frameNumber() const noexcept;

  /**
   * @brief The lines and markers to draw over the frame, in the full frame's pixels.
   * @return The marks.
   */
  const std::vector<ViewerMark>&
  marks() const noexcept;

  /**
   * @brief What the frame shown saw: its rays and hits, and in a cost view, the scale of its colors.
   * @return The statistics.
   */
  const Stats&
  stats() const noexcept;

  /**
   * @brief Whether frames render on the device (G switches).
   * @return Whether they do.
   */
  bool
  onDevice() const noexcept;

  /**
   * @brief Whether the viewer runs: false once Escape or Q asked to close.
   * @return Whether it runs.
   */
  bool
  running() const noexcept;

  /**
   * @brief Where a point of the scene is drawn in the frame, in frame pixels (as pointerDown() and the others take
   * them), as the camera stands now.
   * @param[in]  a_point The point.
   * @param[out] a_x     Its column.
   * @param[out] a_y     Its row, from the top.
   * @return False when the point is not in front of the camera (a_x and a_y are then left as they were).
   */
  [[nodiscard]] bool
  project(const Vec3T<T>& a_point, float& a_x, float& a_y) const noexcept;

  /**
   * @brief The ray a pixel of the frame looks along, as the camera stands now: from the eye, or for an orthographic
   * camera from the pixel's place on the plane through the target, in a unit direction.
   * @param[in]  a_x         The pixel's column (frame pixels).
   * @param[in]  a_y         Its row, from the top.
   * @param[out] a_origin    Where the ray starts.
   * @param[out] a_direction Its unit direction.
   */
  void
  ray(float a_x, float a_y, Vec3T<T>& a_origin, Vec3T<T>& a_direction) const noexcept;

  /**
   * @brief The section plane drawn now, after its preset, its offset and the side kept.
   * @param[out] a_point  A point on it.
   * @param[out] a_normal Its unit normal, pointing into the removed side.
   * @return False when no plane is drawn (a_point and a_normal are then left as they were).
   */
  [[nodiscard]] bool
  sectionPlane(Vec3T<T>& a_point, Vec3T<T>& a_normal) const noexcept;

  /**
   * @brief The camera.
   * @return The camera.
   */
  const Camera<T>&
  camera() const noexcept;

  /**
   * @brief The settings: the frame's size, the look, the regions shown, the surface groups' states.
   * @return The settings.
   */
  const Settings<T>&
  settings() const noexcept;

  /**
   * @brief The section plane.
   * @return Where it is.
   */
  SectionState<T>
  section() const noexcept;

  /**
   * @brief The names, with the surface groups renamed and the active domain.
   * @return The names.
   */
  const RegionNames&
  names() const noexcept;

  /**
   * @brief The active domain's surface groups, as edited.
   * @return The setup.
   */
  const DomainSetup&
  setup() const noexcept;

  /**
   * @brief What is picked.
   * @return The selection.
   */
  Selection<T>
  selection() const;

  /**
   * @brief A title for the window: the view, where it renders, the frame's size and time, the refinement's progress,
   * and the question asked, when one is.
   * @return The title.
   */
  std::string
  title() const;

  /**
   * @brief The status: the frame shown, what is picked, and with details the frame's statistics.
   * @return Its lines.
   */
  const std::vector<std::string>&
  status() const noexcept;

  /**
   * @brief The status, the row of menus and the menu shown (F1 to F6, Tab, H) with its state and keys, as the window of
   * Render::view() draws it.
   * @return Its lines.
   */
  const std::vector<std::string>&
  overlay() const noexcept;

  /**
   * @brief The panel of a view of regions: the exploded view, the domains, the coloring, the probe, what is picked and
   * how to add it, the regions, the surface groups and the pieces of surface (empty for another shape).
   * @return Its lines, with their buttons (see act()).
   */
  const std::vector<PanelRow>&
  panel() const noexcept;

  /**
   * @brief The key menus.
   * @return The menus, in order (F1 is the first).
   */
  const std::vector<KeyGroup>&
  menus() const noexcept;

  /**
   * @brief The question asked for typed text: the program's (see ViewerHooks::m_edited), or the name of the faces
   * picked; "" for none.
   * @return The question.
   */
  const std::string&
  question() const noexcept;

  /**
   * @brief Whether typed text goes to the viewer now (a name or a factor typed, a question answered): a host turns its
   * text input on.
   * @return Whether it does.
   */
  bool
  wantsText() const noexcept;

  /**
   * @brief Takes what the viewer has to say since last asked: what C prints, a pick's or a measurement's numbers, an
   * image saved, why a key did nothing.
   * @return The messages, oldest first (one may span lines).
   */
  std::vector<std::string>
  takeMessages();

protected:
  /**
   * @brief The viewer's state.
   */
  std::unique_ptr<ViewerDetail::Core<S>> m_core;
};

} // namespace EBGeometry::Render

#include "EBGeometry_ViewerCoreImplem.hpp"

#endif

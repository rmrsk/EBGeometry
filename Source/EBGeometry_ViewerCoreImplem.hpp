// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_ViewerCoreImplem.hpp
 * @brief  Implementation of EBGeometry_ViewerCore.hpp
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_VIEWERCOREIMPLEM_HPP
#define EBGEOMETRY_VIEWERCOREIMPLEM_HPP

// Std includes
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <thread>
#include <utility>

// Our includes
#include "EBGeometry_Domain.hpp"
#include "EBGeometry_GPUTransform.hpp"
#include "EBGeometry_SurfacePieces.hpp"
#include "EBGeometry_ViewerCore.hpp"

namespace EBGeometry::Render {

namespace ViewerDetail {

/**
 * @brief Surface groups, as a setup to edit (the viewer's starting point when the settings give one).
 * @param[in] a_setup Surface groups resolving on the host.
 * @return Its surface groups and selectors; no subdomains.
 */
inline DomainSetup
setupOf(const SurfaceGroups& a_setup)
{
  DomainSetup setup;

  for (uint32_t g = 0; g < a_setup.getNumSurfaceGroups(); g++) {
    (void)setup.addSurfaceGroup();
  }

  for (uint32_t i = 0; i < a_setup.getNumSelectors(); i++) {
    setup.add(a_setup.getSurfaceGroupOfSelector(i), a_setup.getSelector(i));
  }

  return setup;
}

/**
 * @brief What a render on a device reads of the selection from pools of the viewer's own: the surface groups as edited
 * and the faces picked one by one, each a view of a mirrored pool.
 * @details Internal helper; not part of the public API.
 */
struct DeviceSelection
{
  /**
   * @brief The surface groups.
   */
  SurfaceGroups m_groups;

  /**
   * @brief The faces picked.
   */
  FaceMask m_faceMask;
};

/**
 * @brief The near clip moved by whole steps, each a fraction of the camera's distance to its target, never below 0.
 * @details Internal helper; not part of the public API. The viewer's Home and End keys and Alt + wheel move the near
 * clip with it, so that a step looks the same at every zoom. What is left within a thousandth of a step of 0 is 0, so
 * that stepping forward and back again comes back to no clip, whatever the rounding (and whatever zooming changed the
 * step in between). A template, instantiated only by the window and the tests, so that it compiles into no other
 * translation unit (see below).
 * @tparam T Floating-point precision.
 * @param[in] a_nearClip The near clip now (not negative).
 * @param[in] a_distance The camera's distance to its target.
 * @param[in] a_fraction A step, as a fraction of a_distance.
 * @param[in] a_steps    Steps to move: positive pushes the near clip away from the eye, negative brings it back.
 * @return The near clip moved, 0 or more.
 */
template <class T>
inline T
steppedNearClip(const T a_nearClip, const T a_distance, const T a_fraction, const int a_steps) noexcept
{
  const T step  = a_fraction * a_distance;
  const T moved = a_nearClip + T(a_steps) * step;

  return (moved > T(1e-3) * step) ? moved : T(0);
}

/**
 * @brief A mesh's faces as picking them one by one needs them: each face's unit normal and center, and its neighbors
 * across its edges.
 * @details Internal helper; not part of the public API. Face ids are the mesh reader's (closestPart()). Neighbors are
 * stored compressed: face f's are m_neighbors[m_firstNeighbor[f]] up to m_neighbors[m_firstNeighbor[f + 1]].
 * @tparam T Floating-point precision.
 */
template <class T>
struct MeshFaces
{
  /**
   * @brief Each face's unit normal (zero for a face with no area).
   */
  std::vector<Vec3T<T>> m_normal;

  /**
   * @brief Each face's center (the mean of its vertices).
   */
  std::vector<Vec3T<T>> m_center;

  /**
   * @brief Where each face's neighbors start in m_neighbors; one entry more than there are faces.
   */
  std::vector<uint32_t> m_firstNeighbor;

  /**
   * @brief The faces sharing an edge with each face, face after face.
   */
  std::vector<uint32_t> m_neighbors;

  /**
   * @brief How many faces there are.
   * @return The count.
   */
  [[nodiscard]] uint32_t
  size() const noexcept
  {
    return static_cast<uint32_t>(m_normal.size());
  }
};

/**
 * @brief A mesh's faces for picking them, from the mesh as the reader returns it (Parser::readIntoPolygonSoup()).
 * @details Internal helper; not part of the public API. Two faces are neighbors when they share an edge: two vertices
 * consecutive in both. A normal is Newell's, so that a polygon's is its plane's.
 * @tparam T Floating-point precision.
 * @param[in] a_soup The mesh.
 * @return The faces.
 */
template <class T>
inline MeshFaces<T>
meshFacesOf(const PolygonSoup<T>& a_soup)
{
  const auto&    vertices = a_soup.getVertexCoordinates();
  const auto&    facets   = a_soup.getFacets();
  const uint32_t n        = static_cast<uint32_t>(facets.size());

  MeshFaces<T> faces;

  faces.m_normal.resize(n, Vec3T<T>::zeros());
  faces.m_center.resize(n, Vec3T<T>::zeros());

  // Each edge, its vertices in increasing order, with the face it bounds; sorted, a shared edge is two entries in a row.
  struct EdgeOf
  {
    size_t   m_low;
    size_t   m_high;
    uint32_t m_face;
  };

  std::vector<EdgeOf> edges;

  for (uint32_t f = 0; f < n; f++) {
    const auto&  facet = facets[f];
    const size_t k     = facet.size();

    Vec3T<T> normal = Vec3T<T>::zeros();
    Vec3T<T> center = Vec3T<T>::zeros();

    for (size_t i = 0; i < k; i++) {
      const Vec3T<T>& a = vertices[facet[i]];
      const Vec3T<T>& b = vertices[facet[(i + 1) % k]];

      normal += Vec3T<T>((a[1] - b[1]) * (a[2] + b[2]), (a[2] - b[2]) * (a[0] + b[0]), (a[0] - b[0]) * (a[1] + b[1]));
      center += a;

      edges.push_back(EdgeOf{Math::min(facet[i], facet[(i + 1) % k]), Math::max(facet[i], facet[(i + 1) % k]), f});
    }

    const T length = normal.length();

    faces.m_normal[f] = (length > T(0)) ? normal / length : Vec3T<T>::zeros();
    faces.m_center[f] = (k > 0) ? center / T(k) : center;
  }

  std::sort(edges.begin(), edges.end(), [](const EdgeOf& a_first, const EdgeOf& a_second) {
    return (a_first.m_low != a_second.m_low)     ? a_first.m_low < a_second.m_low
           : (a_first.m_high != a_second.m_high) ? a_first.m_high < a_second.m_high
                                                 : a_first.m_face < a_second.m_face;
  });

  // Every pair of faces on one edge are neighbors (two on a manifold edge; more on a non-manifold one).
  std::vector<std::pair<uint32_t, uint32_t>> pairs;

  for (size_t i = 0; i < edges.size();) {
    size_t j = i + 1;

    while (j < edges.size() && edges[j].m_low == edges[i].m_low && edges[j].m_high == edges[i].m_high) {
      j++;
    }

    for (size_t a = i; a < j; a++) {
      for (size_t b = i; b < j; b++) {
        if (edges[a].m_face != edges[b].m_face) {
          pairs.emplace_back(edges[a].m_face, edges[b].m_face);
        }
      }
    }

    i = j;
  }

  std::sort(pairs.begin(), pairs.end());
  pairs.erase(std::unique(pairs.begin(), pairs.end()), pairs.end());

  faces.m_firstNeighbor.assign(n + 1U, 0U);

  for (const auto& pair : pairs) {
    faces.m_firstNeighbor[pair.first + 1U]++;
  }

  for (uint32_t f = 0; f < n; f++) {
    faces.m_firstNeighbor[f + 1U] += faces.m_firstNeighbor[f];
  }

  faces.m_neighbors.reserve(pairs.size());

  for (const auto& pair : pairs) {
    faces.m_neighbors.push_back(pair.second);
  }

  return faces;
}

/**
 * @brief The faces a fill from one face reaches: across every edge where the two faces' normals differ by less than
 * a crease angle.
 * @details Internal helper; not part of the public API. A face with no area is crossed whatever the angle, so that a
 * sliver does not stop the fill. The faces come in the order the fill reaches them.
 * @tparam T Floating-point precision.
 * @param[in] a_faces The mesh's faces.
 * @param[in] a_seed  The face the fill starts at.
 * @param[in] a_angle The crease angle, in degrees.
 * @return The faces reached, a_seed first.
 */
template <class T>
inline std::vector<uint32_t>
creaseFill(const MeshFaces<T>& a_faces, const uint32_t a_seed, const T a_angle)
{
  std::vector<uint32_t> reached;

  if (a_seed >= a_faces.size()) {
    return reached;
  }

  const T              cosine = std::cos(a_angle * T(3.14159265358979323846) / T(180));
  std::vector<uint8_t> seen(a_faces.size(), 0U);

  reached.push_back(a_seed);
  seen[a_seed] = 1U;

  for (size_t next = 0; next < reached.size(); next++) {
    const uint32_t  face   = reached[next];
    const Vec3T<T>& normal = a_faces.m_normal[face];

    for (uint32_t k = a_faces.m_firstNeighbor[face]; k < a_faces.m_firstNeighbor[face + 1U]; k++) {
      const uint32_t  other = a_faces.m_neighbors[k];
      const Vec3T<T>& n     = a_faces.m_normal[other];

      const bool flat = normal == Vec3T<T>::zeros() || n == Vec3T<T>::zeros() || dot(normal, n) >= cosine;

      if (seen[other] == 0U && flat) {
        seen[other] = 1U;

        reached.push_back(other);
      }
    }
  }

  return reached;
}

/**
 * @brief The faces a brush covers: those whose center is within a radius of a point, reached from a face under it
 * across neighbors, so that a brush on one side of a thin wall leaves the other side.
 * @details Internal helper; not part of the public API. The face under the brush is covered whatever its center's
 * distance (a face larger than the brush is still painted where it is clicked).
 * @tparam T Floating-point precision.
 * @param[in] a_faces  The mesh's faces.
 * @param[in] a_seed   The face under the brush.
 * @param[in] a_point  The brush's center (the point under the cursor).
 * @param[in] a_radius The brush's radius.
 * @return The faces covered, a_seed first.
 */
template <class T>
inline std::vector<uint32_t>
brushFaces(const MeshFaces<T>& a_faces, const uint32_t a_seed, const Vec3T<T>& a_point, const T a_radius)
{
  std::vector<uint32_t> covered;

  if (a_seed >= a_faces.size()) {
    return covered;
  }

  const T              radius2 = a_radius * a_radius;
  std::vector<uint8_t> seen(a_faces.size(), 0U);

  covered.push_back(a_seed);
  seen[a_seed] = 1U;

  for (size_t next = 0; next < covered.size(); next++) {
    const uint32_t face = covered[next];

    for (uint32_t k = a_faces.m_firstNeighbor[face]; k < a_faces.m_firstNeighbor[face + 1U]; k++) {
      const uint32_t other = a_faces.m_neighbors[k];

      if (seen[other] == 0U && (a_faces.m_center[other] - a_point).length2() <= radius2) {
        seen[other] = 1U;

        covered.push_back(other);
      }
    }
  }

  return covered;
}

/**
 * @brief The pixels of a frame on the outline of what is picked or selected: those within two pixels of an outlined
 * object that are not part of it, or on the lower-keyed side of a border between two.
 * @details Internal helper; not part of the public API. Reads only what it is given, so a background thread may call
 * it (the shape's queries are const; see the thread-safety page).
 *
 * a_keyed holds each pixel's key. With a_several (selected surfaces in a view of regions), it is the frame of the
 * selected surfaces alone (RegionSettings::m_onlySelected), each side of each keyed apart, so that their edges show
 * where the rest of the object hides them; an edge the object hides clearly is then left out, which takes up to four
 * host picks per outline pixel. Otherwise it is the frame itself, and the object outlined is the one keyed a_key (all
 * of a mesh SDF, whatever face).
 * @tparam T Precision.
 * @tparam S Shape type.
 * @param[in] a_shape  The shape on the host.
 * @param[in] a_keyed  The keyed frame.
 * @param[in] a_several Whether the selected surfaces are outlined, from their frame alone.
 * @param[in] a_key    The picked object's key, when not a_several.
 * @param[in] a_alone  The settings of the frame of the selected surfaces alone (a_several only).
 * @param[in] a_shown  The settings of the frame as shown (a_several only).
 * @param[in] a_camera The camera.
 * @param[in] a_explode The exploded view's factor (0: not exploded).
 * @param[in] a_boxes  The regions' boxes, when exploded.
 * @param[in] a_cancel Set to stop early (nullptr: never); the outline is then empty.
 * @return One entry per pixel, 1 on the outline; empty when the keyed frame does not match the frame's size.
 */
template <class T, class S>
std::vector<std::uint8_t>
outlineOf(const S&                                                                                     a_shape,
          const Image&                                                                                 a_keyed,
          const bool                                                                                   a_several,
          const uint32_t                                                                               a_key,
          const Settings<T>&                                                                           a_alone,
          const Settings<T>&                                                                           a_shown,
          const Camera<T>&                                                                             a_camera,
          [[maybe_unused]] const T                                                                     a_explode,
          [[maybe_unused]] const std::shared_ptr<const std::vector<RegionNeighborhoodDetail::Box<T>>>& a_boxes,
          const std::atomic<bool>*                                                                     a_cancel)
{
  constexpr uint32_t Outside = 0xFFFFFFFFU;

  const uint32_t width  = a_keyed.m_width;
  const uint32_t height = a_keyed.m_height;

  if (a_keyed.m_primitives.size() != std::size_t(width) * std::size_t(height)) {
    return {};
  }

  // A pixel's outlined object: Outside, or what it is (all of a mesh SDF is one; a picked surface's side).
  const auto objectAt = [&](const int a_x, const int a_y) {
    const uint32_t id = a_keyed.m_primitives[std::size_t(a_y) * width + std::size_t(a_x)];

    if (primitivesAreFaces<S>) {
      return (id != Outside) ? 0U : Outside;
    }

    if (a_several) {
      return (id - RegionSettings::Selected < 2U * RegionSettings::MaxSelected) ? id : Outside;
    }

    return (id == a_key) ? id : Outside;
  };

  // The hit through a pixel's center, as the frame of a_frame shows it.
  const auto pickAt = [&](const Settings<T>& a_frame, const T a_column, const T a_row) -> HitT<T> {
    if constexpr (hasRegionVisibility<S>) {
      if (a_explode > T(0) && a_boxes != nullptr) {
        const ExplodedView<S> drawn(a_shape.withSettings(a_frame.m_regions), *a_boxes, a_explode);

        return Renderer<T>(a_frame).pick(drawn, a_camera, a_column, a_row);
      }
    }

    return Renderer<T>(a_frame).pick(a_shape, a_camera, a_column, a_row);
  };

  // An edge of the picked surfaces is hidden where the object is hit clearly in front of it. The edge lies between
  // the outline's pixel and the one beside it that showed it, at the nearer of the picked surfaces there (the other
  // may be a surface's back, seen past its rim); the ray through that pixel meets the object as shown before it.
  const auto hidden = [&](const int a_x, const int a_y, const int a_u, const int a_v) {
    const HitT<T> here   = pickAt(a_alone, T(a_x) + T(0.5), T(a_y) + T(0.5));
    const HitT<T> beside = pickAt(a_alone, T(a_u) + T(0.5), T(a_v) + T(0.5));
    const bool    nearer = here.hit() && (!beside.hit() || here.m_t < beside.m_t);
    const HitT<T> edge   = nearer ? here : beside;

    const HitT<T> front =
      nearer ? pickAt(a_shown, T(a_x) + T(0.5), T(a_y) + T(0.5)) : pickAt(a_shown, T(a_u) + T(0.5), T(a_v) + T(0.5));

    // Clearly: by more than a few pixels' width at the edge's depth (at the camera's distance, orthographic).
    const T across    = T(2) * std::tan(T(0.5) * a_camera.m_fieldOfView * pi<T> / T(180)) / T(height);
    const T footprint = across * (a_camera.m_orthographic ? a_camera.m_distance : edge.m_t);

    return edge.hit() && front.hit() && front.m_t < edge.m_t - T(4) * footprint;
  };

  const int w     = static_cast<int>(width);
  const int h     = static_cast<int>(height);
  const int reach = 2;

  std::vector<std::uint8_t> outline(std::size_t(width) * std::size_t(height), 0U);

  // A pixel is on the outline when an outlined object other than its own is near: outside them all, or on the
  // lower-keyed side of a border between two (a line one reach wide either way). Where the object hides the edge,
  // nothing is drawn.
  for (int y = 0; y < h; y++) {
    if (a_cancel != nullptr && a_cancel->load(std::memory_order_relaxed)) {
      return {};
    }

    for (int x = 0; x < w; x++) {
      const uint32_t own = objectAt(x, y);

      bool isNear = false;
      int  nearU  = x;
      int  nearV  = y;

      for (int dy = -reach; dy <= reach && !isNear; dy++) {
        for (int dx = -reach; dx <= reach && !isNear; dx++) {
          const int u = x + dx;
          const int v = y + dy;

          if (u >= 0 && v >= 0 && u < w && v < h) {
            const uint32_t other = objectAt(u, v);

            isNear = other != Outside && other != own && (own == Outside || own < other);
            nearU  = u;
            nearV  = v;
          }
        }
      }

      if (isNear && (!a_several || !hidden(x, y, nearU, nearV))) {
        outline[std::size_t(y) * width + std::size_t(x)] = 1U;
      }
    }
  }

  return outline;
}

// The text helpers below are function templates of a parameter nothing gives, so that they compile only into a
// translation unit that uses them: every program that includes the library includes the viewer's core, and such helpers
// compiled into all of them made GCC stop inlining a tape's primitive dispatch in programs that never open a window.

/**
 * @brief The viewer's keys, in groups: the camera and the light, rendering, the section, and the window.
 * @details Internal helper; not part of the public API. The overlay lists each group under its title with
 * the state its keys change, and the terminal lists them when the window opens.
 * @param[in] a_device Whether the window has a device view to switch to.
 * @return The groups.
 */
template <class = void>
inline std::vector<KeyGroup>
keys(const bool a_device, const bool a_regions = false)
{
  std::vector<KeyGroup> groups{
    {"Camera and light",
     "Camera",
     {{nullptr, "Camera"},
      {"Drag", "Orbit the camera"},
      {"Middle drag, Ctrl + drag", "Pan the camera"},
      {"Wheel", "Zoom towards the point under the cursor (over the background, towards the center)"},
      {"Double-click", "Center the camera on the point under the cursor"},
      {".", "Orbit about the point under the cursor, the view kept (over the background: about the center again)"},
      {"1, 2, 3", "Look from the front, the side, the top; again: from the back, the other side, the bottom"},
      {"O", "Switch between perspective and orthographic"},
      {"+, -", "Narrower or wider field of view"},
      {"Home, End",
       "See through what is in front: push the near clip away from the eye, or bring it back (with Shift, in fine "
       "steps)"},
      {"Alt + wheel", "Push the near clip away (rolled up) or bring it back"},
      {"Ctrl + Home, End", "Take the near clip away"},
      {"R", "Reset the camera, the light, what is picked and what is shown"},
      {nullptr, "Light"},
      {"Right drag", "Zoom to the rectangle drawn"},
      {"Ctrl + right drag", "Move the light"},
      {"Up, Down", "Stronger or weaker light"},
      {"Left, Right", "Less or more ambient light"},
      {"Ctrl + Left, Right", "Less or more fill light, on the sides the light leaves dark"},
      {"Shift + Up, Down", "Stronger or weaker highlights"},
      {"Shift + Left, Right", "Broader or tighter highlights"}}},
    {"Rendering",
     "Rendering",
     {{"M, Shift + M", "Next or previous view: shaded, x-ray, costs, depth"},
      {"P", "Next coloring: by normal, one color, by object"},
      {"S", "Shadows on or off"},
      {"A", "Ambient occlusion on or off"},
      {"F", "Floor on or off"},
      {"U", "Axis planes through the origin: all three, the one facing you most, or none"},
      {"B, Shift + B",
       "The next or previous look of the backdrop and the floor (sky, dark, gradient, shadow only, light grid, "
       "studio, mirror, dark grid, blueprint, light mirror)"},
      {"Ctrl + Up, Down", "More or fewer rays per pixel (1 to 64)"}}},
    {"Section and contours",
     "Section",
     {{"X", "Cut across x, then y, then z"},
      {"Ctrl + X", "Remove the cut"},
      {"Shift + X",
       "See through the cut face and the plane, or make them opaque; with the other side drawn (N), "
       "make it opaque or ghosted"},
      {"N", "Keep the other side; each side with the other ghosted; both sides solid (five in turn)"},
      {"Shift + N",
       "Clean cutaway: an opaque cut face filled by what it cuts, no sheet or lines; Shift + N again goes back"},
      {"Page Up, Page Down", "Move the plane away or back, in coarse steps (these follow the zoom)"},
      {"Z", "Slice view: only the plane, flat on screen (wheel or Up, Down move it, drag pans); Z again leaves"},
      {"Ctrl + wheel", "Move the plane away (rolled up) or back; with Shift, in fine steps (these follow the zoom)"},
      {"I", "Lines of equal distance: off, as set, coarse, fine, finer (these follow the zoom)"}}},
    {"Picking and measuring",
     "Picking",
     {{"Click", "Pick what is under the cursor (the background clears it)"},
      {"Shift + wheel", "Step through the surfaces under the cursor: deeper (rolled up) or back"},
      {"Y, Shift + Y", "Peel the whole frame: show the next surface along every ray, or the one before"},
      {"T", "See through the picked surface, or make it opaque again"},
      {"Shift + T", "Make every surface opaque again"},
      {"Shift + click", "Measure between two points (the background clears it)"},
      {"Right click",
       "Probe a point: where it is, its region and functions (the background "
       "clears it)"}}},
    {"Window",
     "Window",
     {{"Tab, Shift + Tab", "Next or previous menu"},
      {"F1 to F6", "Show a menu"},
      {"H", "Hide or show the menu"},
      {"D", "Show or hide details (numbers, coordinates, statistics)"},
      {"C", "Print the camera and settings as C++"},
      {"W", "Save the full frame as a PPM image"},
      {"Esc, Q", "Close the window"}}}};

  if (a_device) {
    groups[1].m_keys.push_back({"G", "Render on the GPU or the CPU"});
  }

  // A shape whose regions can be shown and hidden (see RegionView) gets a group of its own, before the window's, and
  // the section's keys for its domains.
  if (a_regions) {
    groups[2].m_keys.push_back({"E", "Show the domain's functions, each subdomain's, or the regions'"});
    groups[2].m_keys.push_back({"Shift + E", "Lines where the domain shown does not compute, or none"});

    groups.insert(groups.end() - 1,
                  KeyGroup{"Regions",
                           "Regions",
                           {{nullptr, "Coloring and showing"},
                            {"K", "Color by the next kind (the panel's Color by sets one)"},
                            {"L", "Show only surfaces like the picked one, or everything again"},
                            {"V", "Show one region at a time, in turn, then all"},
                            {"Ctrl + E", "Exploded view on or off: the regions moved apart from the middle"},
                            {"Ctrl + Shift + wheel; Ctrl + +, -",
                             "Explode more or less (by 0.05 a step, with no section plane; 0.1, with Shift 0.01); the "
                             "panel can type it"},
                            {"Shift + V", "Hide the picked region"},
                            {"Ctrl + V", "Show every region"},
                            {nullptr, "Surface groups (as the panel's buttons)"},
                            {"Ctrl + click", "Pick several: add one, or take it out again"},
                            {"], [",
                             "Step the last pick out to the level above (the whole surface, its shape, each "
                             "composition up to the whole object), or back in (also the two keys right of P)"},
                            {"Enter", "Add what is picked to the current surface group"},
                            {"Shift + Enter", "Add the whole picked surfaces"},
                            {"Ctrl + Enter", "Add the interfaces between the picked pieces' regions"},
                            {"Backspace", "Remove the picked pieces from the current surface group"},
                            {"Ctrl + F",
                             "Pick a mesh's faces for its parts (ebgstudio): a fill to a crease angle, a brush, off; "
                             "] and [ change them, Enter names the faces picked as a part"},
                            {"J", "Next surface group (past the last, a new one)"},
                            {"Delete", "Delete the current surface group"}}});
  }

  return groups;
}

/**
 * @brief A number with a given count of decimals.
 * @details Internal helper; not part of the public API.
 * @param[in] a_value    Number.
 * @param[in] a_decimals Decimals.
 * @return The text.
 */
template <class = void>
inline std::string
fixed(const double a_value, const int a_decimals)
{
  char text[64];

  std::snprintf(text, sizeof(text), "%.*f", a_decimals, a_value);

  // A small negative number rounds to "-0.000"; write it without the sign.
  std::string written = text;

  if (written[0] == '-' && written.find_first_of("123456789") == std::string::npos) {
    written.erase(0, 1);
  }

  return written;
}

/**
 * @brief A cost in a cost view's unit, short: "850 ns", "2.5 us", "1.2 ms"; "980 cycles", "12k cycles", "3.4M cycles".
 * @details Internal helper; not part of the public API.
 * @param[in] a_cost The cost.
 * @param[in] a_unit Its unit.
 * @param[in] a_unitText Whether to append the unit.
 * @return The text.
 */
template <class = void>
inline std::string
costText(const double a_cost, const CostUnit a_unit, const bool a_unitText = true)
{
  // One decimal below ten, unless it is zero.
  const auto shortNumber = [](const double a_value) {
    char text[32];

    const bool whole = a_value >= 9.95 || std::abs(a_value - std::round(a_value)) < 0.05;

    std::snprintf(text, sizeof(text), whole ? "%.0f" : "%.1f", a_value);

    return std::string(text);
  };

  // The next unit from where the number would round to 1000 ("999.6" is "1 us", not "1000 ns").
  constexpr double Next = 999.5;

  if (a_unit == CostUnit::Nanoseconds) {
    return (a_cost >= 1e3 * Next) ? shortNumber(1e-6 * a_cost) + (a_unitText ? " ms" : "ms")
           : (a_cost >= Next)     ? shortNumber(1e-3 * a_cost) + (a_unitText ? " us" : "us")
                                  : shortNumber(a_cost) + (a_unitText ? " ns" : "ns");
  }

  const std::string number = (a_cost >= 1e6 * Next)   ? shortNumber(1e-9 * a_cost) + "G"
                             : (a_cost >= 1e3 * Next) ? shortNumber(1e-6 * a_cost) + "M"
                             : (a_cost >= Next)       ? shortNumber(1e-3 * a_cost) + "k"
                                                      : shortNumber(a_cost);

  return a_unitText ? number + " cycles" : number;
}

/**
 * @brief Rays per second, short: "41 Mrays/s", "2.3 Grays/s".
 * @details Internal helper; not part of the public API.
 * @param[in] a_raysPerSecond The rate.
 * @return The text.
 */
template <class = void>
inline std::string
rateText(const double a_raysPerSecond)
{
  const bool   giga  = a_raysPerSecond >= 1e9;
  const double value = giga ? 1e-9 * a_raysPerSecond : 1e-6 * a_raysPerSecond;

  char text[48];

  std::snprintf(text, sizeof(text), (value < 9.95) ? "%.1f %s" : "%.0f %s", value, giga ? "Grays/s" : "Mrays/s");

  return std::string(text);
}

/**
 * @brief A frame rendered on a thread of its own, so that the window keeps answering while it renders.
 * @details Internal helper; not part of the public API.
 */
struct Background
{
  /**
   * @brief The rendering thread.
   */
  std::thread m_thread;

  /**
   * @brief Set to stop the render early.
   */
  std::atomic<bool> m_cancel{false};

  /**
   * @brief Set by the thread when it has finished.
   */
  std::atomic<bool> m_done{false};

  /**
   * @brief Rows finished so far.
   */
  std::atomic<uint32_t> m_rows{0};

  /**
   * @brief The frame.
   */
  Image m_image;

  /**
   * @brief What it saw.
   */
  Stats m_stats;

  /**
   * @brief How long it took, in seconds.
   */
  double m_seconds = 0;

  /**
   * @brief Its refinement stage.
   */
  int m_stage = 0;

  /**
   * @brief Its height in rows.
   */
  uint32_t m_height = 0;

  /**
   * @brief Set once the frame (m_image, m_stats, m_seconds) is final: the window shows it then, and the thread writes
   * only the outline after it.
   */
  std::atomic<bool> m_framed{false};

  /**
   * @brief Whether the window has shown the frame (the window's thread only).
   */
  bool m_shown = false;

  /**
   * @brief Whether it also finds the outline of the selected surfaces (see outlineOf()), after the frame.
   */
  bool m_outlining = false;

  /**
   * @brief The outline found, one entry per pixel (1: on it); empty when none was asked for or the render stopped.
   */
  std::vector<std::uint8_t> m_outline;

  /**
   * @brief Stop the render and wait for the thread.
   */
  void
  stop() noexcept
  {
    m_cancel = true;

    if (m_thread.joinable()) {
      m_thread.join();
    }
  }

  /**
   * @brief Waits for the thread.
   */
  ~Background() noexcept
  {
    this->stop();
  }
};

/**
 * @brief A line of the viewer's overlay or panel, leading with a capital letter: the first letter past its
 * indentation and its markers ("> ", "[x] ", "[~] ", "[ ] ") is capitalized.
 * @details Internal helper; not part of the public API.
 * @param[in] a_line The line.
 * @return The line.
 */
template <class = void>
inline std::string
sentenceCase(std::string a_line)
{
  std::size_t i = a_line.find_first_not_of(' ');

  if (i == std::string::npos) {
    return a_line;
  }

  for (const char* marker : {"> ", "[x] ", "[~] ", "[ ] "}) {
    if (a_line.compare(i, std::strlen(marker), marker) == 0) {
      i += std::strlen(marker);
    }
  }

  if (i < a_line.size() && a_line[i] >= 'a' && a_line[i] <= 'z') {
    a_line[i] = static_cast<char>(a_line[i] - 'a' + 'A');
  }

  return a_line;
}

/**
 * @brief What the viewer's panel offers to color a view of regions by: a kind of key (RegionColoring), or the normal,
 * or one color.
 * @details Internal helper; not part of the public API.
 */
struct ColorChoice
{
  /**
   * @brief Its button's label.
   */
  const char* m_label;

  /**
   * @brief The render coloring.
   */
  ColorBy m_colorBy;

  /**
   * @brief The kind of key, for ColorBy::Primitive.
   */
  RegionColoring m_coloring;
};

/**
 * @brief The colorings the viewer's panel offers, in its order.
 * @details Internal helper; not part of the public API.
 */
inline constexpr ColorChoice colorChoices[] = {{"Material", ColorBy::Primitive, RegionColoring::Material},
                                               {"Region", ColorBy::Primitive, RegionColoring::Region},
                                               {"Surface group", ColorBy::Primitive, RegionColoring::SurfaceGroup},
                                               {"Surface label", ColorBy::Primitive, RegionColoring::SurfaceLabel},
                                               {"Surface", ColorBy::Primitive, RegionColoring::Surface},
                                               {"Part", ColorBy::Primitive, RegionColoring::Part},
                                               {"Interface", ColorBy::Primitive, RegionColoring::Interface},
                                               {"Normal", ColorBy::Normal, RegionColoring::Region},
                                               {"One color", ColorBy::Uniform, RegionColoring::Region}};

/**
 * @brief The state of a Viewer: everything its keys, clicks and panel change, the frames it renders, and the text it
 * shows.
 * @details Internal helper; not part of the public API. While the camera moves, update() draws a quick preview (one
 * ray per pixel, no shadows), at a resolution it lowers or raises to keep each preview at a few tens of milliseconds.
 * Once the camera rests it refines in stages on a background thread, each shown when it is done: full resolution
 * without shadows, then the full settings. Any change cancels the refinement at once, so that the host's loop never
 * waits. Everything a background render reads is copied into it, so that it never sees the camera or the settings
 * change under it; the pools of the surface groups and the faces picked, which it reads through views, are kept until
 * no render can read them.
 * @tparam S Shape type.
 */
template <class S>
class Core
{
public:
  /**
   * @brief Precision.
   */
  using T = ShapePrecision<S>;

  /**
   * @brief The clock that times frames.
   */
  using Clock = std::chrono::steady_clock;

  /**
   * @brief A region's box, for the exploded view.
   */
  using ExplodeBox = RegionNeighborhoodDetail::Box<T>;

  /**
   * @brief What is picked, at a level of the expression.
   */
  using Picked = PickedPiece<T>;

  /**
   * @brief Starts a viewer (see Viewer's constructors).
   * @param[in] a_shape         The shape on the host.
   * @param[in] a_deviceShape   The shape on the device, or null.
   * @param[in] a_camera        The camera.
   * @param[in] a_settings      The settings.
   * @param[in] a_names         The names and domains.
   * @param[in] a_domains       The domains' own shapes on the host.
   * @param[in] a_deviceDomains The same on the device.
   * @param[in] a_hooks         The program's hooks.
   */
  Core(const S&                           a_shape,
       const S*                           a_deviceShape,
       const Camera<T>&                   a_camera,
       const Settings<T>&                 a_settings,
       const RegionNames&                 a_names,
       const std::vector<DomainShape<S>>& a_domains,
       const std::vector<DomainShape<S>>& a_deviceDomains,
       ViewerHooks<T>                     a_hooks)
    : m_menus(keys(a_deviceShape != nullptr, hasRegionVisibility<S>)),
      m_camera(a_camera),
      m_settings(a_settings),
      m_names(a_names),
      m_given(a_settings),
      m_home(a_camera),
      m_hooks(std::move(a_hooks)),
      m_hasDevice(a_deviceShape != nullptr),
      m_domains(a_domains),
      m_deviceDomains(a_deviceDomains),
      m_shape(a_shape),
      m_deviceShape((a_deviceShape != nullptr) ? *a_deviceShape : a_shape)
  {
    static_assert(isShape<S>, "Render::Viewer: the object to look at must be a shape (see isShape)");

    // Each frame records its pixels' objects, for outlining a picked one.
    m_settings.m_recordPrimitives = true;

    // The surface groups as edited: those of the settings given, or with domains registered, the active domain's
    // (edited there, and kept with the domain when another is made active).
    m_edited = setupOf(a_settings.m_regions.m_surfaceGroups);

    load();

    if constexpr (hasRegionVisibility<S>) {
      if (m_names.getNumDomains() > 0U) {
        m_edited = m_names.getDomain(m_names.getActiveDomain());
      }
    }

    applyColors();

    // The section plane: off (0), as the settings give it (1, only when they turn it on), or across the x, y or z axis
    // through the box's center (2 to 4); moved along its normal by an offset, and reversed (the other side removed)
    // when flipped. The plane's fill as given: Shift and X make it, and the cut face, see-through, and give it back.
    m_givenSection = a_settings.m_section;
    m_sectionMode  = m_givenSection ? 1 : 0;
    m_givenFill    = a_settings.m_sectionFill;

    // The slice view (Z): the camera and the settings it changes, as they were, to go back to.
    m_beforeSlice    = m_camera;
    m_sliceFloor     = m_settings.m_floor;
    m_sliceShadows   = m_settings.m_shadows;
    m_sliceOcclusion = m_settings.m_occlusion;
    m_sliceSheet     = m_settings.m_sheetOpacity;
    m_sliceOutside   = m_settings.m_sectionFillOutside;

    m_onDevice = m_hasDevice && GPU::deviceAvailable();

    // Lines of equal distance on the section plane: off (0), as the settings give them (1, only when they set a
    // spacing), or every 1/20 (2), 1/50 (3) or 1/100 (4) of the view's height where the plane is looked at.
    m_givenIso = a_settings.m_isoSpacing;
    m_isoMode  = (m_givenIso > T(0)) ? 1 : 0;

    m_lastChange = Clock::now();
  }

  /**
   * @brief Stops the background render.
   */
  ~Core() noexcept
  {
    m_job.reset();
  }

  Core(const Core&) = delete;
  Core&
  operator=(const Core&) = delete;
  Core(Core&&)           = delete;
  Core&
  operator=(Core&&) = delete;

  /**
   * @brief See Viewer::replace().
   * @param[in] a_shape         The new shape on the host.
   * @param[in] a_deviceShape   The new shape on the device, or null.
   * @param[in] a_names         The new names.
   * @param[in] a_domains       The domains' own shapes on the host.
   * @param[in] a_deviceDomains The same on the device.
   * @param[in] a_home          The camera R returns to.
   */
  void
  replace(const S&                           a_shape,
          const S*                           a_deviceShape,
          const RegionNames&                 a_names,
          const std::vector<DomainShape<S>>& a_domains,
          const std::vector<DomainShape<S>>& a_deviceDomains,
          const Camera<T>&                   a_home)
  {
    // No render may read the old shape once this returns.
    m_job.reset();

    finishRename(false);
    finishTypingExplode(false);

    m_question.clear();
    m_answer.clear();

    m_namingFaces = false;

    const RegionNames old        = m_names;
    const uint32_t    oldRegions = regionCount();
    const bool        hadDevice  = m_hasDevice;

    m_shape         = a_shape;
    m_hasDevice     = a_deviceShape != nullptr;
    m_deviceShape   = m_hasDevice ? *a_deviceShape : a_shape;
    m_domains       = a_domains;
    m_deviceDomains = a_deviceDomains;
    m_names         = a_names;
    m_home          = a_home;
    m_onDevice      = m_hasDevice && GPU::deviceAvailable() && (m_onDevice || !hadDevice);
    m_menus         = keys(m_hasDevice, hasRegionVisibility<S>);

    load();

    if constexpr (hasRegionVisibility<S>) {
      RegionSettings& regions = m_settings.m_regions;

      // The active domain, by its name; the surface groups shown are its own.
      if (old.getNumDomains() > 0U) {
        const std::string active = old.domainName(old.getActiveDomain());

        for (uint32_t i = 0; i < m_names.getNumDomains(); i++) {
          if (m_names.domainName(i) == active) {
            m_names.setActiveDomain(i);
          }
        }
      }

      m_edited       = (m_names.getNumDomains() > 0U) ? m_names.getDomain(m_names.getActiveDomain()) : DomainSetup();
      m_currentGroup = 0;

      // The hidden regions, by their names (a region of no name is named by its number).
      uint64_t hidden = 0U;

      for (uint32_t k = 1; k < Math::min(regionCount(), 64U); k++) {
        for (uint32_t j = 1; j < Math::min(oldRegions, 64U); j++) {
          if (((regions.m_hidden >> j) & 1U) != 0U && old.region(j, false) == m_names.region(k, false)) {
            hidden |= uint64_t(1) << k;
          }
        }
      }

      regions.m_hidden           = hidden;
      regions.m_only             = RegionSettings::None;
      regions.m_hiddenGroups     = 0U;
      regions.m_throughGroups    = 0U;
      regions.m_throughRegions   = 0U;
      regions.m_highlightGroup   = RegionSettings::None;
      regions.m_highlightRegions = 0U;
      regions.m_sectionRegions   = 0U;

      regions.clearSeenThrough();
      sectionSubdomains();

      m_soloRegion = 0;
    }

    // What is picked, probed and measured named the old shape's pieces.
    clearFaces();

    m_faceTool = FaceTool::Off;

    m_selection.clear();
    m_depthHits.clear();
    m_depthHidden.clear();

    m_picked                        = false;
    m_pick                          = HitT<T>();
    m_probed                        = false;
    m_measured                      = 0;
    m_cursorOn                      = false;
    m_settings.m_hidden             = m_given.m_hidden;
    m_settings.m_highlightPrimitive = Settings<T>::NoPrimitive;
    m_settings.m_highlightCount     = 1U;

    // The new shape's surface groups and boxes, when they are next needed.
    m_publishedOnce = false;
    m_editsKnown    = false;

    m_explodeBoxes.reset();

    if (m_explode > T(0)) {
      setExplode(m_explode);
    }

    applyColors();
    showHighlight();

    m_changed   = true;
    m_textStale = true;
  }

  /**
   * @brief See Viewer::pointerDown().
   * @param[in] a_x      Column.
   * @param[in] a_y      Row.
   * @param[in] a_button The button.
   * @param[in] a_mods   The modifiers.
   */
  void
  pointerDown(const float a_x, const float a_y, const Button a_button, const Modifiers a_mods)
  {
    // A drag orbits the camera, or pans it with Ctrl held or with the middle button (the wheel pressed); a drag with
    // the right button draws a rectangle the view zooms to, with Ctrl held moves the light.
    if (a_button == Button::Middle) {
      m_panning  = true;
      m_dragging = false;
      m_pressX   = a_x;
      m_pressY   = a_y;
      m_moved    = false;
    }
    else if (a_button == Button::Left && m_faceTool == FaceTool::Brush && !m_slicing && !a_mods.m_ctrl) {
      // The brush paints the faces under it as it moves (with Alt, takes them out); Ctrl and a drag still pans.
      m_brushing = true;
      m_dragging = false;
      m_panning  = false;
      m_pressX   = a_x;
      m_pressY   = a_y;
      m_moved    = false;

      paintAt(a_x, a_y, a_mods.m_alt);
    }
    else if (a_button == Button::Left) {
      // In the slice view a drag pans: an orbit would turn the plane away.
      m_panning  = m_slicing || a_mods.m_ctrl;
      m_dragging = !m_panning;
      m_pressX   = a_x;
      m_pressY   = a_y;
      m_moved    = false;
      m_grabbed  = false;

      // Orbiting about the point grabbed: the point of the surface under the cursor, which the drag turns about and
      // which becomes the pivot once the drag moves past a click's jitter (a click leaves the pivot as it was).
      if (m_dragging && m_orbitGrab) {
        const HitT<T> hit = pickShown(stageSettings(2), T(a_x), T(a_y));

        m_grabbed =
          hit.hit() && std::isfinite(hit.m_point[0]) && std::isfinite(hit.m_point[1]) && std::isfinite(hit.m_point[2]);
        m_grabPoint = hit.m_point;
      }
    }
    else {
      m_lighting   = a_mods.m_ctrl;
      m_zooming    = !a_mods.m_ctrl;
      m_rightX     = a_x;
      m_rightY     = a_y;
      m_rightMoved = false;
    }

    m_lastX = a_x;
    m_lastY = a_y;
  }

  /**
   * @brief See Viewer::pointerUp().
   * @param[in] a_x      Column.
   * @param[in] a_y      Row.
   * @param[in] a_button The button.
   * @param[in] a_mods   The modifiers.
   * @param[in] a_clicks 2 for a double-click.
   */
  void
  pointerUp(const float a_x, const float a_y, const Button a_button, const Modifiers a_mods, const int a_clicks)
  {
    // A click anywhere keeps the name being typed.
    if (m_renaming != SurfaceGroups::None) {
      finishRename(true);

      m_textStale = true;
    }

    if (a_button == Button::Left && m_brushing) {
      m_brushing = false;

      return;
    }

    if (a_button == Button::Left) {
      if ((m_dragging || m_panning) && !m_moved) {
        click(a_x, a_y, a_mods, a_clicks);
      }

      m_dragging = false;
      m_panning  = false;
    }
    else if (a_button == Button::Middle) {
      // A middle drag only pans: its release picks nothing.
      m_dragging = false;
      m_panning  = false;
    }
    else {
      const bool zoomed = m_zooming && m_rightMoved;

      m_lighting = false;
      m_zooming  = false;

      if (zoomed) {
        zoomTo(m_rightX, m_rightY, a_x, a_y);
      }
      else {
        probe(a_x, a_y);
      }
    }
  }

  /**
   * @brief See Viewer::pointerMove().
   * @param[in] a_x    Column.
   * @param[in] a_y    Row.
   * @param[in] a_mods The modifiers.
   */
  void
  pointerMove(const float a_x, const float a_y, const Modifiers a_mods)
  {
    // The motion in the host's units (a drag turns the camera as far on every display), and in frame pixels.
    const float slack  = 3.0F * m_pixelsPerPoint;
    const float movedX = a_x - m_lastX;
    const float movedY = a_y - m_lastY;
    const T     unitX  = T(movedX / m_pixelsPerPoint);
    const T     unitY  = T(movedY / m_pixelsPerPoint);

    m_lastX = a_x;
    m_lastY = a_y;
    m_moved = m_moved || std::abs(a_x - m_pressX) > slack || std::abs(a_y - m_pressY) > slack;

    if (m_brushing) {
      paintAt(a_x, a_y, a_mods.m_alt);
    }
    else if (m_lighting) {
      m_rightMoved = m_rightMoved || std::abs(a_x - m_rightX) > slack || std::abs(a_y - m_rightY) > slack;

      turnLight(T(0.4) * unitX, -T(0.4) * unitY);

      m_changed = true;
    }
    else if (m_zooming) {
      // The rectangle drawn so far, which the marks show.
      m_rightMoved = m_rightMoved || std::abs(a_x - m_rightX) > slack || std::abs(a_y - m_rightY) > slack;
      m_boxX       = a_x;
      m_boxY       = a_y;
      m_textStale  = true;
    }
    else if (m_panning) {
      // A drag, not the jitter of a click, ends stepping through the surfaces.
      if (m_moved) {
        endStepping(false);
      }

      // Move the target so that the point under the pointer follows it: at the target's distance, the frame's height
      // spans 2 distance tan(fov / 2).
      Vec3T<T> forward;
      Vec3T<T> right;
      Vec3T<T> up;

      m_camera.frame(forward, right, up);

      const T perPixel = T(2) * m_camera.m_distance * std::tan(T(0.5) * m_camera.m_fieldOfView * pi<T> / T(180)) /
                         T(Math::max(m_settings.m_height, 1U));

      m_camera.m_target -= perPixel * (T(movedX) * right - T(movedY) * up);

      m_changed = true;
    }
    else if (m_dragging) {
      if (m_moved) {
        endStepping(false);

        if (m_grabbed) {
          m_pivot    = m_grabPoint;
          m_pivotSet = true;
          m_grabbed  = false;
        }
      }

      const bool     turnsAbout = m_grabbed || m_pivotSet;
      const Vec3T<T> pivot      = m_grabbed ? m_grabPoint : m_pivot;

      Vec3T<T> forward;
      Vec3T<T> right;
      Vec3T<T> up;

      m_camera.frame(forward, right, up);

      m_camera.m_yaw -= T(0.4) * unitX;
      m_camera.m_pitch = Math::clamp(m_camera.m_pitch + T(0.4) * unitY, T(-90), T(90));

      // About a pivot other than the target, the eye and the target turn about it together: the target is where it
      // was in the camera's frame before the turn, in the frame after it, so that the pivot stays where it is on
      // screen and the view does not jump.
      if (turnsAbout) {
        Vec3T<T> turnedForward;
        Vec3T<T> turnedRight;
        Vec3T<T> turnedUp;

        m_camera.frame(turnedForward, turnedRight, turnedUp);

        const Vec3T<T> fromPivot = m_camera.m_target - pivot;

        m_camera.m_target = pivot + dot(fromPivot, forward) * turnedForward + dot(fromPivot, right) * turnedRight +
                            dot(fromPivot, up) * turnedUp;
      }

      m_changed = true;
    }
    else if (m_sectionMode != 0) {
      readCursor(a_x, a_y);

      m_textStale = true;
    }
  }

  /**
   * @brief See Viewer::wheel().
   * @param[in] a_x     Column.
   * @param[in] a_y     Row.
   * @param[in] a_steps Steps rolled.
   * @param[in] a_mods  The modifiers.
   */
  void
  wheel(const float a_x, const float a_y, const int a_steps, const Modifiers a_mods)
  {
    // With Ctrl held the wheel moves the section plane (sectionStep()), in coarse steps, or fine ones with Shift too;
    // otherwise it zooms. A sideways scroll (y = 0) does neither.
    if (a_steps != 0) {
      // Ctrl, Shift and the wheel, while exploded and with no section plane (which takes them for its fine steps): the
      // regions farther apart (rolled up) or closer, by 0.05 a step.
      if (a_mods.m_ctrl && a_mods.m_shift && exploding() && m_sectionMode == 0) {
        setExplode(std::round((m_explode + T(0.05) * T(a_steps)) * T(100)) / T(100));

        m_changed = true;

        return;
      }

      // Alt and the wheel: the near clip away from the eye (rolled up, as the wheel zooms in) or back, by a fiftieth
      // of the camera's distance to its target a step (outside the slice view, which has none).
      if (a_mods.m_alt && !m_slicing) {
        m_camera.m_nearClip = steppedNearClip(m_camera.m_nearClip, m_camera.m_distance, T(0.02), a_steps);

        endStepping(false);

        m_changed = true;

        return;
      }

      // Shift and the wheel step through the surfaces under the cursor; with Ctrl too and a section plane on, the
      // wheel steps the plane finely instead (below).
      if (a_mods.m_shift && !(a_mods.m_ctrl && m_sectionMode != 0)) {
        // Shift and the wheel step through the surfaces under the cursor: the first step picks the nearest,
        // rolling up steps deeper (into the scene, as the wheel zooms in), rolling down back towards the eye.
        // Each is picked in turn, and the primitives in front of it are seen through; for a mesh SDF, whose
        // primitives are its faces, only the faces under the cursor.

        if constexpr (hasRegionVisibility<S>) {
          highlightGroup(RegionSettings::None);
        }

        // Stepping picks one surface at a time: what was picked before is dropped first, so that the surfaces
        // are listed by their own keys.
        if (m_depthHits.empty()) {
          clearSelection();
        }

        Settings<T> frame = stageSettings(2);

        // The surfaces are listed as the user's settings show them, without those stepped past, the translucent
        // ones included (a view of regions): stepping onto one picks it.
        frame.m_hidden = m_settings.m_hidden;

        if constexpr (hasRegionVisibility<S>) {
          frame.m_regions.clearSeenThrough();
          frame.m_regions.m_numSelected = 0U;
        }

        const T column = T(a_x);
        const T row    = T(a_y);

        if (m_depthHits.empty()) {
          m_depthIndex = 0;

          // Exploded, the surfaces as seen, each moved back to where its region is.
          bool stepped = false;

          if constexpr (hasRegionVisibility<S>) {
            if (exploding()) {
              const ViewerDetail::ExplodedView<S> drawn(
                m_shape.withSettings(frame.m_regions), *m_explodeBoxes, m_explode);

              m_depthHits = Renderer<T>(frame).pickAll(drawn, m_camera, column, row);
              stepped     = true;

              for (HitT<T>& h : m_depthHits) {
                h = toReal(frame, h);
              }
            }
          }

          if (!stepped) {
            m_depthHits = Renderer<T>(frame).pickAll(m_shape, m_camera, column, row);
          }
        }
        else if (a_steps > 0 && m_depthIndex + 1 < m_depthHits.size()) {
          m_depthIndex++;
        }
        else if (a_steps < 0 && m_depthIndex > 0) {
          m_depthIndex--;
        }

        m_depthHidden.clear();

        if (!m_depthHits.empty()) {
          m_pick   = m_depthHits[m_depthIndex];
          m_picked = true;

          m_settings.m_highlightPrimitive = primitivesAreFaces<S> ? Settings<T>::AllPrimitives : m_pick.m_primitive;
          m_settings.m_highlightCount     = 1U;

          for (std::size_t i = 0; i < m_depthIndex; i++) {
            const uint32_t id = m_depthHits[i].m_primitive;

            if (id != m_pick.m_primitive &&
                std::find(m_depthHidden.begin(), m_depthHidden.end(), id) == m_depthHidden.end()) {
              m_depthHidden.push_back(id);
            }
          }
        }
      }
      else if (a_mods.m_ctrl && m_sectionMode != 0) {
        m_sectionOffset += awayFromEye() * sectionStep((a_mods.m_shift) ? T(0.005) : T(0.02)) * T(a_steps);
      }
      else if (m_slicing) {
        // In the slice view the wheel moves the plane through the object, in coarse steps.
        m_sectionOffset += awayFromEye() * sectionStep(T(0.02)) * T(a_steps);
      }
      else {
        // The wheel zooms towards what is under the cursor: the camera is scaled about the point there, so that
        // the eye moves along the ray through the cursor by a tenth of its distance to the point, the target
        // with it, and the point stays under the cursor. The target comes closer to what is looked at, so that
        // orbiting and panning work around it. Over the background, the eye zooms towards the target.
        const T factor = (a_steps > 0) ? T(0.9) : T(1) / T(0.9);

        const Settings<T> frame  = stageSettings(2);
        const T           column = T(a_x);
        const T           row    = T(a_y);
        const HitT<T>     hit    = pickShown(frame, column, row);

        if (hit.hit() && std::isfinite(hit.m_point[0]) && std::isfinite(hit.m_point[1]) &&
            std::isfinite(hit.m_point[2])) {
          m_camera.m_target = hit.m_point + factor * (m_camera.m_target - hit.m_point);
        }

        m_camera.m_distance *= factor;

        endStepping(false);
      }

      m_changed = true;
    }

    return;
  }

  /**
   * @brief See Viewer::key().
   * @param[in] a_key  The key.
   * @param[in] a_mods The modifiers.
   */
  void
  key(const Key a_key, const Modifiers a_mods)
  {
    m_textStale = true;

    // While a question is answered, keys type the answer: Enter gives it, Escape cancels, Backspace erases.
    if (!m_question.empty()) {
      const bool give = a_key == Key::Enter || a_key == Key::Escape;

      if (give && m_namingFaces) {
        // The part's name for the faces picked: written by the program (whose files' change reloads the model), or
        // why not.
        const std::string given = (a_key == Key::Escape) ? std::string() : m_answer;

        m_namingFaces = false;

        m_question.clear();
        m_answer.clear();

        if (!given.empty()) {
          const std::string why = m_hooks.m_faceParts(m_faceLeaf, pickedFaces(), given);

          say(why.empty() ? "the picked faces are part " + given + " now" : why);
        }
      }
      else if (give) {
        m_question = m_hooks.m_named ? m_hooks.m_named(a_key == Key::Escape ? std::string() : m_answer) : std::string();

        m_answer.clear();
      }
      else if (a_key == Key::Backspace && !m_answer.empty()) {
        m_answer.pop_back();
      }

      return;
    }

    // Ctrl + Z and Ctrl + Y undo and redo what a program writing the edits wrote.
    if ((m_hooks.m_undo || m_hooks.m_redo) && a_mods.m_ctrl && (a_key == Key::Z || a_key == Key::Y)) {
      const bool  undo = a_key == Key::Z;
      const auto& act  = undo ? m_hooks.m_undo : m_hooks.m_redo;

      if (act && !act()) {
        m_titleNote = undo ? "nothing to undo" : "nothing to redo";
      }

      return;
    }

    // While the exploded view's factor or a surface group's name is typed, keys type it: Enter keeps it, Escape
    // cancels, Backspace erases.
    if (m_typingExplode) {
      if (a_key == Key::Enter || a_key == Key::Escape) {
        finishTypingExplode(a_key != Key::Escape);

        m_changed = true;
      }
      else if (a_key == Key::Backspace && !m_explodeText.empty()) {
        m_explodeText.pop_back();
      }

      return;
    }

    if (m_renaming != SurfaceGroups::None) {
      if (a_key == Key::Enter || a_key == Key::Escape) {
        finishRename(a_key != Key::Escape);
      }
      else if (a_key == Key::Backspace && !m_renameText.empty()) {
        m_renameText.pop_back();
      }

      return;
    }

    // A key that changes nothing (H, C) keeps what earlier events in this pass changed, rather than clearing it.
    const bool wasChanged = m_changed;

    m_changed = true;

    switch (a_key) {
    case Key::Escape:
    case Key::Q: {
      m_running = false;

      break;
    }
    case Key::S: {
      m_settings.m_shadows = !m_settings.m_shadows;

      break;
    }
    case Key::A: {
      m_settings.m_occlusion = !m_settings.m_occlusion;

      break;
    }
    case Key::U: {
      // Drawn over the image: nothing to render again.
      m_axisPlanes = (m_axisPlanes + 1) % 3;
      m_changed    = m_pending;

      m_textStale = true;

      break;
    }
    case Key::F: {
      // Ctrl + F: picking faces, off, a fill, a brush, in turn; only with a program's hooks that read meshes.
      if (a_mods.m_ctrl) {
        if (!hasRegionVisibility<S> || !m_hooks.m_meshFaces || !m_hooks.m_faceParts) {
          say("faces are picked in a program that reads the meshes (ebgstudio)");

          m_changed = wasChanged;

          break;
        }

        m_faceTool = (m_faceTool == FaceTool::Off)    ? FaceTool::Fill
                     : (m_faceTool == FaceTool::Fill) ? FaceTool::Brush
                                                      : FaceTool::Off;

        if (m_faceTool == FaceTool::Off) {
          clearFaces();
        }
        else {
          // The faces picked are the selection's only entry while picking faces.
          if (m_faceTool == FaceTool::Fill) {
            clearSelection();
          }

          say(faceToolText());
        }

        break;
      }

      m_settings.m_floor = !m_settings.m_floor;

      break;
    }
    case Key::P: {
      m_settings.m_colorBy = (m_settings.m_colorBy == ColorBy::Normal)    ? ColorBy::Uniform
                             : (m_settings.m_colorBy == ColorBy::Uniform) ? ColorBy::Primitive
                                                                          : ColorBy::Normal;

      break;
    }
    case Key::O: {
      m_camera.m_orthographic = !m_camera.m_orthographic;

      break;
    }
    case Key::Z: {
      // The slice view, or back to the view before it. Without a plane, it cuts across x first.
      if (m_slicing) {
        leaveSlice();

        break;
      }

      if (m_sectionMode == 0) {
        m_sectionMode   = 2;
        m_sectionOffset = T(0);
      }

      m_beforeSlice    = m_camera;
      m_pivotSet       = false;
      m_sliceFloor     = m_settings.m_floor;
      m_sliceShadows   = m_settings.m_shadows;
      m_sliceOcclusion = m_settings.m_occlusion;
      m_sliceSheet     = m_settings.m_sheetOpacity;
      m_sliceOutside   = m_settings.m_sectionFillOutside;

      // Only the plane: opaque where it lies outside the shape too (a view of regions filled there by what each
      // point is in), so that nothing behind it shows, and no near clip, which could only hide it (leaving gives
      // the near clip back).
      m_settings.m_floor              = false;
      m_settings.m_shadows            = false;
      m_settings.m_occlusion          = false;
      m_settings.m_sheetOpacity       = T(1);
      m_settings.m_sectionFillOutside = true;
      m_camera.m_target               = m_center;
      m_camera.m_nearClip             = T(0);
      m_slicing                       = true;

      aimAtSlice();

      break;
    }
    case Key::Digit1:
    case Key::Digit2:
    case Key::Digit3: {
      // Front, right and top: the yaw and pitch of Camera::fit()'s views, the target and distance kept. Pressed again
      // while the camera is there, the opposite view: back, left, bottom.
      const View view = (a_key == Key::Digit1) ? View::Front : (a_key == Key::Digit2) ? View::Right : View::Top;

      const T yaw   = (view == View::Right) ? T(90) : T(0);
      const T pitch = (view == View::Top) ? T(90) : T(0);

      // The yaw's difference from the view's, in [0, 360).
      const T    turned = std::fmod(std::fmod(m_camera.m_yaw - yaw, T(360)) + T(360), T(360));
      const bool there  = std::abs(m_camera.m_pitch - pitch) < T(1e-3) &&
                         (view == View::Top || Math::min(turned, T(360) - turned) < T(1e-3));

      if (there) {
        m_camera.m_yaw   = (view == View::Top) ? yaw : yaw + T(180);
        m_camera.m_pitch = -pitch;
      }
      else {
        m_camera.m_yaw   = yaw;
        m_camera.m_pitch = pitch;
      }

      m_pivotSet = false;

      break;
    }
    case Key::Period: {
      // The pivot: a drag orbits about the point of the surface under the cursor, the view kept as it is; over the
      // background, about the camera's target again.
      const HitT<T> hit = pickShown(stageSettings(2), T(m_lastX), T(m_lastY));

      if (hit.hit() && std::isfinite(hit.m_point[0]) && std::isfinite(hit.m_point[1]) &&
          std::isfinite(hit.m_point[2])) {
        setPivot(hit.m_point);

        say("pivot at " + pointText(m_pivot));
      }
      else {
        resetPivot();

        say("pivot at the camera's target");
      }

      break;
    }
    case Key::B: {
      // A floor turned off with F stays off; a look without one (gradient) says nothing of what F wants.
      const uint8_t from        = currentLook();
      const bool    floorWanted = m_settings.m_floor || from == uint8_t(Look::Gradient);

      // B steps forward through the looks, Shift and B back, from the look the settings have now.
      const unsigned step = (a_mods.m_shift) ? NumLooks - 1U : 1U;

      m_look = uint8_t((from + step) % NumLooks);

      setLook(m_settings, Look(m_look));

      m_settings.m_floor = m_settings.m_floor && floorWanted;

      break;
    }
    case Key::Plus:
    case Key::Minus: {
      // A narrower view (plus) shows less, larger; on a keyboard without a plus key, = does.
      const bool narrower = a_key != Key::Minus;

      // With Ctrl held, while exploded: the regions farther apart (plus) or closer, by 0.1, with Shift by 0.01.
      if (a_mods.m_ctrl && exploding()) {
        const T step = (a_mods.m_shift) ? T(0.01) : T(0.1);

        setExplode(std::round((m_explode + (narrower ? step : -step)) * T(100)) / T(100));

        break;
      }

      m_camera.m_fieldOfView = Math::clamp(m_camera.m_fieldOfView + (narrower ? T(-5) : T(5)), T(10), T(120));

      break;
    }
    case Key::I: {
      // Off, as the settings give them (skipped when they set no spacing), then every 1/20, 1/50 or 1/100 of the
      // view's height, following it.
      m_isoMode = (m_isoMode + 1) % 5;
      m_isoMode = (m_isoMode == 1 && m_givenIso <= T(0)) ? 2 : m_isoMode;

      m_settings.m_isoSpacing = isoSpacing();

      break;
    }
    case Key::W: {
      // The full frame at the frame's size, rendered now, as a PPM image in the working directory, under the next name
      // not taken, so that an earlier run's images are kept.
      const auto taken = [](const std::string& a_name) { return std::ifstream(a_name, std::ios::binary).is_open(); };

      std::string file = "ebgeometry-view-" + std::to_string(++m_saved) + ".ppm";

      while (taken(file)) {
        file = "ebgeometry-view-" + std::to_string(++m_saved) + ".ppm";
      }

      (void)saveImage(file);

      m_changed = wasChanged;

      break;
    }
    case Key::Tab: {
      const std::size_t count = m_menus.size();

      m_menu      = (a_mods.m_shift) ? (m_menu + count - 1) % count : (m_menu + 1) % count;
      m_overlayOn = true;
      m_changed   = m_pending;

      m_textStale = true;

      break;
    }
    case Key::F1:
    case Key::F2:
    case Key::F3:
    case Key::F4:
    case Key::F5:
    case Key::F6: {
      const std::size_t count = m_menus.size();

      m_menu      = Math::min(static_cast<std::size_t>(static_cast<int>(a_key) - static_cast<int>(Key::F1)), count - 1);
      m_overlayOn = true;
      m_changed   = m_pending;

      m_textStale = true;

      break;
    }
    case Key::H: {
      m_overlayOn = !m_overlayOn;
      m_changed   = m_pending;

      m_textStale = true;

      break;
    }
    case Key::D: {
      m_details = !m_details;
      m_changed = wasChanged;

      m_textStale = true;

      break;
    }
    case Key::C: {
      // The view as C++, to paste into a program: the camera, and the settings of the full frame.
      // The settings as the program gave them, but for what the window changed; not the viewer's own.
      Settings<T> shown = stageSettings(2);

      shown.m_recordPrimitives = m_given.m_recordPrimitives;

      std::string code = "the current view, as C++:\n" + toCode(m_camera, shown);

      if (m_hooks.m_viewText) {
        const std::string text = m_hooks.m_viewText(m_camera, shown);

        if (!text.empty()) {
          code += text + "\n";
        }
      }

      // The setup built by clicking, to paste into the program.
      if constexpr (hasRegionVisibility<S>) {
        const DomainSetup& setup = m_edited;

        if (setup.getNumSurfaceGroups() > 0U) {
          if (m_names.getNumDomains() > 0U) {
            code += "// The surface groups of the domain \"" + m_names.domainName(m_names.getActiveDomain()) + "\"\n";
          }

          code += "DomainSetup setup;\n";

          // The subdomains first, so that the setup builds the same domain (Domain(pool, tape, setup)).
          for (uint32_t d = 0; d < setup.getNumSubdomains(); d++) {
            std::string regions;

            for (const uint32_t r : setup.getRegions(d)) {
              regions += (regions.empty() ? "" : ", ") + std::to_string(r);
            }

            code += "(void)setup.addSubdomain({" + regions + "}); // " + m_names.subdomain(d) + "\n";
          }

          for (uint32_t g = 0; g < setup.getNumSurfaceGroups(); g++) {
            code += "const uint32_t group" + std::to_string(g) + " = setup.addSurfaceGroup(); // " +
                    m_names.surfaceGroup(g) + "\n";
          }

          for (uint32_t i = 0; i < setup.getNumSelectors(); i++) {
            code += "setup.add(group" + std::to_string(setup.getSurfaceGroupOfSelector(i)) + ", " +
                    selectorCode(setup.getSelector(i)) + "); // " + selectorName(setup.getSelector(i)) + "\n";
          }
        }
      }

      say(code);

      m_changed = wasChanged;

      break;
    }
    case Key::X: {
      // X turns the plane on across x, then steps it to y, z and x again; Ctrl and X turn it off; Shift and X
      // make the cut face and the plane's fill see-through (the shape's surfaces behind them show), or give them
      // back. With the removed side drawn (N), that side covers the cut: Shift and X make it opaque where N draws
      // it ghosted and ghosted where N draws it solid, until the next N.
      if (a_mods.m_shift && m_sectionMode != 0 && m_sectionGhost) {
        m_sectionSwap = !m_sectionSwap;

        break;
      }

      if (a_mods.m_shift) {
        const bool opaque = m_settings.m_cutOpacity >= T(1);

        m_settings.m_cutOpacity  = opaque ? T(0.5) : T(1);
        m_settings.m_sectionFill = opaque ? Math::min(m_givenFill, T(0.5)) : m_givenFill;

        break;
      }

      if (a_mods.m_ctrl) {
        m_sectionMode = 0;
      }
      else {
        // The plane shows what it showed last: the visible regions' at first, a domain's after E.
        m_sectionMode = (m_sectionMode < 2) ? 2 : 2 + (m_sectionMode - 1) % 3;
      }

      m_sectionOffset = T(0);

      break;
    }
    case Key::N: {
      // Shift and N: the clean cutaway, as a CAD section shows it, or back to the settings before it. The plane
      // is turned on (across x, if it was off), the removed side is left out, and the plane draws neither the
      // sheet nor lines of equal distance nor a domain's functions: only the opaque cut face, filled by what it
      // cuts (a view of regions: the material of each region), with its contour.
      if (a_mods.m_shift) {
        RegionSettings& regions = m_settings.m_regions;

        // Back to the settings before it, whatever was changed since (the plane turned off included).
        if (m_cutaway) {
          m_sectionMode                   = m_beforeCutaway.m_sectionMode;
          m_sectionOffset                 = m_beforeCutaway.m_sectionOffset;
          m_sectionGhost                  = m_beforeCutaway.m_sectionGhost;
          m_sectionSolid                  = m_beforeCutaway.m_sectionSolid;
          m_sectionSwap                   = m_beforeCutaway.m_sectionSwap;
          m_isoMode                       = m_beforeCutaway.m_isoMode;
          m_settings.m_sheetOpacity       = m_beforeCutaway.m_sheetOpacity;
          m_settings.m_cutOpacity         = m_beforeCutaway.m_cutOpacity;
          m_settings.m_sectionFill        = m_beforeCutaway.m_sectionFill;
          m_settings.m_sectionFillOutside = m_beforeCutaway.m_sectionFillOutside;
          regions.m_sectionDomain         = m_beforeCutaway.m_sectionDomain;
          regions.m_sectionRegions        = m_beforeCutaway.m_sectionRegions;
          m_cutaway                       = false;

          break;
        }

        m_beforeCutaway = Cutaway{m_sectionMode,
                                  m_sectionOffset,
                                  m_sectionGhost,
                                  m_sectionSolid,
                                  m_sectionSwap,
                                  m_isoMode,
                                  m_settings.m_sheetOpacity,
                                  m_settings.m_cutOpacity,
                                  m_settings.m_sectionFill,
                                  m_settings.m_sectionFillOutside,
                                  regions.m_sectionDomain,
                                  regions.m_sectionRegions};

        if (m_sectionMode == 0) {
          m_sectionMode   = 2;
          m_sectionOffset = T(0);
        }

        m_sectionGhost                  = false;
        m_sectionSolid                  = false;
        m_sectionSwap                   = false;
        m_isoMode                       = 0;
        m_settings.m_sheetOpacity       = T(0);
        m_settings.m_cutOpacity         = T(1);
        m_settings.m_sectionFill        = T(1);
        m_settings.m_sectionFillOutside = false;
        regions.m_sectionDomain         = false;
        regions.m_sectionRegions        = 0U;
        m_cutaway                       = true;

        break;
      }

      // Five in turn: this side kept, the other kept, each with the other side ghosted (drawn translucent), then
      // both sides solid (the removed side drawn opaque: the plane shows only outside the shape). The plane stays
      // where it is: its offset is along the normal, which turns around. Shift and X's swap of the removed
      // side's opacity ends here.
      m_sectionSwap = false;

      if (m_sectionGhost && m_sectionFlip && !m_sectionSolid) {
        m_sectionSolid = true;
      }
      else {
        m_sectionGhost  = !m_sectionSolid && (m_sectionGhost != m_sectionFlip);
        m_sectionSolid  = false;
        m_sectionFlip   = !m_sectionFlip;
        m_sectionOffset = -m_sectionOffset;
      }

      break;
    }
    case Key::Up:
    case Key::Down: {
      // The light: stronger or weaker, or with Shift held, its highlights, both in steps of 0.05, kept on them so
      // that repeated steps do not drift. With Ctrl held, more or fewer rays per pixel, 1 x 1 to 8 x 8 (on the
      // arrows rather than on keys some layouts reach only through AltGr).
      const T step = (a_key == Key::Up) ? T(1) : T(-1);

      // In the slice view, the arrows move the plane through the object, as the wheel does; with Shift, in fine
      // steps.
      if (m_slicing && !a_mods.m_ctrl) {
        m_sectionOffset += awayFromEye() * step * sectionStep((a_mods.m_shift) ? T(0.005) : T(0.02));

        break;
      }

      if (a_mods.m_ctrl) {
        m_settings.m_supersampling = (step > T(0)) ? Math::min(m_settings.m_supersampling + 1U, 8U)
                                                   : Math::max(m_settings.m_supersampling, 2U) - 1U;
      }
      else if (a_mods.m_shift) {
        m_settings.m_specular = Math::clamp((std::round(m_settings.m_specular * T(20)) + step) / T(20), T(0), T(1.5));
      }
      else {
        m_settings.m_lightIntensity =
          Math::clamp((std::round(m_settings.m_lightIntensity * T(20)) + step) / T(20), T(0), T(3));
      }

      break;
    }
    case Key::Left:
    case Key::Right: {
      // The ambient light: more or less, in steps of 0.05 as the light's; with Ctrl held, the fill light, in the
      // same steps; or with Shift held, the highlights tighter or broader (the specular exponent).
      const bool more = a_key == Key::Right;

      if (a_mods.m_ctrl) {
        const T steps = std::round(m_settings.m_fillIntensity * T(20)) + (more ? T(1) : T(-1));

        m_settings.m_fillIntensity = Math::clamp(steps / T(20), T(0), T(1.5));
      }
      else if (a_mods.m_shift) {
        m_settings.m_shininess =
          Math::clamp(more ? m_settings.m_shininess * T(1.5) : m_settings.m_shininess / T(1.5), T(2), T(512));
      }
      else {
        const T steps = std::round(m_settings.m_ambient * T(20)) + (more ? T(1) : T(-1));

        m_settings.m_ambient = Math::clamp(steps / T(20), T(0), T(1.5));
      }

      break;
    }
    case Key::Home:
    case Key::End: {
      // The near clip, to see through what is in front without moving the camera: Home pushes it away from the
      // eye, End brings it back, in steps of a twentieth of the camera's distance to its target (a hundredth with
      // Shift held); with Ctrl held, either takes it away. The slice view, which shows only the plane, has none.
      if (m_slicing) {
        m_changed = wasChanged;

        break;
      }

      if (a_mods.m_ctrl) {
        m_camera.m_nearClip = T(0);
      }
      else {
        const T fraction = (a_mods.m_shift) ? T(0.01) : T(0.05);
        m_camera.m_nearClip =
          steppedNearClip(m_camera.m_nearClip, m_camera.m_distance, fraction, (a_key == Key::Home) ? 1 : -1);
      }

      // What Shift and the wheel stepped through was found from the old near clip.
      endStepping(false);

      break;
    }
    case Key::PageUp:
    case Key::PageDown: {
      // The section plane, in coarse steps: Page Up away from the eye.
      m_sectionOffset += awayFromEye() * ((a_key == Key::PageUp) ? T(1) : T(-1)) * sectionStep(T(0.02));

      break;
    }
    case Key::G: {
      m_onDevice = !m_onDevice && m_hasDevice && GPU::deviceAvailable();

      break;
    }
    case Key::M: {
      // M steps forward through the views, Shift and M back: shaded, x-ray, the two costs, then the depth.
      constexpr ViewMode cycle[] = {
        ViewMode::Shaded, ViewMode::XRay, ViewMode::CostHit, ViewMode::CostCrossing, ViewMode::Depth};
      constexpr int count = 5;

      int at = 0;

      for (int i = 0; i < count; i++) {
        at = (cycle[i] == m_settings.m_viewMode) ? i : at;
      }

      const int step = (a_mods.m_shift) ? count - 1 : 1;

      m_settings.m_viewMode = cycle[(at + step) % count];

      break;
    }
    case Key::BracketLeft:
    case Key::BracketRight: {
      // Picking faces: ] and [ widen or narrow the fill's crease angle (by 5 degrees, 1 to 90) or the brush.
      if (m_faceTool != FaceTool::Off) {
        const bool wider = a_key == Key::BracketRight;

        if (m_faceTool == FaceTool::Fill) {
          m_creaseAngle = Math::clamp(m_creaseAngle + (wider ? T(5) : T(-5)), T(1), T(90));
        }
        else {
          m_brushFraction = Math::clamp(m_brushFraction * (wider ? T(1.25) : T(0.8)), T(0.001), T(0.5));
        }

        say(faceToolText());

        m_changed = wasChanged;

        break;
      }

      // ] steps the last pick out to the level above, [ back in.
      if (!stepLevel(a_key == Key::BracketRight)) {
        m_changed = wasChanged;
      }

      break;
    }
    case Key::L: {
      if constexpr (hasRegionVisibility<S>) {
        RegionSettings& regions = m_settings.m_regions;

        regions.m_only =
          (regions.m_only == RegionSettings::None && m_picked) ? m_pick.m_primitive : RegionSettings::None;
      }
      else {
        m_changed = wasChanged;
      }

      break;
    }
    case Key::Enter:
    case Key::Backspace: {
      // Picking faces: Enter asks the name of the part the faces picked become.
      if (m_faceTool != FaceTool::Off && a_key != Key::Backspace) {
        const size_t count = pickedFaces().size();

        if (count > 0U) {
          m_namingFaces = true;
          m_question    = "Name the part of the " + std::to_string(count) + " faces picked";

          m_answer.clear();
        }

        m_changed = wasChanged;

        break;
      }

      // The panel's buttons for the picked piece, as keys.
      const PanelAction action = (a_key == Key::Backspace) ? PanelAction::RemovePiece
                                 : (a_mods.m_ctrl)         ? PanelAction::AddInterface
                                 : (a_mods.m_shift)        ? PanelAction::AddSurface
                                                           : PanelAction::AddPicked;

      if (!editPicked(action)) {
        m_changed = wasChanged;
      }

      break;
    }
    case Key::Delete: {
      // Delete the current surface group (and its selectors).
      if constexpr (hasRegionVisibility<S>) {
        deleteGroup(m_currentGroup);
      }
      else {
        m_changed = wasChanged;
      }

      break;
    }
    case Key::J: {
      if constexpr (hasRegionVisibility<S>) {
        DomainSetup& setup = m_edited;

        if (m_currentGroup + 1U < setup.getNumSurfaceGroups()) {
          m_currentGroup++;
        }
        else {
          m_currentGroup = setup.addSurfaceGroup();
        }
      }
      else {
        m_changed = wasChanged;
      }

      break;
    }
    case Key::K: {
      if constexpr (hasRegionVisibility<S>) {
        // Group only with surface groups to color by.
        const int count = (m_edited.getNumSurfaceGroups() > 0U) ? 7 : 6;

        m_settings.m_regions.setColoring(
          static_cast<RegionColoring>((static_cast<int>(m_settings.m_regions.m_coloring) + 1) % count));

        m_settings.m_colorBy = ColorBy::Primitive;

        applyColors();
        rekeyPick();
      }
      else {
        m_changed = wasChanged;
      }

      break;
    }
    case Key::E: {
      // Ctrl and E: the exploded view of a view of regions on, at the last factor (0.5 at first), or off.
      if (a_mods.m_ctrl) {
        setExplode(exploding() ? T(0) : m_explodeLast);

        break;
      }

      // Shift and E draw lines where the domain or subdomain shown does not compute, or stop.
      if (a_mods.m_shift) {
        m_settings.m_isoSecondary = !m_settings.m_isoSecondary;

        break;
      }

      // The section plane shows, in turn: the whole active domain (each point its own subdomain's function, so
      // that every subdomain's lines show at once), each subdomain's function alone, what a cut-cell code cuts
      // for it, and the visible regions' again (the plane turned on across x if it was off).
      if constexpr (hasRegionVisibility<S>) {
        RegionSettings& regions = m_settings.m_regions;

        // With no domain registered, only the visible regions' field.
        const bool     any   = m_names.getNumDomains() > 0U;
        const uint32_t count = any ? m_names.getDomain(m_names.getActiveDomain()).getNumSubdomains() : 0U;

        // The step now: 0 the visible regions, 1 the domain, 2 + d subdomain d.
        uint32_t now = regions.m_sectionDomain ? 1U : 0U;

        for (uint32_t d = 0; d < count; d++) {
          if (regions.m_sectionRegions != 0U && subdomainAllRegions(d) == regions.m_sectionRegions) {
            now = 2U + d;
          }
        }

        const uint32_t next = (count == 0U) ? 0U : (now + 1U) % (count + 2U);

        regions.m_sectionDomain  = next == 1U;
        regions.m_sectionRegions = (next >= 2U) ? subdomainAllRegions(next - 2U) : uint64_t(0);

        sectionSubdomains();

        if ((regions.m_sectionDomain || regions.m_sectionRegions != 0U) && m_sectionMode == 0) {
          m_sectionMode   = 2;
          m_sectionOffset = T(0);
        }
      }
      else {
        m_changed = wasChanged;
      }

      break;
    }
    case Key::V: {
      if constexpr (hasRegionVisibility<S>) {
        RegionSettings& regions = m_settings.m_regions;

        if (a_mods.m_ctrl) {
          m_soloRegion     = 0;
          regions.m_hidden = 0U;
        }
        else if (a_mods.m_shift) {
          // The picked key is a region's when coloring by region.
          if (m_picked && regions.m_coloring == RegionColoring::Region &&
              m_pick.m_primitive < m_shape.getNumRegions()) {
            regions.setVisible(m_pick.m_primitive, false);

            m_picked = false;

            clearSelection();
          }
        }
        else {
          // One region at a time, among those a 64-bit mask can show alone.
          m_soloRegion = (m_soloRegion + 1U < Math::min(m_shape.getNumRegions(), 64U)) ? m_soloRegion + 1U : 0U;

          if (m_soloRegion == 0U) {
            regions.m_hidden = 0U;
          }
          else {
            regions.showOnly(m_soloRegion);
          }
        }
      }
      else {
        m_changed = wasChanged;
      }

      break;
    }
    case Key::Y: {
      // Peel the frame: Y shows the next surface along every camera ray, Shift and Y the one before.
      if (a_mods.m_shift) {
        m_settings.m_peel = (m_settings.m_peel > 0U) ? m_settings.m_peel - 1U : 0U;
      }
      else if (m_settings.m_peel + 1U < Renderer<T>::MaxCrossings) {
        m_settings.m_peel++;
      }

      break;
    }
    case Key::T: {
      // A shape with regions sees through in itself, so that a surface between a region seen through and another
      // shows as the other's (see RegionView::withSeenThrough()).
      if constexpr (hasRegionVisibility<S>) {
        RegionSettings& regions = m_settings.m_regions;

        if (a_mods.m_shift) {
          regions.clearSeenThrough();
        }
        else if (m_picked) {
          const bool through = !regions.isSeenThrough(m_pick.m_primitive);

          regions.setSeenThrough(m_pick.m_primitive, through);

          // At most RegionSettings::MaxSeenThrough keys: past them, nothing changes, and the pick stays.
          if (through && !regions.isSeenThrough(m_pick.m_primitive)) {
            say("at most " + std::to_string(RegionSettings::MaxSeenThrough) +
                " surfaces can be seen through; Shift + T shows them all");
          }
          else {
            // What is seen through is no longer picked (nor anything picked with it).
            m_picked = false;

            clearSelection();
          }
        }
        else {
          m_changed = wasChanged;
        }

        break;
      }

      // Shift and T make every surface opaque again; T alone toggles the picked surface.
      if (a_mods.m_shift) {
        for (uint32_t i = 0; i < Settings<T>::HiddenPrimitives; i++) {
          m_settings.m_hidden[i] = Settings<T>::NoPrimitive;
        }
      }
      else if (m_picked) {
        const uint32_t id = m_pick.m_primitive;

        uint32_t* slot = nullptr;
        bool      was  = false;

        for (uint32_t i = 0; i < Settings<T>::HiddenPrimitives; i++) {
          if (m_settings.m_hidden[i] == id) {
            m_settings.m_hidden[i] = Settings<T>::NoPrimitive;
            was                    = true;
          }
          else if (slot == nullptr && m_settings.m_hidden[i] == Settings<T>::NoPrimitive) {
            slot = &m_settings.m_hidden[i];
          }
        }

        if (!was && slot == nullptr) {
          say("at most " + std::to_string(Settings<T>::HiddenPrimitives) +
              " surfaces can be seen through; Shift + T shows them all");
        }
        else if (!was) {
          *slot = id;

          // What is seen through is no longer picked.
          m_picked                        = false;
          m_settings.m_highlightPrimitive = Settings<T>::NoPrimitive;
        }
      }
      else {
        m_changed = wasChanged;
      }

      break;
    }
    case Key::R: {
      // The camera, the light and the picked surfaces, as the window opened with them (out of the slice view).
      leaveSlice();

      m_camera                        = m_home;
      m_pivotSet                      = false;
      m_settings.m_light              = m_given.m_light;
      m_settings.m_lightIntensity     = m_given.m_lightIntensity;
      m_settings.m_ambient            = m_given.m_ambient;
      m_settings.m_fillIntensity      = m_given.m_fillIntensity;
      m_settings.m_hidden             = m_given.m_hidden;
      m_settings.m_volumePrimitive    = m_given.m_volumePrimitive;
      m_settings.m_peel               = m_given.m_peel;
      m_explode                       = T(0);
      m_settings.m_highlightPrimitive = m_given.m_highlightPrimitive;
      m_settings.m_highlightCount     = m_given.m_highlightCount;
      m_picked                        = false;

      if (m_typingExplode) {
        finishTypingExplode(false);
      }

      m_selection.clear();
      m_depthHits.clear();
      m_depthHidden.clear();

      // A view of regions shows every region again, none alone and none seen through (its coloring and surface groups
      // stay).
      if constexpr (hasRegionVisibility<S>) {
        m_settings.m_regions.m_hidden = m_given.m_regions.m_hidden;
        m_settings.m_regions.m_only   = m_given.m_regions.m_only;

        m_settings.m_regions.m_highlightGroup   = RegionSettings::None;
        m_settings.m_regions.m_highlightRegions = 0U;
        m_settings.m_regions.m_numSelected      = 0U;
        m_settings.m_regions.m_sectionRegions   = 0U;
        m_settings.m_regions.m_sectionDomain    = false;
        m_settings.m_regions.m_hiddenGroups     = m_given.m_regions.m_hiddenGroups;
        m_settings.m_regions.m_throughGroups    = m_given.m_regions.m_throughGroups;
        m_settings.m_regions.m_throughRegions   = m_given.m_regions.m_throughRegions;

        for (uint32_t i = 0; i < RegionSettings::MaxSeenThrough; i++) {
          m_settings.m_regions.m_through[i] = m_given.m_regions.m_through[i];
        }

        m_soloRegion = 0;
      }

      break;
    }
    default: {
      m_changed = wasChanged;

      break;
    }
    }
  }

  /**
   * @brief See Viewer::text().
   * @param[in] a_utf8 The text.
   */
  void
  text(const std::string& a_utf8)
  {
    // Printable characters only: up to 40 of an answer or a name, digits and a decimal point up to 12 of a factor.
    const auto append = [&a_utf8](std::string& a_to, const std::size_t a_most, const bool a_number) {
      for (const char c : a_utf8) {
        const bool fits = a_number ? ((c >= '0' && c <= '9') || c == '.') : (c >= 32 && c <= 126);

        if (fits && a_to.size() < a_most) {
          a_to += c;
        }
      }
    };

    if (!m_question.empty()) {
      append(m_answer, 40U, false);
    }
    else if (m_typingExplode) {
      append(m_explodeText, 12U, true);
    }
    else if (m_renaming != SurfaceGroups::None) {
      append(m_renameText, 40U, false);
    }

    m_textStale = true;
  }

  /**
   * @brief See Viewer::resize().
   * @param[in] a_width          Width.
   * @param[in] a_height         Height.
   * @param[in] a_pixelsPerPoint Frame pixels per unit of pointer motion.
   */
  void
  resize(const uint32_t a_width, const uint32_t a_height, const float a_pixelsPerPoint)
  {
    m_pixelsPerPoint = (a_pixelsPerPoint > 0.0F) ? a_pixelsPerPoint : 1.0F;

    if (a_width > 0U && a_height > 0U && (a_width != m_settings.m_width || a_height != m_settings.m_height)) {
      m_settings.m_width  = a_width;
      m_settings.m_height = a_height;

      m_changed = true;
    }
  }

  /**
   * @brief See Viewer::setSettings().
   * @param[in] a_settings The settings.
   */
  void
  setSettings(const Settings<T>& a_settings)
  {
    const bool recolor = a_settings.m_colorBy != m_settings.m_colorBy ||
                         a_settings.m_regions.m_coloring != m_settings.m_regions.m_coloring;

    Settings<T> settings = a_settings;

    settings.m_width                    = m_settings.m_width;
    settings.m_height                   = m_settings.m_height;
    settings.m_recordPrimitives         = true;
    settings.m_regions.m_surfaceGroups  = m_settings.m_regions.m_surfaceGroups;
    settings.m_regions.m_faceMask       = m_settings.m_regions.m_faceMask;
    settings.m_regions.m_numSelected    = m_settings.m_regions.m_numSelected;
    settings.m_regions.m_sectionDomain  = m_settings.m_regions.m_sectionDomain;
    settings.m_regions.m_sectionRegions = m_settings.m_regions.m_sectionRegions;

    for (uint32_t i = 0; i < RegionSettings::MaxSelected; i++) {
      settings.m_regions.m_selected[i] = m_settings.m_regions.m_selected[i];
    }

    m_settings = settings;

    if (recolor) {
      applyColors();
    }

    rekeyPick();

    m_changed = true;
  }

  /**
   * @brief See Viewer::setCamera().
   * @param[in] a_camera The camera.
   */
  void
  setCamera(const Camera<T>& a_camera)
  {
    m_camera   = a_camera;
    m_pivotSet = false;

    endStepping(false);

    m_changed = true;
  }

  /**
   * @brief See Viewer::act().
   * @param[in] a_action The action.
   * @param[in] a_index  Its index.
   */
  void
  act(const PanelAction a_action, const uint32_t a_index)
  {
    // A click anywhere keeps the name being typed.
    if (m_renaming != SurfaceGroups::None) {
      finishRename(true);
    }

    if constexpr (hasRegionVisibility<S>) {
      RegionSettings& regions = m_settings.m_regions;
      DomainSetup&    setup   = m_edited;

      switch (a_action) {
      case PanelAction::AddPicked:
      case PanelAction::AddPiece:
      case PanelAction::AddSurface:
      case PanelAction::AddInterface:
      case PanelAction::AddRegion:
      case PanelAction::RemovePiece: {
        (void)editPicked(a_action);

        break;
      }
      case PanelAction::Unpick: {
        if (a_index < m_selection.size()) {
          m_selection.erase(m_selection.begin() + std::ptrdiff_t(a_index));
        }

        m_picked = m_picked && !m_selection.empty();

        rekeyPick();

        break;
      }
      case PanelAction::MakeOpaque: {
        // Every key opaque and shown, every surface group shown; the regions keep their boxes.
        for (uint32_t i = 0; i < RegionSettings::MaxSeenThrough; i++) {
          regions.m_through[i] = RegionSettings::None;
        }

        regions.m_only          = RegionSettings::None;
        regions.m_throughGroups = 0U;
        regions.m_hiddenGroups  = 0U;

        rekeyPick();

        break;
      }
      case PanelAction::UnpickAll: {
        m_picked = false;

        clearSelection();

        break;
      }
      case PanelAction::PickNode: {
        // The node's level, found from the first of its surfaces whose levels hold it; the piece picked is that
        // surface, so that [ and ] step from the node as from a click on it. Nodes covering the same surfaces as
        // the node outside them are that node's level.
        const SurfaceInventory& surfaces = m_names.getInventory();

        // Picking by region has no levels to find the node among: what is picked stays.
        if (m_pickMode == PickMode::Region) {
          say("a node's surfaces are picked when picking surfaces, not regions");

          break;
        }

        std::vector<Picked> picked;

        for (uint32_t surface = 0; surface < surfaces.getNumSurfaces() && picked.empty(); surface++) {
          SurfaceRef<T> piece;

          piece.m_surface = surface;
          piece.m_leaf    = surfaces.getLeaf(surface);
          piece.m_part    = 0U;

          const std::vector<Level> levels = levelsOf(piece);

          for (uint32_t level = 1; level < levels.size() && picked.empty(); level++) {
            if (levels[level].m_level.m_node == a_index) {
              picked.push_back(Picked{piece, levels[level].m_selector, level, a_index});
            }
          }
        }

        // No point was clicked, so there is none to find the pick at again (rekeyPick()): the selection is what
        // is highlighted.
        m_picked    = false;
        m_selection = picked;

        say(picked.empty() ? std::string("that node has no surfaces of its own to pick")
                           : "picked " + levelWords(picked.back()));

        showHighlight();

        break;
      }
      case PanelAction::PickMode: {
        setPickMode((a_index == 1U) ? PickMode::Region : PickMode::Surface);

        break;
      }
      case PanelAction::ToggleRegion: {
        // The box cycles: shown, translucent (see Settings::m_seenThroughOpacity), off, shown again. A
        // region seen through by its key (T) is translucent too; turned off, its key is made opaque.
        const uint32_t k = a_index;

        if (!regions.isVisible(k, m_shape.getNumRegions())) {
          regions.setVisible(k, true);
        }
        else if (!regionSeenThrough(k)) {
          regions.setRegionSeenThrough(k, true);
        }
        else {
          const MaterialLabelId material = m_shape.getTape().getMaterialOf(k);

          regions.setRegionSeenThrough(k, false);

          if (regions.m_coloring == RegionColoring::Region) {
            regions.setSeenThrough(k, false);
          }
          else if (regions.m_coloring == RegionColoring::Material && !material.isNone()) {
            regions.setSeenThrough(material.value(), false);
          }

          regions.setVisible(k, false);
        }

        rekeyPick();

        break;
      }
      case PanelAction::CurrentGroup: {
        // A click makes a surface group current and highlights its surfaces; again, it stops.
        m_currentGroup = a_index;

        highlightGroup((regions.m_highlightGroup == a_index) ? RegionSettings::None : a_index);

        break;
      }
      case PanelAction::DeleteGroup: {
        deleteGroup(a_index);

        break;
      }
      case PanelAction::RemoveSelector: {
        setup.remove(setup.getSurfaceGroupOfSelector(a_index), setup.getSelector(a_index));

        rekeyPick();

        break;
      }
      case PanelAction::NewGroup: {
        m_currentGroup = setup.addSurfaceGroup();

        // A new surface group is named first.
        startRename(m_currentGroup);

        break;
      }
      case PanelAction::RenameGroup: {
        m_currentGroup = a_index;

        startRename(a_index);

        break;
      }
      case PanelAction::NextUnassigned:
      case PanelAction::PickPiece: {
        // The next found piece not wholly in a surface group after the last one picked from the pieces, or
        // the one clicked.
        std::size_t index = m_possible.size();

        if (a_action == PanelAction::PickPiece) {
          index = a_index;
        }
        else {
          const std::vector<PieceCoverage>& covered = coverages();

          for (std::size_t step = 1; step <= m_possible.size(); step++) {
            const std::size_t i = (m_pieceIndex + step) % m_possible.size();

            if (relevant(i) && covered[i].m_coverage != Coverage::Full && m_foundOf[i] != std::size_t(-1)) {
              index = i;

              break;
            }
          }
        }

        if (index < m_possible.size() && m_foundOf[index] != std::size_t(-1)) {
          const SurfacePiece<T>& piece = m_pieces[m_foundOf[index]];

          m_pieceIndex = index;

          HitT<T> at;

          at.m_t            = T(0);
          at.m_point        = piece.m_point;
          at.m_normal       = piece.m_normal;
          m_camera.m_target = piece.m_point;
          m_pivotSet        = false;

          if (!pickAt(at, false)) {
            m_pick.m_point  = piece.m_point;
            m_pick.m_normal = piece.m_normal;
            m_picked        = true;

            m_selection.clear();

            rekeyPick();
          }
        }

        break;
      }
      case PanelAction::ColorBy: {
        if (a_index >= sizeof(colorChoices) / sizeof(colorChoices[0])) {
          break;
        }

        const ColorChoice& choice = colorChoices[a_index];

        m_settings.m_colorBy = choice.m_colorBy;

        if (choice.m_colorBy == ColorBy::Primitive) {
          regions.setColoring(choice.m_coloring);
        }

        applyColors();
        rekeyPick();

        break;
      }
      case PanelAction::AddRest: {
        setup.remove(m_currentGroup, SurfaceSelector::rest());
        setup.add(m_currentGroup, SurfaceSelector::rest());

        rekeyPick();

        break;
      }
      case PanelAction::CopyGroup: {
        // The copy holds the same selectors; a surface is in the first surface group that holds it, so the
        // copy holds what the original leaves until one of them is changed.
        const uint32_t copy = setup.addSurfaceGroup();
        const uint32_t from = a_index;

        for (uint32_t i = 0, n = setup.getNumSelectors(); i < n; i++) {
          if (setup.getSurfaceGroupOfSelector(i) == from) {
            setup.add(copy, setup.getSelector(i));
          }
        }

        m_names.setSurfaceGroup(copy, m_names.surfaceGroup(from, false) + " (copy)");

        m_currentGroup = copy;

        rekeyPick();

        break;
      }
      case PanelAction::SelectDomain: {
        // The active domain keeps its surface groups as edited; the new one's are shown.
        if (a_index < m_names.getNumDomains() && a_index != m_names.getActiveDomain()) {
          m_names.getDomain(m_names.getActiveDomain()) = setup;

          m_names.setActiveDomain(a_index);

          setup                    = m_names.getDomain(a_index);
          m_currentGroup           = 0;
          regions.m_hiddenGroups   = 0U;
          regions.m_throughGroups  = 0U;
          regions.m_highlightGroup = RegionSettings::None;

          // A section showing a domain or a subdomain shows the new domain.
          regions.m_sectionDomain  = regions.m_sectionDomain || regions.m_sectionRegions != 0U;
          regions.m_sectionRegions = 0U;

          sectionSubdomains();
          m_pieceIndex = std::size_t(-1);

          applyColors();
          rekeyPick();

          regions.m_highlightRegions = 0U;
        }

        // The domain clicked is highlighted, its drawn regions' surfaces (a second click stops it).
        const uint64_t mask = subdomainRegions(Subdomains::None);

        highlight(RegionSettings::None, (regions.m_highlightRegions == mask) ? uint64_t(0) : mask);

        break;
      }
      case PanelAction::HighlightSubdomain: {
        const uint64_t mask = subdomainAllRegions(a_index);

        // A section showing a subdomain shows the one clicked.
        if (regions.m_sectionRegions != 0U) {
          regions.m_sectionRegions = mask;
        }

        highlight(RegionSettings::None, (regions.m_highlightRegions == mask) ? uint64_t(0) : mask);

        break;
      }
      case PanelAction::HighlightRegion: {
        const uint64_t mask = (a_index < 64U) ? (uint64_t(1) << a_index) : uint64_t(0);

        highlight(RegionSettings::None, (regions.m_highlightRegions == mask) ? uint64_t(0) : mask);

        break;
      }
      case PanelAction::HideSubdomain:
      case PanelAction::HideDomain: {
        // A subdomain shown again if all its regions are hidden, hidden otherwise; a domain hidden.
        const uint64_t mask = subdomainRegions((a_action == PanelAction::HideDomain) ? Subdomains::None : a_index);

        bool hiddenAll = a_action == PanelAction::HideSubdomain;

        for (uint32_t k = 1; k < 64U; k++) {
          if (((mask >> k) & 1U) != 0U) {
            hiddenAll = hiddenAll && !regions.isVisible(k, m_shape.getNumRegions());
          }
        }

        for (uint32_t k = 1; k < 64U; k++) {
          if (((mask >> k) & 1U) != 0U) {
            regions.setVisible(k, hiddenAll);
          }
        }

        rekeyPick();

        break;
      }
      case PanelAction::OnlySubdomain:
      case PanelAction::OnlyDomain: {
        const uint64_t mask = subdomainRegions((a_action == PanelAction::OnlyDomain) ? Subdomains::None : a_index);

        for (uint32_t k = 1; k < 64U; k++) {
          regions.setVisible(k, ((mask >> k) & 1U) != 0U);
        }

        rekeyPick();

        break;
      }
      case PanelAction::ShowAllRegions: {
        regions.m_hidden = 0U;

        rekeyPick();

        break;
      }
      case PanelAction::HideGroup: {
        // Shown, translucent, hidden, shown again.
        const uint32_t g = a_index;

        if (regions.isSurfaceGroupHidden(g)) {
          regions.setSurfaceGroupHidden(g, false);
        }
        else if (!regions.isSurfaceGroupSeenThrough(g)) {
          regions.setSurfaceGroupSeenThrough(g, true);
        }
        else {
          regions.setSurfaceGroupSeenThrough(g, false);
          regions.setSurfaceGroupHidden(g, true);
        }

        rekeyPick();

        break;
      }
      case PanelAction::Explode: {
        setExplode(exploding() ? T(0) : m_explodeLast);

        break;
      }
      case PanelAction::ExplodeLess: {
        setExplode((exploding() ? m_explode : m_explodeLast) - T(0.1));

        break;
      }
      case PanelAction::ExplodeMore: {
        setExplode((exploding() ? m_explode : m_explodeLast) + T(0.1));

        break;
      }
      case PanelAction::ExplodeType: {
        m_typingExplode = true;

        m_explodeText.clear();

        break;
      }
      case PanelAction::Details: {
        m_details = !m_details;

        break;
      }
      case PanelAction::ListPieces: {
        m_listPieces = !m_listPieces;

        break;
      }
      default: {
        break;
      }
      }
    }
    else {
      if (a_action == PanelAction::Details) {
        m_details = !m_details;
      }

      (void)a_index;
    }

    m_dragging  = false;
    m_panning   = false;
    m_changed   = true;
    m_textStale = true;
  }

  /**
   * @brief See Viewer::setSection().
   * @param[in] a_section Where.
   */
  void
  setSection(const SectionState<T>& a_section)
  {
    m_sectionMode   = static_cast<int>(a_section.m_plane);
    m_sectionOffset = a_section.m_offset;
    m_sectionFlip   = a_section.m_reversed;
    m_sectionGhost  = a_section.m_ghost;
    m_sectionSolid  = a_section.m_ghost && a_section.m_solid;
    m_sectionSwap   = a_section.m_ghost && a_section.m_swapped;
    m_isoMode       = static_cast<int>(a_section.m_lines);

    // The plane as given: placed anywhere, at any angle.
    m_given.m_sectionPoint = a_section.m_point;

    if (a_section.m_normal.length() > T(0)) {
      m_given.m_sectionNormal = a_section.m_normal;
    }

    m_settings.m_isoSpacing = isoSpacing();

    m_changed = true;
  }

  /**
   * @brief See Viewer::section().
   * @return Where the plane is.
   */
  SectionState<T>
  section() const noexcept
  {
    SectionState<T> section;

    section.m_plane    = static_cast<typename SectionState<T>::Plane>(m_sectionMode);
    section.m_offset   = m_sectionOffset;
    section.m_reversed = m_sectionFlip;
    section.m_ghost    = m_sectionGhost;
    section.m_solid    = m_sectionSolid;
    section.m_swapped  = m_sectionSwap;
    section.m_lines    = static_cast<typename SectionState<T>::Lines>(m_isoMode);
    section.m_point    = m_given.m_sectionPoint;
    section.m_normal   = m_given.m_sectionNormal;

    return section;
  }

  /**
   * @brief See Viewer::setExplode().
   * @param[in] a_factor The factor.
   */
  void
  explodeBy(const T a_factor)
  {
    setExplode(a_factor);

    m_changed = true;
  }

  /**
   * @brief See Viewer::explode().
   * @return The factor.
   */
  T
  explodeFactor() const noexcept
  {
    return m_explode;
  }

  /**
   * @brief See Viewer::setOrbitAboutGrab().
   * @param[in] a_on Whether a drag orbits about the point grabbed.
   */
  void
  setOrbitAboutGrab(const bool a_on) noexcept
  {
    m_orbitGrab = a_on;
  }

  /**
   * @brief See Viewer::orbitsAboutGrab().
   * @return Whether a drag orbits about the point grabbed.
   */
  bool
  orbitsAboutGrab() const noexcept
  {
    return m_orbitGrab;
  }

  /**
   * @brief See Viewer::setPivot().
   * @param[in] a_point The point a drag orbits about.
   */
  void
  setPivot(const Vec3T<T>& a_point) noexcept
  {
    m_pivot    = a_point;
    m_pivotSet = true;
    m_changed  = true;
  }

  /**
   * @brief See Viewer::resetPivot().
   */
  void
  resetPivot() noexcept
  {
    m_pivotSet = false;
    m_changed  = true;
  }

  /**
   * @brief See Viewer::pivot().
   * @return The point a drag orbits about.
   */
  Vec3T<T>
  pivot() const noexcept
  {
    return m_pivotSet ? m_pivot : m_camera.m_target;
  }

  /**
   * @brief See Viewer::pivoted().
   * @return Whether a pivot other than the camera's target is set.
   */
  bool
  pivoted() const noexcept
  {
    return m_pivotSet;
  }

  /**
   * @brief See Viewer::center().
   * @return The middle of the shape's box.
   */
  Vec3T<T>
  middle() const noexcept
  {
    return m_center;
  }

  // The ray a pixel (frame pixels) looks along, as PixelQuery casts it through the pixel's center: from the eye in
  // perspective, from the pixel's place on the plane through the target in an orthographic view.
  void
  rayThrough(const float a_x, const float a_y, Vec3T<T>& a_origin, Vec3T<T>& a_direction) const
  {
    Vec3T<T> forward;
    Vec3T<T> right;
    Vec3T<T> up;

    m_camera.frame(forward, right, up);

    const T tanHalf = std::tan(T(0.5) * m_camera.m_fieldOfView * pi<T> / T(180));
    const T w       = T(Math::max(m_settings.m_width, 1U));
    const T h       = T(Math::max(m_settings.m_height, 1U));
    const T x       = (T(2) * T(a_x) - w) / h * tanHalf;
    const T y       = (h - T(2) * T(a_y)) / h * tanHalf;

    a_origin = m_camera.m_orthographic ? m_camera.eye() + m_camera.m_distance * (x * right + y * up) : m_camera.eye();
    a_direction = m_camera.m_orthographic ? forward : RenderDetail::unit(forward + x * right + y * up);
  }

  // Zoom to a rectangle of the frame (two corners, frame pixels), the rectangle filling the frame after (its wider
  // side, for its shape). Over the shape, the camera aims at what is under the rectangle's middle (the first surface
  // shown there) and comes as close as the rectangle asks, from in front of it, backing off while the eye would be
  // inside the shape; over the background, the target moves at its depth to what is under the middle. A rectangle of a
  // few pixels zooms nowhere.
  void
  zoomTo(const float a_x0, const float a_y0, const float a_x1, const float a_y1)
  {
    m_pivotSet = false;

    const T wide = T(std::abs(a_x1 - a_x0));
    const T high = T(std::abs(a_y1 - a_y0));

    if (wide < T(4) || high < T(4)) {
      return;
    }

    Vec3T<T> forward;
    Vec3T<T> right;
    Vec3T<T> up;

    m_camera.frame(forward, right, up);

    const T w     = T(Math::max(m_settings.m_width, 1U));
    const T h     = T(Math::max(m_settings.m_height, 1U));
    const T scale = Math::max(wide / w, high / h);

    const float middleX = 0.5F * (a_x0 + a_x1);
    const float middleY = 0.5F * (a_y0 + a_y1);

    const Settings<T> frame = stageSettings(2);
    const HitT<T>     hit   = pickShown(frame, T(middleX), T(middleY));

    const bool onShape =
      hit.hit() && std::isfinite(hit.m_point[0]) && std::isfinite(hit.m_point[1]) && std::isfinite(hit.m_point[2]);

    if (onShape) {
      // The surface's depth from the eye along the view, which the rectangle's share of the frame scales.
      const T depth = dot(hit.m_point - m_camera.eye(), forward);

      m_camera.m_target   = hit.m_point;
      m_camera.m_distance = Math::max(scale * depth, T(1e-6) * m_scale);

      for (int k = 0; k < 40 && m_shape.signedDistance(m_camera.eye()) < T(0); k++) {
        m_camera.m_distance *= T(1.25);
      }
    }
    else {
      // The middle's ray met with the plane through the target square to the view.
      Vec3T<T> origin;
      Vec3T<T> along;

      rayThrough(middleX, middleY, origin, along);

      const T rate = dot(along, forward);

      if (rate > T(0)) {
        m_camera.m_target = origin + (dot(m_camera.m_target - origin, forward) / rate) * along;
      }

      m_camera.m_distance *= scale;
    }

    endStepping(false);

    m_changed = true;
  }

  // Where a point is drawn (frame pixels): rayThrough() undone. False for a point not in front of the eye.
  bool
  projectPoint(const Vec3T<T>& a_point, float& a_x, float& a_y) const
  {
    Vec3T<T> forward;
    Vec3T<T> right;
    Vec3T<T> up;

    m_camera.frame(forward, right, up);

    const Vec3T<T> d     = a_point - m_camera.eye();
    const T        depth = dot(d, forward);

    if (!m_camera.m_orthographic && !(depth > T(0))) {
      return false;
    }

    const T tanHalf = std::tan(T(0.5) * m_camera.m_fieldOfView * pi<T> / T(180));
    const T scale   = m_camera.m_orthographic ? m_camera.m_distance : depth;
    const T x       = dot(d, right) / scale;
    const T y       = dot(d, up) / scale;
    const T w       = T(Math::max(m_settings.m_width, 1U));
    const T h       = T(Math::max(m_settings.m_height, 1U));

    a_x = float(T(0.5) * (x / tanHalf * h + w));
    a_y = float(T(0.5) * (h - y / tanHalf * h));

    return true;
  }

  // The section plane drawn now: a point on it (its offset applied) and its unit normal, pointing into the removed
  // side. False when none is.
  bool
  drawnPlane(Vec3T<T>& a_point, Vec3T<T>& a_normal) const
  {
    if (m_sectionMode == 0) {
      return false;
    }

    Vec3T<T> normal;
    Vec3T<T> point;

    sectionPlane(normal, point);

    a_normal = normal;
    a_point  = point + m_sectionOffset * normal;

    return true;
  }

  /**
   * @brief See Viewer::writeImage(): the full frame rendered now, written as a PPM image.
   * @param[in] a_file The file.
   * @return Whether it was written.
   */
  bool
  saveImage(const std::string& a_file)
  {
    Image        image;
    const Framed framed = frameOf(stageSettings(2));

    (void)render(framed.m_host,
                 framed.m_device,
                 m_deviceGroups,
                 framed.m_settings,
                 m_camera,
                 m_onDevice,
                 image,
                 nullptr,
                 framed.m_own,
                 framed.m_explode,
                 framed.m_boxes);

    if (Render::writeImage(image, a_file)) {
      say("saved " + a_file + " (" + std::to_string(image.m_width) + " x " + std::to_string(image.m_height) + ")");

      return true;
    }

    say("could not write " + a_file);

    return false;
  }

  /**
   * @brief See Viewer::update().
   * @return Whether the frame, the marks or the text changed.
   */
  bool
  update()
  {
    const uint64_t before = m_frameNumber;

    if (!m_running) {
      return false;
    }

    // An edit of the domains, told once (switching domains is not one).
    if (m_hooks.m_edited && m_question.empty() && m_renaming == SurfaceGroups::None) {
      const uint32_t domain = (m_names.getNumDomains() > 0U) ? m_names.getActiveDomain() : SurfaceGroups::None;

      if (!m_editsKnown || domain != m_editsDomain) {
        m_editsKnown  = true;
        m_editsDomain = domain;
        m_editsTold   = m_edited;
        m_editsNames  = editNames();
      }
      else if (m_edited != m_editsTold || editNames() != m_editsNames) {
        m_editsTold  = m_edited;
        m_editsNames = editNames();
        m_question   = m_hooks.m_edited(m_names, m_edited);

        m_answer.clear();

        m_textStale = true;
      }
    }

    // The camera or the settings changed: drop any refinement, and draw a preview now.
    if (m_changed) {
      // The slice view follows the plane (X, N), and ends with it (Ctrl + X) or with a perspective camera (O).
      if (m_slicing && (m_sectionMode == 0 || !m_camera.m_orthographic)) {
        // O asked for a perspective camera: the one before the slice view, in perspective.
        const bool perspective = m_sectionMode != 0;

        leaveSlice();

        m_camera.m_orthographic = perspective ? false : m_camera.m_orthographic;
      }
      else if (m_slicing) {
        aimAtSlice();
      }

      if (m_job != nullptr) {
        m_job->stop();
        m_job.reset();
      }

      Image image;

      const auto start = Clock::now();
      // What was under the cursor may have moved with the camera or the plane; read again on the next move.
      m_cursorOn = false;

      const Framed framed  = frameOf(stageSettings(0));
      const Stats  stats   = render(framed.m_host,
                                 framed.m_device,
                                 m_deviceGroups,
                                 framed.m_settings,
                                 m_camera,
                                 m_onDevice,
                                 image,
                                 nullptr,
                                 framed.m_own,
                                 framed.m_explode,
                                 framed.m_boxes);
      const auto   seconds = std::chrono::duration<double>(Clock::now() - start).count();

      // Keep previews between about 10 and 40 ms.
      if (seconds > 0.04 && m_previewScale > T(0.125)) {
        m_previewScale *= T(0.5);
      }
      else if (seconds < 0.01 && m_previewScale < T(1)) {
        m_previewScale = Math::min(T(1), T(2) * m_previewScale);
      }

      show(image, stats, seconds, "preview", nullptr);

      m_changed    = false;
      m_pending    = 1;
      m_lastChange = Clock::now();
    }

    // Refine on a background thread once the camera has rested a moment.
    if (m_job == nullptr && m_pending > 0 && !m_dragging && !m_panning && !m_lighting && !m_zooming &&
        Clock::now() - m_lastChange > std::chrono::milliseconds(100)) {
      m_job = std::make_unique<Background>();

      Background* next = m_job.get();

      // The frame's settings first: they publish the surface groups the device view below reads.
      const Framed framed = frameOf(stageSettings(m_pending));

      next->m_stage  = m_pending;
      next->m_height = framed.m_settings.m_height;

      // The selected surfaces' outline (see show()), found after the frame on the same thread: the frame of those
      // surfaces alone, at the frame's size, and the host picks that leave out the edges the object hides.
      const std::vector<SurfaceSelector> outlinedBy = outlineSelectors();

      Settings<T> shown = stageSettings(1);

      shown.m_width    = framed.m_settings.m_width;
      shown.m_height   = framed.m_settings.m_height;
      shown.m_viewMode = ViewMode::Shaded;

      Settings<T> alone = shown;

      alone.m_recordPrimitives = true;

      if constexpr (hasRegionVisibility<S>) {
        alone.m_regions.m_onlySelected = true;
        alone.m_regions.m_numSelected  = static_cast<uint32_t>(outlinedBy.size());

        for (std::size_t i = 0; i < outlinedBy.size(); i++) {
          alone.m_regions.m_selected[i] = outlinedBy[i];
        }
      }

      next->m_outlining = hasRegionVisibility<S> && !outlinedBy.empty();

      // The outline is of the whole view as drawn, as a pick sees it: the viewer's shape, not a domain's own frame.
      const S                                              host       = m_shape;
      const S                                              device     = m_deviceShape;
      const T                                              outExplode = m_explodeBoxes ? m_explode : T(0);
      const std::shared_ptr<const std::vector<ExplodeBox>> outBoxes   = m_explodeBoxes;
      const DeviceSelection                                groups     = m_deviceGroups;
      const Camera<T>                                      view       = m_camera;
      const bool                                           onDevice   = m_onDevice;

      next->m_thread =
        std::thread([next, framed, groups, view, onDevice, shown, alone, host, device, outExplode, outBoxes]() {
          const auto start = Clock::now();

          next->m_stats   = render(framed.m_host,
                                 framed.m_device,
                                 groups,
                                 framed.m_settings,
                                 view,
                                 onDevice,
                                 next->m_image,
                                 next,
                                 framed.m_own,
                                 framed.m_explode,
                                 framed.m_boxes);
          next->m_seconds = std::chrono::duration<double>(Clock::now() - start).count();
          next->m_framed  = true;

          if (next->m_outlining && next->m_stats.m_complete && !next->m_cancel) {
            Image edges;

            next->m_rows = 0;

            const Stats edgeStats =
              render(host, device, groups, alone, view, onDevice, edges, next, false, outExplode, outBoxes);

            if (edgeStats.m_complete) {
              next->m_outline =
                outlineOf<T>(host, edges, true, 0U, alone, shown, view, outExplode, outBoxes, &next->m_cancel);
            }
          }

          next->m_done = true;
        });

      m_pending = 0;
    }

    // A frame is shown as soon as it is final, its selection tinted; its outline, when it has one, follows when the job
    // is done. Any change to the selection sets changed, which stops the job, so the outline shown is always of the
    // selection show() sees.
    if (m_job != nullptr) {
      const char* what = (m_job->m_stage == 1) ? "frame" : "full frame";

      if (m_job->m_framed && !m_job->m_shown && !m_job->m_done) {
        if (m_job->m_stats.m_complete) {
          show(m_job->m_image, m_job->m_stats, m_job->m_seconds, what, nullptr);
        }

        m_job->m_shown = true;
      }

      if (m_job->m_done) {
        m_job->stop();

        if (m_job->m_stats.m_complete) {
          const bool withOutline = m_job->m_outlining && !m_job->m_outline.empty();

          if (withOutline || !m_job->m_shown) {
            show(m_job->m_image, m_job->m_stats, m_job->m_seconds, what, withOutline ? &m_job->m_outline : nullptr);
          }

          m_pending = (m_job->m_stage == 1 && adds(2)) ? 2 : 0;
        }

        m_job.reset();
      }
    }

    const bool composed = m_textStale;

    if (m_textStale) {
      composeText();

      m_textStale = false;
    }

    return composed || m_frameNumber != before;
  }

  /**
   * @brief See Viewer::title().
   * @return The title.
   */
  std::string
  title()
  {
    if (!m_question.empty()) {
      return m_question + ": " + m_answer + "_  (Enter keeps it, Esc cancels)";
    }

    std::string title = m_titleStatus;

    if (m_job != nullptr && m_job->m_stage == 2 && !m_job->m_framed) {
      title += " (refining " + std::to_string((100U * m_job->m_rows.load()) / Math::max(1U, m_job->m_height)) + "%)";
    }

    if (!m_titleNote.empty()) {
      title += " | " + m_titleNote;
    }

    if (m_faceTool != FaceTool::Off) {
      title += " | " + faceToolText();
    }

    return title;
  }

  /**
   * @brief See Viewer::selection().
   * @return What is picked.
   */
  Selection<T>
  selection() const
  {
    Selection<T> selection;

    selection.m_pieces       = m_selection;
    selection.m_picked       = m_picked;
    selection.m_hit          = m_pick;
    selection.m_currentGroup = m_currentGroup;
    selection.m_pickRegions  = m_pickMode == PickMode::Region;

    return selection;
  }

  /**
   * @brief See Viewer::takeMessages().
   * @return The messages.
   */
  std::vector<std::string>
  takeMessages()
  {
    std::vector<std::string> messages;

    messages.swap(m_messages);

    return messages;
  }

  /**
   * @brief The frame.
   */
  Image m_frame;

  /**
   * @brief Moves with each frame.
   */
  uint64_t m_frameNumber = 0;

  /**
   * @brief The marks over the frame.
   */
  std::vector<ViewerMark> m_marks;

  /**
   * @brief The status.
   */
  std::vector<std::string> m_status;

  /**
   * @brief The overlay of menus.
   */
  std::vector<std::string> m_overlay;

  /**
   * @brief The panel.
   */
  std::vector<PanelRow> m_panel;

  /**
   * @brief The key menus.
   */
  std::vector<KeyGroup> m_menus;

  /**
   * @brief Whether the viewer runs.
   */
  bool m_running = true;

  /**
   * @brief What the frame last shown saw.
   */
  Stats m_shownStats;

  /**
   * @brief Whether frames render on the device.
   */
  bool m_onDevice = false;

  /**
   * @brief The camera.
   */
  Camera<T> m_camera;

  /**
   * @brief The settings.
   */
  Settings<T> m_settings;

  /**
   * @brief The names.
   */
  RegionNames m_names;

  /**
   * @brief The surface groups as edited: the active domain's, or those of the settings given.
   */
  DomainSetup m_edited;

  /**
   * @brief A question asked for typed text (the program's, or the name of the faces picked), and the answer so far.
   */
  std::string m_question;

  /**
   * @brief Whether typed text goes to the viewer.
   * @return Whether it does.
   */
  bool
  wantsText() const noexcept
  {
    return !m_question.empty() || m_typingExplode || m_renaming != SurfaceGroups::None;
  }

private:
  /**
   * @brief What a click picks in a view of regions: the part of a surface clicked (a cylinder's cap, a box's face), or
   * the region seen there, every surface of it.
   */
  enum class PickMode : uint8_t
  {
    Surface,
    Region
  };

  /**
   * @brief A level of a piece, as a selector, with the level of the expression it is (none at the part clicked).
   */
  struct Level
  {
    SurfaceSelector m_selector;
    SurfaceLevel    m_level;
  };

  /**
   * @brief Picking a mesh's faces one by one: off, a fill to a crease angle from the face clicked, or a brush.
   */
  enum class FaceTool
  {
    Off,
    Fill,
    Brush
  };

  /**
   * @brief The clean cutaway (Shift + N): what it changed, as it was, to go back to with Shift + N again.
   */
  struct Cutaway
  {
    int      m_sectionMode;
    T        m_sectionOffset;
    bool     m_sectionGhost;
    bool     m_sectionSolid;
    bool     m_sectionSwap;
    int      m_isoMode;
    T        m_sheetOpacity;
    T        m_cutOpacity;
    T        m_sectionFill;
    bool     m_sectionFillOutside;
    bool     m_sectionDomain;
    uint64_t m_sectionRegions;
  };

  /**
   * @brief What a frame renders: the shapes and the settings, and whether the shape is traced as shown. With a domain
   * shown alone in a cost view, its own shape, its regions shown and the regions kept around them hidden (renumbered as
   * its own), traced as shown: each ray stops at the first surface of one of the domain's regions, on the domain's own
   * tape, the loop of Tape::firstRegionChange() a solver's Tape::firstSurface() runs. Only which regions are shown is
   * carried over: the other region settings name the whole shape's regions and surfaces, and the cost view draws
   * nothing they set. Its primitives, keys of the domain's shape, are not recorded.
   */
  struct Framed
  {
    S           m_host;
    S           m_device;
    Settings<T> m_settings;
    bool        m_own;
    T           m_explode = T(0);

    std::shared_ptr<const std::vector<ExplodeBox>> m_boxes;
  };

  /**
   * @brief The views, in the order of ViewMode, for the overlay and the title.
   */
  static constexpr const char* viewNames[] = {
    "Shaded view", "Depth view", "X-ray view", "Cost of firstHit() per pixel", "Cost of firstCrossing() per pixel"};

  /**
   * @brief The section plane's modes, for the overlay.
   */
  static constexpr const char* sectionNames[] = {"Off", "As given", "Across x", "Across y", "Across z"};

  /**
   * @brief Something to tell the program's user.
   * @param[in] a_text What.
   */
  void
  say(std::string a_text)
  {
    m_messages.push_back(std::move(a_text));
  }

  /**
   * @brief A number, as printf's %g writes it.
   * @param[in] a_value The number.
   * @return The text.
   */
  static std::string
  numberText(const double a_value)
  {
    char text[32];

    std::snprintf(text, sizeof(text), "%g", a_value);

    return std::string(text);
  }

  /**
   * @brief A point, as (x, y, z) with printf's %g.
   * @param[in] a_point The point.
   * @return The text.
   */
  static std::string
  pointText(const Vec3T<T>& a_point)
  {
    return "(" + numberText(double(a_point[0])) + ", " + numberText(double(a_point[1])) + ", " +
           numberText(double(a_point[2])) + ")";
  }

  /**
   * @brief The number of regions of a view of regions (1 for another shape).
   * @return The number.
   */
  uint32_t
  regionCount() const
  {
    if constexpr (hasRegionVisibility<S>) {
      return m_shape.getNumRegions();
    }
    else {
      return 1U;
    }
  }

  /**
   * @brief The shape's index of surfaces.
   * @return The index.
   */
  const SurfaceInventory&
  inventory() const noexcept
  {
    return m_names.getInventory();
  }

  /**
   * @brief Finds what the viewer knows of the shape: its box and length scale, and the pieces of surface of a view of
   * regions (each possible piece of the index, with the one found for it, if any; a piece found that the index does not
   * list, when the names were not built from an index, is added, so that nothing found is left out).
   */
  void
  load()
  {
    m_box = m_shape.computeBoundingVolume();

    m_diag   = (m_box.getHighCorner() - m_box.getLowCorner()).length();
    m_scale  = (std::isfinite(m_diag) && m_diag > T(0)) ? m_diag : m_camera.m_distance;
    m_center = (std::isfinite(m_diag) && m_diag > T(0)) ? m_box.getCentroid() : m_camera.m_target;

    m_pieces.clear();

    if constexpr (hasRegionVisibility<S>) {
      m_pieces = findSurfacePieces(m_shape.getTape());
    }

    m_pieceIndex = std::size_t(-1);
    m_possible   = possiblePieces(inventory());

    m_foundOf.assign(m_possible.size(), std::size_t(-1));

    std::vector<bool> listed(m_pieces.size(), false);

    for (std::size_t c = 0; c < m_possible.size(); c++) {
      for (std::size_t f = 0; f < m_pieces.size(); f++) {
        const SurfaceRef<T>& s = m_pieces[f].m_surface;

        if (s.m_surface == m_possible[c].m_surface && s.m_ownerRegion == m_possible[c].m_ownerRegion &&
            s.m_neighborRegion == m_possible[c].m_neighborRegion) {
          m_foundOf[c] = f;
          listed[f]    = true;
        }
      }
    }

    for (std::size_t f = 0; f < m_pieces.size(); f++) {
      if (!listed[f]) {
        const SurfaceRef<T>& s = m_pieces[f].m_surface;

        m_possible.push_back(PossiblePiece{s.m_surface, s.m_ownerRegion, s.m_neighborRegion});
        m_foundOf.push_back(f);
      }
    }

    m_coverageKnown = false;
  }

  /**
   * @brief Shows a frame: its picked object outlined, the title's status, and the text from it.
   * @param[in] a_image   The frame.
   * @param[in] a_stats   What it saw.
   * @param[in] a_seconds How long it took.
   * @param[in] a_what    Which stage ("preview", "frame", "full frame").
   * @param[in] a_outline The outline of the selected surfaces of a view of regions, when the frame has one.
   */
  void
  show(const Image&                     a_image,
       const Stats&                     a_stats,
       const double                     a_seconds,
       const char*                      a_what,
       const std::vector<std::uint8_t>* a_outline)
  {
    if (a_stats.m_cameraInside && !m_warned) {
      say("the camera is inside the solid, so what it sees is seen from inside (drawn grayer and darker).");

      m_warned = true;
    }

    // A picked object, tinted gold in the render, is also outlined (see outlineOf()). The selected surfaces of a view
    // of regions are outlined from a frame of their own, which a background frame finds after it (a_outline): a
    // preview shows them tinted only, so that the host answers while the camera moves. A single pick is outlined
    // from the frame's own keys, which costs nothing.
    constexpr uint32_t Outside = 0xFFFFFFFFU;

    const bool     several = !outlineSelectors().empty();
    const uint32_t key     = m_pick.m_primitive;
    const bool     outline = several || (m_picked && (primitivesAreFaces<S> || key != Outside));

    std::vector<std::uint8_t>        single;
    const std::vector<std::uint8_t>* mask = several ? a_outline : nullptr;

    if (outline && !several) {
      single =
        outlineOf<T>(m_shape, a_image, false, key, Settings<T>(), Settings<T>(), m_camera, T(0), nullptr, nullptr);
      mask = &single;
    }

    m_frame = a_image;

    if (outline && mask != nullptr && mask->size() == a_image.m_pixels.size()) {
      for (std::size_t i = 0; i < m_frame.m_pixels.size(); i++) {
        if ((*mask)[i] != 0U) {
          m_frame.m_pixels[i] = 0xFFB81AFFU;
        }
      }
    }

    m_frameNumber++;

    m_titleStatus =
      std::string("EBGeometry: ") + viewName() + ", " + (m_onDevice ? "GPU" : "CPU") + ", " + a_what + " " +
      std::to_string(a_image.m_width) + "x" + std::to_string(a_image.m_height) + " in " +
      std::to_string(int(1000.0 * a_seconds)) + " ms" +
      // A few grazing rays can seem to leave the solid; say so only when more than one hit in a
      // thousand does.
      ((a_stats.m_insideHits * 1000U > a_stats.m_hits)
         ? (a_stats.m_cameraInside ? ", grayed: seen from inside the solid" : ", red: seen from inside the solid")
         : "") +
      ((a_stats.m_unresolved > 0U) ? ", some rays unresolved" : "");

    m_titleNote.clear();

    m_shownStats   = a_stats;
    m_shownSeconds = a_seconds;
    m_shownWhat    = a_what;
    m_shownWidth   = a_image.m_width;
    m_shownHeight  = a_image.m_height;
    m_textStale    = true;
  }

  /**
   * @brief The brush at a point of the frame: the faces under it painted (with a_remove, taken out).
   * @param[in] a_x      Column.
   * @param[in] a_y      Row.
   * @param[in] a_remove Whether the faces are taken out.
   */
  void
  paintAt(const float a_x, const float a_y, const bool a_remove)
  {
    const Settings<T> frame = stageSettings(2);

    if (pickFacesAt(toReal(frame, pickShown(frame, T(a_x), T(a_y))), true, a_remove)) {
      m_changed = true;
    }
  }

  /**
   * @brief A left click on the scene: a pick, a measurement (Shift), a step through the surfaces ended, faces picked.
   * @param[in] a_x      Column.
   * @param[in] a_y      Row.
   * @param[in] a_mods   The modifiers.
   * @param[in] a_clicks 2 for a double-click.
   */
  void
  click(const float a_x, const float a_y, const Modifiers a_mods, const int a_clicks)
  {
    // A click on the scene picks a surface: no surface group is highlighted then (a measuring click keeps it).
    if constexpr (hasRegionVisibility<S>) {
      if (!a_mods.m_shift) {
        highlightGroup(RegionSettings::None);
      }
    }

    const bool together = hasRegionVisibility<S> && a_mods.m_ctrl;

    const Settings<T> frame  = stageSettings(2);
    const T           column = T(a_x);
    const T           row    = T(a_y);

    // What is seen there, and (exploded) where its region is: a pick names the latter; the camera and a
    // measurement go by what is seen.
    const HitT<T> seen = pickShown(frame, column, row);
    const HitT<T> hit  = toReal(frame, seen);

    // Shift and a click marks a point to measure from or to, not a pick.
    if (a_mods.m_shift) {
      if (!seen.hit()) {
        m_measured = 0;
      }
      else if (m_measured == 1) {
        m_measureB = seen.m_point;
        m_measured = 2;

        say("measured " + numberText(double((m_measureB - m_measureA).length())) + " from " + pointText(m_measureA) +
            " to " + pointText(m_measureB));
      }
      else {
        m_measureA = seen.m_point;
        m_measured = 1;
      }

      m_textStale = true;

      m_dragging = false;
      m_panning  = false;

      return;
    }

    // A click while stepping through surfaces picks the one stepped to (with Ctrl, adds it to what is
    // picked), and stops stepping.
    if (!m_depthHits.empty()) {
      endStepping(together);

      m_dragging = false;
      m_panning  = false;
      m_changed  = true;

      return;
    }

    // Picking faces: a click fills from the face clicked (with Ctrl, adding to the faces picked; with Alt,
    // taking the fill out).
    if (m_faceTool != FaceTool::Off) {
      (void)pickFacesAt(hit, together, a_mods.m_alt);

      m_dragging = false;
      m_panning  = false;
      m_changed  = true;

      return;
    }

    // In a view of regions, a click on a surface picks what the pick mode picks there: the part clicked, or
    // the region; with Ctrl, adds it to what is picked, or takes it out. A double-click also centers the
    // camera on the point.
    if (pickAt(hit, together)) {
      if (a_clicks >= 2) {
        m_camera.m_target = seen.m_point;
        m_pivotSet        = false;
      }

      m_dragging = false;
      m_panning  = false;
      m_changed  = true;

      return;
    }

    m_pick   = hit;
    m_picked = m_pick.hit();

    clearSelection();

    // A double-click also centers the camera on the point.
    if (m_picked && a_clicks >= 2) {
      m_camera.m_target = seen.m_point;
      m_pivotSet        = false;
    }

    // The object picked: a tape's leaf or a BVHUnion's member (any other shape names primitive 0, so the
    // whole of it); a mesh SDF is one object, whose primitive is the face picked on it. It is tinted gold,
    // and outlined (see show()).
    m_settings.m_highlightPrimitive = !m_picked               ? Settings<T>::NoPrimitive
                                      : primitivesAreFaces<S> ? Settings<T>::AllPrimitives
                                                              : m_pick.m_primitive;
    if (m_picked) {
      say((primitivesAreFaces<S> ? "picked object 0, face " + std::to_string(m_pick.m_primitive) + ", at "
                                 : "picked object " + std::to_string(m_pick.m_primitive) + " at ") +
          pointText(m_pick.m_point) + ", normal " + pointText(m_pick.m_normal));
    }

    m_changed = true;
  }

  /**
   * @brief A right click (no drag): probes the point under the cursor.
   * @param[in] a_x Column.
   * @param[in] a_y Row.
   */
  void
  probe(const float a_x, const float a_y)
  {
    // A right click (no drag) probes the point under the cursor: the surface there, or the section plane where
    // it shows in front of it; on the background, it clears the probe.
    if (!m_rightMoved) {

      const Settings<T> frame  = stageSettings(2);
      const T           column = T(a_x);
      const T           row    = T(a_y);
      const HitT<T>     hit    = pickShown(frame, column, row);

      Vec3T<T> forward;
      Vec3T<T> right;
      Vec3T<T> up;

      m_camera.frame(forward, right, up);

      const auto depth = [&](const Vec3T<T>& a_point) { return dot(a_point - m_camera.eye(), forward); };

      readCursor(a_x, a_y);

      const bool onPlane = frame.m_section && m_cursorOn && (!hit.hit() || depth(m_cursorPoint) < depth(hit.m_point));

      m_probed     = onPlane || hit.hit();
      m_probePoint = onPlane ? m_cursorPoint : hit.m_point;

      if (m_probed) {
        say("probe at " + pointText(m_probePoint));
      }

      m_changed = true;
    }
  }

  /**
   * @brief The marks over the frame: the measurement, the axis planes, the probe.
   */
  void
  composeMarks()
  {
    m_marks.clear();

    const auto line =
      [this](
        const int a_x0, const int a_y0, const int a_x1, const int a_y1, const float a_width, const uint32_t a_color) {
        m_marks.push_back(ViewerMark{float(a_x0), float(a_y0), float(a_x1), float(a_y1), a_width, a_color, false});
      };

    // The rectangle a right drag is drawing, which the view zooms to.
    if (m_zooming && m_rightMoved) {
      constexpr uint32_t White = 0xFFFFFFE0U;

      const int x0 = int(m_rightX);
      const int y0 = int(m_rightY);
      const int x1 = int(m_boxX);
      const int y1 = int(m_boxY);

      line(x0, y0, x1, y0, 1.5F, White);
      line(x1, y0, x1, y1, 1.5F, White);
      line(x1, y1, x0, y1, 1.5F, White);
      line(x0, y1, x0, y0, 1.5F, White);
    }

    // The measurement: a marker at each point and a line between them.
    if (m_measured > 0) {
      int ax = 0;
      int ay = 0;
      int bx = 0;
      int by = 0;

      const bool seeA = project(m_measureA, ax, ay);
      const bool seeB = m_measured > 1 && project(m_measureB, bx, by);

      constexpr uint32_t Gold = 0xFFB81AFFU;

      if (seeA && seeB) {
        line(ax, ay, bx, by, 3.0F, Gold);
      }

      if (seeA) {
        m_marks.push_back(ViewerMark{float(ax), float(ay), float(ax), float(ay), 9.0F, Gold, true});
      }

      if (seeB) {
        m_marks.push_back(ViewerMark{float(bx), float(by), float(bx), float(by), 9.0F, Gold, true});
      }
    }

    // The axis planes: each plane through the origin (xy, yz, zx) a grid over the model's box (stretched to hold the
    // origin), in the color of its normal's axis (x red, y green, z blue), the axes in it drawn stronger. Lines are
    // drawn in short pieces, so that what lies behind a perspective camera is left out.
    if (m_axisPlanes > 0) {
      Vec3T<T> lo = m_box.getLowCorner();
      Vec3T<T> hi = m_box.getHighCorner();

      bool bounded = true;

      for (int k = 0; k < 3; k++) {
        bounded = bounded && std::isfinite(lo[k]) && std::isfinite(hi[k]) && lo[k] <= hi[k];
      }

      for (int k = 0; k < 3; k++) {
        const T reach = bounded ? T(0) : m_camera.m_distance;

        lo[k] = bounded ? Math::min(lo[k], T(0)) : -reach;
        hi[k] = bounded ? Math::max(hi[k], T(0)) : reach;

        const T margin = T(0.1) * (hi[k] - lo[k]);

        lo[k] -= margin;
        hi[k] += margin;
      }

      Vec3T<T> forward;
      Vec3T<T> right;
      Vec3T<T> up;

      m_camera.frame(forward, right, up);

      // The plane facing the camera most: the one whose normal is most along the view.
      int facing = 0;

      for (int k = 1; k < 3; k++) {
        facing = (std::abs(forward[k]) > std::abs(forward[facing])) ? k : facing;
      }

      constexpr uint32_t colors[3] = {0xE63C3C00U, 0x3CBE3C00U, 0x466EF000U};

      const auto segment = [&](const Vec3T<T>& a_from, const Vec3T<T>& a_to, const uint32_t a_color) {
        constexpr int pieces = 24;

        for (int s = 0; s < pieces; s++) {
          int x0 = 0;
          int y0 = 0;
          int x1 = 0;
          int y1 = 0;

          const Vec3T<T> p0 = a_from + (T(s) / T(pieces)) * (a_to - a_from);
          const Vec3T<T> p1 = a_from + (T(s + 1) / T(pieces)) * (a_to - a_from);

          if (project(p0, x0, y0) && project(p1, x1, y1)) {
            line(x0, y0, x1, y1, 1.0F, a_color);
          }
        }
      };

      for (int normal = 0; normal < 3; normal++) {
        if (m_axisPlanes == 2 && normal != facing) {
          continue;
        }

        // The plane's two directions.
        const int u = (normal + 1) % 3;
        const int v = (normal + 2) % 3;

        const auto at = [&](const T a_u, const T a_v) {
          Vec3T<T> point = Vec3T<T>::zeros();

          point[u] = a_u;
          point[v] = a_v;

          return point;
        };

        constexpr int lines = 10;

        for (int i = 0; i <= lines; i++) {
          const bool     edge  = (i == 0 || i == lines);
          const uint32_t color = colors[normal] | (edge ? 170U : 70U);

          const T su = lo[u] + (hi[u] - lo[u]) * T(i) / T(lines);
          const T sv = lo[v] + (hi[v] - lo[v]) * T(i) / T(lines);

          segment(at(su, lo[v]), at(su, hi[v]), color);
          segment(at(lo[u], sv), at(hi[u], sv), color);
        }

        // The plane's two axes through the origin, stronger.
        segment(at(T(0), lo[v]), at(T(0), hi[v]), colors[normal] | 230U);
        segment(at(lo[u], T(0)), at(hi[u], T(0)), colors[normal] | 230U);
      }
    }

    // The pivot a drag orbits about, when it is not the camera's target: a white square with a dark rim.
    int vx = 0;
    int vy = 0;

    if (m_pivotSet && project(m_pivot, vx, vy)) {
      m_marks.push_back(ViewerMark{float(vx), float(vy), float(vx), float(vy), 11.0F, 0x141414FFU, true});
      m_marks.push_back(ViewerMark{float(vx), float(vy), float(vx), float(vy), 6.0F, 0xFFFFFFFFU, true});
    }

    // The probe: a cross with a dark rim.
    int px = 0;
    int py = 0;

    if (m_probed && project(m_probePoint, px, py)) {
      line(px - 8, py, px + 8, py, 3.0F, 0x141414FFU);
      line(px, py - 8, px, py + 8, 3.0F, 0x141414FFU);
      line(px - 7, py, px + 7, py, 1.0F, 0x28DCFFFFU);
      line(px, py - 7, px, py + 7, 1.0F, 0x28DCFFFFU);
    }
  }

  auto
  coverageOfGroups(const DomainSetup& a_setup, const std::size_t a_piece)
  {
    const PossiblePiece& piece = m_possible[a_piece];

    if (piece.m_surface < inventory().getNumSurfaces()) {
      return (m_foundOf[a_piece] != std::size_t(-1))
               ? coverageOf(piece, inventory(), a_setup, m_pieces[m_foundOf[a_piece]].m_parts)
               : coverageOf(piece, inventory(), a_setup);
    }

    PieceCoverage judged;

    judged.m_surfaceGroup = a_setup.surfaceGroupOf(m_pieces[m_foundOf[a_piece]].m_surface);
    judged.m_coverage     = (judged.m_surfaceGroup != SurfaceGroups::None) ? Coverage::Full : Coverage::None;

    return judged;
  }

  auto
  coverages() -> const std::vector<PieceCoverage>&
  {
    const DomainSetup& setup = m_edited;

    if (!m_coverageKnown || setup != m_coveredGroups) {
      m_coverage.clear();

      for (std::size_t c = 0; c < m_possible.size(); c++) {
        m_coverage.push_back(coverageOfGroups(setup, c));
      }

      m_coveredGroups = setup;
      m_coverageKnown = true;
    }

    return m_coverage;
  }

  // Start typing a surface group's name, or stop: keeping what was typed (unless nothing was), or not.
  auto
  startRename(const uint32_t a_group)
  {
    m_renaming = a_group;

    m_renameText.clear();
  }

  auto
  finishRename(const bool a_keep)
  {
    if (m_renaming != SurfaceGroups::None && a_keep && !m_renameText.empty()) {
      m_names.setSurfaceGroup(m_renaming, m_renameText);
    }

    m_renaming = SurfaceGroups::None;

    m_renameText.clear();
  }

  // The colors the names give the keys of the coloring shown, over the settings' own (see RegionNames::setColor()).
  //
  // Colored by region, a region with no color, its own or its material's, takes its material's palette color: the
  // colors it has colored by material, which numbers materials from 0 where regions start at 1 (0 is the outside).
  auto
  applyColors()
  {
    if constexpr (hasRegionVisibility<S>) {
      for (uint32_t i = 0; i < Settings<T>::PrimitiveColors; i++) {
        Vec3T<double> color;

        const bool     named      = m_names.colorOf(m_settings.m_regions.m_coloring, i, color);
        const uint32_t material   = m_names.materialOf(i);
        const bool     ofMaterial = !named && m_settings.m_regions.m_coloring == RegionColoring::Region &&
                                material != RegionNames::None && !(m_given.m_primitiveColors[i][0] >= T(0));

        m_settings.m_primitiveColors[i] = named        ? Vec3T<T>(T(color[0]), T(color[1]), T(color[2]))
                                          : ofMaterial ? RenderDetail::palette<T>(material)
                                                       : m_given.m_primitiveColors[i];
        m_settings.m_materialColors[i]  = m_names.colorOf(RegionColoring::Material, i, color)
                                            ? Vec3T<T>(T(color[0]), T(color[1]), T(color[2]))
                                            : m_given.m_materialColors[i];
      }
    }
  }

  // The color a key is drawn in (as the renderer picks it, before shading), as an RGBA pixel for a swatch.
  auto
  swatchOf(const uint32_t a_key)
  {
    const Vec3T<T> linear = (a_key == Settings<T>::NoPrimitive) ? Vec3T<T>(T(0.6), T(0.6), T(0.6))
                            : (a_key < Settings<T>::PrimitiveColors && m_settings.m_primitiveColors[a_key][0] >= T(0))
                              ? m_settings.m_primitiveColors[a_key]
                              : RenderDetail::palette<T>(a_key);

    uint32_t pixel = 0xFFU;

    for (int k = 0; k < 3; k++) {
      const T g = std::pow(Math::clamp(linear[k], T(0), T(1)), T(1) / T(2.2));

      pixel |= uint32_t(Math::clamp(g * T(255) + T(0.5), T(0), T(255))) << (24 - 8 * k);
    }

    return pixel;
  }

  // A surface group's selector, in words and as C++.
  auto
  selectorName(const SurfaceSelector& a_selector)
  {
    std::string name;

    const auto add = [&name](const std::string& a_condition) { name += (name.empty() ? "" : ", ") + a_condition; };

    if (a_selector.m_surface != SurfaceSelector::Any) {
      add(m_names.surface(a_selector.m_surface));
    }
    if (a_selector.m_part != SurfaceSelector::Any) {
      add("part " + std::to_string(a_selector.m_part));
    }
    if (a_selector.m_regionA != SurfaceSelector::Any) {
      add((a_selector.m_regionB != SurfaceSelector::Any)
            ? m_names.region(a_selector.m_regionA) + " | " + m_names.region(a_selector.m_regionB)
            : m_names.region(a_selector.m_regionA) + " | any");
    }
    if (a_selector.m_label != SurfaceSelector::Any) {
      add("label " + m_names.surfaceLabel(a_selector.m_label));
    }
    if (a_selector.m_materialA != SurfaceSelector::Any) {
      add((a_selector.m_materialB != SurfaceSelector::Any)
            ? m_names.material(a_selector.m_materialA) + " | " + m_names.material(a_selector.m_materialB)
            : m_names.material(a_selector.m_materialA) + " | any");
    }

    return name.empty() ? std::string("everything") : name;
  }

  auto
  selectorCode(const SurfaceSelector& a_selector)
  {
    const auto value = [](const uint32_t a_value) {
      return (a_value == SurfaceSelector::Any) ? std::string("SurfaceSelector::Any") : std::to_string(a_value) + "U";
    };

    const SurfaceSelector any;

    const bool noLabelOrMaterial = a_selector.m_label == any.m_label && a_selector.m_materialA == any.m_materialA &&
                                   a_selector.m_materialB == any.m_materialB;
    const bool noSurface = a_selector.m_surface == any.m_surface && a_selector.m_part == any.m_part;

    if (noLabelOrMaterial && noSurface && a_selector.m_regionA != any.m_regionA) {
      return (a_selector.m_regionB != any.m_regionB)
               ? "SurfaceSelector::interface(" + value(a_selector.m_regionA) + ", " + value(a_selector.m_regionB) + ")"
               : "SurfaceSelector::region(" + value(a_selector.m_regionA) + ")";
    }

    if (noLabelOrMaterial && a_selector.m_part == any.m_part && a_selector.m_regionA == any.m_regionA &&
        a_selector.m_surface != any.m_surface) {
      return (a_selector.m_numSurfaces == 1U) ? "SurfaceSelector::surface(" + value(a_selector.m_surface) + ")"
                                              : "SurfaceSelector::surfaces(" + value(a_selector.m_surface) + ", " +
                                                  value(a_selector.m_numSurfaces) + ")";
    }

    return "SurfaceSelector{" + value(a_selector.m_surface) + ", " + value(a_selector.m_part) + ", " +
           value(a_selector.m_regionA) + ", " + value(a_selector.m_regionB) + ", " + value(a_selector.m_label) + ", " +
           value(a_selector.m_materialA) + ", " + value(a_selector.m_materialB) + ", false, " +
           value(a_selector.m_numSurfaces) + "}";
  }

  // What the pick mode picks of a piece: its part, or the region on its side (the one inside, not the background). A
  // surface picked by its labels (a mesh, see RegionNames::setPickedByLabel()) gives the faces labeled as the one
  // clicked (its face group), or the whole piece when that face has no label of its own.
  auto
  selectorOf(const SurfaceRef<T>& a_piece)
  {
    if (m_pickMode == PickMode::Region) {
      return SurfaceSelector::region((a_piece.m_ownerRegion != 0U) ? a_piece.m_ownerRegion : a_piece.m_neighborRegion);
    }

    if (m_names.pickedByLabel(a_piece.m_surface)) {
      const SurfaceInventory& surfaces = m_names.getInventory();

      SurfaceSelector selector = SurfaceSelector::piece(a_piece);

      if (a_piece.m_surface < surfaces.getNumSurfaces() && surfaces.hasPartLabels(a_piece.m_surface)) {
        const SurfaceLabelId label = surfaces.getLabel(a_piece.m_surface, a_piece.m_part);

        if (!label.isNone()) {
          selector.m_label = label.value();
        }
      }

      return selector;
    }

    return SurfaceSelector::piece(a_piece).withPart(a_piece.m_part);
  }

  auto
  sameSelector(const SurfaceSelector& a_first, const SurfaceSelector& a_second)
  {
    return a_first.m_surface == a_second.m_surface && a_first.m_part == a_second.m_part &&
           a_first.m_regionA == a_second.m_regionA && a_first.m_regionB == a_second.m_regionB &&
           a_first.m_label == a_second.m_label && a_first.m_materialA == a_second.m_materialA &&
           a_first.m_materialB == a_second.m_materialB && a_first.m_rest == a_second.m_rest &&
           (a_first.m_surface == SurfaceSelector::Any || a_first.m_numSurfaces == a_second.m_numSurfaces);
  }

  auto
  levelsOf(const SurfaceRef<T>& a_piece)
  {
    std::vector<Level> levels{Level{selectorOf(a_piece), SurfaceLevel{}}};

    if (m_pickMode == PickMode::Surface && a_piece.m_surface != SurfaceRef<T>::None) {
      for (const SurfaceLevel& level : m_names.getInventory().levelsOf(a_piece.m_surface)) {
        const SurfaceSelector selector = SurfaceSelector::surfaces(level.m_firstSurface, level.m_numSurfaces);

        if (!sameSelector(selector, levels.back().m_selector)) {
          levels.push_back(Level{selector, level});
        }
      }
    }

    return levels;
  }

  // A picked entry at a level of its piece (kept within the levels there are).
  auto
  atLevel(const SurfaceRef<T>& a_piece, const uint32_t a_level)
  {
    const std::vector<Level> levels = levelsOf(a_piece);
    const uint32_t           level  = Math::min(a_level, static_cast<uint32_t>(levels.size()) - 1U);

    return Picked{a_piece, levels[level].m_selector, level, levels[level].m_level.m_node};
  }

  // The highlight the render shows: a highlighted surface group's or subdomain's surfaces; else what is picked. The
  // selection is drawn only while nothing else is highlighted.
  auto
  showHighlight()
  {
    if constexpr (hasRegionVisibility<S>) {
      RegionSettings& regions = m_settings.m_regions;

      const bool other = regions.m_highlightGroup != RegionSettings::None || regions.m_highlightRegions != 0U;

      regions.m_numSelected = 0U;

      if (!other) {
        for (const Picked& entry : m_selection) {
          if (regions.m_numSelected < RegionSettings::MaxSelected) {
            regions.m_selected[regions.m_numSelected++] = entry.m_selector;
          }
        }
      }

      // Faces picked one by one are the entry after the selection's last.
      const uint32_t count = regions.m_numSelected + ((regions.m_faceMask.size() != 0U) ? 1U : 0U);

      m_settings.m_highlightPrimitive = other          ? RegionSettings::Highlighted
                                        : (count > 0U) ? RegionSettings::Selected
                                        : m_picked     ? m_pick.m_primitive
                                                       : Settings<T>::NoPrimitive;
      m_settings.m_highlightCount     = (!other && count > 0U) ? count : 1U;
    }
  }

  auto
  clearSelection()
  {
    m_selection.clear();

    showHighlight();
  }

  // The picked surface's key under the region settings now (after the coloring or the surface groups changed): a short ray
  // into the picked point, along its normal, asks the view again; the highlight follows.
  auto
  rekeyPick()
  {
    if constexpr (hasRegionVisibility<S>) {
      if (m_picked) {
        const BoundingVolumes::AABBT<T> bounds = m_shape.computeBoundingVolume();
        const T                         size   = (bounds.getHighCorner() - bounds.getLowCorner()).length();
        const T step = (size > T(0) && size < Math::Limits<T>::max()) ? T(1e-3) * size : T(1e-3);

        // The key as the coloring gives it, not as a highlighted surface group's.
        Settings<T> keyed = m_settings;

        keyed.m_regions.m_highlightGroup   = RegionSettings::None;
        keyed.m_regions.m_highlightRegions = 0U;
        keyed.m_regions.m_numSelected      = 0U;

        const Vec3T<T> n   = m_pick.m_normal / Math::max(m_pick.m_normal.length(), Math::Limits<T>::min());
        const HitT<T>  hit = RenderDetail::shownAs(m_shape, keyed)
                              .firstHit(RayT<T>{m_pick.m_point + step * n, -n}, T(0), T(2) * step, RayOptions<T>());

        m_picked = hit.hit();

        if (m_picked) {
          m_pick.m_primitive = hit.m_primitive;
        }
      }

      showHighlight();
    }
  }

  // What each way of adding a picked piece adds: the piece, its whole surface, every surface of its region (the one
  // inside), or everything between its two regions.
  auto
  selectorFor(const PanelAction a_action, const SurfaceRef<T>& a_piece)
  {
    switch (a_action) {
    case PanelAction::AddSurface: {
      return SurfaceSelector::surface(a_piece.m_surface);
    }
    case PanelAction::AddRegion: {
      return SurfaceSelector::region(a_piece.m_ownerRegion);
    }
    case PanelAction::AddInterface: {
      return SurfaceSelector::interface(a_piece.m_ownerRegion, a_piece.m_neighborRegion);
    }
    case PanelAction::AddRest: {
      return SurfaceSelector::rest();
    }
    default: {
      return SurfaceSelector::piece(a_piece);
    }
    }
  }

  // Whether a possible piece is one the active domain must tag: it touches the domain's regions (every piece, with no
  // domain registered).
  auto
  relevant(const std::size_t a_piece)
  {
    return m_names.getNumDomains() == 0U ||
           m_names.getDomain(m_names.getActiveDomain())
             .touches(m_possible[a_piece].m_ownerRegion, m_possible[a_piece].m_neighborRegion);
  }

  // The drawn regions (1 to 63) of a subdomain of the active domain, a bit each; of all its subdomains (None).
  auto
  subdomainRegions(const uint32_t a_subdomain)
  {
    uint64_t mask = 0U;

    if constexpr (hasRegionVisibility<S>) {
      if (m_names.getNumDomains() > 0U) {
        const DomainSetup& subdomains = m_names.getDomain(m_names.getActiveDomain());

        for (uint32_t k = 1; k < Math::min(m_shape.getNumRegions(), 64U); k++) {
          const uint32_t d = subdomains.subdomainOf(k);

          mask |= (d != Subdomains::None && (a_subdomain == Subdomains::None || d == a_subdomain)) ? (uint64_t(1) << k)
                                                                                                   : uint64_t(0);
        }
      }
    }
    else {
      (void)a_subdomain;
    }

    return mask;
  }

  // All the regions (0 to 63, the background included) of a subdomain of the active domain, a bit each: its field.
  auto
  subdomainAllRegions(const uint32_t a_subdomain)
  {
    uint64_t mask = 0U;

    if constexpr (hasRegionVisibility<S>) {
      if (m_names.getNumDomains() > 0U) {
        const DomainSetup& subdomains = m_names.getDomain(m_names.getActiveDomain());

        for (uint32_t k = 0; k < Math::min(m_shape.getNumRegions(), 64U); k++) {
          mask |= (subdomains.subdomainOf(k) == a_subdomain) ? (uint64_t(1) << k) : uint64_t(0);
        }
      }
    }
    else {
      (void)a_subdomain;
    }

    return mask;
  }

  // The section plane's subdomains from the active domain (RegionSettings::m_sectionSubdomains): each region's
  // subdomain, or excluded.
  auto
  sectionSubdomains()
  {
    if constexpr (hasRegionVisibility<S>) {
      const bool any = m_names.getNumDomains() > 0U;

      for (uint32_t k = 0; k < 64U; k++) {
        const uint32_t d = any ? m_names.getDomain(m_names.getActiveDomain()).subdomainOf(k) : Subdomains::None;

        m_settings.m_regions.m_sectionSubdomains[k] = (d < 32U) ? uint8_t(d) : RegionSettings::ExcludedSubdomain;
      }
    }
  }

  // How many of the object's pieces (those found) some selectors hold, all or part of, in words.
  auto
  piecesOfAll(const std::vector<SurfaceSelector>& a_selectors)
  {
    DomainSetup    alone;
    const uint32_t group = alone.addSurfaceGroup();

    for (std::size_t i = 0; i < a_selectors.size(); i++) {
      alone.add(group, a_selectors[i]);
    }

    uint32_t count = 0;

    for (std::size_t c = 0; c < m_possible.size(); c++) {
      count += (m_foundOf[c] != std::size_t(-1) && coverageOfGroups(alone, c).m_coverage != Coverage::None) ? 1U : 0U;
    }

    return std::to_string(count) + ((count == 1U) ? " piece" : " pieces");
  }

  auto
  piecesOf(const SurfaceSelector& a_selector)
  {
    return piecesOfAll(std::vector<SurfaceSelector>{a_selector});
  }

  // Whether a surface group's selector holds pieces that are all in another surface group (an earlier one holds them
  // first), so that it gives this one nothing.
  auto
  shadowed(const SurfaceSelector& a_selector, const uint32_t a_group)
  {
    DomainSetup alone;

    alone.add(alone.addSurfaceGroup(), a_selector);

    const std::vector<PieceCoverage>& covered = coverages();

    bool matched = false;

    for (std::size_t c = 0; c < m_possible.size(); c++) {
      if (m_foundOf[c] != std::size_t(-1) && coverageOfGroups(alone, c).m_coverage != Coverage::None) {
        matched = true;

        // Held here, only partly held, or held by several surface groups (perhaps this one too): not shadowed.
        if (covered[c].m_surfaceGroup == a_group || covered[c].m_surfaceGroup == SurfaceGroups::None ||
            covered[c].m_coverage != Coverage::Full) {
          return false;
        }
      }
    }

    return matched;
  }

  // Highlight a surface group's surfaces (RegionSettings::Highlighted), or none (None): the picked surfaces' highlight
  // comes back. One highlight at a time: a surface group's surfaces, or some regions' (a subdomain's), or the picked
  // surfaces.
  auto
  highlight(const uint32_t a_group, const uint64_t a_regions)
  {
    if constexpr (hasRegionVisibility<S>) {
      m_settings.m_regions.m_highlightGroup   = a_group;
      m_settings.m_regions.m_highlightRegions = a_regions;

      showHighlight();
    }
    else {
      (void)a_group;
      (void)a_regions;
    }
  }

  auto
  highlightGroup(const uint32_t a_group)
  {
    highlight(a_group, 0U);
  }

  // What the panel's buttons act on: what is picked, or the piece stepped to with Shift and the wheel (none when
  // nothing is).
  auto
  pickedNow()
  {
    std::vector<Picked> entries = m_selection;

    if constexpr (hasRegionVisibility<S>) {
      if (entries.empty() && m_picked) {
        const SurfaceRef<T> piece = m_shape.pieceAt(m_pick.m_point, m_pick.m_normal);

        if (piece.m_surface != SurfaceRef<T>::None) {
          entries.push_back(atLevel(piece, 0U));
        }
      }
    }

    return entries;
  }

  // Add what is picked (or the whole pieces, their surfaces, their regions' surfaces, the interfaces of their two
  // regions) to the current surface group, or remove what holds the pieces there; false when nothing is picked.
  auto
  editPicked(const PanelAction a_action)
  {
    if constexpr (hasRegionVisibility<S>) {
      DomainSetup& setup = m_edited;

      const std::vector<Picked> entries = pickedNow();

      if (entries.empty()) {
        return false;
      }

      for (const Picked& entry : entries) {
        if (a_action == PanelAction::RemovePiece) {
          // Every selector of the current surface group that holds the piece goes.
          for (uint32_t i = setup.getNumSelectors(); i > 0U; i--) {
            const SurfaceSelector selector = setup.getSelector(i - 1U);

            if (setup.getSurfaceGroupOfSelector(i - 1U) == m_currentGroup && selector.matches(entry.m_piece)) {
              setup.remove(m_currentGroup, selector);
            }
          }
        }
        else {
          const SurfaceSelector selector =
            (a_action == PanelAction::AddPicked) ? entry.m_selector : selectorFor(a_action, entry.m_piece);

          if (setup.getNumSurfaceGroups() == 0U) {
            m_currentGroup = setup.addSurfaceGroup();
          }

          // The same selector is held once (several pieces of one surface add the surface once).
          setup.remove(m_currentGroup, selector);

          setup.add(m_currentGroup, selector);
        }
      }

      rekeyPick();

      return true;
    }
    else {
      (void)a_action;

      return false;
    }
  }

  // Pick what the pick mode picks of the piece at a hit; with a_together, add it to what is picked, or take it out if
  // it is there. False when there is no piece there.
  auto
  pickAt(const HitT<T>& a_hit, const bool a_together)
  {
    if constexpr (hasRegionVisibility<S>) {
      const SurfaceRef<T> piece = a_hit.hit() ? m_shape.pieceAt(a_hit.m_point, a_hit.m_normal) : SurfaceRef<T>();

      if (piece.m_surface == SurfaceRef<T>::None) {
        return false;
      }

      // The piece stepped to before joins first.
      m_selection = a_together ? pickedNow() : std::vector<Picked>();

      const Picked entry = atLevel(piece, 0U);

      // The same pick, or a level above the part clicked that holds it, goes again.
      const auto same = std::find_if(m_selection.begin(), m_selection.end(), [&](const Picked& a_entry) {
        return sameSelector(a_entry.m_selector, entry.m_selector) ||
               (a_together && a_entry.m_level > 0U && a_entry.m_selector.matches(piece));
      });

      if (same != m_selection.end()) {
        m_selection.erase(same);
      }
      else if (m_selection.size() < RegionSettings::MaxSelected) {
        m_selection.push_back(entry);
      }
      else {
        say("at most " + std::to_string(RegionSettings::MaxSelected) + " surfaces are picked together");
      }

      m_pick   = a_hit;
      m_picked = !m_selection.empty();

      rekeyPick();

      return true;
    }
    else {
      (void)a_hit;
      (void)a_together;

      return false;
    }
  }

  // The faces picked, in increasing order.
  auto
  pickedFaces()
  {
    std::vector<uint32_t> faces;

    for (uint32_t f = 0; f < m_facePicked.size(); f++) {
      if (m_facePicked[f] != 0U) {
        faces.push_back(f);
      }
    }

    return faces;
  }

  // The faces picked changed: the mask is built again with the next frame.
  auto
  publishFaces()
  {
    m_facesStale = true;
  }

  // Drop the faces picked (and the mesh they are on).
  auto
  clearFaces()
  {
    m_faceLeaf    = SurfaceRef<T>::None;
    m_faceSurface = SurfaceRef<T>::None;

    m_meshFaces.reset();
    m_facePicked.clear();

    publishFaces();
  }

  // The brush's radius: a fraction of the height the view spans at the camera's target.
  auto
  brushRadius()
  {
    return m_brushFraction * T(2) * m_camera.m_distance * std::tan(T(0.5) * m_camera.m_fieldOfView * pi<T> / T(180));
  }

  // Pick faces at a hit with the face tool: the fill from the face there, or the faces under the brush; a_add keeps
  // the faces picked before (else they are dropped first), a_remove takes the faces out instead. False when there is
  // no surface there; a mesh the hooks cannot read is said so in the terminal.
  auto
  pickFacesAt(const HitT<T>& a_hit, const bool a_add, const bool a_remove)
  {
    if constexpr (hasRegionVisibility<S>) {
      const SurfaceRef<T> piece = a_hit.hit() ? m_shape.pieceAt(a_hit.m_point, a_hit.m_normal) : SurfaceRef<T>();

      if (piece.m_surface == SurfaceRef<T>::None) {
        return false;
      }

      if (piece.m_leaf != m_faceLeaf) {
        std::shared_ptr<const ViewerDetail::MeshFaces<T>> faces = m_hooks.m_meshFaces(piece.m_leaf);

        if (faces == nullptr || faces->size() == 0U) {
          say("faces are picked on a mesh read from a file; this surface is none");

          return true;
        }

        m_meshFaces   = faces;
        m_faceLeaf    = piece.m_leaf;
        m_faceSurface = piece.m_surface;

        m_facePicked.assign(m_meshFaces->size(), 0U);
      }
      else if (!a_add && !a_remove) {
        m_facePicked.assign(m_meshFaces->size(), 0U);
      }

      const std::vector<uint32_t> faces =
        (m_faceTool == FaceTool::Fill)
          ? ViewerDetail::creaseFill(*m_meshFaces, piece.m_part, m_creaseAngle)
          : ViewerDetail::brushFaces(*m_meshFaces, piece.m_part, a_hit.m_point, brushRadius());

      for (const uint32_t face : faces) {
        m_facePicked[face] = a_remove ? 0U : 1U;
      }

      publishFaces();

      return true;
    }
    else {
      (void)a_hit;
      (void)a_add;
      (void)a_remove;

      return false;
    }
  }

  // The look the settings have, the floor being on or off aside: the one setLook() gives them, found by comparing
  // what a copy given each look writes; the look B last set when none matches (the backdrop or the floor was changed
  // by hand). Settings that a front end gave (a theme's look, a model's view) are read as the look they are.
  uint8_t
  currentLook() const
  {
    const std::string current = toCode(Camera<T>(), m_settings);

    for (uint8_t k = 0; k < NumLooks; k++) {
      Settings<T> look = m_settings;

      setLook(look, Look(k));

      look.m_floor = m_settings.m_floor;

      if (toCode(Camera<T>(), look) == current) {
        return k;
      }
    }

    return m_look;
  }

  // The face tool in words, for the title.
  auto
  faceToolText()
  {
    const size_t count = static_cast<size_t>(std::count(m_facePicked.begin(), m_facePicked.end(), uint8_t(1)));

    return std::string(m_faceTool == FaceTool::Fill
                         ? "Faces: fill to " + fixed(double(m_creaseAngle), 0) + " degrees"
                         : "Faces: brush of " + fixed(double(100 * m_brushFraction), 1) + "%") +
           " (] [ change it), " + std::to_string(count) + " picked; Enter names them as a part";
  }

  // Pick by another mode: what is picked is picked again from the same pieces (once each).
  auto
  setPickMode(const PickMode a_mode)
  {
    m_pickMode = a_mode;

    std::vector<Picked> repicked;

    for (const Picked& entry : m_selection) {
      const Picked again = atLevel(entry.m_piece, 0U);

      if (std::none_of(repicked.begin(), repicked.end(), [&](const Picked& a_entry) {
            return sameSelector(a_entry.m_selector, again.m_selector);
          })) {
        repicked.push_back(again);
      }
    }

    m_selection = repicked;

    showHighlight();
  }

  // Step the last pick out to the level above (a_out) or back in to the one below; what is stepped to with Shift and
  // the wheel is picked first. False when there is nothing picked, or no level further that way.
  auto
  stepLevel(const bool a_out)
  {
    if constexpr (hasRegionVisibility<S>) {
      std::vector<Picked> entries = m_selection.empty() ? pickedNow() : m_selection;

      if (entries.empty()) {
        return false;
      }

      Picked&        entry = entries.back();
      const uint32_t count = static_cast<uint32_t>(levelsOf(entry.m_piece).size());

      if (a_out ? (entry.m_level + 1U >= count) : (entry.m_level == 0U)) {
        return false;
      }

      // A step keeps the click the pick came from (m_picked, m_pick), or its having none (PickNode).
      entry       = atLevel(entry.m_piece, a_out ? entry.m_level + 1U : entry.m_level - 1U);
      m_selection = entries;

      showHighlight();

      return true;
    }
    else {
      (void)a_out;

      return false;
    }
  }

  // A picked entry's level in words: where it is among the levels, what it is, its label, its name in the program
  // (hooks), and how many surfaces it holds.
  auto
  levelWords(const Picked& a_entry)
  {
    const std::vector<Level> levels = levelsOf(a_entry.m_piece);

    if (a_entry.m_level == 0U || a_entry.m_level >= levels.size()) {
      return std::string();
    }

    const SurfaceLevel& level = levels[a_entry.m_level].m_level;

    const std::string name =
      (m_hooks.m_levelName && level.m_node != SurfaceLevel::None) ? m_hooks.m_levelName(level.m_node) : std::string();

    return "level " + std::to_string(a_entry.m_level) + " of " + std::to_string(levels.size() - 1U) + ": " +
           level.m_operation + (name.empty() ? std::string() : " " + name) +
           (level.m_label.isNone() ? std::string()
                                   : " \"" + m_names.surfaceLabel(level.m_label.value(), false) + "\"") +
           ", " + std::to_string(level.m_numSurfaces) + (level.m_numSurfaces == 1U ? " surface" : " surfaces");
  }

  // Delete a surface group, keeping the current one where it was.
  auto
  deleteGroup(const uint32_t a_group)
  {
    if constexpr (hasRegionVisibility<S>) {
      DomainSetup& setup = m_edited;

      if (a_group < setup.getNumSurfaceGroups()) {
        setup.removeSurfaceGroup(a_group);
        m_names.removeSurfaceGroup(a_group);

        if (m_currentGroup > a_group || m_currentGroup >= setup.getNumSurfaceGroups()) {
          m_currentGroup = (m_currentGroup > 0U) ? m_currentGroup - 1U : 0U;
        }

        // The hidden surface groups after it move down by one.
        const uint32_t hidden = m_settings.m_regions.m_hiddenGroups;
        const uint32_t below  = (1U << a_group) - 1U;

        m_settings.m_regions.m_hiddenGroups = (hidden & below) | ((hidden >> (a_group + 1U)) << a_group);

        const uint32_t through = m_settings.m_regions.m_throughGroups;

        m_settings.m_regions.m_throughGroups = (through & below) | ((through >> (a_group + 1U)) << a_group);

        // The highlighted surface group moves down with the others, or goes with the one deleted.
        const uint32_t highlighted = m_settings.m_regions.m_highlightGroup;

        if (highlighted != RegionSettings::None && highlighted >= a_group) {
          highlightGroup((highlighted == a_group) ? RegionSettings::None : highlighted - 1U);
        }

        rekeyPick();
      }
    }
    else {
      (void)a_group;
    }
  }

  // Stop stepping through the surfaces under the cursor, keeping what it peeled: the surface stepped to is picked (with
  // a_together, added to what is picked), and those in front of it stay seen through (a view of regions: translucent,
  // as with T; otherwise left out). Shift + T makes them opaque again.
  auto
  endStepping(const bool a_together)
  {
    if (m_depthHits.empty()) {
      return;
    }

    (void)pickAt(m_pick, a_together);

    for (const uint32_t id : m_depthHidden) {
      if constexpr (hasRegionVisibility<S>) {
        m_settings.m_regions.setSeenThrough(id, true);
      }
      else {
        for (uint32_t i = 0; i < Settings<T>::HiddenPrimitives; i++) {
          if (m_settings.m_hidden[i] == id) {
            break;
          }

          if (m_settings.m_hidden[i] == Settings<T>::NoPrimitive) {
            m_settings.m_hidden[i] = id;

            break;
          }
        }
      }
    }

    m_depthHits.clear();
    m_depthHidden.clear();
  }

  // Whether a region is seen through: by itself (its box in the panel), or by its key under the coloring now (T), the
  // region's or its material's. Under another coloring, a key seen through belongs to no one region.
  auto
  regionSeenThrough(const uint32_t a_region)
  {
    if constexpr (hasRegionVisibility<S>) {
      const RegionSettings& regions = m_settings.m_regions;

      if (regions.isRegionSeenThrough(a_region)) {
        return true;
      }

      uint32_t key = RegionSettings::None;

      if (regions.m_coloring == RegionColoring::Region) {
        key = a_region;
      }
      else if (regions.m_coloring == RegionColoring::Material) {
        const MaterialLabelId material = m_shape.getTape().getMaterialOf(a_region);

        key = material.isNone() ? RegionSettings::None : material.value();
      }

      return key != RegionSettings::None && regions.isSeenThrough(key);
    }
    else {
      (void)a_region;

      return false;
    }
  }

  // Each region's box, once: from the program (the expression's own boxes), or found on a grid of the shape's box, a
  // region's cell centers grown by a cell and a half; a region no cell found (a thin one) gets an unbounded box, drawn
  // where it is. A region found by only a few cells may reach past its grid box (a thin plate at a slant): its surface
  // is then clipped in the exploded view; programs that have the expression give its boxes instead.
  auto
  ensureBoxes()
  {
    if constexpr (hasRegionVisibility<S>) {
      if (m_explodeBoxes != nullptr) {
        return;
      }

      std::vector<ExplodeBox> given = m_hooks.m_regionBoxes ? m_hooks.m_regionBoxes() : std::vector<ExplodeBox>();

      if (!given.empty()) {
        m_explodeBoxes = std::make_shared<const std::vector<ExplodeBox>>(std::move(given));

        return;
      }

      const uint32_t numRegions = m_shape.getNumRegions();
      const T        inf        = Math::Limits<T>::infinity();

      std::vector<ExplodeBox> boxes(numRegions, ExplodeBox{Vec3T<T>(inf, inf, inf), Vec3T<T>(-inf, -inf, -inf), false});

      const auto     whole  = m_shape.computeBoundingVolume();
      const Vec3T<T> lo     = whole.getLowCorner();
      const Vec3T<T> hi     = whole.getHighCorner();
      const bool     finite = std::isfinite(lo[0]) && std::isfinite(lo[1]) && std::isfinite(lo[2]) &&
                          std::isfinite(hi[0]) && std::isfinite(hi[1]) && std::isfinite(hi[2]);

      if (finite) {
        constexpr int  cells = 48;
        const Vec3T<T> step  = (hi - lo) / T(cells);

        for (int i = 0; i < cells; i++) {
          for (int j = 0; j < cells; j++) {
            for (int k = 0; k < cells; k++) {
              const Vec3T<T> p = lo + Vec3T<T>(T(i) + T(0.5), T(j) + T(0.5), T(k) + T(0.5)) * step;
              const uint32_t r = m_shape.getTape().region(p);

              if (r < numRegions) {
                boxes[r].m_lo   = min(boxes[r].m_lo, p - T(1.5) * step);
                boxes[r].m_hi   = max(boxes[r].m_hi, p + T(1.5) * step);
                boxes[r].m_some = true;
              }
            }
          }
        }
      }

      for (uint32_t r = 1; r < numRegions; r++) {
        if (!boxes[r].m_some) {
          boxes[r] = ExplodeBox{Vec3T<T>(-inf, -inf, -inf), Vec3T<T>(inf, inf, inf), true};
        }
      }

      boxes[0].m_some = false;

      m_explodeBoxes = std::make_shared<const std::vector<ExplodeBox>>(std::move(boxes));
    }
  }

  // Set the factor (0 to 10; 0 turns the exploded view off, the last factor kept).
  auto
  setExplode(const T a_factor)
  {
    if constexpr (hasRegionVisibility<S>) {
      m_explode = Math::clamp(a_factor, T(0), T(10));

      if (m_explode > T(0)) {
        m_explodeLast = m_explode;

        ensureBoxes();
      }
    }
    else {
      (void)a_factor;
    }
  }

  // Type the factor in the panel, or stop: keeping what was typed when it reads as a number.
  auto
  finishTypingExplode(const bool a_keep)
  {
    if (m_typingExplode && a_keep && !m_explodeText.empty()) {
      char*        end   = nullptr;
      const double typed = std::strtod(m_explodeText.c_str(), &end);

      if (end != nullptr && *end == '\0' && std::isfinite(typed)) {
        setExplode(T(typed));
      }
    }

    m_typingExplode = false;

    m_explodeText.clear();
  }

  // The section plane's normal as the settings, the cut's axis and N's flip set it now (pointing into the removed
  // side), and the point its offset is measured from.
  auto
  sectionPlane(Vec3T<T>& a_normal, Vec3T<T>& a_point) const
  {
    a_normal = RenderDetail::unit(m_given.m_sectionNormal);
    a_point  = m_given.m_sectionPoint;

    if (m_sectionMode >= 2) {
      a_normal                    = Vec3T<T>::zeros();
      a_normal[m_sectionMode - 2] = T(1);
      a_point                     = m_center;
    }

    if (m_sectionFlip) {
      a_normal = -a_normal;
    }
  }

  // How far one step of the section plane moves it: a_fraction of the view's height at the target (2 d tan(fov / 2),
  // as tall in an orthographic view), at most that fraction of the shape's size. Zoomed in on a detail of a large
  // shape, by the wheel or by narrowing the field of view, the steps shrink with the view, so that the plane can be
  // placed within what is seen; in a view of the whole shape, which is at least as tall as the shape is large, they
  // are a fixed fraction of its size.
  T
  sectionStep(const T a_fraction) const
  {
    const T height = T(2) * m_camera.m_distance * std::tan(T(0.5) * m_camera.m_fieldOfView * pi<T> / T(180));

    return a_fraction * ((height > T(0) && height < m_scale) ? height : m_scale);
  }

  // How the section plane's offset grows to move it away from the eye: 1 or -1, by which way its normal faces the
  // camera, so that the wheel rolled up, Up and Page Up push the plane into the scene as the wheel zooms in, whichever
  // side the plane keeps. A plane seen edge-on moves along its normal. The normal is taken as it is now, not as the
  // last frame drew it, so that the first step after a cut is made or turned goes the right way.
  auto
  awayFromEye()
  {
    Vec3T<T> forward;
    Vec3T<T> right;
    Vec3T<T> up;
    Vec3T<T> normal;
    Vec3T<T> point;

    m_camera.frame(forward, right, up);
    sectionPlane(normal, point);

    return (dot(forward, normal) < T(0)) ? T(-1) : T(1);
  }

  // The spacing of the lines now. Following the view, zooming in or narrowing the field of view draws them closer, so
  // that about as many show whatever is looked at. The view's height at a depth d is 2 d tan(fov / 2); in perspective,
  // d is where the ray through the middle of the view meets the plane inside the box, as the lines are seen there (at
  // the target, where the eye ends up close after zooming in, a plane several times farther showed them crowded to the
  // renderer's least gap), and the target's distance when that ray misses the plane. An orthographic view is as tall
  // as the perspective one at the target, at any depth. The spacing is rounded to 1, 2 or 5 times a power of ten, so
  // that its values read well and the lines stay put between those steps.
  auto
  isoSpacing()
  {
    if (m_isoMode <= 1) {
      return (m_isoMode == 0) ? T(0) : m_givenIso;
    }

    T depth = m_camera.m_distance;

    if (!m_camera.m_orthographic && m_planeOn) {
      Vec3T<T> forward;
      Vec3T<T> right;
      Vec3T<T> up;

      m_camera.frame(forward, right, up);

      const Vec3T<T> eye   = m_camera.eye();
      const T        along = dot(forward, m_planeNormal);
      const T        t     = (along != T(0)) ? dot(m_planePoint - eye, m_planeNormal) / along : T(-1);
      const Vec3T<T> p     = eye + t * forward;

      bool inside = t > T(0) && std::isfinite(t);

      for (int k = 0; k < 3 && inside; k++) {
        inside = p[k] >= m_box.getLowCorner()[k] && p[k] <= m_box.getHighCorner()[k];
      }

      if (inside) {
        depth = t;
      }
    }

    const T height = T(2) * depth * std::tan(T(0.5) * m_camera.m_fieldOfView * pi<T> / T(180));
    const T step   = height / ((m_isoMode == 2) ? T(20) : (m_isoMode == 3) ? T(50) : T(100));

    if (!(step > T(0)) || !std::isfinite(step)) {
      return m_scale / T(20);
    }

    const T decade = std::pow(T(10), std::floor(std::log10(step)));
    const T digit  = step / decade;

    return decade * ((digit < T(1.5)) ? T(1) : (digit < T(3.5)) ? T(2) : (digit < T(7.5)) ? T(5) : T(10));
  }

  // Where a point of the scene is in the window, in its pixels, as PixelQuery casts the rays; false for a point
  // behind a perspective camera.
  auto
  project(const Vec3T<T>& a_point, int& a_x, int& a_y)
  {
    Vec3T<T> forward;
    Vec3T<T> right;
    Vec3T<T> up;

    m_camera.frame(forward, right, up);

    const Vec3T<T> relative = a_point - m_camera.eye();
    const T        depth    = m_camera.m_orthographic ? m_camera.m_distance : dot(relative, forward);

    // A point at or just in front of the eye would project far outside any window.
    if (depth <= T(1e-6) * m_camera.m_distance) {
      return false;
    }

    const T tanHalf = std::tan(T(0.5) * m_camera.m_fieldOfView * pi<T> / T(180));
    const T w       = T(m_settings.m_width);
    const T h       = T(m_settings.m_height);
    const T x       = dot(relative, right) / depth / tanHalf;
    const T y       = dot(relative, up) / depth / tanHalf;

    a_x = static_cast<int>(Math::clamp(T(0.5) * (x * h + w), T(-1e6), T(1e6)));
    a_y = static_cast<int>(Math::clamp(T(0.5) * (h - y * h), T(-1e6), T(1e6)));

    return true;
  }

  // Show the surface groups as edited: built in a small pool of its own (and its mirror, for a render
  // on a device), when they changed since last shown.
  auto
  publishGroups()
  {
    if (m_publishedOnce && m_edited == m_published) {
      return;
    }

    auto                host  = std::make_unique<Pool>(hostMemoryResource());
    const SurfaceGroups setup = m_edited.buildSurfaceGroups(*host);

    host->freeze();

    m_settings.m_regions.m_surfaceGroups = setup;

    if (GPU::enabled && m_hasDevice && GPU::deviceAvailable()) {
      auto device = std::make_unique<Pool>(Pool::mirror(*host, GPU::memoryResource()));

      m_deviceGroups.m_groups = setup.rebasedView(*device);

      m_groupPools.push_back(std::move(device));
    }

    m_groupPools.push_back(std::move(host));

    m_published     = m_edited;
    m_publishedOnce = true;
  }

  // Show the faces picked, when they changed and no render runs in the background: a mask in a new pool, mirrored for
  // a device, replacing the last one, whose pools are freed (the window's own renders are done with them). Settings made
  // while a background render runs (a pick, a saved image) keep the last mask; the next frame builds the new one.
  auto
  buildFaceMask()
  {
    if constexpr (hasRegionVisibility<S>) {
      if (!m_facesStale || m_job != nullptr) {
        return;
      }

      m_facesStale = false;

      m_facePools.clear();

      auto           host = std::make_unique<Pool>(hostMemoryResource());
      const FaceMask mask =
        m_facePicked.empty()
          ? FaceMask()
          : FaceMask(*host, m_faceSurface, static_cast<uint32_t>(m_facePicked.size()), pickedFaces());

      host->freeze();

      m_settings.m_regions.m_faceMask = mask;
      m_deviceGroups.m_faceMask       = FaceMask();

      if (mask.size() != 0U && GPU::enabled && m_hasDevice && GPU::deviceAvailable()) {
        auto device = std::make_unique<Pool>(Pool::mirror(*host, GPU::memoryResource()));

        m_deviceGroups.m_faceMask = mask.rebasedView(*device);

        m_facePools.push_back(std::move(device));
      }

      m_facePools.push_back(std::move(host));

      showHighlight();
    }
  }

  // The settings of a frame at a refinement stage: 0 the preview, 1 full resolution without shadows, 2
  // the full settings.
  auto
  stageSettings(const int a_stage)
  {
    publishGroups();
    buildFaceMask();

    Settings<T> frame = m_settings;

    Vec3T<T> normal;
    Vec3T<T> point;

    sectionPlane(normal, point);

    frame.m_section       = m_sectionMode != 0;
    frame.m_ghostOpacity  = m_sectionGhost ? ((m_sectionSolid != m_sectionSwap) ? T(1) : T(0.3)) : T(0);
    frame.m_sectionNormal = normal;
    frame.m_sectionPoint  = point + m_sectionOffset * normal;

    m_planeOn     = frame.m_section;
    m_planePoint  = frame.m_sectionPoint;
    m_planeNormal = normal;

    // The lines of equal distance follow the view (the settings keep the spacing in use, for C and the status).
    m_settings.m_isoSpacing = isoSpacing();
    frame.m_isoSpacing      = m_settings.m_isoSpacing;

    // While stepping through the surfaces under the cursor, those in front of the one picked are seen through: for a
    // view of regions drawn translucent, as its keys seen through (T) are; otherwise left out, in the entries of
    // m_hidden left free.
    if constexpr (hasRegionVisibility<S>) {
      for (const uint32_t id : m_depthHidden) {
        frame.m_regions.setSeenThrough(id, true);
      }

      // The surface stepped to is shown as picked, and so solid even where it is seen through.
      if (!m_depthHits.empty()) {
        const SurfaceRef<T> piece = m_shape.pieceAt(m_pick.m_point, m_pick.m_normal);

        if (piece.m_surface != SurfaceRef<T>::None) {
          frame.m_regions.m_numSelected = 1U;
          frame.m_regions.m_selected[0] = selectorOf(piece);
          frame.m_highlightPrimitive    = RegionSettings::Selected;
          frame.m_highlightCount        = 1U;
        }
      }
    }
    else {
      std::size_t next = 0;

      for (uint32_t i = 0; i < Settings<T>::HiddenPrimitives && next < m_depthHidden.size(); i++) {
        if (frame.m_hidden[i] == Settings<T>::NoPrimitive) {
          frame.m_hidden[i] = m_depthHidden[next++];
        }
      }
    }

    if (a_stage < 2) {
      frame.m_supersampling = 1;
      frame.m_shadows       = false;
      frame.m_occlusion     = false;
    }

    if (a_stage == 0) {
      frame.m_width  = Math::max(1U, static_cast<uint32_t>(T(m_settings.m_width) * m_previewScale));
      frame.m_height = Math::max(1U, static_cast<uint32_t>(T(m_settings.m_height) * m_previewScale));
    }

    return frame;
  }

  // Turn the light: a_across degrees about the vertical (the image's, for a light that follows the camera; the
  // scene's up axis otherwise), then a_up degrees towards it, stopping short of straight overhead or below.
  auto
  turnLight(const T a_across, const T a_up)
  {
    const Vec3T<T> k = m_settings.m_lightFromCamera ? Vec3T<T>(T(0), T(1), T(0)) : RenderDetail::unit(m_camera.m_up);

    // Rodrigues' rotation of a vector about a unit axis.
    const auto rotate = [](const Vec3T<T>& a_v, const Vec3T<T>& a_axis, const T a_degrees) {
      const T a = a_degrees * pi<T> / T(180);

      return std::cos(a) * a_v + std::sin(a) * cross(a_axis, a_v) + (T(1) - std::cos(a)) * dot(a_axis, a_v) * a_axis;
    };

    Vec3T<T> v = rotate(RenderDetail::unit(m_settings.m_light), k, a_across);

    const Vec3T<T> side      = cross(v, k);
    const T        elevation = std::asin(Math::clamp(dot(v, k), T(-1), T(1))) * T(180) / pi<T>;
    const T        target    = Math::clamp(elevation + a_up, T(-85), T(85));

    if (side.length() > T(0)) {
      v = rotate(v, RenderDetail::unit(side), target - elevation);
    }

    m_settings.m_light = v;
  }

  // Whether a stage would draw anything the one before it did not.
  auto
  adds(const int a_stage)
  {
    const bool timed = m_settings.m_viewMode == ViewMode::CostHit || m_settings.m_viewMode == ViewMode::CostCrossing;

    // A cost view traces one ray per pixel, unshaded: the full settings add nothing to it.
    return a_stage == 1 ||
           (!timed && (m_settings.m_supersampling > 1U || m_settings.m_shadows || m_settings.m_occlusion));
  }

  // Everything a render reads is passed by value, so that a background render never sees the camera or
  // the settings change under it.
  static auto
  render(const S&                                              a_host,
         const S&                                              a_device,
         const ViewerDetail::DeviceSelection&                  a_deviceScheme,
         const Settings<T>&                                    a_frame,
         const Camera<T>                                       a_view,
         const bool                                            a_onDevice,
         Image&                                                a_image,
         Background*                                           a_job,
         const bool                                            a_asShown,
         const T                                               a_explode,
         const std::shared_ptr<const std::vector<ExplodeBox>>& a_boxes)
  {
    // On a device, the surface groups are read from their pool's mirror.
    Settings<T> frame = a_frame;

    if (a_onDevice) {
      frame.m_regions.m_surfaceGroups = a_deviceScheme.m_groups;
      frame.m_regions.m_faceMask      = a_deviceScheme.m_faceMask;
    }

    const auto draw = [&](const auto& a_hostShape, const auto& a_deviceShape, const Settings<T>& a_settings) {
      const Renderer<T> renderer(a_settings);

      if (a_onDevice && a_job != nullptr) {
        return renderer.renderOnDevice(a_deviceShape, a_view, a_image, a_job->m_cancel, &a_job->m_rows);
      }
      if (a_onDevice) {
        return renderer.renderOnDevice(a_deviceShape, a_view, a_image);
      }
      if (a_job != nullptr) {
        return renderer.render(a_hostShape, a_view, a_image, a_job->m_cancel, &a_job->m_rows);
      }

      return renderer.render(a_hostShape, a_view, a_image);
    };

    // Exploded, the view of regions as shown, its regions moved apart: its own shape, marched, with its own kernels. It
    // is built from the host's view (the device's pool cannot be read on the host) and given the device's.
    if constexpr (hasRegionVisibility<S>) {
      if (a_explode > T(0) && a_boxes != nullptr) {
        const ViewerDetail::ExplodedView<S> host(a_host.withSettings(a_frame.m_regions), *a_boxes, a_explode);

        if (a_onDevice) {
          return draw(host, host.withView(a_device.withSettings(frame.m_regions)), frame);
        }

        return draw(host, host, frame);
      }
    }

    // A cost view of regions times the queries its labels name, firstHit() and firstCrossing() of the object: its
    // tape's own, through the renderer's path for a tape, not the view's tracing of regions (finding where the region
    // changes and what is seen there), which costs more and is no query a program calls. The tape's leaves are not the
    // view's coloring keys, so its primitives are not recorded. A domain's own shape (see ownFrame below) is traced as
    // shown instead.
    if constexpr (hasRegionVisibility<S>) {
      if (!a_asShown && (frame.m_viewMode == ViewMode::CostHit || frame.m_viewMode == ViewMode::CostCrossing)) {
        Settings<T> object = frame;

        object.m_recordPrimitives = false;

        return draw(a_host.getTape(), a_device.getTape(), object);
      }
    }

    return draw(a_host, a_device, frame);
  }

  // The active domain, when a cost view shows it alone (its regions shown, every other hidden, as its Only button
  // leaves them) and the program gave its own shape (see view() with the domains' shapes); else None. The viewer shows
  // and hides regions 1 to 63 only, so only those are compared; and its own shape must have no more, so that the
  // regions kept around the domain's can all be hidden.
  auto
  ownDomain(const Settings<T>& a_frame) -> uint32_t
  {
    if constexpr (hasRegionVisibility<S>) {
      const bool timed = a_frame.m_viewMode == ViewMode::CostHit || a_frame.m_viewMode == ViewMode::CostCrossing;

      if (!timed || m_domains.empty() || m_names.getNumDomains() == 0U) {
        return Subdomains::None;
      }

      const uint32_t active = m_names.getActiveDomain();

      if (active >= m_domains.size() || m_domains[active].m_wholeRegion.size() > 64U) {
        return Subdomains::None;
      }

      const DomainSetup& domain     = m_names.getDomain(active);
      const uint32_t     numRegions = m_shape.getNumRegions();

      for (uint32_t k = 1; k < Math::min(numRegions, 64U); k++) {
        if (a_frame.m_regions.isVisible(k, numRegions) != domain.computesIn(k)) {
          return Subdomains::None;
        }
      }

      return active;
    }
    else {
      (void)a_frame;

      return Subdomains::None;
    }
  }

  auto
  frameOf(const Settings<T>& a_frame) -> Framed
  {
    const uint32_t own = ownDomain(a_frame);

    if (own == Subdomains::None) {
      return Framed{m_shape, m_deviceShape, a_frame, false, m_explodeBoxes ? m_explode : T(0), m_explodeBoxes};
    }

    const DomainShape<S>& domain = m_domains[own];

    Settings<T> frame = a_frame;

    frame.m_regions          = RegionSettings();
    frame.m_recordPrimitives = false;

    // The domain's regions shown, from the domain itself (the whole shape's regions from 64 on have no bit to read).
    const DomainSetup& setup = m_names.getDomain(own);

    for (uint32_t k = 1; k < domain.m_wholeRegion.size(); k++) {
      frame.m_regions.setVisible(k, setup.computesIn(domain.m_wholeRegion[k]));
    }

    const S& device = (own < m_deviceDomains.size()) ? m_deviceDomains[own].m_shape : domain.m_shape;

    return Framed{domain.m_shape, device, frame, true, T(0), nullptr};
  }

  // The view's name; a cost view of a domain alone on its own object says so, and what its rays find.
  auto
  viewName()
  {
    if (ownDomain(m_settings) != Subdomains::None) {
      return "Cost of the first surface of " + m_names.domainName(m_names.getActiveDomain()) +
             " per pixel, on its own object";
    }

    return std::string(viewNames[static_cast<int>(m_settings.m_viewMode)]);
  }

  // The exploded view (see ExplodedView): whether it is drawn, the shape drawn, a pick in it (where the surface is seen),
  // and a hit there moved back to where its region is, for what a pick names (the piece, the region).
  auto
  exploding()
  {
    return m_explode > T(0) && m_explodeBoxes != nullptr;
  }

  auto
  pickShown(const Settings<T>& a_frame, const T a_column, const T a_row) -> HitT<T>
  {
    if constexpr (hasRegionVisibility<S>) {
      if (exploding()) {
        const ViewerDetail::ExplodedView<S> drawn(m_shape.withSettings(a_frame.m_regions), *m_explodeBoxes, m_explode);

        return Renderer<T>(a_frame).pick(drawn, m_camera, a_column, a_row);
      }
    }

    return Renderer<T>(a_frame).pick(m_shape, m_camera, a_column, a_row);
  }

  auto
  toReal(const Settings<T>& a_frame, HitT<T> a_hit) -> HitT<T>
  {
    if constexpr (hasRegionVisibility<S>) {
      if (exploding() && a_hit.hit()) {
        const ViewerDetail::ExplodedView<S> drawn(m_shape.withSettings(a_frame.m_regions), *m_explodeBoxes, m_explode);

        Vec3T<T> back;

        (void)drawn.regionAt(a_hit.m_point, back);

        a_hit.m_point = back;
      }
    }
    else {
      (void)a_frame;
    }

    return a_hit;
  }

  // The slice view's camera turned square to the plane, from its removed side; its target, distance and field of view
  // kept (a pan or a zoom).
  auto
  aimAtSlice()
  {
    const Settings<T> frame = stageSettings(2);
    const Vec3T<T>    n     = RenderDetail::unit(frame.m_sectionNormal);

    Vec3T<T> first;
    Vec3T<T> second;

    m_camera.horizontal(first, second);

    m_camera.m_orthographic = true;
    m_camera.m_pitch = std::asin(Math::clamp(dot(n, RenderDetail::unit(m_camera.m_up)), T(-1), T(1))) * T(180) / pi<T>;
    m_camera.m_yaw   = std::atan2(dot(n, first), dot(n, second)) * T(180) / pi<T>;
  }

  // Leave the slice view: the camera and the settings as they were before it.
  auto
  leaveSlice()
  {
    if (m_slicing) {
      m_camera                        = m_beforeSlice;
      m_pivotSet                      = false;
      m_settings.m_floor              = m_sliceFloor;
      m_settings.m_shadows            = m_sliceShadows;
      m_settings.m_occlusion          = m_sliceOcclusion;
      m_settings.m_sheetOpacity       = m_sliceSheet;
      m_settings.m_sectionFillOutside = m_sliceOutside;
      m_slicing                       = false;
    }
  }

  // What is outlined from a frame of its own (see outlineOf()): in a view of regions, the surfaces of a highlighted
  // subdomain, domain or surface group, or each surface picked, along their own edges; none otherwise.
  auto
  outlineSelectors()
  {
    std::vector<SurfaceSelector> outlinedBy;

    if constexpr (hasRegionVisibility<S>) {
      const RegionSettings& regions = m_settings.m_regions;

      if (regions.m_highlightRegions != 0U) {
        // Every surface with a highlighted region on either side.
        for (uint32_t k = 0; k < 64U && outlinedBy.size() < RegionSettings::MaxSelected; k++) {
          if (regions.isRegionHighlighted(k)) {
            outlinedBy.push_back(SurfaceSelector::region(k));
          }
        }
      }
      else if (regions.m_highlightGroup != RegionSettings::None) {
        // The highlighted surface group's selectors (the remaining surfaces, which no selector names, are not).
        for (uint32_t i = 0; i < m_edited.getNumSelectors() && outlinedBy.size() < RegionSettings::MaxSelected; i++) {
          const SurfaceSelector selector = m_edited.getSelector(i);

          if (m_edited.getSurfaceGroupOfSelector(i) == regions.m_highlightGroup && !selector.m_rest) {
            outlinedBy.push_back(selector);
          }
        }
      }
      else if (m_settings.m_highlightPrimitive == RegionSettings::Selected) {
        for (const Picked& entry : m_selection) {
          outlinedBy.push_back(entry.m_selector);
        }
      }
    }

    return outlinedBy;
  }

  auto
  editNames()
  {
    std::vector<std::string> list;

    for (uint32_t g = 0; g < m_edited.getNumSurfaceGroups(); g++) {
      list.push_back(m_names.surfaceGroup(g, false));
    }

    return list;
  }

  // The text the viewer shows (the status, the overlay of menus, the panel) and the marks over the frame, from the frame
  // last shown and the viewer's state; composed again, without rendering, when only that state changes (the point
  // under the cursor, a measurement).
  void
  composeText()
  {
    // The overlay's text, at a size that stays readable on a window with many pixels.
    const auto percent = [](const uint64_t a_part, const uint64_t a_whole) {
      return fixed(100.0 * double(a_part) / double(Math::max(a_whole, uint64_t(1))), 1) + "%";
    };
    const auto onOff = [](const bool a_on) { return a_on ? "on" : "off"; };
    const auto point = [](const Vec3T<T>& a_v, const int a_decimals) {
      return "(" + fixed(double(a_v[0]), a_decimals) + ", " + fixed(double(a_v[1]), a_decimals) + ", " +
             fixed(double(a_v[2]), a_decimals) + ")";
    };

    const char* coloring = (m_settings.m_colorBy == ColorBy::Normal)      ? "Colored by normal"
                           : (m_settings.m_colorBy == ColorBy::Primitive) ? "Colored by object"
                                                                          : "Colored in one color";

    const bool costView = m_settings.m_viewMode == ViewMode::CostHit || m_settings.m_viewMode == ViewMode::CostCrossing;

    // A cost view: its scale's ends in the frame's unit, and its rays per second (the colorbar shows the scale).
    const std::string view =
      viewName() + ((costView && m_shownStats.m_costUnit != CostUnit::None)
                      ? ", " + costText(m_shownStats.m_costLow, m_shownStats.m_costUnit) + " to " +
                          costText(m_shownStats.m_costHigh, m_shownStats.m_costUnit) + " (dark to bright)" +
                          (m_shownStats.m_costUnit == CostUnit::Cycles ? ", elapsed on the GPU, waits included" : "") +
                          ", " + rateText(m_shownStats.m_raysPerSecond)
                      : std::string());

    // The primitives seen through.
    std::string hidden;

    for (uint32_t i = 0; i < Settings<T>::HiddenPrimitives; i++) {
      if (m_settings.m_hidden[i] != Settings<T>::NoPrimitive) {
        hidden += (hidden.empty() ? "" : ", ") + std::to_string(m_settings.m_hidden[i]);
      }
    }

    const std::string object = primitivesAreFaces<S> ? "face" : "object";

    // Each menu's state, in the order of keys(): what a reader needs, and with details (D) the numbers behind it.
    struct MenuState
    {
      std::vector<std::string> m_now;
      std::vector<std::string> m_details;
    };

    const std::string pickedWhat =
      !m_picked ? std::string("Nothing picked")
                : (primitivesAreFaces<S> ? "Picked face " : "Picked object ") + std::to_string(m_pick.m_primitive);

    std::vector<MenuState> states{
      {{"Yaw " + fixed(double(m_camera.m_yaw), 1) + ", pitch " + fixed(double(m_camera.m_pitch), 1) + ", distance " +
          fixed(double(m_camera.m_distance), 2) +
          (m_camera.m_nearClip > T(0) ? ", near clip " + fixed(double(m_camera.m_nearClip), 3) : std::string()),
        std::string(m_camera.m_orthographic ? "Orthographic" : "Perspective") + ", field of view " +
          fixed(double(m_camera.m_fieldOfView), 0)},
       {"Target " + point(m_camera.m_target, 3) + ", near clip " + fixed(double(m_camera.m_nearClip), 3),
        std::string("Light ") + (m_settings.m_lightFromCamera ? "from the camera, " : "in the scene, ") +
          point(m_settings.m_light, 2) + ", intensity " + fixed(double(m_settings.m_lightIntensity), 2) + ", ambient " +
          fixed(double(m_settings.m_ambient), 2) + ", fill " + fixed(double(m_settings.m_fillIntensity), 2),
        "Highlights of strength " + fixed(double(m_settings.m_specular), 2) + ", tightness " +
          fixed(double(m_settings.m_shininess), 0)}},
      {{view + ", on the " + (m_onDevice ? "GPU" : "CPU"),
        std::string("Shadows ") + onOff(m_settings.m_shadows) + ", ambient occlusion " + onOff(m_settings.m_occlusion) +
          ", floor " + onOff(m_settings.m_floor) + ", look " + lookName(Look(currentLook()))},
       {std::string(coloring) + (exploding() ? ", exploded by " + fixed(double(m_explode), 2) : std::string()),
        std::to_string(m_settings.m_supersampling * m_settings.m_supersampling) + " rays per pixel (" +
          std::to_string(m_settings.m_supersampling) + " x " + std::to_string(m_settings.m_supersampling) + ")"}},
      {{std::string("Cut: ") + sectionNames[m_sectionMode] +
          ((m_sectionMode != 0)
             ? std::string(m_sectionFlip ? ", reversed" : "") +
                 std::string(!m_sectionGhost                     ? ""
                             : (m_sectionSolid != m_sectionSwap) ? ", both sides solid"
                                                                 : ", the other side ghosted") +
                 ", moved " + fixed(double(m_sectionOffset), 3) +
                 (m_slicing ? ", slice view at " + fixed(double(dot(m_planePoint, m_planeNormal)), 3) : std::string()) +
                 (m_cutaway ? ", clean cutaway" : "")
             : std::string()),
        (m_settings.m_isoSpacing > T(0)) ? "Lines of equal distance every " + fixed(double(m_settings.m_isoSpacing), 4)
                                         : std::string("No lines of equal distance")},
       {"Contour " + fixed(double(m_settings.m_contourWidth), 1) + " pixels wide, sheet " +
          fixed(100.0 * double(m_settings.m_sheetOpacity), 0) + "% opaque, cut face " +
          fixed(100.0 * double(m_settings.m_cutOpacity), 0) + "% opaque",
        m_cursorOn ? "Under the cursor " + point(m_cursorPoint, 3) + ", distance " + fixed(double(m_cursorValue), 4)
                   : std::string("Nothing under the cursor on the plane")}},
      {{pickedWhat,
        hidden.empty() ? std::string("Every surface opaque") : "Seen through: " + object + " " + hidden,
        (m_measured == 2)   ? "Measured " + fixed(double((m_measureB - m_measureA).length()), 4)
        : (m_measured == 1) ? std::string("Measuring: Shift + click the second point")
                            : std::string("Nothing measured"),
        m_probed ? "Probe at " + point(m_probePoint, 3) + ", distance " +
                     fixed(double(RenderDetail::shownAs(m_shape, m_settings).signedDistance(m_probePoint)), 4)
                 : std::string("No probe: right click a point")},
       {m_picked ? "Picked at " + point(m_pick.m_point, 3) + ", normal " + point(m_pick.m_normal, 2)
                 : std::string("No picked point"),
        (m_depthHits.empty() ? std::string("Not stepping through surfaces")
                             : "Surface " + std::to_string(m_depthIndex + 1) + " of " +
                                 std::to_string(m_depthHits.size()) + " under the cursor") +
          ((m_settings.m_peel == 0U)   ? std::string()
           : (m_settings.m_peel == 1U) ? std::string(", 1 surface peeled")
                                       : ", " + std::to_string(m_settings.m_peel) + " surfaces peeled"),
        (m_measured == 2) ? "Along x, y, z " + point(m_measureB - m_measureA, 4) + ", from " + point(m_measureA, 3)
                          : std::string("No measurement")}},
      {{}, {}}};

    // The regions' menu and the panel, for a shape whose regions can be shown (see RegionView).
    m_panel.clear();

    if constexpr (hasRegionVisibility<S>) {
      const RegionSettings& regions = m_settings.m_regions;
      const DomainSetup&    setup   = m_edited;

      // Names, with their numbers only with details.
      const auto region  = [&](const uint32_t a_region) { return m_names.region(a_region, m_details); };
      const auto surface = [&](const uint32_t a_surface) { return m_names.surface(a_surface, m_details); };
      const auto group   = [&](const uint32_t a_group) { return m_names.surfaceGroup(a_group, m_details); };

      // A piece in words: its surface (and part, with details) between its owner and its neighbor.
      const auto pieceWords = [&](const SurfaceRef<T>& a_piece) {
        return surface(a_piece.m_surface) + (m_details ? ", part " + std::to_string(a_piece.m_part) : std::string()) +
               ", between " + region(a_piece.m_ownerRegion) + " and " + region(a_piece.m_neighborRegion);
      };

      // A selector in words: what surfaces, then where.
      const auto selectorWords = [&](const SurfaceSelector& a_selector) {
        constexpr uint32_t Any = SurfaceSelector::Any;

        if (a_selector.m_rest) {
          return std::string("All remaining surfaces (those no other entry holds)");
        }

        const bool hasSurface = a_selector.m_surface != Any;
        const bool hasPart    = a_selector.m_part != Any;
        const bool hasRegions = a_selector.m_regionA != Any;
        const bool hasLabel   = a_selector.m_label != Any;
        const bool hasMater   = a_selector.m_materialA != Any;

        std::string words = hasSurface ? surface(a_selector.m_surface) +
                                           (hasPart ? ", part " + std::to_string(a_selector.m_part) : std::string())
                            : hasLabel ? "Surfaces labeled " + m_names.surfaceLabel(a_selector.m_label, m_details)
                                       : std::string("All surfaces");

        if (hasSurface && !hasRegions && !hasMater) {
          return "All of " + words;
        }

        if (hasRegions) {
          words += (a_selector.m_regionB != Any)
                     ? ", between " + region(a_selector.m_regionA) + " and " + region(a_selector.m_regionB)
                     : " of " + region(a_selector.m_regionA);
        }

        if (hasMater) {
          words += (a_selector.m_materialB != Any)
                     ? ", between materials " + m_names.material(a_selector.m_materialA, m_details) + " and " +
                         m_names.material(a_selector.m_materialB, m_details)
                     : " of material " + m_names.material(a_selector.m_materialA, m_details);
        }

        return words;
      };

      const auto keyName = [&](const uint32_t a_key) {
        if (a_key == RegionSettings::None) {
          return std::string("nothing");
        }

        switch (regions.m_coloring) {
        case RegionColoring::Region: {
          return region(a_key);
        }
        case RegionColoring::Material: {
          return m_names.material(a_key, m_details);
        }
        case RegionColoring::SurfaceLabel: {
          return m_names.surfaceLabel(a_key, m_details);
        }
        case RegionColoring::Surface: {
          return surface(a_key);
        }
        case RegionColoring::Interface: {
          return "between " + region(a_key >> 16U) + " and " + region(a_key & 0xFFFFU);
        }
        case RegionColoring::SurfaceGroup: {
          return group(a_key);
        }
        default: {
          return "part " + std::to_string(a_key);
        }
        }
      };

      // The regions' menu shows what the panel does not: what is shown alone or seen through.
      std::string through;

      for (uint32_t i = 0; i < RegionSettings::MaxSeenThrough; i++) {
        if (regions.m_through[i] != RegionSettings::None) {
          through += (through.empty() ? "" : "; ") + keyName(regions.m_through[i]);
        }
      }

      states.insert(states.end() - 1,
                    MenuState{{(regions.m_only != RegionSettings::None) ? "Showing only " + keyName(regions.m_only)
                                                                        : std::string("Showing everything visible"),
                               through.empty() ? std::string("Nothing seen through") : "Seen through: " + through},
                              {}});

      // What the section plane shows: the whole domain's functions, a subdomain's, or the visible regions'.
      if (regions.m_sectionDomain && m_names.getNumDomains() > 0U) {
        states[2].m_now.push_back("Section shows: every subdomain's function of " +
                                  m_names.domainName(m_names.getActiveDomain()));
      }
      else if (regions.m_sectionRegions != 0U) {
        std::string field = "Section shows: the function of a set of regions";

        for (uint32_t d = 0;
             m_names.getNumDomains() > 0U && d < m_names.getDomain(m_names.getActiveDomain()).getNumSubdomains();
             d++) {
          if (subdomainAllRegions(d) == regions.m_sectionRegions) {
            field = "Section shows: the function of subdomain " + m_names.subdomain(d, m_details) + " of " +
                    m_names.domainName(m_names.getActiveDomain());
          }
        }

        states[2].m_now.push_back(field);
      }
      else {
        states[2].m_now.push_back("Section shows: the visible regions' function");
      }

      // In the status, the picked piece in words.
      states[3].m_now.front() = (m_selection.size() > 1U)
                                  ? "Picked: " + std::to_string(m_selection.size()) + " together"
                                : m_picked ? "Picked: " + pieceWords(m_shape.pieceAt(m_pick.m_point, m_pick.m_normal))
                                : !m_selection.empty() ? std::string("Picked") // a node (PickNode): its level follows
                                                       : std::string("Nothing picked");

      // The last pick's level, when it is above the part clicked.
      if (!m_selection.empty() && m_selection.back().m_level > 0U) {
        states[3].m_now.front() += "; " + levelWords(m_selection.back());
      }

      // The panel: lines, buttons (clicked) and swatches (a key's color).
      const auto line = [&](const std::string& a_text) { m_panel.push_back(PanelRow{a_text, {}, 0U}); };

      const auto swatch = [&](const uint32_t a_key) { m_panel.back().m_swatch = swatchOf(a_key); };

      const auto button = [&](const std::string& a_label, const PanelAction a_action, const uint32_t a_value) {
        std::string& text = m_panel.back().m_text;

        text += (text.empty() || text.back() == ' ') ? "" : " ";

        const std::size_t begin = text.size();

        text += "[" + a_label + "]";

        m_panel.back().m_spans.push_back(PanelSpan{begin, text.size(), a_action, a_value});
      };

      // A whole line that acts when clicked anywhere on it.
      const auto clickable = [&](const std::string& a_text, const PanelAction a_action, const uint32_t a_value) {
        line(a_text);

        m_panel.back().m_spans.push_back(PanelSpan{0, std::size_t(-1), a_action, a_value});
      };

      line("");
      button(m_details ? "Hide details" : "Show details", PanelAction::Details, 0U);

      // The exploded view: on or off, and its factor, stepped or typed.
      line("");
      button(exploding() ? "* Exploded" : "Explode", PanelAction::Explode, 0U);

      if (m_typingExplode) {
        line("  by > " + m_explodeText + "_");
      }
      else {
        line("  by " + fixed(double(exploding() ? m_explode : m_explodeLast), 2));
        button("-", PanelAction::ExplodeLess, 0U);
        button("+", PanelAction::ExplodeMore, 0U);
        button("Type", PanelAction::ExplodeType, 0U);
      }

      line("");
      // The domains, one a line; under the active one, its subdomains and the regions each computes in. A button
      // reads what it will do; one that is on is starred.
      if (m_names.getNumDomains() > 0U) {
        const DomainSetup& domain = m_names.getDomain(m_names.getActiveDomain());
        const uint64_t     lit    = regions.m_highlightRegions;

        // Whether every drawn region of a set is hidden (false for none).
        const auto allHidden = [&](const uint64_t a_mask) {
          bool all = a_mask != 0U;

          for (uint32_t k = 1; k < 64U; k++) {
            if (((a_mask >> k) & 1U) != 0U) {
              all = all && !regions.isVisible(k, m_shape.getNumRegions());
            }
          }

          return all;
        };

        line("Domains (click one to see it highlighted, and its subdomains)");

        for (uint32_t i = 0; i < m_names.getNumDomains(); i++) {
          if (i != m_names.getActiveDomain()) {
            line("    ");
            button(m_names.domainName(i), PanelAction::SelectDomain, i);

            continue;
          }

          // The active domain, marked, and starred while highlighted.
          const uint64_t drawn = subdomainRegions(Subdomains::None);

          line("  > ");
          button(std::string((drawn != 0U && lit == drawn) ? "* " : "") + m_names.domainName(i),
                 PanelAction::SelectDomain,
                 i);
          button(allHidden(drawn) ? "Show" : "Hide", PanelAction::HideDomain, 0U);
          button("Only", PanelAction::OnlyDomain, 0U);

          // Its subdomains, each with its regions.
          for (uint32_t d = 0; d < domain.getNumSubdomains(); d++) {
            std::string in;

            for (uint32_t k = 0; k < m_shape.getNumRegions(); k++) {
              if (domain.subdomainOf(k) == d) {
                in += (in.empty() ? "" : ", ") + ((k == 0U) ? region(k) + " (outside everything)" : region(k));
              }
            }

            // Its drawn regions (the background is never drawn: nothing of it to hide or show alone), and all of
            // them, the background's included, whose surfaces a highlight lights.
            const uint64_t mask = subdomainRegions(d);
            const uint64_t all  = subdomainAllRegions(d);

            // Its name highlights it (starred while it is), then its regions.
            line("      ");
            button(std::string((all != 0U && lit == all) ? "* " : "") + "Subdomain " + m_names.subdomain(d, m_details),
                   PanelAction::HighlightSubdomain,
                   d);

            if (mask != 0U) {
              button(allHidden(mask) ? "Show" : "Hide", PanelAction::HideSubdomain, d);
              button("Only", PanelAction::OnlySubdomain, d);
            }

            line("          " + in);
          }
        }

        line("  ");
        button("Show all regions", PanelAction::ShowAllRegions, 0U);
        line("");
      }

      line("Color by");
      line("  ");

      for (uint32_t c = 0; c < std::size(colorChoices); c++) {
        const ColorChoice& choice  = colorChoices[c];
        const bool         current = m_settings.m_colorBy == choice.m_colorBy &&
                             (choice.m_colorBy != ColorBy::Primitive || regions.m_coloring == choice.m_coloring);

        if (c == 4U) {
          line("  ");
        }

        button(std::string(current ? "* " : "") + choice.m_label, PanelAction::ColorBy, c);
      }

      line("");
      // What a click picks, what is picked, and the ways to add it to the current surface group.
      const std::vector<Picked> chosen  = pickedNow();
      const bool                byPart  = m_pickMode == PickMode::Surface;
      const bool                several = chosen.size() > 1U;

      // The probed point: where it is, the region it is in, the active domain's subdomain and functions there, and the
      // nearest surface of its region with its surface group.
      if (m_probed) {
        const auto&    tape = m_shape.getTape();
        const uint32_t in   = tape.region(m_probePoint);

        line("Probe (right click; on the background, clears it)");
        line("  At " + point(m_probePoint, 4) + ", in " + region(in));

        if (m_names.getNumDomains() > 0U) {
          // The active domain built for the readout alone, in a pool of its own.
          Pool           tables(hostMemoryResource());
          const Domain   domain(tables, tape, m_names.getDomain(m_names.getActiveDomain()));
          const uint32_t sub   = domain.subdomainAt(m_probePoint);
          const uint32_t count = domain.getNumSubdomainFunctions();

          std::vector<T> values(count);

          domain.signedDistances(m_probePoint, values.data(), count);

          line("  " + m_names.domainName(m_names.getActiveDomain()) + ": " +
               ((sub == Subdomains::None) ? std::string("excluded")
                                          : "in subdomain " + m_names.subdomain(sub, m_details)));

          for (uint32_t l = 0; l < count; l++) {
            line("    " +
                 ((l + 1U == count) ? std::string("Excluded") : "Subdomain " + m_names.subdomain(l, m_details)) +
                 ": function " + fixed(double(values[l]), 4));
          }
        }

        const SurfaceRef<T> nearest = tape.closestSurface(m_probePoint, in);

        if (nearest.m_surface != SurfaceRef<T>::None) {
          const uint32_t holds = setup.surfaceGroupOf(nearest);

          line("  Nearest surface " + pieceWords(nearest));
          line("    " + ((holds == SurfaceGroups::None) ? std::string("In no surface group") : "In " + group(holds)) +
               ", region's function " + fixed(double(tape.signedDistance(m_probePoint, in)), 4));
        }

        line("");
      }

      line("Pick");
      line("  ");
      button(std::string(byPart ? "* " : "") + "Surface (the part clicked)", PanelAction::PickMode, 0U);
      button(std::string(byPart ? "" : "* ") + "Region", PanelAction::PickMode, 1U);
      line("  Ctrl + click picks several; ] and [ step the last out to the levels above it and back in");

      if (chosen.empty()) {
        line("  Nothing picked: click a surface");
      }
      else {
        line(several ? "  Picked (" + std::to_string(chosen.size()) + ")" : std::string("  Picked"));

        for (std::size_t i = 0; i < chosen.size(); i++) {
          const SurfaceRef<T>& piece = chosen[i].m_piece;

          if (byPart) {
            const uint32_t in = setup.surfaceGroupOf(piece);

            line("    " + surface(piece.m_surface) + ", part " + std::to_string(piece.m_part) + ", between " +
                 region(piece.m_ownerRegion) + " and " + region(piece.m_neighborRegion) +
                 ((in == SurfaceGroups::None) ? std::string(", in no surface group") : ", in " + group(in)));

            if (chosen[i].m_level > 0U) {
              line("      " + levelWords(chosen[i]) + ((i + 1U == chosen.size()) ? " (] and [ step it)" : ""));
            }
          }
          else {
            line("    " + region(chosen[i].m_selector.m_regionA) + ", all its surfaces");
          }

          if (several) {
            button("x", PanelAction::Unpick, uint32_t(i));
          }
        }

        if (!several && m_details) {
          line("    At " + point(m_pick.m_point, 3) + ", normal " + point(m_pick.m_normal, 2));
        }

        if (!m_selection.empty()) {
          line("    ");
          button("Pick nothing", PanelAction::UnpickAll, 0U);
        }

        // The ways to add them, each saying what it adds and how much of the object that is.
        line("  Add to " +
             ((setup.getNumSurfaceGroups() > 0U) ? group(m_currentGroup) : std::string("a new surface group")));

        const SurfaceRef<T>& first = chosen.front().m_piece;

        std::vector<std::pair<PanelAction, std::string>> ways;

        if (byPart) {
          ways.emplace_back(PanelAction::AddPicked, several ? "These parts" : "This part");
          ways.emplace_back(PanelAction::AddPiece,
                            several ? "Their whole pieces, all parts" : "The whole piece, all parts");
          ways.emplace_back(PanelAction::AddSurface,
                            several ? std::string("All of their surfaces") : "All of " + surface(first.m_surface));
          ways.emplace_back(PanelAction::AddRegion,
                            several ? std::string("All surfaces of their regions")
                                    : "All surfaces of " + region(first.m_ownerRegion));
        }
        else {
          ways.emplace_back(PanelAction::AddPicked,
                            several ? std::string("All surfaces of these regions") : std::string("All its surfaces"));
        }

        ways.emplace_back(PanelAction::AddInterface,
                          several ? std::string("Everything between their two regions")
                                  : "Everything between " + region(first.m_ownerRegion) + " and " +
                                      region(first.m_neighborRegion));

        for (const auto& [action, words] : ways) {
          std::vector<SurfaceSelector> selectors;

          for (const Picked& entry : chosen) {
            selectors.push_back((action == PanelAction::AddPicked) ? entry.m_selector
                                                                   : selectorFor(action, entry.m_piece));
          }

          line("    ");
          button(words, action, 0U);
          m_panel.back().m_text += "  " + piecesOfAll(selectors);
        }

        if (setup.getNumSurfaceGroups() > 0U) {
          line("  ");
          button("Remove from " + group(m_currentGroup), PanelAction::RemovePiece, 0U);
        }
      }

      line("");
      line("Regions (box: shown, ~ translucent, off; name: highlight)");

      // The regions' states are 64-bit masks (RegionSettings): from region 64 on, a region is always shown, opaque.
      if (m_shape.getNumRegions() > 64U) {
        line("  Regions from 64 on (" + std::to_string(m_shape.getNumRegions() - 64U) +
             " here) are always shown and opaque: their boxes do nothing");
      }

      // What else hides or fades surfaces, beside the boxes below: the keys seen through (T, or stepping), the key shown
      // alone (L), the surface groups made translucent or hidden, and the camera inside a region; with a way to undo
      // all but the camera (the regions' own boxes are kept).
      {
        std::vector<std::string> others;
        std::string              seen;

        for (uint32_t i = 0; i < RegionSettings::MaxSeenThrough; i++) {
          if (regions.m_through[i] != RegionSettings::None) {
            seen += (seen.empty() ? "" : ", ") + keyName(regions.m_through[i]);
          }
        }

        if (!seen.empty()) {
          others.push_back("seen through: " + seen + " (T)");
        }

        if (regions.m_only != RegionSettings::None) {
          others.push_back("showing only " + keyName(regions.m_only) + " (L)");
        }

        for (uint32_t g = 0; g < setup.getNumSurfaceGroups(); g++) {
          if (regions.isSurfaceGroupHidden(g)) {
            others.push_back("surface group " + group(g) + " hidden");
          }
          else if (regions.isSurfaceGroupSeenThrough(g)) {
            others.push_back("surface group " + group(g) + " translucent");
          }
        }

        const bool inside = m_shownStats.m_cameraInside;

        if (inside) {
          others.push_back("the camera is inside " + region(m_shape.getTape().region(m_camera.eye())) + " (zoom out)");
        }

        if (!others.empty()) {
          line("  Also hiding or fading surfaces:");

          for (const std::string& other : others) {
            line("    " + other);
          }

          if (!seen.empty() || regions.m_only != RegionSettings::None || regions.m_hiddenGroups != 0U ||
              regions.m_throughGroups != 0U) {
            line("    ");
            button("Make all opaque", PanelAction::MakeOpaque, 0U);
          }
        }
      }

      // The background, everything outside: never drawn, but named, with its material's color.
      line("      " + region(0) + ", outside everything" +
           (regions.isRegionHighlighted(0) && regions.m_highlightRegions == 1U ? " (highlighted)" : ""));

      m_panel.back().m_spans.push_back(PanelSpan{6, m_panel.back().m_text.size(), PanelAction::HighlightRegion, 0U});

      if (m_settings.m_colorBy == ColorBy::Primitive && regions.m_coloring == RegionColoring::Material) {
        swatch(m_names.materialOf(0));
      }

      for (uint32_t k = 1; k < m_shape.getNumRegions(); k++) {
        const bool inDomain =
          m_names.getNumDomains() > 0U && m_names.getDomain(m_names.getActiveDomain()).computesIn(k);

        // The box shows or hides the region; its name highlights its surfaces.
        const bool shown       = regions.isVisible(k, m_shape.getNumRegions());
        const bool translucent = shown && regionSeenThrough(k);

        line(std::string(!shown        ? "  [ ] "
                         : translucent ? "  [~] "
                                       : "  [x] ") +
             region(k) + (inDomain ? ", in the domain" : "") + (translucent ? ", translucent" : "") +
             ((k < 64U && regions.m_highlightRegions == (uint64_t(1) << k)) ? " (highlighted)" : ""));

        m_panel.back().m_spans.push_back(PanelSpan{2, 5, PanelAction::ToggleRegion, k});
        m_panel.back().m_spans.push_back(PanelSpan{6, m_panel.back().m_text.size(), PanelAction::HighlightRegion, k});

        if (m_settings.m_colorBy == ColorBy::Primitive && regions.m_coloring == RegionColoring::Region) {
          swatch(k);
        }
        else if (m_settings.m_colorBy == ColorBy::Primitive && regions.m_coloring == RegionColoring::Material) {
          swatch(m_names.materialOf(k));
        }
      }

      line("");
      line("Surface groups (click to select and highlight)");

      for (uint32_t g = 0; g < setup.getNumSurfaceGroups(); g++) {
        if (g == m_renaming) {
          line("  > " + m_renameText + "_");
          line("      Type its name; Enter keeps it, Esc cancels");

          continue;
        }

        line(std::string(g == m_currentGroup ? "  > " : "    "));

        m_panel.back().m_text += group(g) + ((regions.m_highlightGroup == g) ? " (highlighted)" : "") +
                                 (regions.isSurfaceGroupHidden(g)        ? " (hidden)"
                                  : regions.isSurfaceGroupSeenThrough(g) ? " (translucent)"
                                                                         : "");
        m_panel.back().m_spans.push_back(PanelSpan{0, m_panel.back().m_text.size(), PanelAction::CurrentGroup, g});

        if (m_settings.m_colorBy == ColorBy::Primitive && regions.m_coloring == RegionColoring::SurfaceGroup) {
          swatch(g);
        }

        button(regions.isSurfaceGroupHidden(g)        ? "Show"
               : regions.isSurfaceGroupSeenThrough(g) ? "Hide"
                                                      : "Translucent",
               PanelAction::HideGroup,
               g);
        button("Rename", PanelAction::RenameGroup, g);

        button("Copy", PanelAction::CopyGroup, g);

        button("Delete", PanelAction::DeleteGroup, g);

        for (uint32_t i = 0; i < setup.getNumSelectors(); i++) {
          if (setup.getSurfaceGroupOfSelector(i) == g) {
            line("        " + selectorWords(setup.getSelector(i)) + ": " + piecesOf(setup.getSelector(i)) +
                 (shadowed(setup.getSelector(i), g) ? " (all held by another surface group first)" : ""));
            button("x", PanelAction::RemoveSelector, i);
          }
        }
      }

      line("  ");

      button("+ New surface group", PanelAction::NewGroup, 0U);

      if (setup.getNumSurfaceGroups() > 0U) {
        button("Add remaining surfaces to " + group(m_currentGroup), PanelAction::AddRest, 0U);
      }

      // The pieces the object may have: those found, those possible but not found, and how the surface groups cover them.
      const std::vector<PieceCoverage>& covered = coverages();

      uint32_t found       = 0;
      uint32_t unassigned  = 0;
      uint32_t partly      = 0;
      bool     findableGap = false;

      uint32_t touched = 0;

      for (std::size_t c = 0; c < m_possible.size(); c++) {
        if (!relevant(c)) {
          continue;
        }

        touched++;
        found += (m_foundOf[c] != std::size_t(-1)) ? 1U : 0U;
        unassigned += (covered[c].m_coverage == Coverage::None) ? 1U : 0U;
        partly += (covered[c].m_coverage == Coverage::Partly) ? 1U : 0U;
        findableGap = findableGap || (covered[c].m_coverage != Coverage::Full && m_foundOf[c] != std::size_t(-1));
      }

      const uint32_t notFound = touched - found;

      line("");
      line((m_names.getNumDomains() > 0U)
             ? "Pieces of surface " + m_names.domainName(m_names.getActiveDomain()) + " touches"
             : std::string("Pieces of surface"));
      line("  " + std::to_string(found) + " found" +
           ((notFound > 0U) ? ", " + std::to_string(notFound) + " more possible but not found" : std::string()));
      line((unassigned + partly == 0U) ? std::string("  All in a surface group")
                                       : "  " + std::to_string(unassigned) + " in no surface group" +
                                           ((partly > 0U) ? ", " + std::to_string(partly) + " partly" : std::string()));

      if (m_details) {
        line("  Found by 64 x 64 rays along each axis; possible ones from the expression");
      }

      line("  ");

      if (findableGap) {
        button("Next unassigned", PanelAction::NextUnassigned, 0U);
      }

      button(m_listPieces ? "Hide list" : "List", PanelAction::ListPieces, 0U);

      if (m_listPieces) {
        for (std::size_t c = 0, listedPieces = 0; c < m_possible.size() && listedPieces < 40U; c++) {
          if (!relevant(c)) {
            continue;
          }

          listedPieces++;

          SurfaceRef<T> s;

          s.m_surface        = m_possible[c].m_surface;
          s.m_ownerRegion    = m_possible[c].m_ownerRegion;
          s.m_neighborRegion = m_possible[c].m_neighborRegion;

          const PieceCoverage& in   = covered[c];
          const bool           seen = m_foundOf[c] != std::size_t(-1);
          std::string          words =
            surface(s.m_surface) + ", between " + region(s.m_ownerRegion) + " and " + region(s.m_neighborRegion) + ": ";

          words += (in.m_coverage == Coverage::None)            ? std::string("none")
                   : (in.m_coverage == Coverage::Partly)        ? std::string("partly")
                   : (in.m_surfaceGroup != SurfaceGroups::None) ? group(in.m_surfaceGroup)
                                                                : std::string("several surface groups");

          if (!seen) {
            words += " (possible, not found)";
          }
          else if (m_details) {
            std::string parts;

            for (const uint32_t part : m_pieces[m_foundOf[c]].m_parts) {
              parts += (parts.empty() ? "" : ", ") + std::to_string(part);
            }

            words += " (parts " + parts + "; crossed " + std::to_string(m_pieces[m_foundOf[c]].m_crossings) + " times)";
          }

          if (seen) {
            clickable("    " + words, PanelAction::PickPiece, static_cast<uint32_t>(c));
          }
          else {
            line("    " + words);
          }
        }

        if (touched > 40U) {
          line("    And " + std::to_string(touched - 40U) + " more");
        }
      }
    }

    const std::vector<KeyGroup>& groups = m_menus;

    // The status: the frame, what is picked (and the frame's statistics, with details), then the row of menus, the
    // one shown in brackets. Every key works whichever menu is shown.
    std::vector<std::string> lines{std::string(m_shownWhat) + ", " + std::to_string(m_shownWidth) + " x " +
                                   std::to_string(m_shownHeight) + " pixels in " + fixed(1000.0 * m_shownSeconds, 0) +
                                   " ms on the " + (m_onDevice ? "GPU" : "CPU")};

    if (m_details) {
      lines.emplace_back("Rays " + std::to_string(m_shownStats.m_rays) + ", hits " +
                         percent(m_shownStats.m_hits, m_shownStats.m_rays) + ", seen from inside " +
                         std::to_string(m_shownStats.m_insideHits) + ", unresolved " +
                         std::to_string(m_shownStats.m_unresolved));
    }

    lines.emplace_back(states[3].m_now.front());

    // From inside a region (the air around an object, zoomed into), its outer faces cannot show as a block.
    if (m_shownStats.m_cameraInside) {
      std::string where = "the solid";

      if constexpr (hasRegionVisibility<S>) {
        where = m_names.region(m_shape.getTape().region(m_camera.eye()));
      }

      lines.emplace_back("The camera is inside " + where + ": zoom out to see it from outside");
    }

    std::string tabs;

    for (std::size_t g = 0; g < groups.size(); g++) {
      const bool shown = m_overlayOn && g == m_menu;

      tabs += (g > 0 ? "  " : "") + std::string(shown ? "[" : "") + "F" + std::to_string(g + 1) + " " +
              groups[g].m_short + (shown ? "]" : "");
    }

    m_status = lines;

    lines.emplace_back(tabs);
    lines.emplace_back(m_overlayOn ? "Tab: next menu, H: hide, D: details" : "H: show the menu, D: details");

    // The menu shown: its state, then its keys under their headings.
    if (m_overlayOn && m_menu < groups.size()) {
      lines.emplace_back("");
      lines.emplace_back(groups[m_menu].m_title);
      lines.emplace_back("  Now");

      for (const std::string& state : states[m_menu].m_now) {
        lines.emplace_back("    " + state);
      }

      if (m_details) {
        for (const std::string& state : states[m_menu].m_details) {
          lines.emplace_back("    " + state);
        }
      }

      if (groups[m_menu].m_keys.empty() || groups[m_menu].m_keys.front().m_keys != nullptr) {
        lines.emplace_back("  Keys");
      }

      for (const KeyHelp& key : groups[m_menu].m_keys) {
        if (key.m_keys == nullptr) {
          lines.emplace_back(std::string("  ") + key.m_what);

          continue;
        }

        char text[160];

        std::snprintf(text, sizeof(text), "    %-20s %s", key.m_keys, key.m_what);
        lines.emplace_back(text);
      }
    }

    // Every line leads with a capital letter, past its indentation and markers.
    for (std::vector<std::string>* text : {&lines, &m_status}) {
      for (std::string& l : *text) {
        l = sentenceCase(l);
      }
    }

    for (PanelRow& row : m_panel) {
      row.m_text = sentenceCase(row.m_text);
    }

    m_overlay = std::move(lines);

    composeMarks();
  }

  // The point under the cursor (frame pixels) on the section plane, within the shape's box, and the
  // shape's value there: the ray PixelQuery casts through it, met with the plane.
  void
  readCursor(const float a_x, const float a_y)
  {
    const Settings<T> frame = stageSettings(2);

    Vec3T<T> origin;
    Vec3T<T> along;

    rayThrough(a_x, a_y, origin, along);

    const Vec3T<T> normal = RenderDetail::unit(frame.m_sectionNormal);
    const T        rate   = dot(along, normal);

    m_cursorOn = false;

    if (rate != T(0)) {
      const Vec3T<T> p = origin + (dot(frame.m_sectionPoint - origin, normal) / rate) * along;

      m_cursorOn = std::isfinite(m_diag) && m_diag > T(0);

      for (int k = 0; k < 3 && m_cursorOn; k++) {
        const T margin = T(0.05) * (m_box.getHighCorner()[k] - m_box.getLowCorner()[k]);

        m_cursorOn = p[k] >= m_box.getLowCorner()[k] - margin && p[k] <= m_box.getHighCorner()[k] + margin;
      }

      if (m_cursorOn) {
        m_cursorPoint = p;
        // A view of regions gives the section's field there: a subdomain's function, when the section shows one.
        if constexpr (hasRegionVisibility<S>) {
          const auto shown = RenderDetail::shownAs(m_shape, m_settings);

          m_cursorValue = (m_settings.m_regions.m_sectionRegions != 0U || m_settings.m_regions.m_sectionDomain)
                            ? shown.contourValue(p)
                            : shown.signedDistance(p);
        }
        else {
          m_cursorValue = RenderDetail::shownAs(m_shape, m_settings).signedDistance(p);
        }
      }
    }
  }

  /**
   * @brief The settings as given: R and Shift + X go back to some of them.
   */
  Settings<T> m_given;

  /**
   * @brief The camera R returns to.
   */
  Camera<T> m_home;

  /**
   * @brief What the program does for the viewer.
   */
  ViewerHooks<T> m_hooks;

  /**
   * @brief Whether the shape has a device view.
   */
  bool m_hasDevice = false;

  /**
   * @brief Each domain's own shape on the host, for the cost views of a domain shown alone.
   */
  std::vector<DomainShape<S>> m_domains;

  /**
   * @brief The same on the device.
   */
  std::vector<DomainShape<S>> m_deviceDomains;

  /**
   * @brief The shapes shown: copies, so that showing and hiding regions (see RegionView) changes them; every render is
   * given the ones current when it starts, as it is the settings and the camera.
   */
  S m_shape;

  /**
   * @brief The device's.
   */
  S m_deviceShape;

  /**
   * @brief The shape's box, for the section plane, the cursor and the axis planes.
   */
  decltype(std::declval<const S&>().computeBoundingVolume()) m_box;

  /**
   * @brief The box's diagonal.
   */
  T m_diag = T(0);

  /**
   * @brief The scene's length scale, for moving the section plane.
   */
  T m_scale = T(1);

  /**
   * @brief The box's center, which the section plane's axes go through.
   */
  Vec3T<T> m_center = Vec3T<T>::zeros();

  /**
   * @brief The region shown alone (0: all), stepped through with V.
   */
  uint32_t m_soloRegion = 0;

  /**
   * @brief The surface group that Enter adds to (see RegionSettings::m_surfaceGroups).
   */
  uint32_t m_currentGroup = 0;

  /**
   * @brief The surface groups as last shown: built from the edited ones in a small pool of their own, and mirrored for
   * a device, after each change (publishGroups()). Those pools live as long as the viewer, so that a render in the
   * background never outlives the surface groups it reads: each change keeps a pool of a few selectors, and its mirror
   * on a device, until the viewer ends.
   */
  DomainSetup m_published;

  /**
   * @brief Whether the surface groups were shown once.
   */
  bool m_publishedOnce = false;

  /**
   * @brief The device's views of the surface groups and the faces picked.
   */
  DeviceSelection m_deviceGroups;

  /**
   * @brief The pools of the surface groups shown.
   */
  std::vector<std::unique_ptr<Pool>> m_groupPools;

  /**
   * @brief The surface group whose name is being typed (SurfaceGroups::None for none), and the name so far: while it
   * is, keys type it instead of acting.
   */
  uint32_t m_renaming = SurfaceGroups::None;

  /**
   * @brief The name typed so far.
   */
  std::string m_renameText;

  /**
   * @brief The pieces of surface of a view of regions, found once.
   */
  std::vector<SurfacePiece<T>> m_pieces;

  /**
   * @brief The last one picked from the pieces.
   */
  std::size_t m_pieceIndex = std::size_t(-1);

  /**
   * @brief Whether the panel lists the pieces.
   */
  bool m_listPieces = false;

  /**
   * @brief The pieces the object may have (from the index: a superset).
   */
  std::vector<PossiblePiece> m_possible;

  /**
   * @brief Each possible piece's piece found, if any (npos).
   */
  std::vector<std::size_t> m_foundOf;

  /**
   * @brief How the surface groups cover each possible piece, kept until they change: a piece found on the parts of it
   * found, which need not be all its shape's. A piece the inventory does not hold is judged by the surface where it was
   * found.
   */
  std::vector<PieceCoverage> m_coverage;

  /**
   * @brief The surface groups m_coverage is of.
   */
  DomainSetup m_coveredGroups;

  /**
   * @brief Whether m_coverage is known.
   */
  bool m_coverageKnown = false;

  /**
   * @brief Whether the settings turn the section plane on.
   */
  bool m_givenSection = false;

  /**
   * @brief The section plane: off (0), as given (1), across x, y or z (2 to 4).
   */
  int m_sectionMode = 0;

  /**
   * @brief Whether the other side is kept.
   */
  bool m_sectionFlip = false;

  /**
   * @brief Whether the removed side is drawn.
   */
  bool m_sectionGhost = false;

  /**
   * @brief Whether both sides are solid.
   */
  bool m_sectionSolid = false;

  /**
   * @brief Whether the removed side's opacity is swapped.
   */
  bool m_sectionSwap = false;

  /**
   * @brief How far the plane is moved along its normal.
   */
  T m_sectionOffset = T(0);

  /**
   * @brief The plane's fill as given.
   */
  T m_givenFill = T(0);

  /**
   * @brief The look B last set (see setLook()), for settings whose backdrop or floor no look gives (currentLook()).
   */
  uint8_t m_look = 0;

  /**
   * @brief Whether the slice view (Z) is on: the section plane flat on screen, seen square from the removed side by an
   * orthographic camera, without the floor and shadows; the wheel moves the plane and a drag pans.
   */
  bool m_slicing = false;

  /**
   * @brief The camera before the slice view.
   */
  Camera<T> m_beforeSlice;

  /**
   * @brief The floor before the slice view.
   */
  bool m_sliceFloor = false;

  /**
   * @brief The shadows before the slice view.
   */
  bool m_sliceShadows = false;

  /**
   * @brief The ambient occlusion before the slice view.
   */
  bool m_sliceOcclusion = false;

  /**
   * @brief The sheet's opacity before the slice view.
   */
  T m_sliceSheet = T(0);

  /**
   * @brief The fill outside the shape before the slice view.
   */
  bool m_sliceOutside = false;

  /**
   * @brief The preview's resolution, as a fraction of the frame's, adapted to how long previews take.
   */
  T m_previewScale = T(0.5);

  /**
   * @brief Whether a drag orbits.
   */
  bool m_dragging = false;

  /**
   * @brief Whether a drag orbits about the point of the surface grabbed (setOrbitAboutGrab()).
   */
  bool m_orbitGrab = false;

  /**
   * @brief Whether a pivot is set, which a drag orbits about instead of the camera's target.
   */
  bool m_pivotSet = false;

  /**
   * @brief The pivot, when one is set.
   */
  Vec3T<T> m_pivot = Vec3T<T>::zeros();

  /**
   * @brief Whether the drag under way grabbed a point of the surface (orbiting about the point grabbed).
   */
  bool m_grabbed = false;

  /**
   * @brief The point the drag under way grabbed.
   */
  Vec3T<T> m_grabPoint = Vec3T<T>::zeros();

  /**
   * @brief Whether a drag pans.
   */
  bool m_panning = false;

  /**
   * @brief Whether a drag moves the light.
   */
  bool m_lighting = false;

  /**
   * @brief Whether a right drag draws a rectangle to zoom to, and the corner it has reached (the other: m_rightX,
   * m_rightY).
   */
  bool  m_zooming = false;
  float m_boxX    = 0;
  float m_boxY    = 0;

  /**
   * @brief Where the left or middle button went down: a click that moves the pointer less than a few points picks.
   */
  float m_pressX = 0;

  /**
   * @brief Where the button went down.
   */
  float m_pressY = 0;

  /**
   * @brief Whether the pointer moved since the button went down.
   */
  bool m_moved = false;

  /**
   * @brief The pointer's last position.
   */
  float m_lastX = 0;

  /**
   * @brief The pointer's last position.
   */
  float m_lastY = 0;

  /**
   * @brief Frame pixels per unit of the host's pointer motion.
   */
  float m_pixelsPerPoint = 1;

  /**
   * @brief Whether a point is picked (m_pick).
   */
  bool m_picked = false;

  /**
   * @brief The point picked.
   */
  HitT<T> m_pick;

  /**
   * @brief What a click picks.
   */
  PickMode m_pickMode = PickMode::Surface;

  /**
   * @brief What is picked: each the piece clicked and what the pick mode picks of it, at a level of the expression ]
   * and [ step out and back in: the part clicked, the whole surface, a collection's member, its shape, each node up to
   * the whole object). A click picks one, Ctrl and a click adds one or takes it out again (a level holding the surface
   * clicked goes); they are highlighted together, and the panel's buttons add or remove them.
   */
  std::vector<Picked> m_selection;

  /**
   * @brief Picking a mesh's faces one by one, for its parts (Ctrl + F, with a program's hooks that read meshes). The
   * faces picked are of one mesh (its leaf), a flag each; they are shown as the entry after the selection's last,
   * through a mask built in a small pool of its own (and its mirror, for a render on a device). A change only marks the
   * mask stale; it is built again when a frame's settings are made with no render running in the background (see
   * publishFaces()), so once per frame however many moves a brush stroke has, and the pools of the mask it replaces,
   * which no render reads any more, are freed.
   */
  FaceTool m_faceTool = FaceTool::Off;

  /**
   * @brief The mesh's leaf.
   */
  uint32_t m_faceLeaf = SurfaceRef<T>::None;

  /**
   * @brief The mesh's surface.
   */
  uint32_t m_faceSurface = SurfaceRef<T>::None;

  /**
   * @brief The mesh's faces.
   */
  std::shared_ptr<const MeshFaces<T>> m_meshFaces;

  /**
   * @brief Whether each face is picked.
   */
  std::vector<uint8_t> m_facePicked;

  /**
   * @brief The fill's crease angle, in degrees.
   */
  T m_creaseAngle = T(30);

  /**
   * @brief The brush's radius, as a fraction of the view's height at the target.
   */
  T m_brushFraction = T(0.02);

  /**
   * @brief Whether the brush paints.
   */
  bool m_brushing = false;

  /**
   * @brief Whether the faces picked are being named.
   */
  bool m_namingFaces = false;

  /**
   * @brief Whether the mask of the faces picked is stale.
   */
  bool m_facesStale = false;

  /**
   * @brief The pools of the mask.
   */
  std::vector<std::unique_ptr<Pool>> m_facePools;

  /**
   * @brief Stepping through the surfaces under the cursor (Shift + wheel): the crossings there, front to back.
   */
  std::vector<HitT<T>> m_depthHits;

  /**
   * @brief The one picked.
   */
  std::size_t m_depthIndex = 0;

  /**
   * @brief The primitives in front of it, seen through while stepping (a click ends it).
   */
  std::vector<uint32_t> m_depthHidden;

  /**
   * @brief Measuring: none, one point, or two (Shift and a click marks them).
   */
  int m_measured = 0;

  /**
   * @brief The first point.
   */
  Vec3T<T> m_measureA = Vec3T<T>::zeros();

  /**
   * @brief The second point.
   */
  Vec3T<T> m_measureB = Vec3T<T>::zeros();

  /**
   * @brief Whether a point is probed: a point a right click marks (where the ray meets a surface, or the section plane
   * in front of it).
   */
  bool m_probed = false;

  /**
   * @brief The probe.
   */
  Vec3T<T> m_probePoint = Vec3T<T>::zeros();

  /**
   * @brief Where the right button went down (a drag draws a rectangle to zoom to, or moves the light, instead of
   * probing).
   */
  float m_rightX = 0;

  /**
   * @brief Where the right button went down.
   */
  float m_rightY = 0;

  /**
   * @brief Whether the pointer moved since.
   */
  bool m_rightMoved = false;

  /**
   * @brief Whether the cursor is over the section plane, within the box.
   */
  bool m_cursorOn = false;

  /**
   * @brief The point under the cursor on the section plane.
   */
  Vec3T<T> m_cursorPoint = Vec3T<T>::zeros();

  /**
   * @brief The shape's value there.
   */
  T m_cursorValue = T(0);

  /**
   * @brief The spacing of the lines of equal distance, as given.
   */
  T m_givenIso = T(0);

  /**
   * @brief The lines: off (0), as given (1), every 1/20, 1/50 or 1/100 of the view's height (2 to 4).
   */
  int m_isoMode = 0;

  /**
   * @brief Whether the clean cutaway (Shift + N) is on: the plane on, with no sheet, no lines of equal distance and no
   * other side drawn, an opaque cut face filled by what it cuts.
   */
  bool m_cutaway = false;

  /**
   * @brief What the cutaway changed.
   */
  Cutaway m_beforeCutaway{};

  /**
   * @brief The exploded view of a view of regions (Ctrl + E): each region moved away from the middle by a factor times
   * its box's distance from it (see ExplodedView); 0 when off.
   */
  T m_explode = T(0);

  /**
   * @brief The last factor, to turn it on again.
   */
  T m_explodeLast = T(0.5);

  /**
   * @brief The regions' boxes, found when it is first turned on (from the program, or on a grid), shared with the
   * frames rendering in the background.
   */
  std::shared_ptr<const std::vector<ExplodeBox>> m_explodeBoxes;

  /**
   * @brief Whether a factor is typed in the panel.
   */
  bool m_typingExplode = false;

  /**
   * @brief The factor typed so far.
   */
  std::string m_explodeText;

  /**
   * @brief Whether the last frame drew the section plane.
   */
  bool m_planeOn = false;

  /**
   * @brief The section plane as the last frame placed it.
   */
  Vec3T<T> m_planePoint = Vec3T<T>::zeros();

  /**
   * @brief Its normal.
   */
  Vec3T<T> m_planeNormal = Vec3T<T>(T(0), T(0), T(1));

  /**
   * @brief Images saved with W, numbered from 1.
   */
  int m_saved = 0;

  /**
   * @brief How long it took.
   */
  double m_shownSeconds = 0.0;

  /**
   * @brief Which stage it was.
   */
  std::string m_shownWhat;

  /**
   * @brief Its width.
   */
  uint32_t m_shownWidth = 0;

  /**
   * @brief Its height.
   */
  uint32_t m_shownHeight = 0;

  /**
   * @brief Whether the camera inside the solid was said.
   */
  bool m_warned = false;

  /**
   * @brief Whether the camera or the settings changed since the last frame.
   */
  bool m_changed = true;

  /**
   * @brief The next refinement stage to render (0: none left).
   */
  int m_pending = 0;

  /**
   * @brief When the camera last moved.
   */
  Clock::time_point m_lastChange;

  /**
   * @brief The frame rendering in the background.
   */
  std::unique_ptr<Background> m_job;

  /**
   * @brief Whether the overlay shows a menu.
   */
  bool m_overlayOn = false;

  /**
   * @brief Whether the overlay and the panel show details: numbers, coordinates, statistics (D).
   */
  bool m_details = false;

  /**
   * @brief The menu the overlay shows: one at a time, so that the overlay stays short.
   */
  std::size_t m_menu = 0;

  /**
   * @brief The axis planes through the origin, drawn over the frame to check where the model sits: none (0), all three
   * (1), or the one facing the camera most (2) (U).
   */
  int m_axisPlanes = 0;

  /**
   * @brief The title's status: the frame last shown.
   */
  std::string m_titleStatus;

  /**
   * @brief A note after the title's status, until the next frame (nothing to undo).
   */
  std::string m_titleNote;

  /**
   * @brief Whether the text and the marks are to be composed again.
   */
  bool m_textStale = true;

  /**
   * @brief What the viewer has to say, not taken yet.
   */
  std::vector<std::string> m_messages;

  /**
   * @brief Whether the edits were told to the hooks once.
   */
  bool m_editsKnown = false;

  /**
   * @brief The active domain the edits last told were of.
   */
  uint32_t m_editsDomain = SurfaceGroups::None;

  /**
   * @brief Its surface groups last told.
   */
  DomainSetup m_editsTold;

  /**
   * @brief Their names last told.
   */
  std::vector<std::string> m_editsNames;

  /**
   * @brief The answer typed so far.
   */
  std::string m_answer;
};

} // namespace ViewerDetail

template <class S>
inline Viewer<S>::Viewer(const S&           a_shape,
                         const Camera<T>&   a_camera,
                         const Settings<T>& a_settings,
                         const RegionNames& a_names,
                         ViewerHooks<T>     a_hooks)
  : m_core(std::make_unique<ViewerDetail::Core<S>>(a_shape,
                                                   nullptr,
                                                   a_camera,
                                                   a_settings,
                                                   a_names,
                                                   std::vector<DomainShape<S>>(),
                                                   std::vector<DomainShape<S>>(),
                                                   std::move(a_hooks)))
{}

template <class S>
inline Viewer<S>::Viewer(const S&                           a_shape,
                         const Camera<T>&                   a_camera,
                         const Settings<T>&                 a_settings,
                         const RegionNames&                 a_names,
                         const std::vector<DomainShape<S>>& a_domains,
                         ViewerHooks<T>                     a_hooks)
  : m_core(std::make_unique<ViewerDetail::Core<S>>(
      a_shape, nullptr, a_camera, a_settings, a_names, a_domains, std::vector<DomainShape<S>>(), std::move(a_hooks)))
{}

template <class S>
inline Viewer<S>::Viewer(const S&                           a_shape,
                         const S&                           a_deviceShape,
                         const Camera<T>&                   a_camera,
                         const Settings<T>&                 a_settings,
                         const RegionNames&                 a_names,
                         const std::vector<DomainShape<S>>& a_domains,
                         const std::vector<DomainShape<S>>& a_deviceDomains,
                         ViewerHooks<T>                     a_hooks)
  : m_core(std::make_unique<ViewerDetail::Core<S>>(
      a_shape, &a_deviceShape, a_camera, a_settings, a_names, a_domains, a_deviceDomains, std::move(a_hooks)))
{}

template <class S>
inline Viewer<S>::~Viewer() noexcept = default;

template <class S>
inline Viewer<S>::Viewer(Viewer&&) noexcept = default;

template <class S>
inline Viewer<S>&
Viewer<S>::operator=(Viewer&&) noexcept = default;

template <class S>
inline void
Viewer<S>::replace(const S&                           a_shape,
                   const S*                           a_deviceShape,
                   const RegionNames&                 a_names,
                   const std::vector<DomainShape<S>>& a_domains,
                   const std::vector<DomainShape<S>>& a_deviceDomains,
                   const Camera<T>&                   a_home)
{
  m_core->replace(a_shape, a_deviceShape, a_names, a_domains, a_deviceDomains, a_home);
}

template <class S>
inline void
Viewer<S>::pointerDown(const float a_x, const float a_y, const Button a_button, const Modifiers a_mods)
{
  m_core->pointerDown(a_x, a_y, a_button, a_mods);
}

template <class S>
inline void
Viewer<S>::pointerUp(
  const float a_x, const float a_y, const Button a_button, const Modifiers a_mods, const int a_clicks)
{
  m_core->pointerUp(a_x, a_y, a_button, a_mods, a_clicks);
}

template <class S>
inline void
Viewer<S>::pointerMove(const float a_x, const float a_y, const Modifiers a_mods)
{
  m_core->pointerMove(a_x, a_y, a_mods);
}

template <class S>
inline void
Viewer<S>::wheel(const float a_x, const float a_y, const int a_steps, const Modifiers a_mods)
{
  m_core->wheel(a_x, a_y, a_steps, a_mods);
}

template <class S>
inline void
Viewer<S>::key(const Key a_key, const Modifiers a_mods)
{
  m_core->key(a_key, a_mods);
}

template <class S>
inline void
Viewer<S>::text(const std::string& a_utf8)
{
  m_core->text(a_utf8);
}

template <class S>
inline void
Viewer<S>::resize(const uint32_t a_width, const uint32_t a_height, const float a_pixelsPerPoint)
{
  m_core->resize(a_width, a_height, a_pixelsPerPoint);
}

template <class S>
inline void
Viewer<S>::setSettings(const Settings<T>& a_settings)
{
  m_core->setSettings(a_settings);
}

template <class S>
inline void
Viewer<S>::setCamera(const Camera<T>& a_camera)
{
  m_core->setCamera(a_camera);
}

template <class S>
inline void
Viewer<S>::act(const PanelAction a_action, const uint32_t a_index)
{
  m_core->act(a_action, a_index);
}

template <class S>
inline void
Viewer<S>::setSection(const SectionState<T>& a_section)
{
  m_core->setSection(a_section);
}

template <class S>
inline void
Viewer<S>::setExplode(const T a_factor)
{
  m_core->explodeBy(a_factor);
}

template <class S>
inline auto
Viewer<S>::explode() const noexcept -> T
{
  return m_core->explodeFactor();
}

template <class S>
inline void
Viewer<S>::setOrbitAboutGrab(const bool a_on) noexcept
{
  m_core->setOrbitAboutGrab(a_on);
}

template <class S>
inline bool
Viewer<S>::orbitsAboutGrab() const noexcept
{
  return m_core->orbitsAboutGrab();
}

template <class S>
inline void
Viewer<S>::setPivot(const Vec3T<T>& a_point) noexcept
{
  m_core->setPivot(a_point);
}

template <class S>
inline void
Viewer<S>::resetPivot() noexcept
{
  m_core->resetPivot();
}

template <class S>
inline auto
Viewer<S>::pivot() const noexcept -> Vec3T<T>
{
  return m_core->pivot();
}

template <class S>
inline bool
Viewer<S>::pivoted() const noexcept
{
  return m_core->pivoted();
}

template <class S>
inline auto
Viewer<S>::center() const noexcept -> Vec3T<T>
{
  return m_core->middle();
}

template <class S>
inline bool
Viewer<S>::writeImage(const std::string& a_path)
{
  return m_core->saveImage(a_path);
}

template <class S>
inline bool
Viewer<S>::project(const Vec3T<T>& a_point, float& a_x, float& a_y) const noexcept
{
  return m_core->projectPoint(a_point, a_x, a_y);
}

template <class S>
inline void
Viewer<S>::ray(const float a_x, const float a_y, Vec3T<T>& a_origin, Vec3T<T>& a_direction) const noexcept
{
  m_core->rayThrough(a_x, a_y, a_origin, a_direction);
}

template <class S>
inline bool
Viewer<S>::sectionPlane(Vec3T<T>& a_point, Vec3T<T>& a_normal) const noexcept
{
  return m_core->drawnPlane(a_point, a_normal);
}

template <class S>
inline bool
Viewer<S>::update()
{
  return m_core->update();
}

template <class S>
inline const Image&
Viewer<S>::frame() const noexcept
{
  return m_core->m_frame;
}

template <class S>
inline uint64_t
Viewer<S>::frameNumber() const noexcept
{
  return m_core->m_frameNumber;
}

template <class S>
inline const std::vector<ViewerMark>&
Viewer<S>::marks() const noexcept
{
  return m_core->m_marks;
}

template <class S>
inline const Stats&
Viewer<S>::stats() const noexcept
{
  return m_core->m_shownStats;
}

template <class S>
inline bool
Viewer<S>::onDevice() const noexcept
{
  return m_core->m_onDevice;
}

template <class S>
inline bool
Viewer<S>::running() const noexcept
{
  return m_core->m_running;
}

template <class S>
inline const Camera<ShapePrecision<S>>&
Viewer<S>::camera() const noexcept
{
  return m_core->m_camera;
}

template <class S>
inline const Settings<ShapePrecision<S>>&
Viewer<S>::settings() const noexcept
{
  return m_core->m_settings;
}

template <class S>
inline SectionState<ShapePrecision<S>>
Viewer<S>::section() const noexcept
{
  return m_core->section();
}

template <class S>
inline const RegionNames&
Viewer<S>::names() const noexcept
{
  return m_core->m_names;
}

template <class S>
inline const DomainSetup&
Viewer<S>::setup() const noexcept
{
  return m_core->m_edited;
}

template <class S>
inline Selection<ShapePrecision<S>>
Viewer<S>::selection() const
{
  return m_core->selection();
}

template <class S>
inline std::string
Viewer<S>::title() const
{
  return m_core->title();
}

template <class S>
inline const std::vector<std::string>&
Viewer<S>::status() const noexcept
{
  return m_core->m_status;
}

template <class S>
inline const std::vector<std::string>&
Viewer<S>::overlay() const noexcept
{
  return m_core->m_overlay;
}

template <class S>
inline const std::vector<PanelRow>&
Viewer<S>::panel() const noexcept
{
  return m_core->m_panel;
}

template <class S>
inline const std::vector<KeyGroup>&
Viewer<S>::menus() const noexcept
{
  return m_core->m_menus;
}

template <class S>
inline const std::string&
Viewer<S>::question() const noexcept
{
  return m_core->m_question;
}

template <class S>
inline bool
Viewer<S>::wantsText() const noexcept
{
  return m_core->wantsText();
}

template <class S>
inline std::vector<std::string>
Viewer<S>::takeMessages()
{
  return m_core->takeMessages();
}

} // namespace EBGeometry::Render

#endif

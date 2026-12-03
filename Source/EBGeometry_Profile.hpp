// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_Profile.hpp
 * @brief  Profiles: closed outlines of straight edges, circular arcs and quadratic Bezier curves in a plane (Profile),
 * and the solids made of them, turned about an axis like a part on a lathe or extruded (ProfileSDF).
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_PROFILE_HPP
#define EBGEOMETRY_PROFILE_HPP

// Std includes
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <vector>

// Our includes
#include "EBGeometry_Array.hpp"
#include "EBGeometry_BoundingVolumes.hpp"
#include "EBGeometry_DistanceQuality.hpp"
#include "EBGeometry_GPU.hpp"
#include "EBGeometry_Macros.hpp"
#include "EBGeometry_Math.hpp"
#include "EBGeometry_Vec.hpp"

namespace EBGeometry {

/**
 * @brief The kinds of a profile's edges.
 */
enum class ProfileEdge : uint8_t
{
  Line,     ///< A straight edge.
  ArcLeft,  ///< A circular arc that turns left (counterclockwise about its center), at most a half circle.
  ArcRight, ///< A circular arc that turns right (clockwise about its center), at most a half circle.
  Quad      ///< A quadratic Bezier curve.
};

/**
 * @brief A closed outline in a plane, of straight edges, circular arcs and quadratic Bezier curves, for ProfileSDF to
 * turn about an axis or extrude. Host only; not a shape.
 * @details The outline is drawn from a first point, one edge at a time, each from where the last ended, and closes
 * itself with a straight edge back to the first point (none when the last edge ends there). A cubic Bezier curve is
 * drawn as quadratic ones that stay within a given distance of it. The outline may be drawn in either direction, but
 * must not cross or touch itself, which is not checked: the surface's outward normals are taken from the direction the
 * outline runs in, overall, and on an outline that crosses itself they point inward on part of it.
 *
 * Edge k is the k-th edge drawn (a cubic's pieces in order), the closing edge last, and each edge belongs to a part:
 * the k-th call that drew it, the closing edge being the last part. A cubic's pieces are one part, so that a curve
 * drawn as one is picked as one surface.
 * @tparam T Floating-point precision.
 */
template <class T>
class Profile
{
  static_assert(std::is_floating_point_v<T>, "Profile<T>: T must be a floating-point type");

public:
  /**
   * @brief The most edges a profile can have, a cubic's pieces and the closing edge included. It keeps a ProfileSDF
   * small enough to pass to a kernel by value, in both precisions.
   */
  static constexpr uint32_t MaxEdges = 96U;

  /**
   * @brief One edge of the outline.
   */
  struct Edge
  {
    /**
     * @brief Its kind.
     */
    ProfileEdge m_kind;

    /**
     * @brief Where it starts; it ends where the next edge starts (the first one, after the last).
     */
    Vec2T<T> m_start;

    /**
     * @brief An arc's center, or a Bezier curve's control point; unused for a straight edge.
     */
    Vec2T<T> m_control;

    /**
     * @brief The part it belongs to.
     */
    uint32_t m_part;
  };

  /**
   * @brief Starts an outline at a point.
   * @param[in] a_start The first point; finite.
   */
  explicit Profile(const Vec2T<T>& a_start);

  /**
   * @brief Draws a straight edge.
   * @param[in] a_point Where it ends; finite, and not where the outline is now.
   * @return This outline.
   */
  Profile&
  lineTo(const Vec2T<T>& a_point);

  /**
   * @brief Draws a circular arc, the shorter of the two of its radius between its ends (at most a half circle).
   * @param[in] a_point  Where it ends; finite, and not where the outline is now.
   * @param[in] a_radius Its radius, signed: positive turns left (counterclockwise about the center), negative right.
   * Its size must be at least half the distance between the ends; half of it draws a half circle.
   * @return This outline.
   */
  Profile&
  arcTo(const Vec2T<T>& a_point, T a_radius);

  /**
   * @brief Draws a quadratic Bezier curve. One whose control point lies on the line between its ends, halfway, is a
   * straight edge, and drawn as one.
   * @param[in] a_control Its control point; finite.
   * @param[in] a_point   Where it ends; finite, and not where the outline is now.
   * @return This outline.
   */
  Profile&
  quadTo(const Vec2T<T>& a_control, const Vec2T<T>& a_point);

  /**
   * @brief Draws a cubic Bezier curve, as quadratic ones that stay within a distance of it.
   * @details The curve is split into equal stretches of its parameter, as few as keep each stretch's quadratic within
   * the tolerance: the distance between a cubic and the quadratic that matches its ends and its tangents there shrinks
   * with the cube of the stretch. All of them are one part.
   * @param[in] a_control1 Its first control point; finite.
   * @param[in] a_control2 Its second control point; finite.
   * @param[in] a_point    Where it ends; finite, and not where the outline is now.
   * @param[in] a_tolerance How far the quadratic curves may stray from the cubic; finite and positive. The pieces it
   * takes must fit within MaxEdges.
   * @return This outline.
   */
  Profile&
  cubicTo(const Vec2T<T>& a_control1, const Vec2T<T>& a_control2, const Vec2T<T>& a_point, T a_tolerance);

  /**
   * @brief The outline's edges, closed: with the closing edge, when the outline does not end where it started.
   * @return The edges.
   */
  [[nodiscard]] std::vector<Edge>
  closedEdges() const;

  /**
   * @brief Where the outline is now: where the last edge ended.
   * @return The point.
   */
  [[nodiscard]] const Vec2T<T>&
  getCurrentPoint() const noexcept
  {
    return m_current;
  }

protected:
  /**
   * @brief Checks a point an edge ends at, and that the outline has room for more edges.
   * @param[in] a_point The point.
   * @param[in] a_who   The function, for the messages.
   * @param[in] a_count How many edges are to be added.
   */
  void
  checkEnd(const Vec2T<T>& a_point, const char* a_who, uint32_t a_count) const;

  /**
   * @brief The first point.
   */
  Vec2T<T> m_start;

  /**
   * @brief Where the last edge ended.
   */
  Vec2T<T> m_current;

  /**
   * @brief The edges drawn.
   */
  std::vector<Edge> m_edges;

  /**
   * @brief How many parts the edges drawn belong to.
   */
  uint32_t m_parts = 0U;
};

/**
 * @brief Signed distance field for a profile turned about the y axis (a solid of revolution, as made on a lathe), or
 * extruded along it.
 * @details A profile (see Profile) is a closed outline of straight edges, circular arcs and quadratic Bezier curves.
 * Turned (revolve()), its point (r, h) sweeps the circle of radius r about the y axis at height y = h, so the solid is
 * the outline's inside turned about the axis; every point of the outline must have r >= 0, and edges may lie on the
 * axis. Extruded (extrude()), its point (u, v) is (x, z) = (u, v), from y = 0 to the height. Move or turn either with
 * Translate and Rotate, like TorusSDF and ConeSDF.
 *
 * The distance is exact. That to the outline in its plane is exact (a straight edge's and an arc's in closed form, a
 * quadratic Bezier curve's from the roots of a cubic, polished by Newton steps), and its sign comes from how often a
 * ray in the plane crosses the outline, each arc and curve taken as its pieces that run one way in v. Turned, the
 * distance to the solid is the outline's at (sqrt(x^2 + z^2), y); extruded, it is the outline's at (x, z) combined
 * with that to the slab between the ends, as for any extrusion. The edges are held in the shape itself, in arrays of
 * fixed size, so it is trivially copyable and needs no pool.
 *
 * Part k is edge k's part (see Profile); an extrusion's ends are the two parts after them, the one at y = 0 first. By
 * default the shape is the square from (0, 0) to (1, 1), turned: the cylinder of radius 1 from y = 0 to 1.
 * @tparam T Floating-point precision.
 */
template <class T>
class ProfileSDF
{
  static_assert(std::is_floating_point_v<T>, "ProfileSDF<T>: T must be a floating-point type");

public:
  /**
   * @brief How far signedDistance() can be trusted as a distance: the Euclidean distance to the surface.
   */
  static constexpr DistanceQuality distanceQuality = DistanceQuality::Exact;

  /**
   * @brief The most edges a profile can have.
   */
  static constexpr uint32_t MaxEdges = Profile<T>::MaxEdges;

  /**
   * @brief Default constructor: the square from (0, 0) to (1, 1), turned, which is the cylinder of radius 1 from
   * y = 0 to 1.
   */
  ProfileSDF();

  /**
   * @brief A profile turned about the y axis: its point (r, h) sweeps the circle of radius r at height y = h.
   * @param[in] a_profile The profile; every point of it must have r >= 0.
   * @return The solid.
   */
  [[nodiscard]] static ProfileSDF
  revolve(const Profile<T>& a_profile);

  /**
   * @brief A profile extruded along y: its point (u, v) is (x, z) = (u, v), from y = 0 to the height.
   * @param[in] a_profile The profile.
   * @param[in] a_height  How far it is extruded; finite and positive.
   * @return The solid.
   */
  [[nodiscard]] static ProfileSDF
  extrude(const Profile<T>& a_profile, T a_height);

  /**
   * @brief Copy constructor.
   */
  ProfileSDF(const ProfileSDF&) = default;

  /**
   * @brief Move constructor.
   */
  ProfileSDF(ProfileSDF&&) = default;

  /**
   * @brief Copy assignment.
   * @return Reference to (*this).
   */
  ProfileSDF&
  operator=(const ProfileSDF&) = default;

  /**
   * @brief Move assignment.
   * @return Reference to (*this).
   */
  ProfileSDF&
  operator=(ProfileSDF&&) = default;

  /**
   * @brief Whether the profile is turned about the y axis (otherwise it is extruded).
   * @return True for a turned profile.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  bool
  isRevolved() const noexcept
  {
    return m_revolved != 0U;
  }

  /**
   * @brief How far an extruded profile is extruded (0 for a turned one).
   * @return The height.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  T
  getHeight() const noexcept
  {
    return m_height;
  }

  /**
   * @brief How many edges the outline has.
   * @return The count.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  uint32_t
  getNumEdges() const noexcept
  {
    return m_numEdges;
  }

  /**
   * @brief An edge's kind.
   * @param[in] a_edge The edge, below getNumEdges().
   * @return The kind.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  ProfileEdge
  getEdgeKind(const uint32_t a_edge) const noexcept
  {
    EBGEOMETRY_EXPECT(a_edge < m_numEdges);

    return static_cast<ProfileEdge>(m_kinds[a_edge] & uint8_t(~OnAxis));
  }

  /**
   * @brief Where an edge starts.
   * @param[in] a_edge The edge, below getNumEdges().
   * @return The point.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  const Vec2T<T>&
  getEdgeStart(const uint32_t a_edge) const noexcept
  {
    EBGEOMETRY_EXPECT(a_edge < m_numEdges);

    return m_points[a_edge];
  }

  /**
   * @brief Where an edge ends: where the next one starts.
   * @param[in] a_edge The edge, below getNumEdges().
   * @return The point.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  const Vec2T<T>&
  getEdgeEnd(const uint32_t a_edge) const noexcept
  {
    EBGEOMETRY_EXPECT(a_edge < m_numEdges);

    return m_points[(a_edge + 1U < m_numEdges) ? a_edge + 1U : 0U];
  }

  /**
   * @brief An arc's center, or a Bezier curve's control point (unused for a straight edge).
   * @param[in] a_edge The edge, below getNumEdges().
   * @return The point.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  const Vec2T<T>&
  getEdgeControl(const uint32_t a_edge) const noexcept
  {
    EBGEOMETRY_EXPECT(a_edge < m_numEdges);

    return m_controls[a_edge];
  }

  /**
   * @brief The part an edge belongs to.
   * @param[in] a_edge The edge, below getNumEdges().
   * @return The part.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  uint32_t
  getEdgePart(const uint32_t a_edge) const noexcept
  {
    EBGEOMETRY_EXPECT(a_edge < m_numEdges);

    return m_parts[a_edge];
  }

  /**
   * @brief Whether an edge lies on the axis of a turned profile: it turns into a line, which is no surface, and is
   * left out of the distance.
   * @param[in] a_edge The edge, below getNumEdges().
   * @return Whether it does.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  bool
  isOnAxis(const uint32_t a_edge) const noexcept
  {
    EBGEOMETRY_EXPECT(a_edge < m_numEdges);

    return (m_kinds[a_edge] & OnAxis) != 0U;
  }

  /**
   * @brief Whether the outline runs counterclockwise in its plane (its inside on the left of each edge, the r axis
   * first and h second for a turned profile, u first and v second for an extruded one), as it was drawn.
   * @return Whether it does.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  bool
  isCounterclockwise() const noexcept
  {
    return m_counterclockwise != 0U;
  }

  /**
   * @brief The signed distance from a point to the outline, in its plane; negative inside.
   * @details Out of line on a device (its loop over the edges is the whole distance): inlined, it would be copied into
   * every level of every tape kernel, whatever shapes the tape holds, which makes the device compile of every tape
   * kernel much slower.
   * @param[in] a_point The point, as (r, h) for a turned profile or (u, v) for an extruded one.
   * @return The distance.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  T
  profileDistance(const Vec2T<T>& a_point) const noexcept;

  /**
   * @brief Signed distance function for the solid.
   * @details Out of line on a device, whole (not only profileDistance()): what a tape's evaluator inlines of a shape
   * is copied into every level of every tape kernel, and the few lines around the outline's distance were enough to
   * raise the plain tape kernels' register count.
   * @param[in] a_point Position.
   * @return Signed distance from a_point to the surface; negative inside.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  T
  signedDistance(const Vec3T<T>& a_point) const noexcept;

  /**
   * @brief How many parts the shape has (see hasParts): the profile's, and an extrusion's two ends.
   * @return The count.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  uint32_t
  getNumParts() const noexcept
  {
    return m_numParts + ((m_revolved != 0U) ? 0U : 2U);
  }

  /**
   * @brief The part nearest a point (see hasParts): that of the nearest edge (the first on a tie), or, for an
   * extrusion, the end the point is nearer, when the slab between the ends decides the distance there.
   * @details Out of line on a device, as profileDistance().
   * @param[in] a_point Position.
   * @return The part.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  EBGEOMETRY_DEVICE_NOINLINE
  uint32_t
  closestPart(const Vec3T<T>& a_point) const noexcept;

  /**
   * @brief The shape's axis-aligned bounding box: that of the outline, turned or extruded.
   * @return The bounding box.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  BoundingVolumes::AABBT<T>
  computeBoundingVolume() const noexcept;

  /**
   * @brief Where a point is in the outline's plane: (sqrt(x^2 + z^2), y) turned, (x, z) extruded.
   * @param[in] a_point Position.
   * @return The point in the plane.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  Vec2T<T>
  inPlane(const Vec3T<T>& a_point) const noexcept
  {
    return (m_revolved != 0U) ? Vec2T<T>(std::sqrt(a_point[0] * a_point[0] + a_point[2] * a_point[2]), a_point[1])
                              : Vec2T<T>(a_point[0], a_point[2]);
  }

protected:
  /**
   * @brief Sets the shape from a profile.
   * @param[in] a_profile  The profile.
   * @param[in] a_revolved Whether it is turned.
   * @param[in] a_height   An extrusion's height.
   * @param[in] a_who      The factory's name, for the messages.
   */
  void
  build(const Profile<T>& a_profile, bool a_revolved, T a_height, const char* a_who);

  /**
   * @brief The nearest edge to a point in the plane, and the square of its distance.
   * @param[in]  a_point   The point in the plane.
   * @param[out] a_squared The square of the distance.
   * @return The edge.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  uint32_t
  nearestEdge(const Vec2T<T>& a_point, T& a_squared) const noexcept;

  /**
   * @brief Whether a point in the plane is inside the outline: the ray from it towards +u crosses the outline an odd
   * number of times (arcs and curves split where they turn back in v).
   * @param[in] a_point The point in the plane.
   * @return Whether it is inside.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  bool
  insideOutline(const Vec2T<T>& a_point) const noexcept;

  /**
   * @brief The bit of m_kinds that marks a straight edge on the axis of a turned profile, which is no surface.
   */
  static constexpr uint8_t OnAxis = 0x80U;

  /**
   * @brief Number of edges.
   */
  uint32_t m_numEdges = 0U;

  /**
   * @brief Number of the profile's parts.
   */
  uint32_t m_numParts = 0U;

  /**
   * @brief 1 if turned, 0 if extruded.
   */
  uint32_t m_revolved = 1U;

  /**
   * @brief 1 if the outline runs counterclockwise in its plane, 0 if clockwise: which side of each edge is outside.
   */
  uint32_t m_counterclockwise = 1U;

  /**
   * @brief An extrusion's height.
   */
  T m_height = T(0);

  /**
   * @brief The low corner of the outline's box in its plane.
   */
  Vec2T<T> m_lo;

  /**
   * @brief The high corner of the outline's box in its plane.
   */
  Vec2T<T> m_hi;

  /**
   * @brief Where each edge starts.
   */
  Array<Vec2T<T>, MaxEdges> m_points;

  /**
   * @brief Each arc's center, or each Bezier curve's control point.
   */
  Array<Vec2T<T>, MaxEdges> m_controls;

  /**
   * @brief Each edge's kind (a ProfileEdge).
   */
  Array<uint8_t, MaxEdges> m_kinds;

  /**
   * @brief Each edge's part.
   */
  Array<uint8_t, MaxEdges> m_parts;
};

static_assert(std::is_trivially_copyable_v<ProfileSDF<float>>, "ProfileSDF<float> must be trivially copyable");
static_assert(std::is_trivially_copyable_v<ProfileSDF<double>>, "ProfileSDF<double> must be trivially copyable");

} // namespace EBGeometry

#include "EBGeometry_ProfileImplem.hpp"

#endif

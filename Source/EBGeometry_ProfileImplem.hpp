// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_ProfileImplem.hpp
 * @brief  Implementation of EBGeometry_Profile.hpp.
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_PROFILEIMPLEM_HPP
#define EBGEOMETRY_PROFILEIMPLEM_HPP

// Our includes
#include "EBGeometry_Profile.hpp"

namespace EBGeometry {

/**
 * @brief Helpers for profiles: distances to and crossings of their edges in the plane.
 * @details Internal helpers; not part of the public API.
 */
namespace ProfileDetail {

/**
 * @brief The cross product of two vectors in the plane (the z component of their 3D cross product).
 * @tparam T Floating-point precision.
 * @param[in] a_u The first vector.
 * @param[in] a_v The second vector.
 * @return u.x v.y - u.y v.x.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline T
cross(const Vec2T<T>& a_u, const Vec2T<T>& a_v) noexcept
{
  return a_u[0] * a_v[1] - a_u[1] * a_v[0];
}

/**
 * @brief A point on a quadratic Bezier curve.
 * @tparam T Floating-point precision.
 * @param[in] a_a Start.
 * @param[in] a_c Control point.
 * @param[in] a_b End.
 * @param[in] a_u Parameter, from 0 to 1.
 * @return The point.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline Vec2T<T>
quadAt(const Vec2T<T>& a_a, const Vec2T<T>& a_c, const Vec2T<T>& a_b, const T a_u) noexcept
{
  const T v = T(1) - a_u;

  return (v * v) * a_a + (T(2) * a_u * v) * a_c + (a_u * a_u) * a_b;
}

/**
 * @brief Whether a direction from an arc's center lies within the arc's sweep (at most a half circle).
 * @tparam T Floating-point precision.
 * @param[in] a_a     From the center to the arc's start.
 * @param[in] a_b     From the center to the arc's end.
 * @param[in] a_turn  1 if the arc turns left (counterclockwise), -1 if right.
 * @param[in] a_q     The direction.
 * @param[in] a_strict Whether the arc's ends are left out.
 * @return Whether it does.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline bool
inSweep(const Vec2T<T>& a_a, const Vec2T<T>& a_b, const T a_turn, const Vec2T<T>& a_q, const bool a_strict) noexcept
{
  const T first  = a_turn * cross(a_a, a_q);
  const T second = a_turn * cross(a_q, a_b);

  return a_strict ? (first > T(0) && second > T(0)) : (first >= T(0) && second >= T(0));
}

/**
 * @brief The square of the distance from a point to a straight edge.
 * @tparam T Floating-point precision.
 * @param[in] a_a     Start.
 * @param[in] a_b     End.
 * @param[in] a_point The point.
 * @return The square of the distance.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline T
lineDistance2(const Vec2T<T>& a_a, const Vec2T<T>& a_b, const Vec2T<T>& a_point) noexcept
{
  const Vec2T<T> ab = a_b - a_a;
  const Vec2T<T> ap = a_point - a_a;
  const T        t  = Math::clamp(dot(ap, ab) / Math::max(dot(ab, ab), Math::Limits<T>::min()), T(0), T(1));

  return (ap - t * ab).length2();
}

/**
 * @brief The square of the distance from a point to a circular arc of at most a half circle.
 * @tparam T Floating-point precision.
 * @param[in] a_a      Start.
 * @param[in] a_b      End.
 * @param[in] a_center Center.
 * @param[in] a_turn   1 if the arc turns left, -1 if right.
 * @param[in] a_point  The point.
 * @return The square of the distance.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline T
arcDistance2(
  const Vec2T<T>& a_a, const Vec2T<T>& a_b, const Vec2T<T>& a_center, const T a_turn, const Vec2T<T>& a_point) noexcept
{
  const Vec2T<T> a = a_a - a_center;
  const Vec2T<T> b = a_b - a_center;
  const Vec2T<T> q = a_point - a_center;

  // Within the sweep the nearest point is along the ray from the center; outside it, the nearer end.
  if (inSweep(a, b, a_turn, q, false)) {
    const T d = q.length() - a.length();

    return d * d;
  }

  return Math::min((a_point - a_a).length2(), (a_point - a_b).length2());
}

/**
 * @brief The square of the distance from a point to a quadratic Bezier curve.
 * @details The nearest parameter is a root of a cubic, found in closed form (as in Quilez's sdBezier) and polished by
 * two Newton steps, which restore the precision the closed form loses when the curve is nearly straight.
 * @tparam T Floating-point precision.
 * @param[in] a_a       Start.
 * @param[in] a_c       Control point.
 * @param[in] a_b       End.
 * @param[in] a_point   The point.
 * @return The square of the distance.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline T
quadDistance2(const Vec2T<T>& a_a, const Vec2T<T>& a_c, const Vec2T<T>& a_b, const Vec2T<T>& a_point) noexcept
{
  // B(u) = a_a + 2 u a + u^2 b, with a = c - a_a and b = a_a - 2 c + a_b.
  const Vec2T<T> a = a_c - a_a;
  const Vec2T<T> b = a_a - T(2) * a_c + a_b;
  const Vec2T<T> d = a_a - a_point;

  const T bb = dot(b, b);

  // Polish a parameter, clamped to the curve, by Newton steps on (B(u) - p) . B'(u) = 0, and return its distance.
  const auto polished = [&](T u) {
    u = Math::clamp(u, T(0), T(1));

    for (int i = 0; i < 2; i++) {
      const Vec2T<T> r  = d + (T(2) * a + b * u) * u;
      const Vec2T<T> dr = T(2) * (a + b * u);
      const T        g  = dot(r, dr);
      const T        dg = dot(dr, dr) + T(2) * dot(r, b);

      if (dg > T(0)) {
        u = Math::clamp(u - g / dg, T(0), T(1));
      }
    }

    return (d + (T(2) * a + b * u) * u).length2();
  };

  T best = Math::min(d.length2(), (a_b - a_point).length2());

  if (!(bb > T(0))) {
    return Math::min(best, lineDistance2(a_a, a_b, a_point));
  }

  const T kk = T(1) / bb;
  const T kx = kk * dot(a, b);
  const T ky = kk * (T(2) * dot(a, a) + dot(d, b)) / T(3);
  const T kz = kk * dot(d, a);
  const T p  = ky - kx * kx;
  const T q  = kx * (T(2) * kx * kx - T(3) * ky) + kz;
  const T h  = q * q + T(4) * p * p * p;

  if (h >= T(0)) {
    const T s  = std::sqrt(h);
    const T x0 = (s - q) / T(2);
    const T x1 = (-s - q) / T(2);
    const T u0 = std::copysign(std::cbrt(std::abs(x0)), x0);
    const T u1 = std::copysign(std::cbrt(std::abs(x1)), x1);

    best = Math::min(best, polished(u0 + u1 - kx));
  }
  else {
    const T z = std::sqrt(-p);
    const T v = std::acos(Math::clamp(q / (p * z * T(2)), T(-1), T(1))) / T(3);
    const T m = std::cos(v);
    const T n = std::sin(v) * T(1.7320508075688772);

    best = Math::min(best, polished((m + m) * z - kx));
    best = Math::min(best, polished((-n - m) * z - kx));
    best = Math::min(best, polished((n - m) * z - kx));
  }

  return best;
}

/**
 * @brief Whether a run of an edge that goes one way in v crosses the ray from a point towards +u, by the half-open
 * rule (an end exactly at the ray's height counts on the side above), so that a point the outline passes through is
 * counted once.
 * @tparam T Floating-point precision.
 * @param[in] a_v0    The run's start's v.
 * @param[in] a_v1    The run's end's v.
 * @param[in] a_point The point.
 * @return Whether the run spans the ray's height.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline bool
spans(const T a_v0, const T a_v1, const Vec2T<T>& a_point) noexcept
{
  return (a_v0 > a_point[1]) != (a_v1 > a_point[1]);
}

/**
 * @brief How often a straight edge crosses the ray from a point towards +u (0 or 1).
 * @tparam T Floating-point precision.
 * @param[in] a_a     Start.
 * @param[in] a_b     End.
 * @param[in] a_point The point.
 * @return The count.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline uint32_t
lineCrossings(const Vec2T<T>& a_a, const Vec2T<T>& a_b, const Vec2T<T>& a_point) noexcept
{
  if (!spans(a_a[1], a_b[1], a_point)) {
    return 0U;
  }

  const T u = a_a[0] + (a_point[1] - a_a[1]) * (a_b[0] - a_a[0]) / (a_b[1] - a_a[1]);

  return (a_point[0] < u) ? 1U : 0U;
}

/**
 * @brief How often a circular arc of at most a half circle crosses the ray from a point towards +u.
 * @details The arc is split where it is highest or lowest, into runs that each go one way in v; each run on the ray's
 * height crosses it once, on the side of the center the run lies on.
 * @tparam T Floating-point precision.
 * @param[in] a_a      Start.
 * @param[in] a_b      End.
 * @param[in] a_center Center.
 * @param[in] a_turn   1 if the arc turns left, -1 if right.
 * @param[in] a_point  The point.
 * @return The count.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline uint32_t
arcCrossings(
  const Vec2T<T>& a_a, const Vec2T<T>& a_b, const Vec2T<T>& a_center, const T a_turn, const Vec2T<T>& a_point) noexcept
{
  const Vec2T<T> a = a_a - a_center;
  const Vec2T<T> b = a_b - a_center;
  const T        r = a.length();

  // The runs' ends: the start, the top or the bottom if the arc passes it, and the end.
  Vec2T<T> ends[3];
  int      count = 0;

  ends[count++] = a_a;

  if (inSweep(a, b, a_turn, Vec2T<T>(T(0), T(1)), true)) {
    ends[count++] = a_center + Vec2T<T>(T(0), r);
  }
  else if (inSweep(a, b, a_turn, Vec2T<T>(T(0), T(-1)), true)) {
    ends[count++] = a_center + Vec2T<T>(T(0), -r);
  }

  ends[count++] = a_b;

  uint32_t crossings = 0U;

  for (int i = 0; i + 1 < count; i++) {
    const Vec2T<T>& p = ends[i];
    const Vec2T<T>& q = ends[i + 1];

    if (!spans(p[1], q[1], a_point)) {
      continue;
    }

    // The side of the center the run lies on: its middle's, or, for a half circle from top to bottom, the side it
    // turns to.
    Vec2T<T> middle = (p - a_center) + (q - a_center);

    if (!(middle.length2() > T(1E-6) * r * r)) {
      middle = a_turn * Vec2T<T>(-(p[1] - a_center[1]), p[0] - a_center[0]);
    }

    const T dv = a_point[1] - a_center[1];
    const T du = std::sqrt(Math::max(r * r - dv * dv, T(0)));
    const T u  = a_center[0] + ((middle[0] >= T(0)) ? du : -du);

    crossings += (a_point[0] < u) ? 1U : 0U;
  }

  return crossings;
}

/**
 * @brief How often a quadratic Bezier curve crosses the ray from a point towards +u.
 * @details The curve is split where it is highest or lowest, into runs that each go one way in v; each run on the
 * ray's height crosses it once, where the quadratic v(u) = v_p has its root within the run.
 * @tparam T Floating-point precision.
 * @param[in] a_a     Start.
 * @param[in] a_c     Control point.
 * @param[in] a_b     End.
 * @param[in] a_point The point.
 * @return The count.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline uint32_t
quadCrossings(const Vec2T<T>& a_a, const Vec2T<T>& a_c, const Vec2T<T>& a_b, const Vec2T<T>& a_point) noexcept
{
  // v(t) = a_a.v + bv t + av t^2.
  const T av = a_a[1] - T(2) * a_c[1] + a_b[1];
  const T bv = T(2) * (a_c[1] - a_a[1]);

  T        params[3];
  Vec2T<T> ends[3];
  int      count = 0;

  params[count] = T(0);
  ends[count++] = a_a;

  if (av != T(0)) {
    const T turn = (a_a[1] - a_c[1]) / av;

    if (turn > T(0) && turn < T(1)) {
      params[count] = turn;
      ends[count++] = quadAt(a_a, a_c, a_b, turn);
    }
  }

  params[count] = T(1);
  ends[count++] = a_b;

  uint32_t crossings = 0U;

  for (int i = 0; i + 1 < count; i++) {
    if (!spans(ends[i][1], ends[i + 1][1], a_point)) {
      continue;
    }

    // The root of av t^2 + bv t + (a_a.v - v_p) within the run: the one nearer the run, clamped to it.
    const T c  = a_a[1] - a_point[1];
    const T t0 = params[i];
    const T t1 = params[i + 1];

    T t;

    if (std::abs(av) <= T(1E-12) * (std::abs(bv) + std::abs(c))) {
      t = -c / bv;
    }
    else {
      const T disc = std::sqrt(Math::max(bv * bv - T(4) * av * c, T(0)));
      const T k    = -T(0.5) * (bv + std::copysign(disc, bv));
      const T r0   = (k != T(0)) ? c / k : T(0);
      const T r1   = k / av;
      const T m    = T(0.5) * (t0 + t1);

      t = (std::abs(r0 - m) <= std::abs(r1 - m)) ? r0 : r1;
    }

    t = Math::clamp(t, t0, t1);

    crossings += (a_point[0] < quadAt(a_a, a_c, a_b, t)[0]) ? 1U : 0U;
  }

  return crossings;
}

} // namespace ProfileDetail

template <class T>
inline Profile<T>::Profile(const Vec2T<T>& a_start) : m_start(a_start), m_current(a_start)
{
  EBGEOMETRY_REQUIRE(std::isfinite(a_start[0]) && std::isfinite(a_start[1]),
                     "Profile: the first point must be finite (%g, %g)",
                     double(a_start[0]),
                     double(a_start[1]));
}

template <class T>
inline void
Profile<T>::checkEnd(const Vec2T<T>& a_point, const char* a_who, const uint32_t a_count) const
{
  EBGEOMETRY_REQUIRE(std::isfinite(a_point[0]) && std::isfinite(a_point[1]),
                     "Profile::%s: the point must be finite (%g, %g)",
                     a_who,
                     double(a_point[0]),
                     double(a_point[1]));
  EBGEOMETRY_REQUIRE(a_point[0] != m_current[0] || a_point[1] != m_current[1],
                     "Profile::%s: the edge must end elsewhere than where it starts (%g, %g)",
                     a_who,
                     double(a_point[0]),
                     double(a_point[1]));
  EBGEOMETRY_REQUIRE(m_edges.size() + a_count + 1U <= MaxEdges,
                     "Profile::%s: a profile has at most %u edges, the closing one included",
                     a_who,
                     unsigned(MaxEdges));
}

template <class T>
inline Profile<T>&
Profile<T>::lineTo(const Vec2T<T>& a_point)
{
  this->checkEnd(a_point, "lineTo", 1U);

  m_edges.push_back(Edge{ProfileEdge::Line, m_current, Vec2T<T>::zeros(), m_parts++});
  m_current = a_point;

  return *this;
}

template <class T>
inline Profile<T>&
Profile<T>::arcTo(const Vec2T<T>& a_point, const T a_radius)
{
  this->checkEnd(a_point, "arcTo", 1U);

  const Vec2T<T> chord = a_point - m_current;
  const T        half  = T(0.5) * chord.length();

  EBGEOMETRY_REQUIRE(
    std::isfinite(a_radius) && std::abs(a_radius) >= half * (T(1) - T(64) * Math::Limits<T>::epsilon()),
    "Profile::arcTo: the radius (%g) must be finite, and at least half the distance between the ends (%g)",
    double(a_radius),
    double(half));

  // The center is off the chord's middle, to the left for a left turn: the shorter arc turns about it. A radius within
  // rounding of half the chord is a half circle, centered on the chord: the square root would turn that rounding
  // into an offset of its square root.
  const T excess = std::abs(a_radius) - half;
  const T rise =
    (excess <= T(64) * Math::Limits<T>::epsilon() * half) ? T(0) : std::sqrt(excess * (std::abs(a_radius) + half));
  const Vec2T<T> left   = Vec2T<T>(-chord[1], chord[0]) / (T(2) * half);
  const Vec2T<T> center = m_current + T(0.5) * chord + ((a_radius > T(0)) ? rise : -rise) * left;

  m_edges.push_back(
    Edge{(a_radius > T(0)) ? ProfileEdge::ArcLeft : ProfileEdge::ArcRight, m_current, center, m_parts++});
  m_current = a_point;

  return *this;
}

template <class T>
inline Profile<T>&
Profile<T>::quadTo(const Vec2T<T>& a_control, const Vec2T<T>& a_point)
{
  EBGEOMETRY_REQUIRE(std::isfinite(a_control[0]) && std::isfinite(a_control[1]),
                     "Profile::quadTo: the control point must be finite (%g, %g)",
                     double(a_control[0]),
                     double(a_control[1]));

  this->checkEnd(a_point, "quadTo", 1U);

  // A curve whose control point is halfway between its ends is the straight edge.
  const Vec2T<T> bend  = m_current - T(2) * a_control + a_point;
  const T        scale = (a_control - m_current).length() + (a_point - a_control).length();

  if (!(bend.length() > T(64) * Math::Limits<T>::epsilon() * scale)) {
    m_edges.push_back(Edge{ProfileEdge::Line, m_current, Vec2T<T>::zeros(), m_parts++});
  }
  else {
    m_edges.push_back(Edge{ProfileEdge::Quad, m_current, a_control, m_parts++});
  }

  m_current = a_point;

  return *this;
}

template <class T>
inline Profile<T>&
Profile<T>::cubicTo(const Vec2T<T>& a_control1,
                    const Vec2T<T>& a_control2,
                    const Vec2T<T>& a_point,
                    const T         a_tolerance)
{
  EBGEOMETRY_REQUIRE(std::isfinite(a_control1[0]) && std::isfinite(a_control1[1]) && std::isfinite(a_control2[0]) &&
                       std::isfinite(a_control2[1]),
                     "Profile::cubicTo: the control points must be finite");
  EBGEOMETRY_REQUIRE(std::isfinite(a_tolerance) && a_tolerance > T(0),
                     "Profile::cubicTo: the tolerance must be finite and positive (%g)",
                     double(a_tolerance));

  // The quadratic matching a cubic's ends and end tangents strays from it by at most sqrt(3) / 36 |p3 - 3 c2 + 3 c1 -
  // p0|, which shrinks with the cube of a stretch of the parameter: n equal stretches stray by that over n^3.
  const Vec2T<T> p0    = m_current;
  const T        error = T(0.048112522432468815) * (a_point - T(3) * a_control2 + T(3) * a_control1 - p0).length();
  const double   ratio = double(error) / double(a_tolerance);
  const uint32_t n     = static_cast<uint32_t>(Math::max(1.0, std::ceil(std::cbrt(ratio) - 1E-9)));

  EBGEOMETRY_REQUIRE(double(n) + double(m_edges.size()) + 1.0 <= double(MaxEdges),
                     "Profile::cubicTo: the curve needs %u pieces within the tolerance %g, more than the %u edges a "
                     "profile can have; use a larger tolerance",
                     unsigned(Math::min(double(n), 1E9)),
                     double(a_tolerance),
                     unsigned(MaxEdges));

  this->checkEnd(a_point, "cubicTo", n);

  const auto at = [&](const T u) {
    const T v = T(1) - u;

    return (v * v * v) * p0 + (T(3) * u * v * v) * a_control1 + (T(3) * u * u * v) * a_control2 + (u * u * u) * a_point;
  };

  const auto tangent = [&](const T u) {
    const T v = T(1) - u;

    return (T(3) * v * v) * (a_control1 - p0) + (T(6) * u * v) * (a_control2 - a_control1) +
           (T(3) * u * u) * (a_point - a_control2);
  };

  const uint32_t part = m_parts++;

  for (uint32_t i = 0; i < n; i++) {
    const T u0 = T(i) / T(n);
    const T u1 = T(i + 1U) / T(n);

    const Vec2T<T> q0 = (i == 0U) ? p0 : at(u0);
    const Vec2T<T> q3 = (i + 1U == n) ? a_point : at(u1);

    // The stretch as a cubic of its own, and the quadratic matching its ends and end tangents.
    const Vec2T<T> c1      = q0 + ((u1 - u0) / T(3)) * tangent(u0);
    const Vec2T<T> c2      = q3 - ((u1 - u0) / T(3)) * tangent(u1);
    const Vec2T<T> control = (T(3) * (c1 + c2) - q0 - q3) / T(4);

    const Vec2T<T> bend  = q0 - T(2) * control + q3;
    const T        scale = (control - q0).length() + (q3 - control).length();

    if (!(bend.length() > T(64) * Math::Limits<T>::epsilon() * scale)) {
      m_edges.push_back(Edge{ProfileEdge::Line, q0, Vec2T<T>::zeros(), part});
    }
    else {
      m_edges.push_back(Edge{ProfileEdge::Quad, q0, control, part});
    }
  }

  m_current = a_point;

  return *this;
}

template <class T>
inline std::vector<typename Profile<T>::Edge>
Profile<T>::closedEdges() const
{
  std::vector<Edge> edges = m_edges;

  if (m_current[0] != m_start[0] || m_current[1] != m_start[1]) {
    edges.push_back(Edge{ProfileEdge::Line, m_current, Vec2T<T>::zeros(), m_parts});
  }

  return edges;
}

template <class T>
inline ProfileSDF<T>::ProfileSDF()
{
  Profile<T> square(Vec2T<T>(T(0), T(0)));

  square.lineTo(Vec2T<T>(T(1), T(0))).lineTo(Vec2T<T>(T(1), T(1))).lineTo(Vec2T<T>(T(0), T(1)));

  this->build(square, true, T(0), "ProfileSDF");
}

template <class T>
inline ProfileSDF<T>
ProfileSDF<T>::revolve(const Profile<T>& a_profile)
{
  ProfileSDF<T> solid;

  solid.build(a_profile, true, T(0), "ProfileSDF::revolve");

  return solid;
}

template <class T>
inline ProfileSDF<T>
ProfileSDF<T>::extrude(const Profile<T>& a_profile, const T a_height)
{
  EBGEOMETRY_REQUIRE(std::isfinite(a_height) && a_height > T(0),
                     "ProfileSDF::extrude: the height must be finite and positive (%g)",
                     double(a_height));

  ProfileSDF<T> solid;

  solid.build(a_profile, false, a_height, "ProfileSDF::extrude");

  return solid;
}

template <class T>
inline void
ProfileSDF<T>::build(const Profile<T>& a_profile, const bool a_revolved, const T a_height, const char* a_who)
{
  const std::vector<typename Profile<T>::Edge> edges = a_profile.closedEdges();

  EBGEOMETRY_REQUIRE(
    edges.size() >= 2U, "%s: the profile must have at least two edges (%u)", a_who, unsigned(edges.size()));
  EBGEOMETRY_REQUIRE(edges.size() <= MaxEdges,
                     "%s: the profile has %u edges, more than %u",
                     a_who,
                     unsigned(edges.size()),
                     unsigned(MaxEdges));

  m_numEdges = uint32_t(edges.size());
  m_numParts = 0U;
  m_revolved = a_revolved ? 1U : 0U;
  m_height   = a_height;

  for (uint32_t e = 0; e < m_numEdges; e++) {
    m_points[e]   = edges[e].m_start;
    m_controls[e] = edges[e].m_control;
    m_kinds[e]    = static_cast<uint8_t>(edges[e].m_kind);
    m_parts[e]    = static_cast<uint8_t>(edges[e].m_part);
    m_numParts    = Math::max(m_numParts, edges[e].m_part + 1U);
  }

  // The outline's box, and its area (from points along each edge), which must not vanish.
  m_lo = m_points[0];
  m_hi = m_points[0];

  double area = 0.0;

  for (uint32_t e = 0; e < m_numEdges; e++) {
    const Vec2T<T>&   a    = m_points[e];
    const Vec2T<T>&   b    = this->getEdgeEnd(e);
    const Vec2T<T>&   c    = m_controls[e];
    const ProfileEdge kind = this->getEdgeKind(e);

    constexpr int samples = 64;

    Vec2T<T> previous = a;

    for (int s = 1; s <= samples; s++) {
      const T  u = T(s) / T(samples);
      Vec2T<T> p = b;

      if (s < samples) {
        if (kind == ProfileEdge::Line) {
          p = a + u * (b - a);
        }
        else if (kind == ProfileEdge::Quad) {
          p = ProfileDetail::quadAt(a, c, b, u);
        }
        else {
          // Along the arc: the angle between the ends, at most a half circle, split evenly.
          const Vec2T<T> from  = a - c;
          const Vec2T<T> to    = b - c;
          const T        sweep = std::atan2(std::abs(ProfileDetail::cross(from, to)), dot(from, to));
          const T        angle = ((kind == ProfileEdge::ArcLeft) ? sweep : -sweep) * u;
          const T        cs    = std::cos(angle);
          const T        sn    = std::sin(angle);

          p = c + Vec2T<T>(cs * from[0] - sn * from[1], sn * from[0] + cs * from[1]);
        }
      }

      area += 0.5 * (double(previous[0]) * double(p[1]) - double(p[0]) * double(previous[1]));
      previous = p;
    }

    m_lo = min(m_lo, a);
    m_hi = max(m_hi, a);

    // The extremes within the edge: an arc's along the axes, a curve's where it turns in u or v.
    if (kind == ProfileEdge::ArcLeft || kind == ProfileEdge::ArcRight) {
      const Vec2T<T> from = a - c;
      const Vec2T<T> to   = b - c;
      const T        turn = (kind == ProfileEdge::ArcLeft) ? T(1) : T(-1);
      const T        r    = from.length();

      for (int k = 0; k < 4; k++) {
        const Vec2T<T> direction((k == 0) ? T(1) : (k == 1) ? T(-1) : T(0), (k == 2) ? T(1) : (k == 3) ? T(-1) : T(0));

        if (ProfileDetail::inSweep(from, to, turn, direction, false)) {
          m_lo = min(m_lo, c + r * direction);
          m_hi = max(m_hi, c + r * direction);
        }
      }
    }
    else if (kind == ProfileEdge::Quad) {
      for (int k = 0; k < 2; k++) {
        const T denominator = a[k] - T(2) * c[k] + b[k];

        if (denominator != T(0)) {
          const T u = (a[k] - c[k]) / denominator;

          if (u > T(0) && u < T(1)) {
            const Vec2T<T> p = ProfileDetail::quadAt(a, c, b, u);

            m_lo = min(m_lo, p);
            m_hi = max(m_hi, p);
          }
        }
      }
    }
  }

  const double scale = double(Math::max(m_hi[0] - m_lo[0], m_hi[1] - m_lo[1]));

  EBGEOMETRY_REQUIRE(std::abs(area) > 1E-12 * scale * scale,
                     "%s: the profile must enclose an area (it encloses %g)",
                     a_who,
                     std::abs(area));

  m_counterclockwise = (area > 0.0) ? 1U : 0U;

  // The unused tails zeroed, so that two shapes built alike are alike byte for byte.
  for (uint32_t e = m_numEdges; e < MaxEdges; e++) {
    m_points[e]   = Vec2T<T>::zeros();
    m_controls[e] = Vec2T<T>::zeros();
    m_kinds[e]    = 0U;
    m_parts[e]    = 0U;
  }

  if (a_revolved) {
    const T slack = T(64) * Math::Limits<T>::epsilon() * Math::max(std::abs(m_lo[0]), std::abs(m_hi[0]));

    EBGEOMETRY_REQUIRE(m_lo[0] >= -slack,
                       "%s: every point of a turned profile must have r >= 0, but it reaches r = %g",
                       a_who,
                       double(m_lo[0]));

    // A straight edge on the axis turns into a line, not a surface: it bounds the outline, but nothing is near it.
    for (uint32_t e = 0; e < m_numEdges; e++) {
      if (this->getEdgeKind(e) == ProfileEdge::Line && std::abs(m_points[e][0]) <= slack &&
          std::abs(this->getEdgeEnd(e)[0]) <= slack) {
        m_kinds[e] = static_cast<uint8_t>(m_kinds[e] | OnAxis);
      }
    }
  }
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline uint32_t
ProfileSDF<T>::nearestEdge(const Vec2T<T>& a_point, T& a_squared) const noexcept
{
  uint32_t nearest = 0U;

  a_squared = Math::Limits<T>::max();

  for (uint32_t e = 0; e < m_numEdges; e++) {
    const Vec2T<T>& a    = m_points[e];
    const Vec2T<T>& b    = m_points[(e + 1U < m_numEdges) ? e + 1U : 0U];
    const Vec2T<T>& c    = m_controls[e];
    const uint8_t   kind = m_kinds[e];

    T squared;

    if ((kind & OnAxis) != 0U) {
      continue;
    }

    if (kind == uint8_t(ProfileEdge::Line)) {
      squared = ProfileDetail::lineDistance2(a, b, a_point);
    }
    else if (kind == uint8_t(ProfileEdge::Quad)) {
      squared = ProfileDetail::quadDistance2(a, c, b, a_point);
    }
    else {
      squared = ProfileDetail::arcDistance2(a, b, c, (kind == uint8_t(ProfileEdge::ArcLeft)) ? T(1) : T(-1), a_point);
    }

    if (squared < a_squared) {
      a_squared = squared;
      nearest   = e;
    }
  }

  return nearest;
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline T
ProfileSDF<T>::profileDistance(const Vec2T<T>& a_point) const noexcept
{
  T squared;

  (void)this->nearestEdge(a_point, squared);

  const T distance = std::sqrt(squared);

  return this->insideOutline(a_point) ? -distance : distance;
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline bool
ProfileSDF<T>::insideOutline(const Vec2T<T>& a_point) const noexcept
{
  // Inside where the ray towards +u crosses the outline an odd number of times.
  uint32_t crossings = 0U;

  for (uint32_t e = 0; e < m_numEdges; e++) {
    const Vec2T<T>& a    = m_points[e];
    const Vec2T<T>& b    = m_points[(e + 1U < m_numEdges) ? e + 1U : 0U];
    const Vec2T<T>& c    = m_controls[e];
    const uint8_t   kind = m_kinds[e] & uint8_t(~OnAxis);

    if (kind == uint8_t(ProfileEdge::Line)) {
      crossings += ProfileDetail::lineCrossings(a, b, a_point);
    }
    else if (kind == uint8_t(ProfileEdge::Quad)) {
      // A curve stays within the triangle of its ends and control point: one wholly above or below the point's
      // height cannot cross the ray.
      const T vLo = Math::min(Math::min(a[1], b[1]), c[1]);
      const T vHi = Math::max(Math::max(a[1], b[1]), c[1]);

      if (a_point[1] >= vLo && a_point[1] <= vHi) {
        crossings += ProfileDetail::quadCrossings(a, c, b, a_point);
      }
    }
    else {
      crossings +=
        ProfileDetail::arcCrossings(a, b, c, (kind == uint8_t(ProfileEdge::ArcLeft)) ? T(1) : T(-1), a_point);
    }
  }

  return (crossings & 1U) != 0U;
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline T
ProfileSDF<T>::signedDistance(const Vec3T<T>& a_point) const noexcept
{
  EBGEOMETRY_EXPECT(std::isfinite(a_point[0]));
  EBGEOMETRY_EXPECT(std::isfinite(a_point[1]));
  EBGEOMETRY_EXPECT(std::isfinite(a_point[2]));

  const T d = this->profileDistance(this->inPlane(a_point));

  if (m_revolved != 0U) {
    return d;
  }

  // The extrusion: the outline's distance combined with that to the slab between the ends.
  const T w0 = d;
  const T w1 = std::abs(a_point[1] - T(0.5) * m_height) - T(0.5) * m_height;
  const T o0 = Math::max(w0, T(0));
  const T o1 = Math::max(w1, T(0));

  return Math::min(Math::max(w0, w1), T(0)) + std::sqrt(o0 * o0 + o1 * o1);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline uint32_t
ProfileSDF<T>::closestPart(const Vec3T<T>& a_point) const noexcept
{
  T squared;

  const Vec2T<T> p    = this->inPlane(a_point);
  const uint32_t edge = this->nearestEdge(p, squared);

  if (m_revolved == 0U) {
    // The ends decide where the slab is farther than the outline: inside, the nearer of the two; outside the slab
    // and within the outline, the end above or below.
    const T d = this->insideOutline(p) ? -std::sqrt(squared) : std::sqrt(squared);
    const T w = std::abs(a_point[1] - T(0.5) * m_height) - T(0.5) * m_height;

    if (w > d) {
      return m_numParts + ((a_point[1] < T(0.5) * m_height) ? 0U : 1U);
    }
  }

  return m_parts[edge];
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline BoundingVolumes::AABBT<T>
ProfileSDF<T>::computeBoundingVolume() const noexcept
{
  if (m_revolved != 0U) {
    const T r = m_hi[0];

    return BoundingVolumes::AABBT<T>(Vec3T<T>(-r, m_lo[1], -r), Vec3T<T>(r, m_hi[1], r));
  }

  return BoundingVolumes::AABBT<T>(Vec3T<T>(m_lo[0], T(0), m_lo[1]), Vec3T<T>(m_hi[0], m_height, m_hi[1]));
}

} // namespace EBGeometry

#endif

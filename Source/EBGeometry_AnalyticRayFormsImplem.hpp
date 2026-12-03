// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_AnalyticRayFormsImplem.hpp
 * @brief  Implementation of EBGeometry_AnalyticRayForms.hpp.
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_ANALYTICRAYFORMSIMPLEM_HPP
#define EBGEOMETRY_ANALYTICRAYFORMSIMPLEM_HPP

// Std includes
#include <cmath>
#include <type_traits>

// Our includes
#include "EBGeometry_AnalyticRayForms.hpp"

namespace EBGeometry {

namespace RayDetail {

/**
 * @brief The first crossing of a convex object along a ray, from the span [a_in, a_out] the ray is inside
 * it: entering at a_in if that is in [a_tMin, a_tMax], or, for a ray that starts inside, leaving at a_out.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_ray       Ray.
 * @param[in] a_in        Where the ray enters (or -infinity).
 * @param[in] a_inNormal  Outward normal there.
 * @param[in] a_out       Where it leaves (or +infinity); a_out < a_in for a ray that misses.
 * @param[in] a_outNormal Outward normal there.
 * @param[in] a_tMin      Start of the interval.
 * @param[in] a_tMax      End of the interval.
 * @return The crossing, or a miss.
 * @details Always inlined on the host, as are ballSpan() and tubeSpan(): several ray forms call each, and a tape
 * instantiates them all, so left to itself GCC keeps them out of line, and a fused composition's trace pays a call
 * per leaf.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
EBGEOMETRY_HOST_ALWAYS_INLINE
inline HitT<T>
convexHit(const RayT<T>&  a_ray,
          const T         a_in,
          const Vec3T<T>& a_inNormal,
          const T         a_out,
          const Vec3T<T>& a_outNormal,
          const T         a_tMin,
          const T         a_tMax) noexcept
{
  HitT<T> hit;

  if (!(a_in <= a_out)) {
    return hit;
  }

  const bool entering = a_in >= a_tMin && a_in <= a_tMax;
  const bool leaving  = !entering && a_in < a_tMin && a_out >= a_tMin && a_out <= a_tMax;

  if (entering || leaving) {
    hit.m_status   = HitStatus::Hit;
    hit.m_t        = entering ? a_in : a_out;
    hit.m_point    = a_ray.at(hit.m_t);
    hit.m_entering = entering;
    hit.m_exact    = true;
    hit.m_normal   = entering ? a_inNormal : a_outNormal;
  }

  return hit;
}

/**
 * @brief Where a ray is inside a slab lo <= x[axis] <= hi, with the normals at its ends.
 * @details Internal helper; not part of the public API. A ray along the slab is inside it everywhere or
 * nowhere.
 * @tparam T Floating-point precision.
 * @param[in]     a_ray       Ray.
 * @param[in]     a_axis      Axis.
 * @param[in]     a_lo        Low side.
 * @param[in]     a_hi        High side.
 * @param[in,out] a_in        Raised to where the ray enters the slab.
 * @param[in,out] a_inNormal  Set to the outward normal there, if raised.
 * @param[in,out] a_out       Lowered to where it leaves.
 * @param[in,out] a_outNormal Set to the outward normal there, if lowered.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
slab(const RayT<T>& a_ray,
     const size_t   a_axis,
     const T        a_lo,
     const T        a_hi,
     T&             a_in,
     Vec3T<T>&      a_inNormal,
     T&             a_out,
     Vec3T<T>&      a_outNormal) noexcept
{
  const T o = a_ray.m_origin[a_axis];
  const T d = a_ray.m_direction[a_axis];

  if (d == T(0)) {
    if (o < a_lo || o > a_hi) {
      a_in  = Math::Limits<T>::infinity();
      a_out = -Math::Limits<T>::infinity();
    }

    return;
  }

  const T tLow  = (a_lo - o) / d;
  const T tHigh = (a_hi - o) / d;

  Vec3T<T> nLo = Vec3T<T>::zeros();
  Vec3T<T> nHi = Vec3T<T>::zeros();

  nLo[a_axis] = T(-1);
  nHi[a_axis] = T(1);

  const T        tNear = (d > T(0)) ? tLow : tHigh;
  const T        tFar  = (d > T(0)) ? tHigh : tLow;
  const Vec3T<T> nNear = (d > T(0)) ? nLo : nHi;
  const Vec3T<T> nFar  = (d > T(0)) ? nHi : nLo;

  if (tNear > a_in) {
    a_in       = tNear;
    a_inNormal = nNear;
  }
  if (tFar < a_out) {
    a_out       = tFar;
    a_outNormal = nFar;
  }
}

/**
 * @brief Where a ray is inside a sphere.
 * @details Internal helper; not part of the public API. The discriminant is the squared radius less the
 * squared distance of the center from the ray's line, |oc x d|^2, not b^2 - c: for a small ball far from
 * the origin, |oc|^2 - r^2 cancels, and in float a ray passing within about 1e-3 of the radius of the
 * surface could go either way. The nearer root is c / q, which does not cancel either.
 * @tparam T Floating-point precision.
 * @param[in]  a_ray    Ray.
 * @param[in]  a_center Center.
 * @param[in]  a_radius Radius.
 * @param[out] a_in     Where it enters.
 * @param[out] a_out    Where it leaves (below a_in if it misses).
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
EBGEOMETRY_HOST_ALWAYS_INLINE
inline void
ballSpan(const RayT<T>& a_ray, const Vec3T<T>& a_center, const T a_radius, T& a_in, T& a_out) noexcept
{
  const Vec3T<T> oc   = a_ray.m_origin - a_center;
  const Vec3T<T> l    = cross(oc, a_ray.m_direction);
  const T        b    = dot(oc, a_ray.m_direction);
  const T        disc = a_radius * a_radius - dot(l, l);

  if (disc < T(0)) {
    a_in  = Math::Limits<T>::infinity();
    a_out = -Math::Limits<T>::infinity();

    return;
  }

  const T root = std::sqrt(disc);
  const T q    = -b - ((b >= T(0)) ? root : -root);

  // Both roots are zero: the ray starts on the surface, along it.
  if (q == T(0)) {
    a_in  = T(0);
    a_out = T(0);

    return;
  }

  const T c = dot(oc, oc) - a_radius * a_radius;

  a_in  = Math::min(q, c / q);
  a_out = Math::max(q, c / q);
}

/**
 * @brief Where a ray is inside an infinite cylinder around the line through a point along a unit axis.
 * @details Internal helper; not part of the public API. A ray along the axis is inside it everywhere or
 * nowhere. As for a sphere (see ballSpan()), the discriminant is a r^2 - |o x d|^2 rather than b^2 - a c,
 * and the nearer root c / q, so that a thin cylinder far from the origin does not cancel.
 * @tparam T Floating-point precision.
 * @param[in]  a_ray    Ray.
 * @param[in]  a_point  Point on the axis.
 * @param[in]  a_axis   Unit axis.
 * @param[in]  a_radius Radius.
 * @param[out] a_in     Where it enters.
 * @param[out] a_out    Where it leaves (below a_in if it misses).
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
EBGEOMETRY_HOST_ALWAYS_INLINE
inline void
tubeSpan(
  const RayT<T>& a_ray, const Vec3T<T>& a_point, const Vec3T<T>& a_axis, const T a_radius, T& a_in, T& a_out) noexcept
{
  const Vec3T<T> oc = a_ray.m_origin - a_point;
  const Vec3T<T> d  = a_ray.m_direction - dot(a_ray.m_direction, a_axis) * a_axis;
  const Vec3T<T> o  = oc - dot(oc, a_axis) * a_axis;

  const T a = dot(d, d);
  const T c = dot(o, o) - a_radius * a_radius;

  if (a == T(0)) {
    a_in  = (c <= T(0)) ? -Math::Limits<T>::infinity() : Math::Limits<T>::infinity();
    a_out = (c <= T(0)) ? Math::Limits<T>::infinity() : -Math::Limits<T>::infinity();

    return;
  }

  const Vec3T<T> l    = cross(o, d);
  const T        b    = dot(o, d);
  const T        disc = a * a_radius * a_radius - dot(l, l);

  if (disc < T(0)) {
    a_in  = Math::Limits<T>::infinity();
    a_out = -Math::Limits<T>::infinity();

    return;
  }

  const T root = std::sqrt(disc);
  const T q    = -b - ((b >= T(0)) ? root : -root);

  // Both roots are zero: the ray starts on the surface, along it.
  if (q == T(0)) {
    a_in  = T(0);
    a_out = T(0);

    return;
  }

  a_in  = Math::min(q / a, c / q);
  a_out = Math::max(q / a, c / q);
}

/**
 * @brief The outward normal of an infinite cylinder at a point on its surface.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_p     Point.
 * @param[in] a_point Point on the axis.
 * @param[in] a_axis  Unit axis.
 * @return The unit normal.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline Vec3T<T>
tubeNormal(const Vec3T<T>& a_p, const Vec3T<T>& a_point, const Vec3T<T>& a_axis) noexcept
{
  const Vec3T<T> r      = a_p - a_point;
  const Vec3T<T> radial = r - dot(r, a_axis) * a_axis;
  const T        length = radial.length();

  return (length > T(0)) ? radial / length : Vec3T<T>::zeros();
}

/**
 * @brief Where a ray is inside a finite cylinder between two centers, with the normals at its ends.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in]  a_ray       Ray.
 * @param[in]  a_center1   Center of one cap.
 * @param[in]  a_center2   Center of the other.
 * @param[in]  a_radius    Radius.
 * @param[out] a_in        Where it enters.
 * @param[out] a_inNormal  Outward normal there.
 * @param[out] a_out       Where it leaves (below a_in if it misses).
 * @param[out] a_outNormal Outward normal there.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
cylinderSpan(const RayT<T>&  a_ray,
             const Vec3T<T>& a_center1,
             const Vec3T<T>& a_center2,
             const T         a_radius,
             T&              a_in,
             Vec3T<T>&       a_inNormal,
             T&              a_out,
             Vec3T<T>&       a_outNormal) noexcept
{
  const Vec3T<T> delta  = a_center2 - a_center1;
  const T        length = delta.length();
  const Vec3T<T> axis   = delta / length;

  tubeSpan(a_ray, a_center1, axis, a_radius, a_in, a_out);

  a_inNormal  = tubeNormal(a_ray.at(a_in), a_center1, axis);
  a_outNormal = tubeNormal(a_ray.at(a_out), a_center1, axis);

  // Clip by the slab 0 <= (x - center1) . axis <= length between the caps.
  const T o = dot(a_ray.m_origin - a_center1, axis);
  const T d = dot(a_ray.m_direction, axis);

  if (d == T(0)) {
    if (o < T(0) || o > length) {
      a_in  = Math::Limits<T>::infinity();
      a_out = -Math::Limits<T>::infinity();
    }

    return;
  }

  const T tLow  = -o / d;
  const T tHigh = (length - o) / d;

  const T        tNear = (d > T(0)) ? tLow : tHigh;
  const T        tFar  = (d > T(0)) ? tHigh : tLow;
  const Vec3T<T> nNear = (d > T(0)) ? -axis : axis;
  const Vec3T<T> nFar  = (d > T(0)) ? axis : -axis;

  if (tNear > a_in) {
    a_in       = tNear;
    a_inNormal = nNear;
  }
  if (tFar < a_out) {
    a_out       = tFar;
    a_outNormal = nFar;
  }
}

/**
 * @brief Where a ray is inside a capsule: the hull of where it is inside the cylinder between the centers and
 * the two balls at its ends, which is one span since the capsule is convex.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in]  a_ray     Ray.
 * @param[in]  a_center1 Center of one cap.
 * @param[in]  a_center2 Center of the other.
 * @param[in]  a_radius  Radius.
 * @param[out] a_in      Where it enters.
 * @param[out] a_out     Where it leaves (below a_in if it misses).
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
capsuleSpan(const RayT<T>&  a_ray,
            const Vec3T<T>& a_center1,
            const Vec3T<T>& a_center2,
            const T         a_radius,
            T&              a_in,
            T&              a_out) noexcept
{
  // The capsule is convex, so the ray is inside it over one span: the hull of its spans through the
  // cylinder between the centers and through the two balls.
  a_in  = Math::Limits<T>::infinity();
  a_out = -Math::Limits<T>::infinity();

  const auto widen = [&a_in, &a_out](const T a_lo, const T a_hi) noexcept {
    if (a_lo <= a_hi) {
      a_in  = Math::min(a_in, a_lo);
      a_out = Math::max(a_out, a_hi);
    }
  };

  T a;
  T b;

  RayDetail::ballSpan(a_ray, a_center1, a_radius, a, b);
  widen(a, b);
  RayDetail::ballSpan(a_ray, a_center2, a_radius, a, b);
  widen(a, b);

  if ((a_center2 - a_center1).length() > T(0)) {
    Vec3T<T> nA;
    Vec3T<T> nB;

    RayDetail::cylinderSpan(a_ray, a_center1, a_center2, a_radius, a, nA, b, nB);
    widen(a, b);
  }
}

/**
 * @brief Where a ray is inside a convex object: from m_in to m_out (m_out below m_in for a ray that
 * misses), with the outward normals there.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 */
template <class T>
struct ConvexSpan
{
  /**
   * @brief Where the ray enters (or -infinity).
   */
  T m_in;

  /**
   * @brief Outward normal there.
   */
  Vec3T<T> m_inNormal;

  /**
   * @brief Where it leaves (or +infinity).
   */
  T m_out;

  /**
   * @brief Outward normal there.
   */
  Vec3T<T> m_outNormal;
};

/**
 * @brief Where a ray is behind a plane (its value along the ray is v0 + t * rate; the solid is where it is
 * negative).
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The plane.
 * @param[in] a_ray   Ray.
 * @return The span: everywhere or nowhere for a ray along the plane.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const PlaneSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  const Vec3T<T>& n    = a_shape.getNormal();
  const T         v0   = dot(a_ray.m_origin - a_shape.getPoint(), n);
  const T         rate = dot(a_ray.m_direction, n);
  const T         inf  = Math::Limits<T>::infinity();

  if (rate == T(0)) {
    return (v0 < T(0)) ? ConvexSpan<T>{-inf, n, inf, n} : ConvexSpan<T>{inf, n, -inf, n};
  }

  const T crossing = -v0 / rate;

  return (rate < T(0)) ? ConvexSpan<T>{crossing, n, inf, n} : ConvexSpan<T>{-inf, n, crossing, n};
}

/**
 * @brief Where a ray is inside a sphere.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The sphere.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const SphereSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  T in;
  T out;

  RayDetail::ballSpan(a_ray, a_shape.getCenter(), a_shape.getRadius(), in, out);

  if (!(in <= out)) {
    return ConvexSpan<T>{in, Vec3T<T>::zeros(), out, Vec3T<T>::zeros()};
  }

  const T r = a_shape.getRadius();

  return ConvexSpan<T>{in, (a_ray.at(in) - a_shape.getCenter()) / r, out, (a_ray.at(out) - a_shape.getCenter()) / r};
}

/**
 * @brief Where a ray is inside a box.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The box.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const BoxSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  ConvexSpan<T> span{-Math::Limits<T>::infinity(), Vec3T<T>::zeros(), Math::Limits<T>::infinity(), Vec3T<T>::zeros()};

  for (size_t axis = 0; axis < 3; axis++) {
    RayDetail::slab(a_ray,
                    axis,
                    a_shape.getLowCorner()[axis],
                    a_shape.getHighCorner()[axis],
                    span.m_in,
                    span.m_inNormal,
                    span.m_out,
                    span.m_outNormal);
  }

  return span;
}

/**
 * @brief Where a ray is inside a finite cylinder.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The cylinder.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const CylinderSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  ConvexSpan<T> span;

  RayDetail::cylinderSpan(a_ray,
                          a_shape.getCenter1(),
                          a_shape.getCenter2(),
                          a_shape.getRadius(),
                          span.m_in,
                          span.m_inNormal,
                          span.m_out,
                          span.m_outNormal);

  return span;
}

/**
 * @brief Where a ray is inside an infinite cylinder.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The cylinder.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const InfiniteCylinderSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  Vec3T<T> axis = Vec3T<T>::zeros();

  axis[a_shape.getAxis()] = T(1);

  T in;
  T out;

  RayDetail::tubeSpan(a_ray, a_shape.getCenter(), axis, a_shape.getRadius(), in, out);

  if (!(in <= out)) {
    return ConvexSpan<T>{in, Vec3T<T>::zeros(), out, Vec3T<T>::zeros()};
  }

  return ConvexSpan<T>{in,
                       RayDetail::tubeNormal(a_ray.at(in), a_shape.getCenter(), axis),
                       out,
                       RayDetail::tubeNormal(a_ray.at(out), a_shape.getCenter(), axis)};
}

/**
 * @brief Where a ray is inside a capsule.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The capsule.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const CapsuleSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  const Vec3T<T>& c1     = a_shape.getCenter1();
  const Vec3T<T>& c2     = a_shape.getCenter2();
  const T         length = (c2 - c1).length();

  ConvexSpan<T> span;

  RayDetail::capsuleSpan(a_ray, c1, c2, a_shape.getRadius(), span.m_in, span.m_out);

  if (!(span.m_in <= span.m_out)) {
    return span;
  }

  // The normal of a capsule at a surface point is away from the nearest point of its segment.
  const auto normal = [&c1, &c2, length](const Vec3T<T>& a_p) noexcept {
    const Vec3T<T> axis = (length > T(0)) ? (c2 - c1) / length : Vec3T<T>::zeros();
    const T        h    = Math::clamp(dot(a_p - c1, axis), T(0), length);
    const Vec3T<T> n    = a_p - (c1 + h * axis);
    const T        l    = n.length();

    return (l > T(0)) ? n / l : Vec3T<T>::zeros();
  };

  span.m_inNormal  = normal(a_ray.at(span.m_in));
  span.m_outNormal = normal(a_ray.at(span.m_out));

  return span;
}

/**
 * @brief Clips a span to the half-space where dot(x - a_point, a_normal) <= 0, behind a plane with the unit
 * outward normal a_normal.
 * @details Internal helper; not part of the public API. A ray along the plane is behind it everywhere or
 * nowhere.
 * @tparam T Floating-point precision.
 * @param[in]     a_ray       Ray.
 * @param[in]     a_point     A point on the plane.
 * @param[in]     a_normal    Unit outward normal.
 * @param[in,out] a_in        Raised to where the ray enters the half-space.
 * @param[in,out] a_inNormal  Set to a_normal, if raised.
 * @param[in,out] a_out       Lowered to where it leaves.
 * @param[in,out] a_outNormal Set to a_normal, if lowered.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
halfSpace(const RayT<T>&  a_ray,
          const Vec3T<T>& a_point,
          const Vec3T<T>& a_normal,
          T&              a_in,
          Vec3T<T>&       a_inNormal,
          T&              a_out,
          Vec3T<T>&       a_outNormal) noexcept
{
  const T v0   = dot(a_ray.m_origin - a_point, a_normal);
  const T rate = dot(a_ray.m_direction, a_normal);

  if (rate == T(0)) {
    if (v0 > T(0)) {
      a_in  = Math::Limits<T>::infinity();
      a_out = -Math::Limits<T>::infinity();
    }

    return;
  }

  const T crossing = -v0 / rate;

  if (rate < T(0)) {
    if (crossing > a_in) {
      a_in       = crossing;
      a_inNormal = a_normal;
    }
  }
  else if (crossing < a_out) {
    a_out       = crossing;
    a_outNormal = a_normal;
  }
}

/**
 * @brief Where a ray is inside an ellipsoid: the roots of a quadratic in coordinates scaled so that the
 * ellipsoid is the unit sphere.
 * @details Internal helper; not part of the public API. As for a sphere (see ballSpan()), the discriminant is
 * a - |o x d|^2 rather than b^2 - a c, and the nearer root c / q. The normal is the gradient of
 * |(x - center) / radii|^2.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The ellipsoid.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const EllipsoidSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  const Vec3T<T>& c     = a_shape.getCenter();
  const Vec3T<T>& radii = a_shape.getRadii();
  const T         inf   = Math::Limits<T>::infinity();

  const Vec3T<T> o = (a_ray.m_origin - c) / radii;
  const Vec3T<T> d = a_ray.m_direction / radii;
  const Vec3T<T> l = cross(o, d);

  const T a    = dot(d, d);
  const T b    = dot(o, d);
  const T disc = a - dot(l, l);

  if (disc < T(0)) {
    return ConvexSpan<T>{inf, Vec3T<T>::zeros(), -inf, Vec3T<T>::zeros()};
  }

  const T root = std::sqrt(disc);
  const T q    = -b - ((b >= T(0)) ? root : -root);

  // Both roots are zero: the ray starts on the surface, along it.
  const T in  = (q == T(0)) ? T(0) : Math::min(q / a, (dot(o, o) - T(1)) / q);
  const T out = (q == T(0)) ? T(0) : Math::max(q / a, (dot(o, o) - T(1)) / q);

  const auto normal = [&c, &radii](const Vec3T<T>& a_p) noexcept {
    const Vec3T<T> g      = (a_p - c) / (radii * radii);
    const T        length = g.length();

    return (length > T(0)) ? g / length : Vec3T<T>::zeros();
  };

  return ConvexSpan<T>{in, normal(a_ray.at(in)), out, normal(a_ray.at(out))};
}

/**
 * @brief Where a ray is inside a capped cone: inside the cone's quadratic, within the slab between its ends.
 * @details Internal helper; not part of the public API. Along the ray, the offset across the axis is
 * P0 + t Dp and the position along it y0 + t dy, so the side is the zero set of
 * Q(t) = |P0 + t Dp|^2 - (r1 + k (y0 + t dy))^2, k the radius' change per unit length. Within the slab the
 * radius is never negative, so the solid there is where Q <= 0: between the roots when the quadratic's leading
 * coefficient is positive, outside them when it is negative (the ray is steeper than the side, and would reach
 * the other nappe of the double cone beyond the slab). The frustum being convex, what is left in the slab is
 * one interval. The side's normal is the gradient of |P| - (r1 + k y).
 * @tparam T Floating-point precision.
 * @param[in] a_shape The frustum.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const CappedConeSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  const Vec3T<T>& c1     = a_shape.getCenter1();
  const Vec3T<T>  delta  = a_shape.getCenter2() - c1;
  const T         length = delta.length();
  const Vec3T<T>  axis   = delta / length;
  const T         r1     = a_shape.getRadius1();
  const T         k      = (a_shape.getRadius2() - r1) / length;
  const T         inf    = Math::Limits<T>::infinity();

  const Vec3T<T> w0 = a_ray.m_origin - c1;
  const T        y0 = dot(w0, axis);
  const T        dy = dot(a_ray.m_direction, axis);
  const Vec3T<T> p0 = w0 - y0 * axis;
  const Vec3T<T> dp = a_ray.m_direction - dy * axis;

  const T radius0 = r1 + k * y0;
  const T qa      = dot(dp, dp) - k * k * dy * dy;
  const T qb      = dot(p0, dp) - k * dy * radius0;
  const T qc      = dot(p0, p0) - radius0 * radius0;

  // Where Q <= 0, as one interval, or two (below lo and above hi) when the leading coefficient is negative.
  T    lo       = -inf;
  T    hi       = inf;
  bool outsides = false;

  if (qa == T(0)) {
    if (qb == T(0)) {
      if (qc > T(0)) {
        return ConvexSpan<T>{inf, Vec3T<T>::zeros(), -inf, Vec3T<T>::zeros()};
      }
    }
    else if (qb > T(0)) {
      hi = -qc / (T(2) * qb);
    }
    else {
      lo = -qc / (T(2) * qb);
    }
  }
  else {
    const T disc = qb * qb - qa * qc;

    if (disc < T(0)) {
      if (qa > T(0)) {
        return ConvexSpan<T>{inf, Vec3T<T>::zeros(), -inf, Vec3T<T>::zeros()};
      }
    }
    else {
      const T root = std::sqrt(disc);
      const T q    = -qb - ((qb >= T(0)) ? root : -root);
      const T t1   = (q == T(0)) ? T(0) : Math::min(q / qa, qc / q);
      const T t2   = (q == T(0)) ? T(0) : Math::max(q / qa, qc / q);

      lo       = t1;
      hi       = t2;
      outsides = qa < T(0);
    }
  }

  // The slab between the ends.
  ConvexSpan<T> slab{-inf, Vec3T<T>::zeros(), inf, Vec3T<T>::zeros()};

  RayDetail::halfSpace(a_ray, c1, -axis, slab.m_in, slab.m_inNormal, slab.m_out, slab.m_outNormal);
  RayDetail::halfSpace(a_ray, c1 + delta, axis, slab.m_in, slab.m_inNormal, slab.m_out, slab.m_outNormal);

  const auto side = [&c1, &axis, k](const Vec3T<T>& a_p) noexcept {
    const Vec3T<T> w      = a_p - c1;
    const Vec3T<T> across = w - dot(w, axis) * axis;
    const T        r      = across.length();
    const Vec3T<T> g      = ((r > T(0)) ? across / r : Vec3T<T>::zeros()) - k * axis;
    const T        gl     = g.length();

    return (gl > T(0)) ? g / gl : Vec3T<T>::zeros();
  };

  // Intersect the slab with [a_lo, a_hi], the side's crossings giving the normals at finite ends.
  const auto clip = [&](const T a_lo, const T a_hi) noexcept {
    ConvexSpan<T> span = slab;

    if (a_lo > span.m_in) {
      span.m_in       = a_lo;
      span.m_inNormal = side(a_ray.at(a_lo));
    }
    if (a_hi < span.m_out) {
      span.m_out       = a_hi;
      span.m_outNormal = side(a_ray.at(a_hi));
    }

    return span;
  };

  if (!outsides) {
    return clip(lo, hi);
  }

  // Q <= 0 below lo and above hi; inside the slab only one of the two can be left.
  const ConvexSpan<T> below = clip(-inf, lo);
  const ConvexSpan<T> above = clip(hi, inf);

  return (below.m_in <= below.m_out) ? below : above;
}

/**
 * @brief Where a ray is inside a regular prism: behind each side's plane, within the slab between its ends.
 * @details Internal helper; not part of the public API. Side k's outward normal is at angle (2 k + 1) pi / n
 * from the vertex direction, and its plane at the apothem, the circumradius times cos(pi / n). The normals are
 * turned from one side to the next by a fixed rotation.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The prism.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const PolygonPrismSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  const Vec3T<T>& c1    = a_shape.getCenter1();
  const Vec3T<T>& c2    = a_shape.getCenter2();
  const Vec3T<T>  axis  = (c2 - c1) / (c2 - c1).length();
  const Vec3T<T>& u     = a_shape.getVertexDirection();
  const Vec3T<T>  v     = cross(axis, u);
  const unsigned  sides = a_shape.getSides();
  const T         half  = pi<T> / T(sides);
  const T         inf   = Math::Limits<T>::infinity();

  const T apothem = a_shape.getRadius() * std::cos(half);
  const T stepCos = std::cos(T(2) * half);
  const T stepSin = std::sin(T(2) * half);

  ConvexSpan<T> span{-inf, Vec3T<T>::zeros(), inf, Vec3T<T>::zeros()};

  RayDetail::halfSpace(a_ray, c1, -axis, span.m_in, span.m_inNormal, span.m_out, span.m_outNormal);
  RayDetail::halfSpace(a_ray, c2, axis, span.m_in, span.m_inNormal, span.m_out, span.m_outNormal);

  T cosAngle = std::cos(half);
  T sinAngle = std::sin(half);

  for (unsigned k = 0; k < sides && span.m_in <= span.m_out; k++) {
    const Vec3T<T> normal = cosAngle * u + sinAngle * v;

    RayDetail::halfSpace(
      a_ray, c1 + apothem * normal, normal, span.m_in, span.m_inNormal, span.m_out, span.m_outNormal);

    const T nextCos = cosAngle * stepCos - sinAngle * stepSin;

    sinAngle = sinAngle * stepCos + cosAngle * stepSin;
    cosAngle = nextCos;
  }

  return span;
}

/**
 * @brief Where a ray is inside a convex polyhedron: behind each of its faces' planes.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The polyhedron.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const ConvexPolyhedronSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  const T inf = Math::Limits<T>::infinity();

  ConvexSpan<T> span{-inf, Vec3T<T>::zeros(), inf, Vec3T<T>::zeros()};

  for (uint32_t f = 0; f < a_shape.getNumFaces() && span.m_in <= span.m_out; f++) {
    const Vec3T<T>& normal = a_shape.getNormal(f);

    RayDetail::halfSpace(
      a_ray, a_shape.getOffset(f) * normal, normal, span.m_in, span.m_inNormal, span.m_out, span.m_outNormal);
  }

  return span;
}

/**
 * @brief Where a ray is inside a quadric, G(x) <= 0, with G the quadric's implicit function: G along the ray is a
 * quadratic in t, which is negative between its roots, outside them, or on one side of a single root.
 * @details Internal helper; not part of the public API. The roots are found without cancellation (the nearer as c /
 * q), and the normal at each end is the gradient of G there. An empty span has its m_out below its m_in.
 * @tparam T Floating-point precision.
 * @param[in]  a_shape  The quadric.
 * @param[in]  a_ray    Ray.
 * @param[out] a_first  The earlier span.
 * @param[out] a_second The later span.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
quadricSpans(const QuadricSDF<T>& a_shape,
             const RayT<T>&       a_ray,
             ConvexSpan<T>&       a_first,
             ConvexSpan<T>&       a_second) noexcept
{
  using Kind = typename QuadricSDF<T>::Kind;

  const T inf = Math::Limits<T>::infinity();

  const ConvexSpan<T> empty{inf, Vec3T<T>::zeros(), -inf, Vec3T<T>::zeros()};

  a_first  = empty;
  a_second = empty;

  const Vec3T<T> o = a_ray.m_origin - a_shape.getCenter();
  const Vec3T<T> d = a_ray.m_direction;

  // The distance from the axis squared, rr(t) = r2 t^2 + r1 t + r0, and the height y(t) = o_y + d_y t.
  const T r2 = d[0] * d[0] + d[2] * d[2];
  const T r1 = T(2) * (o[0] * d[0] + o[2] * d[2]);
  const T r0 = o[0] * o[0] + o[2] * o[2];

  // G = alpha rr + beta y^2 + gamma y + delta.
  const Kind kind = a_shape.getKind();
  const T    a    = a_shape.getA();
  const T    c    = a_shape.getC();

  T alpha;
  T beta;
  T gamma;
  T delta;

  if (kind == Kind::Paraboloid) {
    alpha = T(0.5) / a;
    beta  = T(0);
    gamma = T(1);
    delta = T(0);
  }
  else {
    alpha = T(1) / (a * a);
    beta  = -T(1) / (c * c);
    gamma = T(0);
    delta = (kind == Kind::HyperboloidOneSheet) ? T(-1) : T(1);
  }

  const T qa = alpha * r2 + beta * d[1] * d[1];
  const T qb = alpha * r1 + T(2) * beta * o[1] * d[1] + gamma * d[1];
  const T qc = alpha * r0 + beta * o[1] * o[1] + gamma * o[1] + delta;

  const auto normal = [&](const T a_t) noexcept {
    const Vec3T<T> p = o + a_t * d;
    const Vec3T<T> g(T(2) * alpha * p[0], T(2) * beta * p[1] + gamma, T(2) * alpha * p[2]);
    const T        length = g.length();

    return (length > T(0)) ? g / length : Vec3T<T>::zeros();
  };

  const auto span = [&](const T a_in, const T a_out) noexcept {
    return ConvexSpan<T>{
      a_in, (a_in > -inf) ? normal(a_in) : Vec3T<T>::zeros(), a_out, (a_out < inf) ? normal(a_out) : Vec3T<T>::zeros()};
  };

  if (qa == T(0)) {
    if (qb > T(0)) {
      a_first = span(-inf, -qc / qb);
    }
    else if (qb < T(0)) {
      a_first = span(-qc / qb, inf);
    }
    else if (qc <= T(0)) {
      a_first = span(-inf, inf);
    }

    return;
  }

  const T disc = qb * qb - T(4) * qa * qc;

  if (disc < T(0)) {
    if (qa < T(0)) {
      a_first = span(-inf, inf);
    }

    return;
  }

  const T q  = -T(0.5) * (qb + ((qb < T(0)) ? -std::sqrt(disc) : std::sqrt(disc)));
  T       t1 = q / qa;
  T       t2 = (q != T(0)) ? qc / q : t1;

  if (t2 < t1) {
    const T t = t1;

    t1 = t2;
    t2 = t;
  }

  if (qa > T(0)) {
    a_first = span(t1, t2);
  }
  else {
    a_first  = span(-inf, t1);
    a_second = span(t2, inf);
  }
}

/**
 * @brief Where a ray is inside one of a box frame's twelve bars, with the normals at the ends.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The frame.
 * @param[in] a_bar   The bar, numbered as the frame's parts.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
barSpan(const BoxFrameSDF<T>& a_shape, const uint32_t a_bar, const RayT<T>& a_ray) noexcept
{
  const Vec3T<T>& lo = a_shape.getLowCorner();
  const Vec3T<T>& hi = a_shape.getHighCorner();
  const T         t  = a_shape.getThickness();

  const uint32_t axis   = a_bar / 4U;
  const uint32_t first  = (axis == 0U) ? 1U : 0U;
  const uint32_t second = (axis == 2U) ? 1U : 2U;

  Vec3T<T> barLo = lo;
  Vec3T<T> barHi = hi;

  if ((a_bar & 2U) != 0U) {
    barLo[first] = hi[first] - t;
  }
  else {
    barHi[first] = lo[first] + t;
  }

  if ((a_bar & 1U) != 0U) {
    barLo[second] = hi[second] - t;
  }
  else {
    barHi[second] = lo[second] + t;
  }

  const T inf = Math::Limits<T>::infinity();

  ConvexSpan<T> span{-inf, Vec3T<T>::zeros(), inf, Vec3T<T>::zeros()};

  for (size_t dir = 0; dir < 3; dir++) {
    RayDetail::slab(a_ray, dir, barLo[dir], barHi[dir], span.m_in, span.m_inNormal, span.m_out, span.m_outNormal);
  }

  return span;
}

/**
 * @brief Where a ray is inside each of a box frame's twelve bars, sorted by where it enters them, with the face it
 * enters and leaves each by.
 * @details Internal helper; not part of the public API. A face is 2 axis + 1 on the high side, 2 axis on the low.
 * @tparam T Floating-point precision.
 */
template <class T>
struct FrameSpans
{
  /**
   * @brief Where the ray enters each bar; above m_out for a bar it misses.
   */
  T m_in[12];

  /**
   * @brief Where it leaves each bar.
   */
  T m_out[12];

  /**
   * @brief The face it enters each bar by.
   */
  uint8_t m_inFace[12];

  /**
   * @brief The face it leaves each bar by.
   */
  uint8_t m_outFace[12];
};

/**
 * @brief The face of an axis-aligned box an outward normal is the normal of: 2 axis, plus 1 on the high side.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_normal The normal, a unit vector along an axis (zero for an end at infinity).
 * @return The face.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline uint8_t
boxFace(const Vec3T<T>& a_normal) noexcept
{
  const uint8_t axis = (a_normal[1] != T(0)) ? 1U : ((a_normal[2] != T(0)) ? 2U : 0U);

  return uint8_t(2U * axis + ((a_normal[axis] > T(0)) ? 1U : 0U));
}

/**
 * @brief The outward normal of a box face numbered as boxFace() numbers it.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_face The face.
 * @return The normal.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline Vec3T<T>
boxFaceNormal(const uint8_t a_face) noexcept
{
  Vec3T<T> normal = Vec3T<T>::zeros();

  normal[a_face / 2U] = (a_face % 2U != 0U) ? T(1) : T(-1);

  return normal;
}

/**
 * @brief Where a ray is inside each of a box frame's bars, each bar's span computed once.
 * @details Internal helper; not part of the public API. The crossings of the frame are found from these twelve
 * spans alone: computing a bar's span where each is needed instead made a tape's ray kernels several times slower to
 * compile, since the compiler copies it into every place.
 * @tparam T Floating-point precision.
 * @param[in]  a_shape The frame.
 * @param[in]  a_ray   Ray.
 * @param[out] a_spans The spans.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
frameSpans(const BoxFrameSDF<T>& a_shape, const RayT<T>& a_ray, FrameSpans<T>& a_spans) noexcept
{
  for (uint32_t bar = 0; bar < 12U; bar++) {
    const ConvexSpan<T> span = RayDetail::barSpan(a_shape, bar, a_ray);

    a_spans.m_in[bar]      = span.m_in;
    a_spans.m_out[bar]     = span.m_out;
    a_spans.m_inFace[bar]  = RayDetail::boxFace(span.m_inNormal);
    a_spans.m_outFace[bar] = RayDetail::boxFace(span.m_outNormal);
  }
}

/**
 * @brief The end of the stretch of a box frame a ray is inside from a_t on: the bars' spans that contain it are
 * followed, from one to the next where they overlap, until none goes further.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in]     a_spans The bars' spans.
 * @param[in]     a_t     Where the stretch starts, inside a bar.
 * @param[in,out] a_face  The face where the stretch ends.
 * @return Where it ends.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline T
frameStretchEnd(const FrameSpans<T>& a_spans, const T a_t, uint8_t& a_face) noexcept
{
  T end = a_t;

  for (uint32_t pass = 0; pass < 12U; pass++) {
    bool further = false;

    for (uint32_t bar = 0; bar < 12U; bar++) {
      if (a_spans.m_in[bar] <= end && a_spans.m_out[bar] > end) {
        end     = a_spans.m_out[bar];
        a_face  = a_spans.m_outFace[bar];
        further = true;
      }
    }

    if (!further) {
      break;
    }
  }

  return end;
}

/**
 * @brief The first time at or after a_t that a ray enters one of a box frame's bars, or infinity.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in]  a_spans  The bars' spans.
 * @param[in]  a_t      The earliest time.
 * @param[out] a_face   The face where the ray enters.
 * @param[out] a_inside Whether the ray is inside a bar just after a_t (it entered before a_t).
 * @return Where the ray enters, a_t itself if it is inside a bar there.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline T
frameNextEntry(const FrameSpans<T>& a_spans, const T a_t, uint8_t& a_face, bool& a_inside) noexcept
{
  T next = Math::Limits<T>::infinity();

  a_inside = false;

  for (uint32_t bar = 0; bar < 12U; bar++) {
    const T in  = a_spans.m_in[bar];
    const T out = a_spans.m_out[bar];

    if (!(in <= out) || out <= a_t) {
      continue;
    }

    if (in < a_t) {
      a_inside = true;
    }
    else if (in < next) {
      next   = in;
      a_face = a_spans.m_inFace[bar];
    }
  }

  return a_inside ? a_t : next;
}

/**
 * @brief Where a ray is inside a cut sphere: inside the sphere, and above the cut.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The cut sphere.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const CutSphereSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  const Vec3T<T>& c = a_shape.getCenter();
  const T         r = a_shape.getRadius();

  ConvexSpan<T> span;

  RayDetail::ballSpan(a_ray, c, r, span.m_in, span.m_out);

  if (!(span.m_in <= span.m_out)) {
    return span;
  }

  span.m_inNormal  = (a_ray.at(span.m_in) - c) / r;
  span.m_outNormal = (a_ray.at(span.m_out) - c) / r;

  RayDetail::halfSpace(a_ray,
                       c + a_shape.getHeight() * Vec3T<T>::unit(1),
                       -Vec3T<T>::unit(1),
                       span.m_in,
                       span.m_inNormal,
                       span.m_out,
                       span.m_outNormal);

  return span;
}

/**
 * @brief Where a ray is inside a wedge: behind both faces.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The wedge.
 * @param[in] a_ray   Ray.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline ConvexSpan<T>
convexSpan(const WedgeSDF<T>& a_shape, const RayT<T>& a_ray) noexcept
{
  const Vec3T<T> n   = a_shape.getFaceNormal();
  const T        inf = Math::Limits<T>::infinity();

  ConvexSpan<T> span{-inf, Vec3T<T>::zeros(), inf, Vec3T<T>::zeros()};

  RayDetail::halfSpace(a_ray, a_shape.getTip(), n, span.m_in, span.m_inNormal, span.m_out, span.m_outNormal);
  RayDetail::halfSpace(
    a_ray, a_shape.getTip(), Vec3T<T>(-n[0], n[1], n[2]), span.m_in, span.m_inNormal, span.m_out, span.m_outNormal);

  return span;
}

/**
 * @brief Where a ray is inside a tube: inside the outer cylinder and outside the inner one, which can leave
 * two spans, before and after the hollow.
 * @details Internal helper; not part of the public API. A span that is empty has its m_out below its m_in.
 * @tparam T Floating-point precision.
 * @param[in]  a_shape  The tube.
 * @param[in]  a_ray    Ray.
 * @param[out] a_first  The earlier span.
 * @param[out] a_second The later span.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
tubeSpans(const TubeSDF<T>& a_shape, const RayT<T>& a_ray, ConvexSpan<T>& a_first, ConvexSpan<T>& a_second) noexcept
{
  const Vec3T<T>& c1   = a_shape.getCenter1();
  const Vec3T<T>& c2   = a_shape.getCenter2();
  const Vec3T<T>  axis = (c2 - c1) / (c2 - c1).length();
  const T         inf  = Math::Limits<T>::infinity();

  ConvexSpan<T> outer;

  RayDetail::cylinderSpan(
    a_ray, c1, c2, a_shape.getOuterRadius(), outer.m_in, outer.m_inNormal, outer.m_out, outer.m_outNormal);

  a_first  = outer;
  a_second = ConvexSpan<T>{inf, Vec3T<T>::zeros(), -inf, Vec3T<T>::zeros()};

  if (!(outer.m_in <= outer.m_out)) {
    return;
  }

  T holeIn;
  T holeOut;

  RayDetail::tubeSpan(a_ray, c1, axis, a_shape.getInnerRadius(), holeIn, holeOut);

  if (!(holeIn <= holeOut)) {
    return;
  }

  // The hollow's wall faces the axis.
  const Vec3T<T> wallIn  = -RayDetail::tubeNormal(a_ray.at(holeIn), c1, axis);
  const Vec3T<T> wallOut = -RayDetail::tubeNormal(a_ray.at(holeOut), c1, axis);

  a_first.m_out       = Math::min(outer.m_out, holeIn);
  a_first.m_outNormal = (holeIn < outer.m_out) ? wallIn : outer.m_outNormal;

  a_second.m_in        = Math::max(outer.m_in, holeOut);
  a_second.m_inNormal  = (holeOut > outer.m_in) ? wallOut : outer.m_inNormal;
  a_second.m_out       = outer.m_out;
  a_second.m_outNormal = outer.m_outNormal;

  // A span the hollow covers entirely is empty.
  if (!(a_first.m_in < a_first.m_out)) {
    a_first = a_second;

    a_second = ConvexSpan<T>{inf, Vec3T<T>::zeros(), -inf, Vec3T<T>::zeros()};
  }
  if (!(a_first.m_in < a_first.m_out)) {
    a_first = ConvexSpan<T>{inf, Vec3T<T>::zeros(), -inf, Vec3T<T>::zeros()};
  }
  if (!(a_second.m_in < a_second.m_out)) {
    a_second = ConvexSpan<T>{inf, Vec3T<T>::zeros(), -inf, Vec3T<T>::zeros()};
  }
}

/**
 * @brief The first crossing of a convex shape along a ray, from its span.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in] a_shape The shape.
 * @param[in] a_ray   Ray.
 * @param[in] a_tMin  Start of the interval.
 * @param[in] a_tMax  End of the interval.
 * @return The crossing, or a miss.
 */
template <class T, class S>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline HitT<T>
convexFirstHit(const S& a_shape, const RayT<T>& a_ray, const T a_tMin, const T a_tMax) noexcept
{
  const ConvexSpan<T> span = RayDetail::convexSpan(a_shape, a_ray);

  return RayDetail::convexHit(a_ray, span.m_in, span.m_inNormal, span.m_out, span.m_outNormal, a_tMin, a_tMax);
}

/**
 * @brief Where a ray is inside a convex shape, without the normals: its span's two ends.
 * @details Internal helper; not part of the public API. A span list keeps no normals, so for a shape whose span
 * computes its normals apart from its ends, the list takes the ends alone. Computed as a span and then dropped,
 * the normals are left to the compiler to remove, which it does not where it keeps the normal's function out of
 * line, and a fused CSG solid then traces markedly slower on the host.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in]  a_shape The shape.
 * @param[in]  a_ray   Ray.
 * @param[out] a_in    Where the ray enters (or -infinity).
 * @param[out] a_out   Where it leaves (or +infinity); below a_in for a ray that misses.
 */
template <class T, class S>
EBGEOMETRY_HOST_DEVICE
inline void
convexInterval(const S& a_shape, const RayT<T>& a_ray, T& a_in, T& a_out) noexcept
{
  if constexpr (std::is_same_v<S, SphereSDF<T>>) {
    RayDetail::ballSpan(a_ray, a_shape.getCenter(), a_shape.getRadius(), a_in, a_out);
  }
  else if constexpr (std::is_same_v<S, InfiniteCylinderSDF<T>>) {
    Vec3T<T> axis = Vec3T<T>::zeros();

    axis[a_shape.getAxis()] = T(1);

    RayDetail::tubeSpan(a_ray, a_shape.getCenter(), axis, a_shape.getRadius(), a_in, a_out);
  }
  else if constexpr (std::is_same_v<S, CapsuleSDF<T>>) {
    RayDetail::capsuleSpan(a_ray, a_shape.getCenter1(), a_shape.getCenter2(), a_shape.getRadius(), a_in, a_out);
  }
  else {
    const ConvexSpan<T> span = RayDetail::convexSpan(a_shape, a_ray);

    a_in  = span.m_in;
    a_out = span.m_out;
  }
}

/**
 * @brief A convex shape's list over an interval: its one span, cut to the interval.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in]  a_shape The shape.
 * @param[in]  a_ray   Ray.
 * @param[in]  a_tMin  Start of the interval.
 * @param[in]  a_tMax  End of the interval.
 * @param[out] a_spans The list.
 */
template <class T, class S>
EBGEOMETRY_HOST_DEVICE
inline void
convexSpans(const S& a_shape, const RayT<T>& a_ray, const T a_tMin, const T a_tMax, RaySpansT<T>& a_spans) noexcept
{
  T in;
  T out;

  RayDetail::convexInterval(a_shape, a_ray, in, out);

  a_spans.reset(a_tMax);
  a_spans.addClipped(in, out, a_tMin, a_tMax);
}

} // namespace RayDetail

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<PlaneSDF<T>>::firstHit(const PlaneSDF<T>& a_shape,
                               const RayT<T>&     a_ray,
                               const T            a_tMin,
                               const T            a_tMax,
                               const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<PlaneSDF<T>>::spans(const PlaneSDF<T>& a_shape,
                            const RayT<T>&     a_ray,
                            const T            a_tMin,
                            const T            a_tMax,
                            const RayOptions<T>& /*a_options*/,
                            const bool /*a_firstOnly*/,
                            RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<SphereSDF<T>>::firstHit(const SphereSDF<T>& a_shape,
                                const RayT<T>&      a_ray,
                                const T             a_tMin,
                                const T             a_tMax,
                                const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<SphereSDF<T>>::spans(const SphereSDF<T>& a_shape,
                             const RayT<T>&      a_ray,
                             const T             a_tMin,
                             const T             a_tMax,
                             const RayOptions<T>& /*a_options*/,
                             const bool /*a_firstOnly*/,
                             RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<BoxSDF<T>>::firstHit(const BoxSDF<T>& a_shape,
                             const RayT<T>&   a_ray,
                             const T          a_tMin,
                             const T          a_tMax,
                             const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<BoxSDF<T>>::spans(const BoxSDF<T>& a_shape,
                          const RayT<T>&   a_ray,
                          const T          a_tMin,
                          const T          a_tMax,
                          const RayOptions<T>& /*a_options*/,
                          const bool /*a_firstOnly*/,
                          RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<CylinderSDF<T>>::firstHit(const CylinderSDF<T>& a_shape,
                                  const RayT<T>&        a_ray,
                                  const T               a_tMin,
                                  const T               a_tMax,
                                  const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<CylinderSDF<T>>::spans(const CylinderSDF<T>& a_shape,
                               const RayT<T>&        a_ray,
                               const T               a_tMin,
                               const T               a_tMax,
                               const RayOptions<T>& /*a_options*/,
                               const bool /*a_firstOnly*/,
                               RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<InfiniteCylinderSDF<T>>::firstHit(const InfiniteCylinderSDF<T>& a_shape,
                                          const RayT<T>&                a_ray,
                                          const T                       a_tMin,
                                          const T                       a_tMax,
                                          const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<InfiniteCylinderSDF<T>>::spans(const InfiniteCylinderSDF<T>& a_shape,
                                       const RayT<T>&                a_ray,
                                       const T                       a_tMin,
                                       const T                       a_tMax,
                                       const RayOptions<T>& /*a_options*/,
                                       const bool /*a_firstOnly*/,
                                       RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<CapsuleSDF<T>>::firstHit(const CapsuleSDF<T>& a_shape,
                                 const RayT<T>&       a_ray,
                                 const T              a_tMin,
                                 const T              a_tMax,
                                 const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<CapsuleSDF<T>>::spans(const CapsuleSDF<T>& a_shape,
                              const RayT<T>&       a_ray,
                              const T              a_tMin,
                              const T              a_tMax,
                              const RayOptions<T>& /*a_options*/,
                              const bool /*a_firstOnly*/,
                              RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<EllipsoidSDF<T>>::firstHit(const EllipsoidSDF<T>& a_shape,
                                   const RayT<T>&         a_ray,
                                   const T                a_tMin,
                                   const T                a_tMax,
                                   const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<EllipsoidSDF<T>>::spans(const EllipsoidSDF<T>& a_shape,
                                const RayT<T>&         a_ray,
                                const T                a_tMin,
                                const T                a_tMax,
                                const RayOptions<T>& /*a_options*/,
                                const bool /*a_firstOnly*/,
                                RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<CappedConeSDF<T>>::firstHit(const CappedConeSDF<T>& a_shape,
                                    const RayT<T>&          a_ray,
                                    const T                 a_tMin,
                                    const T                 a_tMax,
                                    const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<CappedConeSDF<T>>::spans(const CappedConeSDF<T>& a_shape,
                                 const RayT<T>&          a_ray,
                                 const T                 a_tMin,
                                 const T                 a_tMax,
                                 const RayOptions<T>& /*a_options*/,
                                 const bool /*a_firstOnly*/,
                                 RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<PolygonPrismSDF<T>>::firstHit(const PolygonPrismSDF<T>& a_shape,
                                      const RayT<T>&            a_ray,
                                      const T                   a_tMin,
                                      const T                   a_tMax,
                                      const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<PolygonPrismSDF<T>>::spans(const PolygonPrismSDF<T>& a_shape,
                                   const RayT<T>&            a_ray,
                                   const T                   a_tMin,
                                   const T                   a_tMax,
                                   const RayOptions<T>& /*a_options*/,
                                   const bool /*a_firstOnly*/,
                                   RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<CutSphereSDF<T>>::firstHit(const CutSphereSDF<T>& a_shape,
                                   const RayT<T>&         a_ray,
                                   const T                a_tMin,
                                   const T                a_tMax,
                                   const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<CutSphereSDF<T>>::spans(const CutSphereSDF<T>& a_shape,
                                const RayT<T>&         a_ray,
                                const T                a_tMin,
                                const T                a_tMax,
                                const RayOptions<T>& /*a_options*/,
                                const bool /*a_firstOnly*/,
                                RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<WedgeSDF<T>>::firstHit(const WedgeSDF<T>& a_shape,
                               const RayT<T>&     a_ray,
                               const T            a_tMin,
                               const T            a_tMax,
                               const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<WedgeSDF<T>>::spans(const WedgeSDF<T>& a_shape,
                            const RayT<T>&     a_ray,
                            const T            a_tMin,
                            const T            a_tMax,
                            const RayOptions<T>& /*a_options*/,
                            const bool /*a_firstOnly*/,
                            RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<TubeSDF<T>>::firstHit(const TubeSDF<T>& a_shape,
                              const RayT<T>&    a_ray,
                              const T           a_tMin,
                              const T           a_tMax,
                              const RayOptions<T>& /*a_options*/) noexcept
{
  RayDetail::ConvexSpan<T> first;
  RayDetail::ConvexSpan<T> second;

  RayDetail::tubeSpans(a_shape, a_ray, first, second);

  // The spans are in order, so the first that gives a crossing in the interval gives the first crossing.
  const HitT<T> hit =
    RayDetail::convexHit(a_ray, first.m_in, first.m_inNormal, first.m_out, first.m_outNormal, a_tMin, a_tMax);

  return hit.hit() ? hit
                   : RayDetail::convexHit(
                       a_ray, second.m_in, second.m_inNormal, second.m_out, second.m_outNormal, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<TubeSDF<T>>::spans(const TubeSDF<T>& a_shape,
                           const RayT<T>&    a_ray,
                           const T           a_tMin,
                           const T           a_tMax,
                           const RayOptions<T>& /*a_options*/,
                           const bool /*a_firstOnly*/,
                           RaySpansT<T>& a_spans) noexcept
{
  RayDetail::ConvexSpan<T> first;
  RayDetail::ConvexSpan<T> second;

  RayDetail::tubeSpans(a_shape, a_ray, first, second);

  a_spans.reset(a_tMax);
  a_spans.addClipped(first.m_in, first.m_out, a_tMin, a_tMax);
  a_spans.addClipped(second.m_in, second.m_out, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<ConvexPolyhedronSDF<T>>::firstHit(const ConvexPolyhedronSDF<T>& a_shape,
                                          const RayT<T>&                a_ray,
                                          const T                       a_tMin,
                                          const T                       a_tMax,
                                          const RayOptions<T>& /*a_options*/) noexcept
{
  return RayDetail::convexFirstHit(a_shape, a_ray, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<ConvexPolyhedronSDF<T>>::spans(const ConvexPolyhedronSDF<T>& a_shape,
                                       const RayT<T>&                a_ray,
                                       const T                       a_tMin,
                                       const T                       a_tMax,
                                       const RayOptions<T>& /*a_options*/,
                                       const bool /*a_firstOnly*/,
                                       RaySpansT<T>& a_spans) noexcept
{
  RayDetail::convexSpans(a_shape, a_ray, a_tMin, a_tMax, a_spans);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<QuadricSDF<T>>::firstHit(const QuadricSDF<T>& a_shape,
                                 const RayT<T>&       a_ray,
                                 const T              a_tMin,
                                 const T              a_tMax,
                                 const RayOptions<T>& /*a_options*/) noexcept
{
  RayDetail::ConvexSpan<T> first;
  RayDetail::ConvexSpan<T> second;

  RayDetail::quadricSpans(a_shape, a_ray, first, second);

  // The spans are in order, so the first that gives a crossing in the interval gives the first crossing.
  const HitT<T> hit =
    RayDetail::convexHit(a_ray, first.m_in, first.m_inNormal, first.m_out, first.m_outNormal, a_tMin, a_tMax);

  return hit.hit() ? hit
                   : RayDetail::convexHit(
                       a_ray, second.m_in, second.m_inNormal, second.m_out, second.m_outNormal, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<QuadricSDF<T>>::spans(const QuadricSDF<T>& a_shape,
                              const RayT<T>&       a_ray,
                              const T              a_tMin,
                              const T              a_tMax,
                              const RayOptions<T>& /*a_options*/,
                              const bool /*a_firstOnly*/,
                              RaySpansT<T>& a_spans) noexcept
{
  RayDetail::ConvexSpan<T> first;
  RayDetail::ConvexSpan<T> second;

  RayDetail::quadricSpans(a_shape, a_ray, first, second);

  a_spans.reset(a_tMax);
  a_spans.addClipped(first.m_in, first.m_out, a_tMin, a_tMax);
  a_spans.addClipped(second.m_in, second.m_out, a_tMin, a_tMax);
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<BoxFrameSDF<T>>::firstHit(const BoxFrameSDF<T>& a_shape,
                                  const RayT<T>&        a_ray,
                                  const T               a_tMin,
                                  const T               a_tMax,
                                  const RayOptions<T>& /*a_options*/) noexcept
{
  RayDetail::FrameSpans<T> bars;

  RayDetail::frameSpans(a_shape, a_ray, bars);

  HitT<T> hit;
  uint8_t face   = 0;
  bool    inside = false;

  const T entry = RayDetail::frameNextEntry(bars, a_tMin, face, inside);

  // A ray that starts inside the frame crosses it first where it leaves; one outside, where it enters.
  const T t = inside ? RayDetail::frameStretchEnd(bars, a_tMin, face) : entry;

  if (t >= a_tMin && t <= a_tMax) {
    hit.m_status   = HitStatus::Hit;
    hit.m_t        = t;
    hit.m_point    = a_ray.at(t);
    hit.m_entering = !inside;
    hit.m_exact    = true;
    hit.m_normal   = RayDetail::boxFaceNormal<T>(face);
  }

  return hit;
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<BoxFrameSDF<T>>::spans(const BoxFrameSDF<T>& a_shape,
                               const RayT<T>&        a_ray,
                               const T               a_tMin,
                               const T               a_tMax,
                               const RayOptions<T>& /*a_options*/,
                               const bool /*a_firstOnly*/,
                               RaySpansT<T>& a_spans) noexcept
{
  RayDetail::FrameSpans<T> bars;

  RayDetail::frameSpans(a_shape, a_ray, bars);

  a_spans.reset(a_tMax);

  // Each stretch inside the frame, in order: from where the ray next enters a bar to where it leaves the last bar
  // that overlaps it. There are at most twelve.
  T t = a_tMin;

  for (uint32_t stretch = 0; stretch < 12U && t <= a_tMax; stretch++) {
    uint8_t face   = 0;
    bool    inside = false;

    const T in = RayDetail::frameNextEntry(bars, t, face, inside);

    if (!(in <= a_tMax)) {
      break;
    }

    const T end = RayDetail::frameStretchEnd(bars, in, face);

    // A ray that starts inside a bar entered it before the interval: its span's start is no crossing.
    a_spans.addClipped(inside ? -Math::Limits<T>::infinity() : in, end, a_tMin, a_tMax);

    if (!(end > t)) {
      break;
    }

    t = end;
  }
}

namespace RayDetail {

/**
 * @brief A polynomial's value, c[0] + c[1] x + ... + c[n] x^n.
 * @tparam T Floating-point precision.
 * @param[in] a_c      The coefficients.
 * @param[in] a_degree n.
 * @param[in] a_x      Where.
 * @return The value.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline T
polynomialAt(const T* a_c, const int a_degree, const T a_x) noexcept
{
  T value = a_c[a_degree];

  for (int k = a_degree - 1; k >= 0; k--) {
    value = value * a_x + a_c[k];
  }

  return value;
}

/**
 * @brief The real roots of a polynomial of degree four at most within an interval, in increasing order, where it
 * changes sign.
 * @details Its derivatives' roots split the interval into stretches on which it is monotone, from the linear
 * derivative up, and each stretch whose ends differ in sign holds one root, found by Newton steps kept within a
 * bisection bracket. A root of even multiplicity (a ray grazing a surface) is not reported. Leading coefficients that
 * are negligible beside the others are dropped.
 * @tparam T Floating-point precision.
 * @param[in]  a_c      The coefficients, c[0] to c[a_degree].
 * @param[in]  a_degree The degree, at most 4.
 * @param[in]  a_lo     Start of the interval.
 * @param[in]  a_hi     End of the interval.
 * @param[out] a_roots  The roots.
 * @return How many.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline int
polynomialRoots(const T* a_c, int a_degree, const T a_lo, const T a_hi, T* a_roots) noexcept
{
  T largest = T(0);

  for (int k = 0; k <= a_degree; k++) {
    largest = Math::max(largest, std::abs(a_c[k]));
  }

  while (a_degree > 0 && std::abs(a_c[a_degree]) <= T(16) * Math::Limits<T>::epsilon() * largest) {
    a_degree--;
  }

  if (a_degree < 1 || !(a_lo <= a_hi)) {
    return 0;
  }

  // The polynomial and its derivatives, the k-th derivative (scaled) of degree a_degree - k in levels[k].
  T levels[5][5];

  for (int k = 0; k <= a_degree; k++) {
    levels[0][k] = a_c[k];
  }

  for (int d = 1; d < a_degree; d++) {
    for (int k = 0; k <= a_degree - d; k++) {
      levels[d][k] = T(k + 1) * levels[d - 1][k + 1];
    }
  }

  // The roots of the linear level, then of each level above from the stretches between them.
  T   roots[4];
  int count = 0;

  {
    const T* line = levels[a_degree - 1];

    if (line[1] != T(0)) {
      const T x = -line[0] / line[1];

      if (x >= a_lo && x <= a_hi) {
        roots[count++] = x;
      }
    }
  }

  for (int d = a_degree - 2; d >= 0; d--) {
    const T*  p      = levels[d];
    const int degree = a_degree - d;

    T   ends[6];
    int numEnds = 0;

    ends[numEnds++] = a_lo;

    for (int i = 0; i < count; i++) {
      ends[numEnds++] = roots[i];
    }

    ends[numEnds++] = a_hi;

    int found = 0;
    T   next[4];

    for (int i = 0; i + 1 < numEnds; i++) {
      T a  = ends[i];
      T b  = ends[i + 1];
      T fa = polynomialAt(p, degree, a);
      T fb = polynomialAt(p, degree, b);

      if (fa == T(0)) {
        if (found == 0 || next[found - 1] != a) {
          next[found++] = a;
        }

        continue;
      }

      if (fb == T(0)) {
        if (i + 2 == numEnds) {
          next[found++] = b;
        }

        continue;
      }

      if ((fa > T(0)) == (fb > T(0))) {
        continue;
      }

      // Newton from the middle, falling back on bisection when a step leaves the bracket.
      T x = T(0.5) * (a + b);

      for (int iteration = 0; iteration < 64; iteration++) {
        const T f = polynomialAt(p, degree, x);

        if (f == T(0)) {
          break;
        }

        if ((f > T(0)) == (fa > T(0))) {
          a  = x;
          fa = f;
        }
        else {
          b = x;
        }

        T df = T(0);

        for (int k = degree; k >= 1; k--) {
          df = df * x + T(k) * p[k];
        }

        T step = (df != T(0)) ? x - f / df : a;

        if (!(step > a && step < b)) {
          step = T(0.5) * (a + b);
        }

        if (std::abs(step - x) <= T(4) * Math::Limits<T>::epsilon() * Math::max(std::abs(x), b - a)) {
          x = step;

          break;
        }

        x = step;
      }

      next[found++] = x;
    }

    count = found;

    for (int i = 0; i < count; i++) {
      roots[i] = next[i];
    }
  }

  for (int i = 0; i < count; i++) {
    a_roots[i] = roots[i];
  }

  return count;
}

/**
 * @brief A straight edge's or an arc's curve as the conic F(x) = 0 it lies on, in the profile's plane, F(x) = a x0^2 +
 * b x0 x1 + c x1^2 + d x0 + e x1 + f: a line, or the arc's circle. A Bezier curve's crossings are not taken from its
 * conic (see turnedCurveCrossings()).
 * @tparam T Floating-point precision.
 */
template <class T>
struct ProfileConic
{
  /**
   * @brief The coefficients a to f.
   */
  T m_c[6];

  /**
   * @brief The value at a point.
   * @param[in] a_x0 The first coordinate.
   * @param[in] a_x1 The second.
   * @return F.
   */
  EBGEOMETRY_HOST_DEVICE
  inline T
  at(const T a_x0, const T a_x1) const noexcept
  {
    return (m_c[0] * a_x0 + m_c[1] * a_x1 + m_c[3]) * a_x0 + (m_c[2] * a_x1 + m_c[4]) * a_x1 + m_c[5];
  }
};

/**
 * @brief An edge of a profile in a working precision: its kind, ends, and center or control point.
 * @tparam R Working precision.
 */
template <class R>
struct ProfileEdgeIn
{
  /**
   * @brief Its kind.
   */
  ProfileEdge m_kind;

  /**
   * @brief Start.
   */
  Vec2T<R> m_a;

  /**
   * @brief End.
   */
  Vec2T<R> m_b;

  /**
   * @brief Center or control point.
   */
  Vec2T<R> m_c;
};

/**
 * @brief A profile's edge in a working precision.
 * @tparam R Working precision.
 * @tparam T The profile's precision.
 * @param[in] a_shape The solid.
 * @param[in] a_edge  The edge.
 * @return The edge.
 */
template <class R, class T>
EBGEOMETRY_HOST_DEVICE
inline ProfileEdgeIn<R>
profileEdgeIn(const ProfileSDF<T>& a_shape, const uint32_t a_edge) noexcept
{
  const Vec2T<T>& a = a_shape.getEdgeStart(a_edge);
  const Vec2T<T>& b = a_shape.getEdgeEnd(a_edge);
  const Vec2T<T>& c = a_shape.getEdgeControl(a_edge);

  return ProfileEdgeIn<R>{
    a_shape.getEdgeKind(a_edge), Vec2T<R>(R(a[0]), R(a[1])), Vec2T<R>(R(b[0]), R(b[1])), Vec2T<R>(R(c[0]), R(c[1]))};
}

/**
 * @brief A straight edge's or an arc's conic (see ProfileConic).
 * @tparam R Working precision.
 * @param[in] a_edge The edge, a straight one or an arc.
 * @return The conic.
 */
template <class R>
EBGEOMETRY_HOST_DEVICE
inline ProfileConic<R>
profileConic(const ProfileEdgeIn<R>& a_edge) noexcept
{
  const Vec2T<R>& a = a_edge.m_a;
  const Vec2T<R>& b = a_edge.m_b;
  const Vec2T<R>& c = a_edge.m_c;

  ProfileConic<R> conic = {{R(0), R(0), R(0), R(0), R(0), R(0)}};

  if (a_edge.m_kind == ProfileEdge::Line) {
    // The unit normal's line through the start.
    const Vec2T<R> ab = b - a;
    const R        n0 = -ab[1] / ab.length();
    const R        n1 = ab[0] / ab.length();

    conic.m_c[3] = n0;
    conic.m_c[4] = n1;
    conic.m_c[5] = -(n0 * a[0] + n1 * a[1]);
  }
  else {
    // The circle, divided by its radius so that the gradient is of unit length on it.
    const R r = (a - c).length();

    conic.m_c[0] = R(1) / r;
    conic.m_c[2] = R(1) / r;
    conic.m_c[3] = -R(2) * c[0] / r;
    conic.m_c[4] = -R(2) * c[1] / r;
    conic.m_c[5] = (c[0] * c[0] + c[1] * c[1] - r * r) / r;
  }

  return conic;
}

/**
 * @brief Where a point on a quadratic Bezier curve's parabola lies along it: its parameter u, with B(u) = a + 2 u g +
 * u^2 k, g = c - a and k = a - 2 c + b. On the parabola, cross(k, p - a) = 2 u cross(k, g), which gives u; a nearly
 * straight curve, where both sides vanish, is placed by Newton steps from its projection onto the chord.
 * @tparam R Working precision.
 * @param[in] a_a     The curve's start.
 * @param[in] a_c     Its control point.
 * @param[in] a_b     Its end.
 * @param[in] a_point The point, in the profile's plane.
 * @return The parameter (outside [0, 1] for a point of the parabola beyond the curve).
 */
template <class R>
EBGEOMETRY_HOST_DEVICE
inline R
quadParameter(const Vec2T<R>& a_a, const Vec2T<R>& a_c, const Vec2T<R>& a_b, const Vec2T<R>& a_point) noexcept
{
  const Vec2T<R> ab   = a_b - a_a;
  const Vec2T<R> g    = a_c - a_a;
  const Vec2T<R> k    = a_a - R(2) * a_c + a_b;
  const R        bend = ProfileDetail::cross(k, g);

  if (std::abs(bend) > R(1E-3) * k.length() * g.length()) {
    return ProfileDetail::cross(k, a_point - a_a) / (R(2) * bend);
  }

  R u = dot(a_point - a_a, ab) / dot(ab, ab);

  for (int i = 0; i < 4; i++) {
    const Vec2T<R> r  = a_a + (R(2) * g + k * u) * u - a_point;
    const Vec2T<R> dr = R(2) * (g + k * u);
    const R        f  = dot(r, dr);
    const R        df = dot(dr, dr) + R(2) * dot(r, k);

    if (df != R(0)) {
      u -= f / df;
    }
  }

  return u;
}

/**
 * @brief Whether a point of a straight edge's or an arc's conic lies on the edge, within a slack that keeps a ray
 * through a corner from slipping between the two edges there.
 * @tparam R Working precision.
 * @param[in] a_edge  The edge, a straight one or an arc.
 * @param[in] a_point The point, in the profile's plane.
 * @return Whether it does.
 */
template <class R>
EBGEOMETRY_HOST_DEVICE
inline bool
onProfileEdge(const ProfileEdgeIn<R>& a_edge, const Vec2T<R>& a_point) noexcept
{
  const Vec2T<R>& a     = a_edge.m_a;
  const Vec2T<R>& b     = a_edge.m_b;
  const Vec2T<R>& c     = a_edge.m_c;
  const R         slack = R(256) * Math::Limits<R>::epsilon();

  if (a_edge.m_kind == ProfileEdge::Line) {
    const Vec2T<R> ab = b - a;
    const R        s  = dot(a_point - a, ab) / dot(ab, ab);

    return s >= -slack && s <= R(1) + slack;
  }

  // Within the arc's sweep, widened by the slack at both ends.
  const Vec2T<R> from = a - c;
  const Vec2T<R> to   = b - c;
  const Vec2T<R> q    = a_point - c;
  const R        turn = (a_edge.m_kind == ProfileEdge::ArcLeft) ? R(1) : R(-1);
  const R        size = from.length() * q.length();

  return turn * ProfileDetail::cross(from, q) >= -slack * size && turn * ProfileDetail::cross(q, to) >= -slack * size;
}

/**
 * @brief Where a ray crosses the surface an edge of a turned profile sweeps, within [0, a_span] of a parameter from a
 * point of the ray.
 * @details A point of the ray is at r = sqrt(q(t)) from the axis, q quadratic, and height y(t), linear: the edge's
 * conic F(r, y) = 0 is P(t) + r L(t) = 0 (P quadratic, L linear), squared to P^2 - q L^2 = 0, of degree four, whose
 * roots are those of F(r, y) and of F(-r, y): a root is kept where F(r, y) is the smaller of the two, and on the
 * edge. Without an r term (an arc centered on the axis, a straight edge across it) F is P, and solved as it is. Each
 * root is polished by Newton steps on F itself, which keeps the accuracy squaring loses.
 * @tparam R Working precision.
 * @param[in]  a_edge  The edge, a straight one or an arc.
 * @param[in]  a_q     q's coefficients, constant term first.
 * @param[in]  a_y     y's coefficients.
 * @param[in]  a_span  The parameter's range.
 * @param[out] a_roots The crossings.
 * @return How many.
 */
template <class R>
EBGEOMETRY_HOST_DEVICE
inline int
turnedEdgeCrossings(const ProfileEdgeIn<R>& a_edge, const R* a_q, const R* a_y, const R a_span, R* a_roots) noexcept
{
  const ProfileConic<R> conic = profileConic(a_edge);
  const R*              k     = conic.m_c;

  const R qc = a_q[0];
  const R qb = a_q[1];
  const R qa = a_q[2];
  const R y0 = a_y[0];
  const R y1 = a_y[1];

  // F(r, y) = P(t) + r L(t): P = a q + c y^2 + e y + f and L = b y + d.
  const R p0 = k[0] * qc + k[2] * y0 * y0 + k[4] * y0 + k[5];
  const R p1 = k[0] * qb + R(2) * k[2] * y0 * y1 + k[4] * y1;
  const R p2 = k[0] * qa + k[2] * y1 * y1;
  const R l0 = k[1] * y0 + k[3];
  const R l1 = k[1] * y1;

  R   candidates[4];
  int count = 0;

  if (std::abs(l0) + std::abs(l1) * a_span <=
      R(16) * Math::Limits<R>::epsilon() * (std::abs(p0) + std::abs(p1) * a_span + std::abs(p2) * a_span * a_span)) {
    const R plain[3] = {p0, p1, p2};

    count = polynomialRoots(plain, 2, R(0), a_span, candidates);
  }
  else {
    // P^2 - q L^2.
    const R coefficients[5] = {p0 * p0 - qc * l0 * l0,
                               R(2) * p0 * p1 - (qb * l0 * l0 + R(2) * qc * l0 * l1),
                               p1 * p1 + R(2) * p0 * p2 - (qa * l0 * l0 + R(2) * qb * l0 * l1 + qc * l1 * l1),
                               R(2) * p1 * p2 - (R(2) * qa * l0 * l1 + qb * l1 * l1),
                               p2 * p2 - qa * l1 * l1};

    count = polynomialRoots(coefficients, 4, R(0), a_span, candidates);
  }

  int found = 0;

  for (int i = 0; i < count; i++) {
    R t = candidates[i];

    // Polish on F(sqrt(q), y), whose derivative is F_r q' / (2 r) + F_y y'.
    for (int iteration = 0; iteration < 2; iteration++) {
      const R r = std::sqrt(Math::max((qa * t + qb) * t + qc, R(0)));
      const R y = y0 + y1 * t;

      if (!(r > R(0))) {
        break;
      }

      const R f  = conic.at(r, y);
      const R fr = R(2) * k[0] * r + k[1] * y + k[3];
      const R fy = k[1] * r + R(2) * k[2] * y + k[4];
      const R df = fr * (R(2) * qa * t + qb) / (R(2) * r) + fy * y1;

      if (df != R(0)) {
        const R step = t - f / df;

        if (std::abs(step - t) <= R(0.01) * a_span) {
          t = step;
        }
      }
    }

    const R r = std::sqrt(Math::max((qa * t + qb) * t + qc, R(0)));
    const R y = y0 + y1 * t;

    if (std::abs(conic.at(r, y)) <= std::abs(conic.at(-r, y)) && onProfileEdge(a_edge, Vec2T<R>(r, y))) {
      a_roots[found++] = t;
    }
  }

  return found;
}

/**
 * @brief The crossings of a turned profile's quadratic Bezier curve on one stretch of its parameter, with t eliminated
 * (see turnedCurveCrossings()): y1^2 R(u)^2 = y1^2 q((Y(u) - y0) / y1), of degree four in u.
 * @tparam P Working precision.
 * @param[in]  a_edge  The edge, a Bezier curve.
 * @param[in]  a_q     q's coefficients, constant term first.
 * @param[in]  a_y     y's coefficients.
 * @param[in]  a_span  The ray parameter's range.
 * @param[in]  a_uA    The stretch's start.
 * @param[in]  a_uB    Its end.
 * @param[out] a_roots The crossings.
 * @param[in]  a_room  How many a_roots can take.
 * @return How many.
 */
template <class P>
EBGEOMETRY_HOST_DEVICE
inline int
turnedCurveRootsInU(const ProfileEdgeIn<P>& a_edge,
                    const P*                a_q,
                    const P*                a_y,
                    const P                 a_span,
                    const P                 a_uA,
                    const P                 a_uB,
                    P*                      a_roots,
                    const int               a_room) noexcept
{
  const Vec2T<P>& a  = a_edge.m_a;
  const Vec2T<P>  g  = a_edge.m_c - a;
  const Vec2T<P>  k  = a - P(2) * a_edge.m_c + a_edge.m_b;
  const P         y0 = a_y[0];
  const P         y1 = a_y[1];

  // y1^2 R(u)^2 - qa s^2 - qb y1 s - qc y1^2 = 0, with s = Y(u) - y0.
  const P r[3] = {a[0], P(2) * g[0], k[0]};
  const P h[3] = {a[1] - y0, P(2) * g[1], k[1]};

  P coefficients[5] = {P(0), P(0), P(0), P(0), P(0)};

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      coefficients[i + j] += y1 * y1 * r[i] * r[j] - a_q[2] * h[i] * h[j];
    }

    coefficients[i] -= a_q[1] * y1 * h[i];
  }

  coefficients[0] -= a_q[0] * y1 * y1;

  P         us[4];
  const int count = polynomialRoots(coefficients, 4, a_uA, a_uB, us);
  int       found = 0;

  for (int i = 0; i < count && found < a_room; i++) {
    const P t = (a[1] + us[i] * (P(2) * g[1] + us[i] * k[1]) - y0) / y1;

    if (t >= P(0) && t <= a_span) {
      a_roots[found++] = t;
    }
  }

  return found;
}

/**
 * @brief Where a ray crosses the surface a quadratic Bezier curve of a turned profile sweeps, within [0, a_span] of a
 * parameter from a point of the ray.
 * @details The curve is (R(u), Y(u)) = a + 2 u g + u^2 k for u in [0, 1] (g = c - a, k = a - 2 c + b), and a point
 * of the ray is at r^2 = q(t) from the axis and at height y(t) = y0 + y1 t. The crossings are solved in the curve's
 * parameter, not from its conic: the conic degenerates to a double line as the curve straightens, and its roots then
 * lose about the square of the curve's relative bend in accuracy, which the short pieces a cubic is drawn as cannot
 * afford in single precision.
 *
 * The curve is split into stretches where it turns in y (Y' = 0) and where its slope passes 45 degrees (Y' = +-R'):
 * on each, Y is monotone, and the curve is steep or flat. Each stretch is solved by the first of these that applies,
 * with s = |y1| / sqrt(qa), the tangent of the ray's angle to the plane across the axis:
 * - u from the height, u(t) = Y^-1(y(t)), and h(t) = q(t) - R(u(t))^2 over the ray's stretch of t, when y1^2 B <=
 *   qa / 2 for B the largest of d^2(R^2)/dY^2 at five points of the stretch. Then h'' = 2 qa - y1^2 d^2(R^2)/dY^2 is
 *   positive wherever the samples bound d^2(R^2)/dY^2 to within a factor of two (a steep stretch, where it is
 *   smooth): h is convex, with at most two roots, one on each side of its minimum, each found by Newton steps kept
 *   within a bisection bracket.
 * - t eliminated, t = (Y(u) - y0) / y1, when s >= 1/2: y1^2 R(u)^2 = y1^2 q(t(u)) is of degree four in u, with its
 *   roots on the stretch. Its accuracy falls with s^2 (a ray across the axis meets the surface twice at nearly one u).
 * - A nearly level ray, s <= 1e-2: from each of the two crossings at the radius the curve has at the ray's starting
 *   height, Newton steps on h(t) (exact at once for y1 = 0), each kept where they converge and the ray's height there
 *   is on the stretch.
 * - Otherwise (a flat stretch and a ray between those angles, or Newton steps that do not converge beside a turn in
 *   y), t eliminated as above, in double precision.
 * As R(u) >= 0 on a turned profile, r = R(u) follows from r^2 = R(u)^2, and no root is mirrored. The curve's ends are
 * widened by a slack that keeps a ray through the corner with the next edge from slipping between the two.
 * @tparam R Working precision.
 * @param[in]  a_edge  The edge, a Bezier curve.
 * @param[in]  a_q     q's coefficients, constant term first.
 * @param[in]  a_y     y's coefficients.
 * @param[in]  a_span  The parameter's range.
 * @param[out] a_roots The crossings (at most sixteen).
 * @return How many.
 */
template <class R>
EBGEOMETRY_HOST_DEVICE
inline int
turnedCurveCrossings(const ProfileEdgeIn<R>& a_edge, const R* a_q, const R* a_y, const R a_span, R* a_roots) noexcept
{
  constexpr int Room = 16;

  const Vec2T<R>& a = a_edge.m_a;
  const Vec2T<R>  g = a_edge.m_c - a;
  const Vec2T<R>  k = a - R(2) * a_edge.m_c + a_edge.m_b;

  const R qc = a_q[0];
  const R qb = a_q[1];
  const R qa = a_q[2];
  const R y0 = a_y[0];
  const R y1 = a_y[1];

  const auto radius = [&](const R a_u) { return a[0] + a_u * (R(2) * g[0] + a_u * k[0]); };
  const auto height = [&](const R a_u) { return a[1] + a_u * (R(2) * g[1] + a_u * k[1]); };
  const auto dR     = [&](const R a_u) { return R(2) * (g[0] + a_u * k[0]); };
  const auto dY     = [&](const R a_u) { return R(2) * (g[1] + a_u * k[1]); };

  // d^2(R^2)/dY^2 = 2 (dR/dY)^2 + 2 R d^2R/dY^2.
  const auto bend = [&](const R a_u) {
    const R ru = dR(a_u);
    const R yu = dY(a_u);
    const R ry = ru / yu;

    return std::abs(R(2) * ry * ry + R(2) * radius(a_u) * (R(2) * k[0] * yu - R(2) * k[1] * ru) / (yu * yu * yu));
  };

  // The stretches, the curve's ends widened by the slack.
  const R slack = R(16) * Math::Limits<R>::epsilon();

  R   cuts[5] = {-slack, R(1) + slack, R(0), R(0), R(0)};
  int numCuts = 2;

  const R numerators[3]   = {-g[1], g[0] - g[1], -g[0] - g[1]};
  const R denominators[3] = {k[1], k[1] - k[0], k[1] + k[0]};

  for (int i = 0; i < 3; i++) {
    if (denominators[i] != R(0)) {
      const R u = numerators[i] / denominators[i];

      if (u > R(0) && u < R(1)) {
        // Inserted in order.
        int j = numCuts - 1;

        cuts[numCuts++] = cuts[j];

        while (j > 0 && cuts[j - 1] > u) {
          cuts[j] = cuts[j - 1];
          j--;
        }

        cuts[j] = u;
      }
    }
  }

  int found = 0;

  for (int s = 0; s + 1 < numCuts; s++) {
    const R uA = cuts[s];
    const R uB = cuts[s + 1];
    const R yA = height(uA);
    const R yB = height(uB);

    // The root of k1 u^2 + 2 g1 u + (a1 - y) = 0 on the stretch, where g1 + k1 u has the sign Y grows with along it.
    const R grows = (g[1] + k[1] * R(0.5) * (uA + uB) >= R(0)) ? R(1) : R(-1);

    const auto atHeight = [&](const R a_height) {
      const R c0 = a[1] - a_height;

      R u;

      if (std::abs(k[1]) <= R(16) * Math::Limits<R>::epsilon() * std::abs(g[1])) {
        u = -c0 / (R(2) * g[1]);
      }
      else {
        const R root = grows * std::sqrt(Math::max(g[1] * g[1] - k[1] * c0, R(0)));

        u = (g[1] * root > R(0)) ? -c0 / (g[1] + root) : (root - g[1]) / k[1];
      }

      return Math::clamp(u, uA, uB);
    };

    // h(t) = q(t) - R(u(t))^2 with u from the ray's height, and its derivative.
    const auto h = [&](const R a_t) {
      const R r = radius(atHeight(y0 + y1 * a_t));

      return (qa * a_t + qb) * a_t + qc - r * r;
    };

    const auto dh = [&](const R a_t) {
      const R u  = atHeight(y0 + y1 * a_t);
      const R yu = dY(u);

      return R(2) * qa * a_t + qb - ((yu != R(0)) ? R(2) * radius(u) * dR(u) / yu * y1 : R(0));
    };

    R    largest = R(0);
    bool bounded = true;

    for (int i = 0; i <= 4; i++) {
      const R b = bend(uA + (uB - uA) * R(i) / R(4));

      bounded = bounded && std::isfinite(b);
      largest = Math::max(largest, b);
    }

    if (bounded && R(2) * y1 * y1 * largest <= qa) {
      // u from the height: the ray's stretch of t within the stretch's heights.
      R tA = R(0);
      R tB = a_span;

      if (y1 != R(0)) {
        const R t0 = (yA - y0) / y1;
        const R t1 = (yB - y0) / y1;

        tA = Math::max(tA, Math::min(t0, t1));
        tB = Math::min(tB, Math::max(t0, t1));
      }
      else if (y0 < Math::min(yA, yB) || y0 > Math::max(yA, yB)) {
        continue;
      }

      if (!(tA <= tB)) {
        continue;
      }

      // The minimum, where h' (increasing) changes sign.
      R tMin = tA;

      if (dh(tB) <= R(0)) {
        tMin = tB;
      }
      else if (dh(tA) < R(0)) {
        R lo = tA;
        R hi = tB;

        for (int i = 0; i < 64 && hi - lo > R(4) * Math::Limits<R>::epsilon() * Math::max(std::abs(hi), R(1)); i++) {
          const R m = R(0.5) * (lo + hi);

          if (dh(m) < R(0)) {
            lo = m;
          }
          else {
            hi = m;
          }
        }

        tMin = R(0.5) * (lo + hi);
      }

      if (!(h(tMin) < R(0))) {
        continue;
      }

      // A root on each side of the minimum whose end is outside the surface.
      const auto root = [&](R a_lo, R a_hi) {
        R fLo = h(a_lo);
        R x   = R(0.5) * (a_lo + a_hi);

        for (int i = 0; i < 64; i++) {
          const R f = h(x);

          if (f == R(0)) {
            break;
          }

          if ((f > R(0)) == (fLo > R(0))) {
            a_lo = x;
            fLo  = f;
          }
          else {
            a_hi = x;
          }

          const R df   = dh(x);
          R       step = (df != R(0)) ? x - f / df : x;

          if (!(step > Math::min(a_lo, a_hi) && step < Math::max(a_lo, a_hi))) {
            step = R(0.5) * (a_lo + a_hi);
          }

          if (std::abs(step - x) <= R(4) * Math::Limits<R>::epsilon() * Math::max(std::abs(x), std::abs(a_hi - a_lo))) {
            x = step;

            break;
          }

          x = step;
        }

        return x;
      };

      if (tMin > tA && h(tA) >= R(0) && found < Room) {
        a_roots[found++] = root(tA, tMin);
      }

      if (tB > tMin && h(tB) >= R(0) && found < Room) {
        a_roots[found++] = root(tMin, tB);
      }
    }
    else if (y1 * y1 >= R(0.25) * qa) {
      found += turnedCurveRootsInU<R>(a_edge, a_q, a_y, a_span, uA, uB, a_roots + found, Room - found);
    }
    else {
      // A nearly level ray: from each of the two crossings at the radius of the curve at the ray's starting height,
      // Newton steps on h(t), exact at once for y1 = 0. A crossing is kept where they converge and the ray's height there
      // is on the stretch; where they do not (beside a turn in y), the stretch is solved with t eliminated in double
      // precision.
      bool fallback = !(y1 * y1 <= R(1E-4) * qa);

      if (!fallback) {
        const R r  = radius(atHeight(y0));
        const R c0 = qc - r * r;
        const R D  = qb * qb - R(4) * qa * c0;

        if (D >= R(0) && qa > R(0)) {
          // The two roots of qa t^2 + qb t + c0, without cancellation.
          const R w        = -R(0.5) * (qb + ((qb >= R(0)) ? std::sqrt(D) : -std::sqrt(D)));
          const R start[2] = {(w != R(0)) ? Math::min(w / qa, c0 / w) : R(0),
                              (w != R(0)) ? Math::max(w / qa, c0 / w) : R(0)};

          R   kept[2];
          int numKept = 0;

          for (int side = 0; side < 2 && !fallback; side++) {
            R    t         = start[side];
            bool converged = y1 == R(0);

            for (int i = 0; i < 8 && !converged; i++) {
              const R df = dh(t);

              if (!(df != R(0))) {
                break;
              }

              const R step = h(t) / df;

              t -= step;

              converged = std::abs(step) <= R(4) * Math::Limits<R>::epsilon() * Math::max(std::abs(t), R(1));
            }

            const R y = y0 + y1 * t;

            if (!converged || !std::isfinite(t)) {
              fallback = true;
            }
            else if (t >= R(0) && t <= a_span && y >= Math::min(yA, yB) && y <= Math::max(yA, yB)) {
              kept[numKept++] = t;
            }
          }

          for (int i = 0; i < numKept && !fallback && found < Room; i++) {
            a_roots[found++] = kept[i];
          }
        }
      }

      if (fallback) {
        // t eliminated in double precision.
        if constexpr (std::is_same_v<R, double>) {
          found += turnedCurveRootsInU<R>(a_edge, a_q, a_y, a_span, uA, uB, a_roots + found, Room - found);
        }
        else {
          const ProfileEdgeIn<double> edge{a_edge.m_kind,
                                           Vec2T<double>(double(a[0]), double(a[1])),
                                           Vec2T<double>(double(a_edge.m_b[0]), double(a_edge.m_b[1])),
                                           Vec2T<double>(double(a_edge.m_c[0]), double(a_edge.m_c[1]))};

          const double q[3] = {double(qc), double(qb), double(qa)};
          const double y[2] = {double(y0), double(y1)};

          double    roots[4];
          const int count = turnedCurveRootsInU<double>(edge, q, y, double(a_span), double(uA), double(uB), roots, 4);

          for (int i = 0; i < count && found < Room; i++) {
            a_roots[found++] = R(roots[i]);
          }
        }
      }
    }
  }

  return found;
}

/**
 * @brief Where a ray crosses the surface a quadratic Bezier curve of an extruded profile sweeps, within [0, a_span]
 * of a parameter from a point of the ray.
 * @details In the profile's plane the ray is p(t) = p0 + t p1, and the curve B(u) = a + 2 u g + u^2 k. The ray meets
 * the curve where cross(p1, B(u) - p0) = 0, a quadratic in u, at t = dot(B(u) - p0, p1) / |p1|^2. Solved in the
 * curve's parameter rather than from its conic, which degenerates as the curve straightens. The curve's ends are
 * widened by a slack, as for turnedCurveCrossings().
 * @tparam R Working precision.
 * @param[in]  a_edge  The edge, a Bezier curve.
 * @param[in]  a_p0    The ray's point at the parameter's start, in the plane.
 * @param[in]  a_p1    The ray's direction, in the plane.
 * @param[in]  a_span  The parameter's range.
 * @param[out] a_roots The crossings (at most two).
 * @return How many.
 */
template <class R>
EBGEOMETRY_HOST_DEVICE
inline int
extrudedCurveCrossings(
  const ProfileEdgeIn<R>& a_edge, const Vec2T<R>& a_p0, const Vec2T<R>& a_p1, const R a_span, R* a_roots) noexcept
{
  const R length = dot(a_p1, a_p1);

  if (!(length > R(0))) {
    return 0;
  }

  const Vec2T<R> w     = a_edge.m_a - a_p0;
  const Vec2T<R> g     = a_edge.m_c - a_edge.m_a;
  const Vec2T<R> k     = a_edge.m_a - R(2) * a_edge.m_c + a_edge.m_b;
  const R        slack = R(16) * Math::Limits<R>::epsilon();

  const R coefficients[3] = {
    ProfileDetail::cross(a_p1, w), R(2) * ProfileDetail::cross(a_p1, g), ProfileDetail::cross(a_p1, k)};

  R         us[4];
  const int count = polynomialRoots(coefficients, 2, -slack, R(1) + slack, us);
  int       found = 0;

  for (int i = 0; i < count; i++) {
    const R t = dot(w + us[i] * (R(2) * g + us[i] * k), a_p1) / length;

    if (t >= R(0) && t <= a_span) {
      a_roots[found++] = t;
    }
  }

  return found;
}

/**
 * @brief The first crossing of a profile's solid along a ray within an interval, from the roots of each edge's
 * surface (and an extrusion's ends): its parameter, and the edge it is on (ProfileSDF::MaxEdges and the next for an
 * extrusion's ends at y = 0 and at its height).
 * @details The ray is taken from its point at the interval's start, so that the polynomials are in a parameter of the
 * shape's size, and edges whose box misses the ray's trace in the profile's plane are skipped. Turned, each edge's
 * crossings are those of turnedEdgeCrossings(), or of turnedCurveCrossings() for a Bezier curve; extruded, a Bezier
 * curve's are those of extrudedCurveCrossings(). Out of line on a device.
 * @tparam T Floating-point precision.
 * @param[in]  a_shape     The solid.
 * @param[in]  a_ray       Ray, with a unit direction.
 * @param[in]  a_t0        Start of the interval.
 * @param[in]  a_t1        End of the interval.
 * @param[in]  a_inclusive Whether a crossing at the start counts.
 * @param[out] a_edge      The edge.
 * @return The crossing's parameter, or infinity if there is none.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
EBGEOMETRY_DEVICE_NOINLINE
inline T
profileNextCrossing(const ProfileSDF<T>& a_shape,
                    const RayT<T>&       a_ray,
                    const T              a_t0,
                    const T              a_t1,
                    const bool           a_inclusive,
                    uint32_t&            a_edge) noexcept
{
  const Vec3T<T>& d    = a_ray.m_direction;
  const Vec3T<T>  o    = a_ray.at(a_t0);
  const T         span = a_t1 - a_t0;

  // Past a crossing, the same crossing found again from it lies within rounding of it: a gap keeps it out.
  const BoundingVolumes::AABBT<T> box = a_shape.computeBoundingVolume();
  const T                         gap =
    a_inclusive ? T(0) : T(256) * Math::Limits<T>::epsilon() * (box.getHighCorner() - box.getLowCorner()).length();

  T best = Math::Limits<T>::infinity();

  a_edge = ProfileSDF<T>::MaxEdges;

  const auto consider = [&](const T a_tau, const uint32_t a_which) {
    if (a_tau < best && (a_inclusive ? a_tau >= T(0) : a_tau > gap) && a_tau <= span) {
      best   = a_tau;
      a_edge = a_which;
    }
  };

  if (a_shape.isRevolved()) {
    // r(t)^2 = q(t) = qa t^2 + qb t + qc, and y(t) = o.y + d.y t.
    const T q[3] = {o[0] * o[0] + o[2] * o[2], T(2) * (o[0] * d[0] + o[2] * d[2]), d[0] * d[0] + d[2] * d[2]};
    const T y[2] = {o[1], d[1]};

    // The ray's trace in the plane over the interval, for skipping edges far from it.
    const T yLo   = Math::min(o[1], o[1] + d[1] * span);
    const T yHi   = Math::max(o[1], o[1] + d[1] * span);
    const T tNear = (q[2] > T(0)) ? Math::clamp(-q[1] / (T(2) * q[2]), T(0), span) : T(0);
    const T rLo   = std::sqrt(Math::max((q[2] * tNear + q[1]) * tNear + q[0], T(0)));
    const T rHi   = std::sqrt(Math::max(Math::max(q[0], (q[2] * span + q[1]) * span + q[0]), T(0)));

    for (uint32_t e = 0; e < a_shape.getNumEdges(); e++) {
      if (a_shape.isOnAxis(e)) {
        continue;
      }

      // The edge's box: its ends and control point, or the arc's circle.
      const Vec2T<T>& a = a_shape.getEdgeStart(e);
      const Vec2T<T>& b = a_shape.getEdgeEnd(e);
      const Vec2T<T>& c = a_shape.getEdgeControl(e);

      const ProfileEdge kind = a_shape.getEdgeKind(e);

      Vec2T<T> lo = min(a, b);
      Vec2T<T> hi = max(a, b);

      if (kind == ProfileEdge::Quad) {
        lo = min(lo, c);
        hi = max(hi, c);
      }
      else if (kind != ProfileEdge::Line) {
        const T r = (a - c).length();

        lo = min(lo, c - Vec2T<T>(r, r));
        hi = max(hi, c + Vec2T<T>(r, r));
      }

      if (hi[0] < rLo || lo[0] > rHi || hi[1] < yLo || lo[1] > yHi) {
        continue;
      }

      if (kind == ProfileEdge::Quad) {
        T         roots[16];
        const int count = turnedCurveCrossings(profileEdgeIn<T>(a_shape, e), q, y, span, roots);

        for (int i = 0; i < count; i++) {
          consider(roots[i], e);
        }
      }
      else {
        T         roots[4];
        const int count = turnedEdgeCrossings(profileEdgeIn<T>(a_shape, e), q, y, span, roots);

        for (int i = 0; i < count; i++) {
          consider(roots[i], e);
        }
      }
    }
  }
  else {
    // The extrusion: in the plane the ray is (u, v) = (o.x + d.x t, o.z + d.z t), and F of it is a quadratic.
    // The slacks: along y, of the height; in the plane, where an end's point is tested against the outline, of the
    // outline's size.
    const T height = a_shape.getHeight();
    const T slack  = T(256) * Math::Limits<T>::epsilon() * height;
    const T across =
      T(256) * Math::Limits<T>::epsilon() *
      Vec2T<T>(box.getHighCorner()[0] - box.getLowCorner()[0], box.getHighCorner()[2] - box.getLowCorner()[2]).length();

    for (uint32_t e = 0; e < a_shape.getNumEdges(); e++) {
      const bool quad = a_shape.getEdgeKind(e) == ProfileEdge::Quad;

      const ProfileEdgeIn<T> edge = profileEdgeIn<T>(a_shape, e);

      T   roots[4];
      int count = 0;

      if (quad) {
        count = extrudedCurveCrossings(edge, Vec2T<T>(o[0], o[2]), Vec2T<T>(d[0], d[2]), span, roots);
      }
      else {
        // The roots of F(u(t), v(t)), and those on the edge.
        const ProfileConic<T> conic = profileConic(edge);
        const T*              k     = conic.m_c;

        const T coefficients[3] = {conic.at(o[0], o[2]),
                                   T(2) * k[0] * o[0] * d[0] + k[1] * (o[0] * d[2] + o[2] * d[0]) +
                                     T(2) * k[2] * o[2] * d[2] + k[3] * d[0] + k[4] * d[2],
                                   k[0] * d[0] * d[0] + k[1] * d[0] * d[2] + k[2] * d[2] * d[2]};

        T         candidates[4];
        const int numCandidates = polynomialRoots(coefficients, 2, T(0), span, candidates);

        for (int i = 0; i < numCandidates; i++) {
          if (onProfileEdge(edge, Vec2T<T>(o[0] + d[0] * candidates[i], o[2] + d[2] * candidates[i]))) {
            roots[count++] = candidates[i];
          }
        }
      }

      for (int i = 0; i < count; i++) {
        const T y = o[1] + d[1] * roots[i];

        if (y >= -slack && y <= height + slack) {
          consider(roots[i], e);
        }
      }
    }

    // The ends, where the ray's point in the plane is inside the outline.
    if (d[1] != T(0)) {
      for (uint32_t end = 0; end < 2U; end++) {
        const T t = (((end == 0U) ? T(0) : height) - o[1]) / d[1];

        if (t >= T(0) && t <= span && a_shape.profileDistance(Vec2T<T>(o[0] + d[0] * t, o[2] + d[2] * t)) <= across) {
          consider(t, ProfileSDF<T>::MaxEdges + end);
        }
      }
    }
  }

  return a_t0 + best;
}

/**
 * @brief The outward normal of a profile's solid at a point on one of its edges' surfaces, or on an extrusion's end.
 * @tparam T Floating-point precision.
 * @param[in] a_shape The solid.
 * @param[in] a_edge  The edge (ProfileSDF::MaxEdges and the next for an extrusion's ends).
 * @param[in] a_point The point.
 * @return The unit normal.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline Vec3T<T>
profileNormal(const ProfileSDF<T>& a_shape, const uint32_t a_edge, const Vec3T<T>& a_point) noexcept
{
  if (a_edge >= ProfileSDF<T>::MaxEdges) {
    return Vec3T<T>(T(0), (a_edge == ProfileSDF<T>::MaxEdges) ? T(-1) : T(1), T(0));
  }

  // The edge's tangent at the point, turned to the outside: to its right for an outline drawn counterclockwise, to its
  // left otherwise. A line's tangent is its direction, an arc's is across its radius, and a Bezier curve's is its
  // derivative at the point's parameter.
  const Vec2T<T>    p    = a_shape.inPlane(a_point);
  const Vec2T<T>&   a    = a_shape.getEdgeStart(a_edge);
  const Vec2T<T>&   b    = a_shape.getEdgeEnd(a_edge);
  const Vec2T<T>&   c    = a_shape.getEdgeControl(a_edge);
  const ProfileEdge kind = a_shape.getEdgeKind(a_edge);

  Vec2T<T> tangent = b - a;

  if (kind == ProfileEdge::ArcLeft) {
    tangent = Vec2T<T>(c[1] - p[1], p[0] - c[0]);
  }
  else if (kind == ProfileEdge::ArcRight) {
    tangent = Vec2T<T>(p[1] - c[1], c[0] - p[0]);
  }
  else if (kind == ProfileEdge::Quad) {
    const T u = Math::clamp(quadParameter(a, c, b, p), T(0), T(1));

    tangent = T(2) * ((c - a) + (a - T(2) * c + b) * u);

    // A control point on an end leaves the derivative zero there; the tangent's limit at that end is the chord.
    if (!(tangent.length() > T(0))) {
      tangent = b - a;
    }
  }

  Vec2T<T> n = a_shape.isCounterclockwise() ? Vec2T<T>(tangent[1], -tangent[0]) : Vec2T<T>(-tangent[1], tangent[0]);

  const T length = n.length();

  n = (length > T(0)) ? n / length : Vec2T<T>(T(1), T(0));

  if (!a_shape.isRevolved()) {
    return Vec3T<T>(n[0], T(0), n[1]);
  }

  // Turned: the plane's r direction is away from the axis.
  const T r = std::sqrt(a_point[0] * a_point[0] + a_point[2] * a_point[2]);

  if (!(r > T(0))) {
    return Vec3T<T>(T(0), (n[1] >= T(0)) ? T(1) : T(-1), T(0));
  }

  return Vec3T<T>(n[0] * a_point[0] / r, n[1], n[0] * a_point[2] / r);
}

/**
 * @brief Where a ray is within a profile's solid's box, cut to an interval.
 * @tparam T Floating-point precision.
 * @param[in]  a_shape The solid.
 * @param[in]  a_ray   Ray.
 * @param[in]  a_tMin  Start of the interval.
 * @param[in]  a_tMax  End of the interval.
 * @param[out] a_t0    Where it enters the box (or a_tMin).
 * @param[out] a_t1    Where it leaves it (or a_tMax).
 * @return Whether the ray meets the box within the interval.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline bool
profileBox(
  const ProfileSDF<T>& a_shape, const RayT<T>& a_ray, const T a_tMin, const T a_tMax, T& a_t0, T& a_t1) noexcept
{
  const BoundingVolumes::AABBT<T> box    = a_shape.computeBoundingVolume();
  const T                         margin = T(1E-3) * (box.getHighCorner() - box.getLowCorner()).length();

  T        in  = a_tMin;
  T        out = a_tMax;
  Vec3T<T> inNormal;
  Vec3T<T> outNormal;

  for (size_t axis = 0; axis < 3; axis++) {
    slab(
      a_ray, axis, box.getLowCorner()[axis] - margin, box.getHighCorner()[axis] + margin, in, inNormal, out, outNormal);
  }

  a_t0 = in;
  a_t1 = out;

  return in <= out;
}

} // namespace RayDetail

template <class T>
EBGEOMETRY_HOST_DEVICE
inline HitT<T>
RayForm<ProfileSDF<T>>::firstHit(const ProfileSDF<T>& a_shape,
                                 const RayT<T>&       a_ray,
                                 const T              a_tMin,
                                 const T              a_tMax,
                                 const RayOptions<T>& /*a_options*/) noexcept
{
  HitT<T> hit;
  T       t0;
  T       t1;

  if (!RayDetail::profileBox(a_shape, a_ray, a_tMin, a_tMax, t0, t1)) {
    return hit;
  }

  uint32_t edge;

  const T t = RayDetail::profileNextCrossing(a_shape, a_ray, t0, t1, true, edge);

  if (t <= a_tMax) {
    hit.m_status   = HitStatus::Hit;
    hit.m_t        = t;
    hit.m_point    = a_ray.at(t);
    hit.m_normal   = RayDetail::profileNormal(a_shape, edge, hit.m_point);
    hit.m_entering = dot(hit.m_normal, a_ray.m_direction) < T(0);
    hit.m_exact    = true;
  }

  return hit;
}

template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
RayForm<ProfileSDF<T>>::spans(const ProfileSDF<T>& a_shape,
                              const RayT<T>&       a_ray,
                              const T              a_tMin,
                              const T              a_tMax,
                              const RayOptions<T>& /*a_options*/,
                              const bool    a_firstOnly,
                              RaySpansT<T>& a_spans) noexcept
{
  a_spans.reset(a_tMax);

  T t0;
  T t1;

  if (!RayDetail::profileBox(a_shape, a_ray, a_tMin, a_tMax, t0, t1)) {
    return;
  }

  // From one crossing to the next, the ray is inside where it is inside halfway: a ray through a corner, or one that
  // grazes a surface, crosses twice at one place, and changes nothing there.
  const auto inside = [&](const T a_t) { return a_shape.signedDistance(a_ray.at(a_t)) < T(0); };

  bool     in    = inside(t0);
  T        start = (in && t0 <= a_tMin) ? -Math::Limits<T>::infinity() : t0;
  uint32_t edge;

  T next = RayDetail::profileNextCrossing(a_shape, a_ray, t0, t1, true, edge);

  for (uint32_t step = 0; step < 4U * RaySpansT<T>::Capacity + 4U && next <= t1; step++) {
    const T    after = RayDetail::profileNextCrossing(a_shape, a_ray, next, t1, false, edge);
    const T    until = (after <= t1) ? after : t1;
    const bool state = inside(T(0.5) * (next + until));

    if (state != in) {
      if (in) {
        a_spans.addClipped(start, next, a_tMin, a_tMax);

        if (a_firstOnly) {
          return;
        }
      }
      else {
        start = next;
      }

      in = !in;
    }

    next = after;
  }

  if (in) {
    a_spans.addClipped(start, Math::Limits<T>::infinity(), a_tMin, a_tMax);
  }
}

} // namespace EBGeometry

#endif

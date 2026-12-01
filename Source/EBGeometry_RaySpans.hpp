// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_RaySpans.hpp
 * @brief  The span arithmetic that traces a composition along a ray: each operand's spans (where the ray
 * is inside it, see RaySpansT), combined by union, intersection and complement, mapped through affine
 * maps, and read for the first crossing. The fused operations, BVHUnion and Tape all trace through it.
 * @details Every list is complete up to its horizon. A combination is complete up to the smaller of its
 * operands' horizons, and a span that reaches past it ends there with an Open end. The first crossing of
 * the whole is read from the final list; where the list's horizon comes before any crossing, the trace
 * starts again from the horizon (traceSpans()). An operand under unions only needs its first crossing (the
 * union's first crossing is the nearest of its operands', unless the ray starts inside one), so it is
 * asked for that alone, and its horizon is there. So is a complement's operand, since the complement is
 * complete up to the same horizon. An intersection asks the operand it starts from for all its spans, and,
 * when only its first crossing is needed, each other operand for its first span within the list so far,
 * one span of that list at a time (traceWithin()): a crossing of an operand outside the list's spans
 * cannot be the intersection's.
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_RAYSPANS_HPP
#define EBGEOMETRY_RAYSPANS_HPP

// Std includes
#include <cmath>
#include <cstdint>

// Our includes
#include "EBGeometry_Macros.hpp"
#include "EBGeometry_Math.hpp"
#include "EBGeometry_Ray.hpp"

namespace EBGeometry {

// A span list is left uninitialized past m_count (zeroing it costs local-memory stores on a device), and GCC
// cannot see that only the first m_count spans are ever read.
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#endif

namespace RayDetail {

/**
 * @brief An end that is no crossing.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_t Where it is.
 * @return The end.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline SpanEndT<T>
openAt(const T a_t) noexcept
{
  return SpanEndT<T>{a_t, 0U, SpanEndT<T>::Open};
}

/**
 * @brief The end a hit is.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_hit The hit.
 * @return The end.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline SpanEndT<T>
endOf(const HitT<T>& a_hit) noexcept
{
  return SpanEndT<T>{a_hit.m_t, 0U, a_hit.m_exact ? SpanEndT<T>::Exact : SpanEndT<T>::Marched};
}

/**
 * @brief Copy a list, only as many spans as it holds.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in]  a_from The list.
 * @param[out] a_to   The copy.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
copySpans(const RaySpansT<T>& a_from, RaySpansT<T>& a_to) noexcept
{
  a_to.m_count   = a_from.m_count;
  a_to.m_horizon = a_from.m_horizon;

  for (uint32_t i = 0; i < a_from.m_count; i++) {
    a_to.m_spans[i] = a_from.m_spans[i];
  }
}

/**
 * @brief A span cut to a horizon: an end beyond it becomes an Open end there.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_span    The span; it begins at or before the horizon.
 * @param[in] a_horizon The horizon.
 * @return The span.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline typename RaySpansT<T>::Span
cut(const typename RaySpansT<T>::Span& a_span, const T a_horizon) noexcept
{
  typename RaySpansT<T>::Span span = a_span;

  if (span.m_out.m_t > a_horizon) {
    span.m_out = openAt(a_horizon);
  }

  return span;
}

/**
 * @brief The union of two lists: where the ray is inside either.
 * @details Internal helper; not part of the public API. Complete up to the smaller horizon. Where two ends
 * meet, the one that is no crossing wins, since the ray is inside the other operand there.
 * @tparam T Floating-point precision.
 * @param[in]  a_a   One list.
 * @param[in]  a_b   The other.
 * @param[out] a_out The union; not one of the two.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
unite(const RaySpansT<T>& a_a, const RaySpansT<T>& a_b, RaySpansT<T>& a_out) noexcept
{
  const T horizon = Math::min(a_a.m_horizon, a_b.m_horizon);

  a_out.reset(horizon);

  uint32_t i = 0;
  uint32_t j = 0;

  bool                        open = false;
  typename RaySpansT<T>::Span current{};

  while (true) {
    const bool fromA = i < a_a.m_count && a_a.m_spans[i].m_in.m_t <= horizon;
    const bool fromB = j < a_b.m_count && a_b.m_spans[j].m_in.m_t <= horizon;

    if (!fromA && !fromB) {
      break;
    }

    // The span that begins first, and of two that begin together the one already inside.
    bool takeA = fromA;

    if (fromA && fromB) {
      const SpanEndT<T>& a = a_a.m_spans[i].m_in;
      const SpanEndT<T>& b = a_b.m_spans[j].m_in;

      takeA = a.m_t < b.m_t || (a.m_t == b.m_t && !a.crossing());
    }

    const typename RaySpansT<T>::Span span = cut(takeA ? a_a.m_spans[i++] : a_b.m_spans[j++], horizon);

    if (!open) {
      current = span;
      open    = true;
    }
    else if (span.m_in.m_t <= current.m_out.m_t) {
      if (span.m_out.m_t > current.m_out.m_t || (span.m_out.m_t == current.m_out.m_t && !span.m_out.crossing())) {
        current.m_out = span.m_out;
      }
    }
    else {
      a_out.add(current.m_in, current.m_out);

      current = span;
    }
  }

  if (open) {
    a_out.add(current.m_in, current.m_out);
  }
}

/**
 * @brief The intersection of two lists: where the ray is inside both.
 * @details Internal helper; not part of the public API. Complete up to the smaller horizon. Where two ends
 * meet, the crossing wins, since the ray crosses the other operand's surface there.
 * @tparam T Floating-point precision.
 * @param[in]  a_a   One list.
 * @param[in]  a_b   The other.
 * @param[out] a_out The intersection; not one of the two.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
intersect(const RaySpansT<T>& a_a, const RaySpansT<T>& a_b, RaySpansT<T>& a_out) noexcept
{
  const T horizon = Math::min(a_a.m_horizon, a_b.m_horizon);

  a_out.reset(horizon);

  uint32_t i = 0;
  uint32_t j = 0;

  while (i < a_a.m_count && j < a_b.m_count) {
    if (a_a.m_spans[i].m_in.m_t > horizon || a_b.m_spans[j].m_in.m_t > horizon) {
      break;
    }

    const typename RaySpansT<T>::Span a = cut(a_a.m_spans[i], horizon);
    const typename RaySpansT<T>::Span b = cut(a_b.m_spans[j], horizon);

    const bool laterA = a.m_in.m_t > b.m_in.m_t || (a.m_in.m_t == b.m_in.m_t && a.m_in.crossing());
    const bool earlyA = a.m_out.m_t < b.m_out.m_t || (a.m_out.m_t == b.m_out.m_t && a.m_out.crossing());

    const SpanEndT<T>& in  = laterA ? a.m_in : b.m_in;
    const SpanEndT<T>& out = earlyA ? a.m_out : b.m_out;

    if (in.m_t <= out.m_t) {
      a_out.add(in, out);
    }

    // The span that ends first can meet nothing more.
    if (a.m_out.m_t <= b.m_out.m_t) {
      i++;
    }
    else {
      j++;
    }
  }
}

/**
 * @brief Cut a list to a horizon: spans that begin beyond it dropped, and ends beyond it Open ends there.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in]     a_horizon The horizon; no later than the list's.
 * @param[in,out] a_spans   The list.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
cutTo(const T a_horizon, RaySpansT<T>& a_spans) noexcept
{
  uint32_t count = 0;

  while (count < a_spans.m_count && a_spans.m_spans[count].m_in.m_t <= a_horizon) {
    if (a_spans.m_spans[count].m_out.m_t > a_horizon) {
      a_spans.m_spans[count].m_out = openAt(a_horizon);
    }

    count++;
  }

  a_spans.m_count   = count;
  a_spans.m_horizon = a_horizon;
}

/**
 * @brief Keep a list only up to its first crossing, which is all a union asked for its first crossing
 * needs: the horizon there.
 * @details Internal helper; not part of the public API. A shorter list makes the next union cheaper, and
 * the next operand is traced only up to it.
 * @tparam T Floating-point precision.
 * @param[in,out] a_spans The list.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
keepFirst(RaySpansT<T>& a_spans) noexcept
{
  if (a_spans.m_count == 0U) {
    return;
  }

  const typename RaySpansT<T>::Span& first = a_spans.m_spans[0];

  if (first.m_in.crossing()) {
    RayDetail::cutTo(first.m_in.m_t, a_spans);
  }
  else if (first.m_out.crossing()) {
    RayDetail::cutTo(first.m_out.m_t, a_spans);
  }
}

/**
 * @brief Unite a list into another, in place: each of the operand's spans merged with the spans it meets,
 * or inserted between them.
 * @details Internal helper; not part of the public API. Complete up to the smaller horizon. No list is
 * copied: on a device every span copied is local memory traffic, which is most of what tracing costs there.
 * @tparam T Floating-point precision.
 * @param[in,out] a_spans   The list.
 * @param[in]     a_operand The list to unite into it.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
uniteInto(RaySpansT<T>& a_spans, const RaySpansT<T>& a_operand) noexcept
{
  const T horizon = Math::min(a_spans.m_horizon, a_operand.m_horizon);

  if (horizon < a_spans.m_horizon) {
    RayDetail::cutTo(horizon, a_spans);
  }

  // Each of the operand's spans in turn: merged with the list's spans it meets, or inserted between them.
  for (uint32_t k = 0; k < a_operand.m_count && a_operand.m_spans[k].m_in.m_t <= horizon; k++) {
    typename RaySpansT<T>::Span span = RayDetail::cut(a_operand.m_spans[k], horizon);

    uint32_t first = 0;

    while (first < a_spans.m_count && a_spans.m_spans[first].m_out.m_t < span.m_in.m_t) {
      first++;
    }

    // Where two ends meet, the one that is no crossing wins: the ray is inside the other span there.
    uint32_t last = first;

    while (last < a_spans.m_count && a_spans.m_spans[last].m_in.m_t <= span.m_out.m_t) {
      const typename RaySpansT<T>::Span& other = a_spans.m_spans[last];

      if (other.m_in.m_t < span.m_in.m_t || (other.m_in.m_t == span.m_in.m_t && !other.m_in.crossing())) {
        span.m_in = other.m_in;
      }
      if (other.m_out.m_t > span.m_out.m_t || (other.m_out.m_t == span.m_out.m_t && !other.m_out.crossing())) {
        span.m_out = other.m_out;
      }

      last++;
    }

    const uint32_t merged = last - first;

    if (merged == 0U) {
      // A new span: a full list keeps its first spans, and is known only up to where the dropped one begins.
      if (a_spans.m_count == RaySpansT<T>::Capacity) {
        if (first == a_spans.m_count) {
          a_spans.m_horizon = Math::min(a_spans.m_horizon, span.m_in.m_t);

          break;
        }

        a_spans.m_horizon = Math::min(a_spans.m_horizon, a_spans.m_spans[a_spans.m_count - 1U].m_in.m_t);
        a_spans.m_count--;
      }

      for (uint32_t m = a_spans.m_count; m > first; m--) {
        a_spans.m_spans[m] = a_spans.m_spans[m - 1U];
      }

      a_spans.m_count++;
    }
    else if (merged > 1U) {
      for (uint32_t m = last; m < a_spans.m_count; m++) {
        a_spans.m_spans[m - merged + 1U] = a_spans.m_spans[m];
      }

      a_spans.m_count -= merged - 1U;
    }

    a_spans.m_spans[first] = span;
  }
}

/**
 * @brief Intersect a list with another, in place.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in,out] a_spans   The list.
 * @param[in]     a_operand The list to intersect it with.
 * @param[in,out] a_scratch Scratch.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
intersectInto(RaySpansT<T>& a_spans, const RaySpansT<T>& a_operand, RaySpansT<T>& a_scratch) noexcept
{
  if (a_operand.m_count == 0U || a_spans.m_count == 0U) {
    a_spans.reset(Math::min(a_spans.m_horizon, a_operand.m_horizon));

    return;
  }

  RayDetail::intersect(a_spans, a_operand, a_scratch);
  RayDetail::copySpans(a_scratch, a_spans);
}

/**
 * @brief The complement of a list over [a_t0, a_t1]: where the ray is outside. A crossing is the same
 * crossing seen from the other side; its normal, worked out at the end, is reversed then.
 * @details Internal helper; not part of the public API. Complete up to the list's horizon.
 * @tparam T Floating-point precision.
 * @param[in]  a_a   The list.
 * @param[in]  a_t0  Start of the interval.
 * @param[out] a_out The complement; not the list.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
complement(const RaySpansT<T>& a_a, const T a_t0, RaySpansT<T>& a_out) noexcept
{
  const T horizon = a_a.m_horizon;

  a_out.reset(horizon);

  // The gap the ray is in: from where it starts, while there is one.
  SpanEndT<T> start = openAt(a_t0);
  bool        gap   = true;

  for (uint32_t i = 0; i < a_a.m_count && a_a.m_spans[i].m_in.m_t <= horizon; i++) {
    const typename RaySpansT<T>::Span span = cut(a_a.m_spans[i], horizon);

    // A span that begins at the start of the interval, inside, has no gap before it.
    if (span.m_in.crossing() && gap) {
      a_out.add(start, span.m_in);
    }

    // A span that ends where nothing more is known leaves no gap after it.
    gap = span.m_out.crossing();

    if (!gap) {
      break;
    }

    start = span.m_out;
  }

  if (gap) {
    a_out.add(start, openAt(horizon));
  }
}

/**
 * @brief A ray seen through an affine map, with the interval it is traced over: what the operand of the
 * map is traced with.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 */
template <class T>
struct MappedRay
{
  /**
   * @brief The mapped ray, with a unit direction.
   */
  RayT<T> m_ray;

  /**
   * @brief Distance along the mapped ray per distance along the original.
   */
  T m_scale;

  /**
   * @brief Start of the interval, along the mapped ray.
   */
  T m_t0;

  /**
   * @brief End of the interval, along the mapped ray.
   */
  T m_t1;
};

/**
 * @brief A ray mapped by an affine map (CSGOps::affinePoint()'s coefficients: the matrix's rows, then the
 * shift).
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_map The map's coefficients.
 * @param[in] a_ray The ray.
 * @param[in] a_t0  Start of the interval.
 * @param[in] a_t1  End of the interval.
 * @return The mapped ray.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline MappedRay<T>
mapRay(const T* a_map, const RayT<T>& a_ray, const T a_t0, const T a_t1) noexcept
{
  const T*        m = a_map;
  const Vec3T<T>& o = a_ray.m_origin;
  const Vec3T<T>& d = a_ray.m_direction;

  const Vec3T<T> origin(m[0] * o[0] + m[1] * o[1] + m[2] * o[2] + m[9],
                        m[3] * o[0] + m[4] * o[1] + m[5] * o[2] + m[10],
                        m[6] * o[0] + m[7] * o[1] + m[8] * o[2] + m[11]);
  const Vec3T<T> direction(m[0] * d[0] + m[1] * d[1] + m[2] * d[2],
                           m[3] * d[0] + m[4] * d[1] + m[5] * d[2],
                           m[6] * d[0] + m[7] * d[1] + m[8] * d[2]);

  const T scale = direction.length();

  return MappedRay<T>{RayT<T>{origin, direction / scale}, scale, a_t0 * scale, a_t1 * scale};
}

/**
 * @brief Map an operand's list, traced along a mapped ray, back to the original ray: distances divided by
 * the scale.
 * @details Internal helper; not part of the public API. The ends of the interval map back to exactly the
 * ends of the original one, so that a list complete over the mapped interval is complete over the original,
 * and every distance stays inside it.
 * @tparam T Floating-point precision.
 * @param[in]     a_mapped The mapped ray.
 * @param[in]     a_t0     Start of the original interval.
 * @param[in]     a_t1     End of the original interval.
 * @param[in,out] a_spans  The operand's list, mapped in place.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
mapBack(const MappedRay<T>& a_mapped, const T a_t0, const T a_t1, RaySpansT<T>& a_spans) noexcept
{
  const auto distance = [&a_mapped, a_t0, a_t1](const T a_t) noexcept -> T {
    if (a_t <= a_mapped.m_t0) {
      return a_t0;
    }
    if (a_t >= a_mapped.m_t1) {
      return a_t1;
    }

    // Rounded, the quotient can land just outside the original interval.
    return Math::clamp(a_t / a_mapped.m_scale, a_t0, a_t1);
  };

  a_spans.m_horizon = distance(a_spans.m_horizon);

  for (uint32_t i = 0; i < a_spans.m_count; i++) {
    a_spans.m_spans[i].m_in.m_t  = distance(a_spans.m_spans[i].m_in.m_t);
    a_spans.m_spans[i].m_out.m_t = distance(a_spans.m_spans[i].m_out.m_t);
  }
}

/**
 * @brief A normal of the operand of an affine map, mapped back to the original frame: by the transposed
 * matrix, and normalized.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in] a_map    The map's coefficients.
 * @param[in] a_normal The operand's normal.
 * @return The normal.
 */
template <class T>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline Vec3T<T>
mapNormalBack(const T* a_map, const Vec3T<T>& a_normal) noexcept
{
  const T*        m = a_map;
  const Vec3T<T>& n = a_normal;
  const Vec3T<T>  g(m[0] * n[0] + m[3] * n[1] + m[6] * n[2],
                   m[1] * n[0] + m[4] * n[1] + m[7] * n[2],
                   m[2] * n[0] + m[5] * n[1] + m[8] * n[2]);
  const T         length = g.length();

  return (length > T(0)) ? g / length : g;
}

/**
 * @brief Name the leaf every crossing of a list lies on.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in]     a_leaf  The leaf.
 * @param[in,out] a_spans The list.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
nameLeaf(const uint32_t a_leaf, RaySpansT<T>& a_spans) noexcept
{
  for (uint32_t i = 0; i < a_spans.m_count; i++) {
    a_spans.m_spans[i].m_in.m_leaf  = a_leaf;
    a_spans.m_spans[i].m_out.m_leaf = a_leaf;
  }
}

/**
 * @brief Shift the leaves every crossing of a list names by an offset: an operand's own leaves, numbered
 * among its composition's.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @param[in]     a_offset The operand's first leaf.
 * @param[in,out] a_spans  The list.
 */
template <class T>
EBGEOMETRY_HOST_DEVICE
inline void
offsetLeaves(const uint32_t a_offset, RaySpansT<T>& a_spans) noexcept
{
  for (uint32_t i = 0; i < a_spans.m_count; i++) {
    a_spans.m_spans[i].m_in.m_leaf += a_offset;
    a_spans.m_spans[i].m_out.m_leaf += a_offset;
  }
}

/**
 * @brief Whether a point is inside a shape: within its box, and its value negative.
 * @details Internal helper; not part of the public API. What a list needs where the ray crosses nothing in
 * the interval: whether it is inside throughout.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in] a_shape The shape.
 * @param[in] a_point The point.
 * @return True if inside.
 */
template <class T, class S>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline bool
insideAt(const S& a_shape, const Vec3T<T>& a_point) noexcept
{
  const auto      box = a_shape.computeBoundingVolume();
  const Vec3T<T>& lo  = box.getLowCorner();
  const Vec3T<T>& hi  = box.getHighCorner();

  for (size_t dir = 0; dir < 3; dir++) {
    if (!(a_point[dir] >= lo[dir] && a_point[dir] <= hi[dir])) {
      return false;
    }
  }

  return RayDetail::valueAt(a_shape, a_point) < T(0);
}

/**
 * @brief A shape's first crossing along a ray (firstHit()).
 * @details Internal helper; not part of the public API. What the span code and leafHit() call on an
 * operand or a leaf: out of line on a device for every shape, so that a kernel holds one copy of each
 * shape's trace (see CalledOutOfLine).
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in] a_shape   The shape.
 * @param[in] a_ray     The ray, with a unit direction.
 * @param[in] a_t0      Start of the interval.
 * @param[in] a_t1      End of the interval.
 * @param[in] a_options How to march.
 * @return The crossing, a miss, or an unresolved query.
 */
template <class T, class S>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
EBGEOMETRY_DEVICE_NOINLINE
inline HitT<T>
shapeHit(const S& a_shape, const RayT<T>& a_ray, const T a_t0, const T a_t1, const RayOptions<T>& a_options) noexcept
{
  return EBGeometry::firstHit(a_shape, a_ray, a_t0, a_t1, a_options);
}

/**
 * @brief A shape's first crossing along a ray, for a span list: its distance, kind and whether the ray enters
 * there.
 * @details Internal helper; not part of the public API. A span end keeps nothing else (see endOf()), so a
 * shape without a ray form is marched without its normal and primitive (RayDetail::march() with a_resolve
 * false). A shape with a ray form goes through shapeHit() as it is, normal included, also when the options
 * force a march: a second call into the march from here, for those shapes, changes ptxas's allocation of the
 * traced path and slows exactly traced mesh shells on a device.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in] a_shape   The shape.
 * @param[in] a_ray     The ray, with a unit direction.
 * @param[in] a_t0      Start of the interval.
 * @param[in] a_t1      End of the interval.
 * @param[in] a_options How to march.
 * @return The crossing, a miss, or an unresolved query.
 */
template <class T, class S>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline HitT<T>
spanHit(const S& a_shape, const RayT<T>& a_ray, const T a_t0, const T a_t1, const RayOptions<T>& a_options) noexcept
{
  if constexpr (HasRayFirstHit<S, T>::value) {
    return RayDetail::shapeHit(a_shape, a_ray, a_t0, a_t1, a_options);
  }
  else {
    return RayDetail::march(a_shape, a_ray, a_t0, a_t1, a_options, false);
  }
}

/**
 * @brief How far a shape is traced on past an interval it crosses nowhere, to learn whether the interval is inside: to
 * where the ray leaves the shape's box.
 * @details Internal helper; not part of the public API. For a shape whose trace is cheap however far it goes
 * (TracedOnCheaply): its trace finds every crossing, so where a ray crosses nothing in an interval, the first crossing
 * past it says whether the interval is inside, which it is when the ray leaves the shape there, and is not when the ray
 * enters there or leaves the box first. Asking instead whether the interval is inside (insideAt()) would be, for a
 * mesh, a whole nearest-triangle search: a tape holding a mesh traced its rays 2-4 times slower than the mesh alone on
 * a device, most of it in those searches (armadillo, float, sm_86). The box is padded by the ray tolerance, so that a
 * surface lying on the box's face (a mesh's always does) is not missed by the rounding of where the ray leaves it. A
 * box unbounded the way the ray goes has no such end: the question is asked instead.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in]  a_shape   The shape.
 * @param[in]  a_ray     The ray.
 * @param[in]  a_t1      End of the interval.
 * @param[in]  a_options The ray options (the tolerance and scale).
 * @param[out] a_tEnd    Where to trace to: a_t1, or where the ray leaves the box past it.
 * @return Whether the ray is outside the box at a_tEnd (or never in it past a_t1), so that a trace to there with no
 * crossing past a_t1 says the interval is outside; false for a box unbounded that way.
 */
template <class T, class S>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline bool
traceEnd(const S& a_shape, const RayT<T>& a_ray, const T a_t1, const RayOptions<T>& a_options, T& a_tEnd) noexcept
{
  const auto     box   = a_shape.computeBoundingVolume();
  const T        scale = RayDetail::scaleOf(box.getLowCorner(), box.getHighCorner(), a_options);
  const Vec3T<T> pad   = (a_options.m_tolerance * scale) * Vec3T<T>::ones();

  T t0 = a_t1;
  T t1 = Math::Limits<T>::infinity();

  a_tEnd = a_t1;

  if (!RayDetail::clip(box.getLowCorner() - pad, box.getHighCorner() + pad, a_ray, t0, t1)) {
    return true;
  }

  if (!(t1 < Math::Limits<T>::infinity())) {
    return false;
  }

  a_tEnd = Math::max(a_t1, t1);

  return true;
}

/**
 * @brief Whether a shape is inside throughout an interval of a ray that crosses it nowhere there.
 * @details Internal helper; not part of the public API. A shape traced on cheaply (TracedOnCheaply) is traced on from
 * the interval's end to its box's end (see traceEnd()); any other, or one whose box has no end that way or whose trace
 * there is unresolved, is asked at the interval's start (insideAt()).
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in] a_shape   The shape.
 * @param[in] a_ray     The ray.
 * @param[in] a_t0      Start of the interval.
 * @param[in] a_t1      End of the interval.
 * @param[in] a_options How to march.
 * @return True if inside.
 */
template <class T, class S>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline bool
insideUncrossed(
  const S& a_shape, const RayT<T>& a_ray, const T a_t0, const T a_t1, const RayOptions<T>& a_options) noexcept
{
  if constexpr (TracedOnCheaply<S>::value) {
    T tEnd = a_t1;

    if (RayDetail::traceEnd(a_shape, a_ray, a_t1, a_options, tEnd)) {
      if (!(tEnd > a_t1)) {
        // Outside the box at the interval's end: outside there, so throughout.
        return false;
      }

      const HitT<T> hit = RayDetail::spanHit(a_shape, a_ray, a_t1, tEnd, a_options);

      if (hit.m_status != HitStatus::Unresolved) {
        return hit.hit() && !hit.m_entering;
      }
    }
  }

  return RayDetail::insideAt(a_shape, a_ray.at(a_t0));
}

/**
 * @brief The list up to a shape's first crossing, from spanHit(): a span from it if the ray enters there, or to it if
 * the ray starts inside; the horizon there.
 * @details Internal helper; not part of the public API. Where the ray crosses nothing, the list is the whole interval
 * if the ray is inside throughout, and empty otherwise. An unresolved query leaves the horizon where it stopped. A
 * shape traced on cheaply (TracedOnCheaply) is traced past the interval, to where the ray leaves its box (see
 * traceEnd()), so that the one trace also says whether an interval it crosses nowhere is inside.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in]  a_shape   The shape.
 * @param[in]  a_ray     The ray.
 * @param[in]  a_t0      Start of the interval.
 * @param[in]  a_t1      End of the interval.
 * @param[in]  a_options How to march.
 * @param[out] a_spans   The list.
 */
template <class T, class S>
EBGEOMETRY_HOST_DEVICE
inline void
firstSpan(const S&             a_shape,
          const RayT<T>&       a_ray,
          const T              a_t0,
          const T              a_t1,
          const RayOptions<T>& a_options,
          RaySpansT<T>&        a_spans) noexcept
{
  a_spans.reset(a_t1);

  // Traced on past the interval (see traceEnd()), the one trace also says whether an interval crossed nowhere is
  // inside.
  T                     tEnd    = a_t1;
  [[maybe_unused]] bool decides = false;

  if constexpr (TracedOnCheaply<S>::value) {
    decides = RayDetail::traceEnd(a_shape, a_ray, a_t1, a_options, tEnd);
  }

  const HitT<T> hit = RayDetail::spanHit(a_shape, a_ray, a_t0, tEnd, a_options);

  if constexpr (TracedOnCheaply<S>::value) {
    if (hit.m_status == HitStatus::Miss || hit.m_t > a_t1) {
      // Nothing crossed in the interval: inside throughout if the ray leaves the shape at its next crossing.
      const bool inside = (hit.m_status == HitStatus::Hit)               ? !hit.m_entering
                          : (hit.m_status == HitStatus::Miss && decides) ? false
                                                                         : RayDetail::insideAt(a_shape, a_ray.at(a_t0));

      if (inside) {
        a_spans.add(openAt(a_t0), openAt(a_t1));
      }

      return;
    }
  }

  switch (hit.m_status) {
  case HitStatus::Hit: {
    if (hit.m_entering) {
      a_spans.add(endOf(hit), openAt(hit.m_t));
    }
    else {
      a_spans.add(openAt(a_t0), endOf(hit));
    }

    a_spans.m_horizon = hit.m_t;

    break;
  }
  case HitStatus::Unresolved: {
    a_spans.m_horizon = Math::max(a_t0, Math::min(hit.m_t, a_t1));

    break;
  }
  default: {
    if (RayDetail::insideAt(a_shape, a_ray.at(a_t0))) {
      a_spans.add(openAt(a_t0), openAt(a_t1));
    }

    break;
  }
  }
}

/**
 * @brief Pairs crossings, in order, into spans: a span from each crossing the ray enters at to the next it
 * leaves at.
 * @details Internal helper; not part of the public API. A crossing the ray leaves at before any it enters
 * at closes a span from the start of the interval; a repeated crossing of the same kind (a ray through an
 * edge shared by two faces crosses both) is skipped.
 * @tparam T Floating-point precision.
 */
template <class T>
struct CrossingPairer
{
  /**
   * @brief Where the open span begins.
   */
  SpanEndT<T> m_start;

  /**
   * @brief Whether a span is open.
   */
  bool m_inside = false;

  /**
   * @brief Whether no crossing has been seen yet.
   */
  bool m_first = true;

  /**
   * @brief Take the next crossing.
   * @param[in]     a_end      The crossing.
   * @param[in]     a_entering Whether the ray enters there.
   * @param[in]     a_t0       Start of the interval.
   * @param[in,out] a_spans    The list.
   */
  EBGEOMETRY_HOST_DEVICE
  inline void
  take(const SpanEndT<T>& a_end, const bool a_entering, const T a_t0, RaySpansT<T>& a_spans) noexcept
  {
    if (a_entering) {
      if (!m_inside) {
        m_start  = a_end;
        m_inside = true;
      }
    }
    else if (m_inside) {
      a_spans.add(m_start, a_end);

      m_inside = false;
    }
    else if (m_first) {
      a_spans.add(openAt(a_t0), a_end);
    }

    m_first = false;
  }

  /**
   * @brief Close the open span, if any, at an Open end.
   * @param[in]     a_t     Where it ends.
   * @param[in,out] a_spans The list.
   */
  EBGEOMETRY_HOST_DEVICE
  inline void
  finish(const T a_t, RaySpansT<T>& a_spans) noexcept
  {
    if (m_inside) {
      a_spans.add(m_start, openAt(a_t));

      m_inside = false;
    }
  }
};

/**
 * @brief Every span of a shape over an interval, from spanHit() called from one crossing to the next.
 * @details Internal helper; not part of the public API. What a shape without spans() (see RayForm) gives an
 * intersection or a complement: each search starts a step (RayOptions::m_tolerance, times the scale) past
 * the last crossing.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in]  a_shape   The shape.
 * @param[in]  a_ray     The ray.
 * @param[in]  a_t0      Start of the interval.
 * @param[in]  a_t1      End of the interval.
 * @param[in]  a_options How to march.
 * @param[out] a_spans   The list.
 */
template <class T, class S>
EBGEOMETRY_HOST_DEVICE
inline void
crossingSpans(const S&             a_shape,
              const RayT<T>&       a_ray,
              const T              a_t0,
              const T              a_t1,
              const RayOptions<T>& a_options,
              RaySpansT<T>&        a_spans) noexcept
{
  a_spans.reset(a_t1);

  const auto box   = a_shape.computeBoundingVolume();
  const T    scale = RayDetail::scaleOf(box.getLowCorner(), box.getHighCorner(), a_options);
  const T    step  = a_options.m_tolerance * scale;

  CrossingPairer<T> pairer;

  T t = a_t0;

  // Two crossings per span, and one more to find out the list is full.
  for (uint32_t k = 0; k < 2U * RaySpansT<T>::Capacity + 1U; k++) {
    const HitT<T> hit = RayDetail::spanHit(a_shape, a_ray, t, a_t1, a_options);

    if (hit.m_status == HitStatus::Miss) {
      break;
    }

    if (hit.m_status == HitStatus::Unresolved) {
      const T horizon = Math::max(a_t0, Math::min(hit.m_t, a_t1));

      pairer.finish(horizon, a_spans);

      a_spans.m_horizon = Math::min(a_spans.m_horizon, horizon);

      return;
    }

    pairer.take(endOf(hit), hit.m_entering, a_t0, a_spans);

    if (a_spans.m_horizon < a_t1) {
      return;
    }

    t = hit.m_t + step;

    if (!(t <= a_t1)) {
      break;
    }

    if (k + 1U == 2U * RaySpansT<T>::Capacity + 1U) {
      // Out of searches with the interval not done: known only up to here.
      pairer.finish(t, a_spans);

      a_spans.m_horizon = Math::min(a_spans.m_horizon, t);

      return;
    }
  }

  if (pairer.m_first) {
    if (RayDetail::insideAt(a_shape, a_ray.at(a_t0))) {
      a_spans.add(openAt(a_t0), openAt(a_t1));
    }
  }
  else {
    pairer.finish(a_t1, a_spans);
  }
}

/**
 * @brief A shape's list over an interval: from its ray form's spans() if it has one, and otherwise from
 * spanHit(), up to the first crossing (firstSpan()) or from crossing to crossing (crossingSpans()).
 * @details Internal helper; not part of the public API. What a composition asks of each operand.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in]  a_shape     The shape.
 * @param[in]  a_ray       The ray.
 * @param[in]  a_t0        Start of the interval.
 * @param[in]  a_t1        End of the interval.
 * @param[in]  a_options   How to march.
 * @param[in]  a_firstOnly Whether only the first crossing is needed.
 * @param[out] a_spans     The list.
 */
template <class T, class S>
EBGEOMETRY_HOST_DEVICE
inline void
shapeSpans(const S&             a_shape,
           const RayT<T>&       a_ray,
           const T              a_t0,
           const T              a_t1,
           const RayOptions<T>& a_options,
           const bool           a_firstOnly,
           RaySpansT<T>&        a_spans) noexcept
{
  if constexpr (HasRaySpans<S, T>::value) {
    RayForm<S>::spans(a_shape, a_ray, a_t0, a_t1, a_options, a_firstOnly, a_spans);
  }
  else {
    if (a_firstOnly) {
      RayDetail::firstSpan(a_shape, a_ray, a_t0, a_t1, a_options, a_spans);
    }
    else {
      RayDetail::crossingSpans(a_shape, a_ray, a_t0, a_t1, a_options, a_spans);
    }
  }
}

/**
 * @brief An operand's list within another list's spans: what an intersection asks an operand for once its other
 * operands are known, since outside their spans the intersection is empty whatever the operand does.
 * @details Internal helper; not part of the public API. The operand is traced (a_trace) over each span of the
 * other list in turn, and the list is its spans there: the intersection with the other list is the same as with
 * the operand's whole list. With a_firstOnly, it stops at the first span it finds, its horizon where that trace
 * stopped: the intersection's first crossing comes no later. It also stops where a trace is known no further, or
 * the list is full. Where the ray is in none of the other list's spans, the operand is not traced at all.
 * @tparam T     Floating-point precision.
 * @tparam Trace Callable writing the operand's list over an interval: (t0, t1, list).
 * @param[in]  a_trace     The operand's trace.
 * @param[in]  a_within    The other list.
 * @param[in]  a_firstOnly Whether only the intersection's first crossing is needed.
 * @param[out] a_piece     Scratch for one span's trace.
 * @param[out] a_spans     The list; not the other list.
 */
template <class T, class Trace>
EBGEOMETRY_HOST_DEVICE
inline void
traceWithin(const Trace&        a_trace,
            const RaySpansT<T>& a_within,
            const bool          a_firstOnly,
            RaySpansT<T>&       a_piece,
            RaySpansT<T>&       a_spans) noexcept
{
  a_spans.reset(a_within.m_horizon);

  for (uint32_t i = 0; i < a_within.m_count && a_within.m_spans[i].m_in.m_t <= a_within.m_horizon; i++) {
    const T t0 = a_within.m_spans[i].m_in.m_t;
    const T t1 = Math::min(a_within.m_spans[i].m_out.m_t, a_within.m_horizon);

    a_trace(t0, t1, a_piece);

    for (uint32_t k = 0; k < a_piece.m_count && a_piece.m_spans[k].m_in.m_t <= a_piece.m_horizon; k++) {
      const typename RaySpansT<T>::Span span = RayDetail::cut(a_piece.m_spans[k], a_piece.m_horizon);

      a_spans.add(span.m_in, span.m_out);
    }

    if (a_piece.m_horizon < t1 || (a_firstOnly && a_piece.m_count > 0U)) {
      a_spans.m_horizon = Math::min(a_spans.m_horizon, a_piece.m_horizon);
    }

    // Cut back to this span or before it: the list is known no further, so no later span can add to it.
    if (a_spans.m_horizon <= t1) {
      return;
    }
  }
}

/**
 * @brief Narrow a ray's interval to the first span of a list, where a tape's ray program traces an operand within
 * the list's spans (TapeDetail::RayOp::WithinBegin), as traceWithin() does.
 * @details Internal helper; not part of the public API. Out of line on a device. The interval the ray had is kept in
 * the list's first unused span, which the operand's clauses never reach (they work on the lists above it), so the
 * window needs no storage of its own. A full list first gives up its last span, and is then known only up to where
 * that span began. windowEnd() finds the next span from the interval's start, so the operand's clauses must leave the
 * interval as they found it (a nested window restores it).
 * @tparam T Floating-point precision.
 * @tparam R A MappedRay.
 * @param[in,out] a_below The list; holds the ray's interval past its last span until windowEnd() restores it.
 * @param[in,out] a_ray   The ray, with its interval.
 * @return False if the list has no span, and nothing was changed.
 */
template <class T, class R>
EBGEOMETRY_HOST_DEVICE
EBGEOMETRY_DEVICE_NOINLINE
inline bool
windowBegin(RaySpansT<T>& a_below, R& a_ray) noexcept
{
  if (a_below.m_count == 0U || a_below.m_spans[0].m_in.m_t > a_below.m_horizon) {
    return false;
  }

  if (a_below.m_count == RaySpansT<T>::Capacity) {
    a_below.m_count--;
    a_below.m_horizon = Math::min(a_below.m_horizon, a_below.m_spans[a_below.m_count].m_in.m_t);
  }

  typename RaySpansT<T>::Span& outside = a_below.m_spans[a_below.m_count];

  outside.m_in.m_t  = a_ray.m_t0;
  outside.m_out.m_t = a_ray.m_t1;
  a_ray.m_t0        = a_below.m_spans[0].m_in.m_t;
  a_ray.m_t1        = Math::min(a_below.m_spans[0].m_out.m_t, a_below.m_horizon);

  return true;
}

/**
 * @brief After an operand traced within one span of a list (see windowBegin()): narrow the ray's interval to the
 * next span if the operand found nothing in this one, or else keep its list and restore the interval, as traceWithin()
 * does (TapeDetail::RayOp::WithinEnd).
 * @details Internal helper; not part of the public API. Out of line on a device. The next span is the first that
 * begins after the interval's start.
 * @tparam T Floating-point precision.
 * @tparam R A MappedRay.
 * @param[in]     a_below The list, holding the interval windowBegin() kept past its last span.
 * @param[in,out] a_piece The operand's list in this span; emptied up to the list's horizon if the operand is outside
 *                        it in every span.
 * @param[in,out] a_ray   The ray, with its interval.
 * @return True if the operand is to be traced again, in the next span.
 */
template <class T, class R>
EBGEOMETRY_HOST_DEVICE
EBGEOMETRY_DEVICE_NOINLINE
inline bool
windowEnd(const RaySpansT<T>& a_below, RaySpansT<T>& a_piece, R& a_ray) noexcept
{
  // Found where the trace stopped short of the span's end, or a span of the operand in it (as traceWithin() tells
  // it).
  const bool found = a_piece.m_horizon < a_ray.m_t1 || a_piece.m_count > 0U;

  uint32_t next = 0U;

  while (next < a_below.m_count && a_below.m_spans[next].m_in.m_t <= a_ray.m_t0) {
    next++;
  }

  if (!found && next < a_below.m_count && a_below.m_spans[next].m_in.m_t <= a_below.m_horizon) {
    a_ray.m_t0 = a_below.m_spans[next].m_in.m_t;
    a_ray.m_t1 = Math::min(a_below.m_spans[next].m_out.m_t, a_below.m_horizon);

    return true;
  }

  // Outside the operand in every span of the list: its list is empty as far as the list is known.
  if (!found) {
    a_piece.reset(a_below.m_horizon);
  }

  a_ray.m_t0 = a_below.m_spans[a_below.m_count].m_in.m_t;
  a_ray.m_t1 = a_below.m_spans[a_below.m_count].m_out.m_t;

  return false;
}

/**
 * @brief A marched operand's list within another list's spans (see traceWithin()), marched over each of them.
 * @details Internal helper; not part of the public API.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in]  a_shape     The operand.
 * @param[in]  a_ray       The ray.
 * @param[in]  a_within    The other list.
 * @param[in]  a_options   How to march.
 * @param[in]  a_firstOnly Whether only the intersection's first crossing is needed.
 * @param[out] a_piece     Scratch for one span's trace.
 * @param[out] a_spans     The list; not the other list.
 */
template <class T, class S>
EBGEOMETRY_HOST_DEVICE
inline void
spansWithin(const S&             a_shape,
            const RayT<T>&       a_ray,
            const RaySpansT<T>&  a_within,
            const RayOptions<T>& a_options,
            const bool           a_firstOnly,
            RaySpansT<T>&        a_piece,
            RaySpansT<T>&        a_spans) noexcept
{
  RayDetail::traceWithin(
    [&a_shape, &a_ray, &a_options, a_firstOnly](const T a_t0, const T a_t1, RaySpansT<T>& a_list) {
      RayDetail::shapeSpans(a_shape, a_ray, a_t0, a_t1, a_options, a_firstOnly, a_list);
    },
    a_within,
    a_firstOnly,
    a_piece,
    a_spans);
}

/**
 * @brief A shape's crossing at a distance along a ray, with its normal and primitive: what a composition
 * asks the leaf its trace ended on.
 * @details Internal helper; not part of the public API. Calls the shape's firstHit() over a window of
 * RayOptions::m_tolerance times its scale around a_t, and takes the crossing nearest a_t. Where rounding
 * leaves the window empty, the normal is the shape's gradient.
 * @tparam T Floating-point precision.
 * @tparam S Shape type.
 * @param[in] a_shape   The shape.
 * @param[in] a_ray     The ray.
 * @param[in] a_t       The crossing's distance.
 * @param[in] a_options How to march.
 * @return The crossing (its m_normal, m_primitive and m_exact).
 */
template <class T, class S>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline HitT<T>
leafHit(const S& a_shape, const RayT<T>& a_ray, const T a_t, const RayOptions<T>& a_options) noexcept
{
  const auto box   = a_shape.computeBoundingVolume();
  const T    delta = a_options.m_tolerance * RayDetail::scaleOf(box.getLowCorner(), box.getHighCorner(), a_options);

  HitT<T> nearest;

  T from = a_t - delta;

  // At most three crossings in the window: a ray grazing an edge may cross two faces there.
  for (int k = 0; k < 3; k++) {
    const HitT<T> hit = RayDetail::shapeHit(a_shape, a_ray, from, a_t + delta, a_options);

    if (!hit.hit()) {
      break;
    }

    if (!nearest.hit() || std::abs(hit.m_t - a_t) < std::abs(nearest.m_t - a_t)) {
      nearest = hit;
    }

    if (hit.m_t >= a_t) {
      break;
    }

    from = hit.m_t + T(1e-3) * delta;
  }

  if (!nearest.hit()) {
    const Vec3T<T> point = a_ray.at(a_t);

    nearest.m_normal    = RayDetail::gradientNormal(a_shape, point, delta);
    nearest.m_primitive = RayDetail::primitiveOf(a_shape, point);
  }

  return nearest;
}

/**
 * @brief The first crossing of a composition along a ray, from its lists: the first crossing in the list,
 * if it comes no later than the list's horizon; otherwise the trace starts again from the horizon.
 * @details Internal helper; not part of the public API. A_trace(t0, t1, allSpans, spans) writes the
 * composition's list over [t0, t1]; allSpans asks every operand for all its spans, which a trace that
 * gets no further (its horizon at its start) is repeated with. A query that still gets no further, or
 * starts again too many times (64 passes), is unresolved. A_resolve(t, leaf) then gives the crossing's normal and
 * primitive, from the leaf its end names.
 * @tparam T       Floating-point precision.
 * @tparam Trace   Callable writing the list.
 * @tparam Resolve Callable giving the crossing on a leaf.
 * @param[in] a_trace   The trace.
 * @param[in] a_resolve The crossing on a leaf.
 * @param[in] a_ray     The ray.
 * @param[in] a_tMin    Start of the interval.
 * @param[in] a_tMax    End of the interval.
 * @return The crossing, a miss, or an unresolved query.
 */
template <class T, class Trace, class Resolve>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline HitT<T>
traceSpans(
  const Trace& a_trace, const Resolve& a_resolve, const RayT<T>& a_ray, const T a_tMin, const T a_tMax) noexcept
{
  constexpr uint32_t MaxPasses = 64;

  HitT<T> hit;

  if (!(a_tMin <= a_tMax)) {
    return hit;
  }

  T    t0  = a_tMin;
  bool all = false;

  RaySpansT<T> spans;

  for (uint32_t pass = 0; pass < MaxPasses; pass++) {
    a_trace(t0, a_tMax, all, spans);

    const T horizon = spans.m_horizon;

    for (uint32_t i = 0; i < spans.m_count; i++) {
      for (int side = 0; side < 2; side++) {
        const SpanEndT<T>& end = (side == 0) ? spans.m_spans[i].m_in : spans.m_spans[i].m_out;

        if (end.crossing() && end.m_t >= t0 && end.m_t <= horizon) {
          const HitT<T> leaf = a_resolve(end.m_t, end.m_leaf);

          hit.m_status    = HitStatus::Hit;
          hit.m_t         = end.m_t;
          hit.m_point     = a_ray.at(end.m_t);
          hit.m_primitive = leaf.m_primitive;
          hit.m_normal    = leaf.m_normal;
          hit.m_entering  = (side == 0);
          hit.m_exact     = (end.m_kind == SpanEndT<T>::Exact);

          // The leaf's normal faces out of the leaf; the composition's faces the way the ray crosses. For a ray
          // along the surface the dot product is rounding noise, and either orientation may come out.
          if ((dot(hit.m_normal, a_ray.m_direction) < T(0)) != hit.m_entering) {
            hit.m_normal = -hit.m_normal;
          }

          return hit;
        }
      }
    }

    // No crossing up to the horizon: none at all if that is the end, otherwise start again from it.
    if (!(horizon < a_tMax)) {
      return hit;
    }

    if (horizon > t0) {
      t0  = horizon;
      all = false;
    }
    else if (!all) {
      all = true;
    }
    else {
      break;
    }
  }

  hit.m_status = HitStatus::Unresolved;
  hit.m_t      = t0;
  hit.m_point  = a_ray.at(t0);

  return hit;
}

/**
 * @brief The first crossing of a composition along a ray, from its lists, without asking the leaf it lies on
 * for its normal and primitive: traceSpans() without the resolve. What a composition's firstCrossing() is.
 * @details Internal helper; not part of the public API.
 * @tparam T     Floating-point precision.
 * @tparam Trace Callable writing the list (see traceSpans()).
 * @param[in] a_trace The trace.
 * @param[in] a_ray   The ray.
 * @param[in] a_tMin  Start of the interval.
 * @param[in] a_tMax  End of the interval.
 * @return The crossing, a miss, or an unresolved query.
 */
template <class T, class Trace>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline CrossingT<T>
traceCrossing(const Trace& a_trace, const RayT<T>& a_ray, const T a_tMin, const T a_tMax) noexcept
{
  const auto none = [](const T, const uint32_t) noexcept { return HitT<T>(); };

  return RayDetail::crossingOf(RayDetail::traceSpans(a_trace, none, a_ray, a_tMin, a_tMax));
}

} // namespace RayDetail

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic pop
#endif

} // namespace EBGeometry

#endif

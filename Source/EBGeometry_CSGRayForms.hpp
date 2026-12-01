// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_CSGRayForms.hpp
 * @brief  The ray forms (see RayForm) of compositions: the fused union, intersection, difference, complement
 * and affine maps (Fused::Node), and BVHUnion. Each traces its operands' spans along the ray (see
 * EBGeometry_RaySpans.hpp) and combines them, so that a composition of shapes with ray forms is traced
 * exactly; an operand without one is marched by itself, in its own box. The fused offset and annulus of a
 * shape whose level sets have a closed form have their ray form in EBGeometry_OffsetRayForms.hpp. The other
 * fused operations (smooth blends, offsets and annuli of anything else, elongation, repetition, blur,
 * mollification) have no ray form, and are marched. Tape's ray form, which does the same clause by clause, is
 * in EBGeometry_Tape.hpp.
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_CSGRAYFORMS_HPP
#define EBGEOMETRY_CSGRAYFORMS_HPP

// Std includes
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>

// Our includes
#include "EBGeometry_AnalyticRayForms.hpp"
#include "EBGeometry_BVHUnion.hpp"
#include "EBGeometry_CSGOps.hpp"
#include "EBGeometry_Fused.hpp"
#include "EBGeometry_MeshRayForms.hpp"
#include "EBGeometry_Ray.hpp"

namespace EBGeometry {

namespace Fused {

namespace Detail {

/**
 * @brief Whether a fused operation is traced exactly from its operands' spans: union, intersection (and so
 * difference), complement and affine maps.
 * @tparam Op Operation.
 */
template <class Op>
struct TracedExactly : std::false_type
{
};

/**
 * @brief Union and intersection are traced exactly.
 * @tparam IsUnion Whether this is a union.
 */
template <bool IsUnion>
struct TracedExactly<CombineOp<IsUnion>> : std::true_type
{
};

/**
 * @brief Complement is traced exactly.
 */
template <>
struct TracedExactly<ComplementOp> : std::true_type
{
};

/**
 * @brief Affine maps are traced exactly.
 * @tparam T Floating-point precision.
 */
template <class T>
struct TracedExactly<AffineOp<T>> : std::true_type
{
};

} // namespace Detail

} // namespace Fused

namespace RayDetail {

/**
 * @brief Whether a shape is a fused node traced from its operands' spans.
 * @details Internal helper; not part of the public API.
 * @tparam S Shape type.
 */
template <class S>
struct IsTracedFused : std::false_type
{
};

/**
 * @brief A fused node is, if its operation is traced exactly.
 * @tparam Op Operation.
 * @tparam Cs Operand types.
 */
template <class Op, class... Cs>
struct IsTracedFused<Fused::Node<Op, Cs...>> : Fused::Detail::TracedExactly<Op>
{
};

/**
 * @brief A fused node's spans cost a walk if an operand's do, or if its operation is not traced exactly (see
 * SpansCostAWalk).
 * @tparam T  Floating-point precision.
 * @tparam Op Operation.
 * @tparam Cs Operand types.
 */
template <class T, class Op, class... Cs>
struct SpansCostAWalk<Fused::Node<Op, Cs...>, T>
  : std::bool_constant<!Fused::Detail::TracedExactly<Op>::value || (SpansCostAWalk<Cs, T>::value || ...)>
{
};

/**
 * @brief A BVHUnion's spans cost a walk of its BVH (see SpansCostAWalk).
 * @tparam T  Floating-point precision.
 * @tparam K  BVH branching factor.
 * @tparam Ps Primitive types.
 */
template <class T, size_t K, class... Ps>
struct SpansCostAWalk<BVHUnion<T, K, Ps...>, T> : std::true_type
{
};

/**
 * @brief How many leaves a shape has, as a fused composition numbers the crossings of its operands: its
 * operands' leaves for a traced fused node, and one for any other shape.
 * @details Internal helper; not part of the public API.
 * @tparam S Shape type.
 */
template <class S>
struct LeafCount
{
  /**
   * @brief The count.
   */
  static constexpr uint32_t value = 1;
};

/**
 * @brief A fused node's leaves: its operands', one after another (one if it is not traced).
 * @tparam Op Operation.
 * @tparam Cs Operand types.
 */
template <class Op, class... Cs>
struct LeafCount<Fused::Node<Op, Cs...>>
{
  /**
   * @brief The count.
   */
  static constexpr uint32_t value = Fused::Detail::TracedExactly<Op>::value ? (LeafCount<Cs>::value + ...) : 1U;
};

/**
 * @brief The first leaf of operand I among a fused node's leaves.
 * @details Internal helper; not part of the public API. A constant, not a function: a constexpr function is
 * host code to nvcc unless marked otherwise.
 * @tparam I  Operand index.
 * @tparam Cs Operand types.
 */
template <size_t I, class... Cs>
struct FirstLeaf;

/**
 * @brief Operand 0's first leaf is leaf 0.
 * @tparam C  First operand type.
 * @tparam Cs The others.
 */
template <class C, class... Cs>
struct FirstLeaf<0, C, Cs...>
{
  /**
   * @brief The leaf.
   */
  static constexpr uint32_t value = 0;
};

/**
 * @brief Operand I's first leaf is past the first operand's leaves.
 * @tparam I  Operand index.
 * @tparam C  First operand type.
 * @tparam Cs The others.
 */
template <size_t I, class C, class... Cs>
struct FirstLeaf<I, C, Cs...>
{
  /**
   * @brief The leaf.
   */
  static constexpr uint32_t value = LeafCount<C>::value + FirstLeaf<I - 1, Cs...>::value;
};

/**
 * @brief Whether an intersection traces a fused node's operand only within the spans of its other operands,
 * though it has a ray form: one whose spans over a whole ray cost far more than its first crossings within
 * them (a mesh's offset or annulus, see EBGeometry_OffsetRayForms.hpp, which specialises it).
 * @details Internal helper; not part of the public API.
 * @tparam C Operand type.
 */
template <class C, class = void>
struct DeferredOperand : std::false_type
{
};

/**
 * @brief Whether an intersection marches (or defers, see DeferredOperand) a fused node's operand, within the
 * spans of its other operands: 1 for an operand without a ray form or deferred, 2 for the complement of one,
 * 0 for any other.
 * @details Internal helper; not part of the public API. Only an operand that is itself marched (or deferred),
 * or the complement of one, is: an operand holding a marched part deeper (a union of a ball and a blend) has
 * a ray form, and is traced in the order written.
 * @tparam C Operand type.
 * @tparam T Floating-point precision.
 */
template <class C, class T>
struct MarchedOperand
{
  /**
   * @brief The kind.
   */
  static constexpr int value = (HasRayFirstHit<C, T>::value && !DeferredOperand<C>::value) ? 0 : 1;
};

/**
 * @brief The complement of an operand without a ray form is marched.
 * @tparam D Complemented operand type.
 * @tparam T Floating-point precision.
 */
template <class D, class T>
struct MarchedOperand<Fused::Node<Fused::ComplementOp, D>, T>
{
  /**
   * @brief The kind.
   */
  static constexpr int value = (HasRayFirstHit<D, T>::value && !DeferredOperand<D>::value) ? 0 : 2;
};

/**
 * @brief The first of a fused node's operands an intersection does not march, which it traces first: 0 if
 * it marches all.
 * @details Internal helper; not part of the public API.
 * @tparam T  Floating-point precision.
 * @tparam Cs Operand types.
 */
template <class T, class... Cs>
struct FirstTraced
{
  /**
   * @brief Whether there is one.
   */
  static constexpr bool found = false;

  /**
   * @brief The operand.
   */
  static constexpr size_t value = 0;
};

/**
 * @brief The first operand if it is not marched, and otherwise the first of the others that is not.
 * @tparam T  Floating-point precision.
 * @tparam C  First operand type.
 * @tparam Cs The others.
 */
template <class T, class C, class... Cs>
struct FirstTraced<T, C, Cs...>
{
  /**
   * @brief Whether there is one.
   */
  static constexpr bool found = MarchedOperand<C, T>::value == 0 || FirstTraced<T, Cs...>::found;

  /**
   * @brief The operand.
   */
  static constexpr size_t value =
    MarchedOperand<C, T>::value == 0 ? 0 : (FirstTraced<T, Cs...>::found ? 1 + FirstTraced<T, Cs...>::value : 0);
};

/**
 * @brief Operand I of a fused node, as the shape it is.
 * @details Internal helper; not part of the public API.
 * @tparam I  Operand index.
 * @tparam Op Operation.
 * @tparam Cs Operand types.
 * @param[in] a_node The node.
 * @return The operand.
 */
template <size_t I, class Op, class... Cs>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline auto
fusedOperand(const Fused::Node<Op, Cs...>& a_node) noexcept
{
  using C = typename Fused::Detail::TypeAt<I, Cs...>::type;

  return CSGDetail::fromStored<C>(Fused::Detail::get<I>(a_node.layout().m_operands), a_node.location());
}

/**
 * @brief Operand I's list of a fused node, its crossings named among the node's leaves.
 * @details Internal helper; not part of the public API.
 * @tparam I  Operand index.
 * @tparam T  Floating-point precision.
 * @tparam Op Operation.
 * @tparam Cs Operand types.
 * @param[in]  a_node      The node.
 * @param[in]  a_ray       The ray.
 * @param[in]  a_t0        Start of the interval.
 * @param[in]  a_t1        End of the interval.
 * @param[in]  a_options   How to march.
 * @param[in]  a_firstOnly Whether only the first crossing is needed.
 * @param[out] a_spans     The list.
 */
template <size_t I, class T, class Op, class... Cs>
EBGEOMETRY_HOST_DEVICE
inline void
fusedOperandSpans(const Fused::Node<Op, Cs...>& a_node,
                  const RayT<T>&                a_ray,
                  const T                       a_t0,
                  const T                       a_t1,
                  const RayOptions<T>&          a_options,
                  const bool                    a_firstOnly,
                  RaySpansT<T>&                 a_spans) noexcept
{
  using C = typename Fused::Detail::TypeAt<I, Cs...>::type;

  RayDetail::shapeSpans(RayDetail::fusedOperand<I>(a_node), a_ray, a_t0, a_t1, a_options, a_firstOnly, a_spans);

  if constexpr (IsTracedFused<C>::value) {
    RayDetail::offsetLeaves(FirstLeaf<I, Cs...>::value, a_spans);
  }
  else {
    RayDetail::nameLeaf(FirstLeaf<I, Cs...>::value, a_spans);
  }
}

/**
 * @brief Unite a fused node's operands I, I + 1, ... into a list.
 * @details Internal helper; not part of the public API. Each operand is traced only up to what the list
 * so far is known up to, beyond which it can change nothing known.
 * @tparam I  First operand to unite.
 * @tparam T  Floating-point precision.
 * @tparam Op Operation.
 * @tparam Cs Operand types.
 * @param[in]     a_node      The node.
 * @param[in]     a_ray       The ray.
 * @param[in]     a_t0        Start of the interval.
 * @param[in]     a_options   How to march.
 * @param[in]     a_firstOnly Whether the operands need only their first crossings.
 * @param[in,out] a_spans     The list so far.
 * @param[in,out] a_operand   Scratch for an operand's list.
 */
template <size_t I, class T, class Op, class... Cs>
EBGEOMETRY_HOST_DEVICE
inline void
fusedUnite(const Fused::Node<Op, Cs...>& a_node,
           const RayT<T>&                a_ray,
           const T                       a_t0,
           const RayOptions<T>&          a_options,
           const bool                    a_firstOnly,
           RaySpansT<T>&                 a_spans,
           RaySpansT<T>&                 a_operand) noexcept
{
  if constexpr (I < sizeof...(Cs)) {
    RayDetail::fusedOperandSpans<I>(a_node, a_ray, a_t0, a_spans.m_horizon, a_options, a_firstOnly, a_operand);
    RayDetail::uniteInto(a_spans, a_operand);

    if (a_firstOnly) {
      RayDetail::keepFirst(a_spans);
    }

    RayDetail::fusedUnite<I + 1>(a_node, a_ray, a_t0, a_options, a_firstOnly, a_spans, a_operand);
  }
}

/**
 * @brief Intersect a fused node's operands I, I + 1, ... other than operand Skip into a list: those it traces,
 * or (Marched) those it marches (see MarchedOperand).
 * @details Internal helper; not part of the public API. A traced operand is traced up to what the list so far is known
 * up to, or, when only the first crossing is needed and its spans cost a walk (SpansCostAWalk), within the list's spans
 * up to the first it finds (RayDetail::traceWithin()); a marched one only within the list's spans
 * (RayDetail::spansWithin()), and the complement of one is taken of its spans there, so the traced operands go first.
 * @tparam I       First operand to intersect.
 * @tparam Marched Whether to intersect the marched operands (or the traced ones).
 * @tparam Skip    The operand the list started from.
 * @tparam T       Floating-point precision.
 * @tparam Op      Operation.
 * @tparam Cs      Operand types.
 * @param[in]     a_node      The node.
 * @param[in]     a_ray       The ray.
 * @param[in]     a_t0        Start of the interval.
 * @param[in]     a_options   How to march.
 * @param[in]     a_firstOnly Whether only the intersection's first crossing is needed.
 * @param[in,out] a_spans     The list so far.
 * @param[in,out] a_operand   Scratch for an operand's list.
 * @param[in,out] a_scratch   Scratch for an intersection.
 */
template <size_t I, bool Marched, size_t Skip, class T, class Op, class... Cs>
EBGEOMETRY_HOST_DEVICE
inline void
fusedIntersect(const Fused::Node<Op, Cs...>& a_node,
               const RayT<T>&                a_ray,
               const T                       a_t0,
               const RayOptions<T>&          a_options,
               const bool                    a_firstOnly,
               RaySpansT<T>&                 a_spans,
               RaySpansT<T>&                 a_operand,
               RaySpansT<T>&                 a_scratch) noexcept
{
  if constexpr (I < sizeof...(Cs)) {
    using C = typename Fused::Detail::TypeAt<I, Cs...>::type;

    constexpr int kind = MarchedOperand<C, T>::value;

    if constexpr (I != Skip && (kind != 0) == Marched) {
      if constexpr (kind == 1) {
        RayDetail::spansWithin(
          RayDetail::fusedOperand<I>(a_node), a_ray, a_spans, a_options, a_firstOnly, a_scratch, a_operand);
        RayDetail::nameLeaf(FirstLeaf<I, Cs...>::value, a_operand);
        RayDetail::intersectInto(a_spans, a_operand, a_scratch);
      }
      else if constexpr (kind == 2) {
        // All the complemented operand's spans within the list: its complement there is the same. The trace
        // uses a_scratch as its scratch, which the complement then overwrites.
        RayDetail::spansWithin(RayDetail::fusedOperand<0>(RayDetail::fusedOperand<I>(a_node)),
                               a_ray,
                               a_spans,
                               a_options,
                               false,
                               a_scratch,
                               a_operand);
        RayDetail::nameLeaf(FirstLeaf<I, Cs...>::value, a_operand);
        RayDetail::complement(a_operand, a_t0, a_scratch);
        RayDetail::intersectInto(a_spans, a_scratch, a_operand);
      }
      else if constexpr (RayDetail::SpansCostAWalk<C, T>::value) {
        if (a_firstOnly) {
          // Within the list's spans only, one at a time, up to the first it finds: a crossing of the operand
          // outside them cannot be the intersection's, and restarting there would land on it again.
          RayDetail::traceWithin(
            [&a_node, &a_ray, &a_options](const T a_from, const T a_to, RaySpansT<T>& a_list) {
              RayDetail::fusedOperandSpans<I>(a_node, a_ray, a_from, a_to, a_options, true, a_list);
            },
            a_spans,
            true,
            a_scratch,
            a_operand);
        }
        else {
          RayDetail::fusedOperandSpans<I>(a_node, a_ray, a_t0, a_spans.m_horizon, a_options, false, a_operand);
        }

        RayDetail::intersectInto(a_spans, a_operand, a_scratch);
      }
      else {
        RayDetail::fusedOperandSpans<I>(a_node, a_ray, a_t0, a_spans.m_horizon, a_options, false, a_operand);
        RayDetail::intersectInto(a_spans, a_operand, a_scratch);
      }
    }

    RayDetail::fusedIntersect<I + 1, Marched, Skip>(
      a_node, a_ray, a_t0, a_options, a_firstOnly, a_spans, a_operand, a_scratch);
  }
}

/**
 * @brief The crossing at a distance along a ray on one of operand I's leaves of a fused node.
 * @details Internal helper; not part of the public API.
 * @tparam I  Operand index.
 * @tparam T  Floating-point precision.
 * @tparam Op Operation.
 * @tparam Cs Operand types.
 * @param[in] a_node    The node.
 * @param[in] a_ray     The ray.
 * @param[in] a_t       The crossing's distance.
 * @param[in] a_leaf    The leaf, among the node's.
 * @param[in] a_options How to march.
 * @return The crossing on the leaf.
 */
template <size_t I, class T, class Op, class... Cs>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline HitT<T>
fusedOperandLeafHit(const Fused::Node<Op, Cs...>& a_node,
                    const RayT<T>&                a_ray,
                    const T                       a_t,
                    const uint32_t                a_leaf,
                    const RayOptions<T>&          a_options) noexcept
{
  using C = typename Fused::Detail::TypeAt<I, Cs...>::type;

  if constexpr (IsTracedFused<C>::value) {
    return RayForm<C>::leafHit(
      RayDetail::fusedOperand<I>(a_node), a_ray, a_t, a_leaf - FirstLeaf<I, Cs...>::value, a_options);
  }
  else {
    return RayDetail::leafHit(RayDetail::fusedOperand<I>(a_node), a_ray, a_t, a_options);
  }
}

/**
 * @brief The crossing at a distance along a ray on a leaf of a fused node: in the operand holding the leaf.
 * @details Internal helper; not part of the public API. A fold over the operands rather than a recursion,
 * which nvcc can leave without device code.
 * @tparam T  Floating-point precision.
 * @tparam Op Operation.
 * @tparam Cs Operand types.
 * @tparam Is Operand indices.
 * @param[in] a_node    The node.
 * @param[in] a_ray     The ray.
 * @param[in] a_t       The crossing's distance.
 * @param[in] a_leaf    The leaf, among the node's.
 * @param[in] a_options How to march.
 * @return The crossing on the leaf.
 */
template <class T, class Op, class... Cs, size_t... Is>
[[nodiscard]] EBGEOMETRY_HOST_DEVICE
inline HitT<T>
fusedLeafHit(const Fused::Node<Op, Cs...>& a_node,
             const RayT<T>&                a_ray,
             const T                       a_t,
             const uint32_t                a_leaf,
             const RayOptions<T>&          a_options,
             std::index_sequence<Is...>) noexcept
{
  HitT<T> hit;

  const auto holds = [a_leaf](const uint32_t a_first, const uint32_t a_count) noexcept {
    return a_leaf >= a_first && a_leaf < a_first + a_count;
  };

  (void)((holds(FirstLeaf<Is, Cs...>::value, LeafCount<typename Fused::Detail::TypeAt<Is, Cs...>::type>::value)
            ? (hit = RayDetail::fusedOperandLeafHit<Is>(a_node, a_ray, a_t, a_leaf, a_options), true)
            : false) ||
         ...);

  return hit;
}

} // namespace RayDetail

/**
 * @brief The ray form of a fused union, intersection, difference (an intersection with a complement),
 * complement or affine map: its operands' spans, combined. Exact where every leaf has a ray form, and
 * callable on a device.
 * @details A union asks its operands only for their first crossings unless the ray starts inside one, and
 * an intersection or complement asks for all their spans (see EBGeometry_RaySpans.hpp). An operand without
 * a ray form is marched in its own box. The normal is the leaf's at the crossing the trace ends at, mapped
 * back through the affine maps above it. HitT::m_primitive is 0: a fused composition is one shape.
 * @tparam Op Operation.
 * @tparam Cs Operand types.
 */
template <class Op, class... Cs>
struct RayForm<Fused::Node<Op, Cs...>, std::enable_if_t<Fused::Detail::TracedExactly<Op>::value>>
{
  /**
   * @brief The node type.
   */
  using Node = Fused::Node<Op, Cs...>;

  /**
   * @brief Floating-point precision.
   */
  using T = typename Node::T;

  /**
   * @brief The first crossing of the composition along a ray.
   * @param[in] a_shape   The composition.
   * @param[in] a_ray     Ray, with a unit direction.
   * @param[in] a_tMin    Start of the interval.
   * @param[in] a_tMax    End of the interval.
   * @param[in] a_options How to march the operands without a ray form.
   * @return The crossing, a miss, or an unresolved query.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline HitT<T>
  firstHit(const Node& a_shape, const RayT<T>& a_ray, T a_tMin, T a_tMax, const RayOptions<T>& a_options) noexcept
  {
    const auto trace =
      [&a_shape, &a_ray, &a_options](const T a_t0, const T a_t1, const bool a_all, RaySpansT<T>& a_spans) noexcept {
        spans(a_shape, a_ray, a_t0, a_t1, a_options, !a_all, a_spans);
      };

    const auto resolve = [&a_shape, &a_ray, &a_options](const T a_t, const uint32_t a_leaf) noexcept {
      return leafHit(a_shape, a_ray, a_t, a_leaf, a_options);
    };

    HitT<T> hit = RayDetail::traceSpans(trace, resolve, a_ray, a_tMin, a_tMax);

    hit.m_primitive = 0U;

    return hit;
  }

  /**
   * @brief The first crossing of the composition along a ray, without the normal or primitive there: the trace of
   * firstHit() without asking the leaf it ends on.
   * @param[in] a_shape   The composition.
   * @param[in] a_ray     Ray, with a unit direction.
   * @param[in] a_tMin    Start of the interval.
   * @param[in] a_tMax    End of the interval.
   * @param[in] a_options How to march the operands without a ray form.
   * @return The crossing, a miss, or an unresolved query.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline CrossingT<T>
  firstCrossing(const Node& a_shape, const RayT<T>& a_ray, T a_tMin, T a_tMax, const RayOptions<T>& a_options) noexcept
  {
    const auto trace =
      [&a_shape, &a_ray, &a_options](const T a_t0, const T a_t1, const bool a_all, RaySpansT<T>& a_spans) noexcept {
        spans(a_shape, a_ray, a_t0, a_t1, a_options, !a_all, a_spans);
      };

    return RayDetail::traceCrossing(trace, a_ray, a_tMin, a_tMax);
  }

  /**
   * @brief Where a ray is inside the composition over an interval, its crossings named by the leaves they
   * lie on (depth first, see RayDetail::LeafCount).
   * @param[in]  a_shape     The composition.
   * @param[in]  a_ray       Ray, with a unit direction.
   * @param[in]  a_tMin      Start of the interval.
   * @param[in]  a_tMax      End of the interval.
   * @param[in]  a_options   How to march the operands without a ray form.
   * @param[in]  a_firstOnly Whether only the first crossing is needed.
   * @param[out] a_spans     The list.
   */
  EBGEOMETRY_HOST_DEVICE
  static inline void
  spans(const Node&          a_shape,
        const RayT<T>&       a_ray,
        T                    a_tMin,
        T                    a_tMax,
        const RayOptions<T>& a_options,
        bool                 a_firstOnly,
        RaySpansT<T>&        a_spans) noexcept
  {
    if constexpr (std::is_same_v<Op, Fused::UnionOp>) {
      RaySpansT<T> operand;

      RayDetail::fusedOperandSpans<0>(a_shape, a_ray, a_tMin, a_tMax, a_options, a_firstOnly, a_spans);

      if (a_firstOnly) {
        RayDetail::keepFirst(a_spans);
      }

      RayDetail::fusedUnite<1>(a_shape, a_ray, a_tMin, a_options, a_firstOnly, a_spans, operand);
    }
    else if constexpr (std::is_same_v<Op, Fused::IntersectionOp>) {
      // The operand it starts from gives all its spans: where its first one ends, the ray may still be inside the
      // others. Asked for the first crossing only, the other traced operands whose spans cost a walk are traced within
      // the list's spans, up to the first they find. The marched ones go last, marched only where the others leave the
      // intersection open.
      constexpr size_t first = RayDetail::FirstTraced<T, Cs...>::value;

      RaySpansT<T> operand;
      RaySpansT<T> scratch;

      RayDetail::fusedOperandSpans<first>(a_shape, a_ray, a_tMin, a_tMax, a_options, false, a_spans);
      RayDetail::fusedIntersect<0, false, first>(
        a_shape, a_ray, a_tMin, a_options, a_firstOnly, a_spans, operand, scratch);
      RayDetail::fusedIntersect<0, true, first>(
        a_shape, a_ray, a_tMin, a_options, a_firstOnly, a_spans, operand, scratch);
    }
    else if constexpr (std::is_same_v<Op, Fused::ComplementOp>) {
      RaySpansT<T> operand;

      // The complement of a list is complete up to the list's horizon, so a first-only list will do, where the
      // operand's spans cost a walk (an analytic operand gives them all at no more cost).
      using C = typename Fused::Detail::TypeAt<0, Cs...>::type;

      const bool firstOnly = RayDetail::SpansCostAWalk<C, T>::value && a_firstOnly;

      RayDetail::fusedOperandSpans<0>(a_shape, a_ray, a_tMin, a_tMax, a_options, firstOnly, operand);
      RayDetail::complement(operand, a_tMin, a_spans);
    }
    else {
      const CSGOps::AffineCoefficients<T> map    = CSGOps::affineCoefficients(a_shape.layout().m_op.m_map);
      const RayDetail::MappedRay<T>       mapped = RayDetail::mapRay(map.m_values, a_ray, a_tMin, a_tMax);

      RayDetail::fusedOperandSpans<0>(a_shape, mapped.m_ray, mapped.m_t0, mapped.m_t1, a_options, a_firstOnly, a_spans);
      RayDetail::mapBack(mapped, a_tMin, a_tMax, a_spans);
    }
  }

  /**
   * @brief The crossing at a distance along a ray on one of the composition's leaves: its normal (outward
   * of the leaf, in the composition's frame) and its primitive.
   * @param[in] a_shape   The composition.
   * @param[in] a_ray     Ray, with a unit direction.
   * @param[in] a_t       The crossing's distance.
   * @param[in] a_leaf    The leaf, as spans() names it.
   * @param[in] a_options How to march the operands without a ray form.
   * @return The crossing on the leaf.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline HitT<T>
  leafHit(const Node& a_shape, const RayT<T>& a_ray, T a_t, uint32_t a_leaf, const RayOptions<T>& a_options) noexcept
  {
    if constexpr (std::is_same_v<Op, Fused::UnionOp> || std::is_same_v<Op, Fused::IntersectionOp> ||
                  std::is_same_v<Op, Fused::ComplementOp>) {
      return RayDetail::fusedLeafHit(a_shape, a_ray, a_t, a_leaf, a_options, std::index_sequence_for<Cs...>{});
    }
    else {
      const CSGOps::AffineCoefficients<T> map    = CSGOps::affineCoefficients(a_shape.layout().m_op.m_map);
      const RayDetail::MappedRay<T>       mapped = RayDetail::mapRay(map.m_values, a_ray, a_t, a_t);

      HitT<T> hit = RayDetail::fusedLeafHit(
        a_shape, mapped.m_ray, mapped.m_t0, a_leaf, a_options, std::index_sequence_for<Cs...>{});

      hit.m_normal = RayDetail::mapNormalBack(map.m_values, hit.m_normal);

      return hit;
    }
  }
};

/**
 * @brief BVHUnion's ray form: the union of the spans of the primitives whose boxes the ray meets, found by
 * walking the BVH nearest box first and leaving out the boxes beyond what the union so far is known up to.
 * Exact where a primitive type has a ray form (and marched one primitive at a time otherwise), and
 * callable on a device.
 * @details Unless the ray starts inside a primitive, only the first crossings are needed, and the walk
 * stops at the first box beyond the nearest. HitT::m_primitive is the member crossed, in the order the
 * constructor was given the primitives (BVHUnion::getMemberIndex()). Each member is traced through its own type's
 * ray form.
 * @tparam T  Floating-point precision.
 * @tparam K  BVH branching factor.
 * @tparam Ps Primitive types.
 */
template <class T, size_t K, class... Ps>
struct RayForm<BVHUnion<T, K, Ps...>>
{
  /**
   * @brief The first crossing of the union along a ray.
   * @param[in] a_shape   The union.
   * @param[in] a_ray     Ray, with a unit direction.
   * @param[in] a_tMin    Start of the interval.
   * @param[in] a_tMax    End of the interval.
   * @param[in] a_options How to march primitives without a ray form.
   * @return The crossing, a miss, or an unresolved query.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline HitT<T>
  firstHit(const BVHUnion<T, K, Ps...>& a_shape,
           const RayT<T>&               a_ray,
           T                            a_tMin,
           T                            a_tMax,
           const RayOptions<T>&         a_options) noexcept
  {
    const auto trace =
      [&a_shape, &a_ray, &a_options](const T a_t0, const T a_t1, const bool a_all, RaySpansT<T>& a_spans) noexcept {
        spans(a_shape, a_ray, a_t0, a_t1, a_options, !a_all, a_spans);
      };

    const auto resolve = [&a_shape, &a_ray, &a_options](const T a_t, const uint32_t a_leaf) noexcept {
      return leafHit(a_shape, a_ray, a_t, a_leaf, a_options);
    };

    return RayDetail::traceSpans(trace, resolve, a_ray, a_tMin, a_tMax);
  }

  /**
   * @brief The first crossing of the union along a ray, without the normal or primitive there: the trace of
   * firstHit() without asking the leaf it ends on.
   * @param[in] a_shape   The union.
   * @param[in] a_ray     Ray, with a unit direction.
   * @param[in] a_tMin    Start of the interval.
   * @param[in] a_tMax    End of the interval.
   * @param[in] a_options How to march primitives without a ray form.
   * @return The crossing, a miss, or an unresolved query.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline CrossingT<T>
  firstCrossing(const BVHUnion<T, K, Ps...>& a_shape,
                const RayT<T>&               a_ray,
                T                            a_tMin,
                T                            a_tMax,
                const RayOptions<T>&         a_options) noexcept
  {
    const auto trace =
      [&a_shape, &a_ray, &a_options](const T a_t0, const T a_t1, const bool a_all, RaySpansT<T>& a_spans) noexcept {
        spans(a_shape, a_ray, a_t0, a_t1, a_options, !a_all, a_spans);
      };

    return RayDetail::traceCrossing(trace, a_ray, a_tMin, a_tMax);
  }

  /**
   * @brief Where a ray is inside the union over an interval, each crossing named by its primitive: the
   * unbounded ones first, then the BVH's, in their stored order.
   * @param[in]  a_shape     The union.
   * @param[in]  a_ray       Ray, with a unit direction.
   * @param[in]  a_tMin      Start of the interval.
   * @param[in]  a_tMax      End of the interval.
   * @param[in]  a_options   How to march primitives without a ray form.
   * @param[in]  a_firstOnly Whether only the first crossing is needed.
   * @param[out] a_spans     The list.
   */
  EBGEOMETRY_HOST_DEVICE
  static inline void
  spans(const BVHUnion<T, K, Ps...>& a_shape,
        const RayT<T>&               a_ray,
        T                            a_tMin,
        T                            a_tMax,
        const RayOptions<T>&         a_options,
        bool                         a_firstOnly,
        RaySpansT<T>&                a_spans) noexcept
  {
    // One type: the leaf is the primitive, traced directly, with no type test (kept apart so that a union of one
    // type compiles to the code it needs and nothing more). Several: each leaf through visit().
    if constexpr (sizeof...(Ps) == 1) {
      using First = typename BVHUnion<T, K, Ps...>::First;

      using Root = typename BVHUnion<T, K, Ps...>::Root;

      a_spans.reset(a_tMax);

      RaySpansT<T> operand;

      const PoolLocation location   = a_shape.location();
      const Root         bvh        = a_shape.getBVH();
      const auto         unbounded  = a_shape.getUnboundedPrimitives();
      const auto         primitives = bvh.getPrimitives();

      // Each primitive is traced only up to what the union so far is known up to, beyond which it can change
      // nothing known.
      const auto add =
        [&a_ray, a_tMin, &a_options, a_firstOnly, &location, &operand](
          RaySpansT<T>& a_union, const CSGDetail::Stored<First>& a_primitive, const uint32_t a_leaf) noexcept {
          RayDetail::shapeSpans(CSGDetail::fromStored<First>(a_primitive, location),
                                a_ray,
                                a_tMin,
                                a_union.m_horizon,
                                a_options,
                                a_firstOnly,
                                operand);
          RayDetail::nameLeaf(a_leaf, operand);
          RayDetail::uniteInto(a_union, operand);

          if (a_firstOnly) {
            RayDetail::keepFirst(a_union);
          }
        };

      for (uint32_t i = 0; i < unbounded.size(); i++) {
        add(a_spans, unbounded[i], i);
      }

      const uint32_t numUnbounded = unbounded.size();

      const auto leaf =
        [&primitives, &add, numUnbounded](RaySpansT<T>& a_union, const size_t a_offset, const size_t a_count) noexcept {
          for (size_t i = a_offset; i < a_offset + a_count; i++) {
            add(a_union, primitives[static_cast<uint32_t>(i)], numUnbounded + static_cast<uint32_t>(i));
          }
        };

      // A box the ray enters beyond what the union is known up to can change nothing known.
      const auto bound = [](const RaySpansT<T>& a_union) noexcept -> T { return a_union.m_horizon; };

      bvh.traverse(BVH::RayQuery<T>(a_ray.m_origin, a_ray.m_direction, a_tMin), a_spans, leaf, bound);
    }
    else {
      using Root = typename BVHUnion<T, K, Ps...>::Root;

      a_spans.reset(a_tMax);

      RaySpansT<T> operand;

      using Leaf = typename BVHUnion<T, K, Ps...>::Leaf;

      const Root bvh        = a_shape.getBVH();
      const auto unbounded  = a_shape.getUnboundedPrimitives();
      const auto primitives = bvh.getPrimitives();

      // Each primitive is traced only up to what the union so far is known up to, beyond which it can change
      // nothing known.
      const auto add = [&a_shape, &a_ray, a_tMin, &a_options, a_firstOnly, &operand](
                         RaySpansT<T>& a_union, const Leaf& a_primitive, const uint32_t a_leaf) noexcept {
        const T horizon = a_union.m_horizon;

        (void)a_shape.visit(a_primitive, [&](const auto& a_member) noexcept {
          RayDetail::shapeSpans(a_member, a_ray, a_tMin, horizon, a_options, a_firstOnly, operand);

          return 0;
        });
        RayDetail::nameLeaf(a_leaf, operand);
        RayDetail::uniteInto(a_union, operand);

        if (a_firstOnly) {
          RayDetail::keepFirst(a_union);
        }
      };

      for (uint32_t i = 0; i < unbounded.size(); i++) {
        add(a_spans, unbounded[i], i);
      }

      const uint32_t numUnbounded = unbounded.size();

      const auto leaf =
        [&primitives, &add, numUnbounded](RaySpansT<T>& a_union, const size_t a_offset, const size_t a_count) noexcept {
          for (size_t i = a_offset; i < a_offset + a_count; i++) {
            add(a_union, primitives[static_cast<uint32_t>(i)], numUnbounded + static_cast<uint32_t>(i));
          }
        };

      // A box the ray enters beyond what the union is known up to can change nothing known.
      const auto bound = [](const RaySpansT<T>& a_union) noexcept -> T { return a_union.m_horizon; };

      bvh.traverse(BVH::RayQuery<T>(a_ray.m_origin, a_ray.m_direction, a_tMin), a_spans, leaf, bound);
    }
  }

  /**
   * @brief The crossing at a distance along a ray on one of the union's primitives.
   * @param[in] a_shape   The union.
   * @param[in] a_ray     Ray, with a unit direction.
   * @param[in] a_t       The crossing's distance.
   * @param[in] a_leaf    The primitive, as spans() names it.
   * @param[in] a_options How to march primitives without a ray form.
   * @return The crossing on the primitive.
   */
  [[nodiscard]] EBGEOMETRY_HOST_DEVICE
  static inline HitT<T>
  leafHit(const BVHUnion<T, K, Ps...>& a_shape,
          const RayT<T>&               a_ray,
          T                            a_t,
          uint32_t                     a_leaf,
          const RayOptions<T>&         a_options) noexcept
  {
    // One type: the leaf is the primitive, traced directly, with no type test (kept apart so that a union of one
    // type compiles to the code it needs and nothing more). Several: each leaf through visit().
    if constexpr (sizeof...(Ps) == 1) {
      using First = typename BVHUnion<T, K, Ps...>::First;

      const PoolLocation location  = a_shape.location();
      const auto         unbounded = a_shape.getUnboundedPrimitives();

      const auto primitives = a_shape.getBVH().getPrimitives();

      const CSGDetail::Stored<First> stored =
        (a_leaf < unbounded.size()) ? unbounded[a_leaf] : primitives[a_leaf - unbounded.size()];

      // The hit names the member crossed, not what the member would name (a mesh's face): a union's parts are
      // its members, as a tape's are its leaves.
      HitT<T> hit = RayDetail::leafHit(CSGDetail::fromStored<First>(stored, location), a_ray, a_t, a_options);

      hit.m_primitive = a_shape.getMemberIndex(a_leaf);

      return hit;
    }
    else {
      const auto unbounded  = a_shape.getUnboundedPrimitives();
      const auto primitives = a_shape.getBVH().getPrimitives();

      const typename BVHUnion<T, K, Ps...>::Leaf stored =
        (a_leaf < unbounded.size()) ? unbounded[a_leaf] : primitives[a_leaf - unbounded.size()];

      // The hit names the member crossed, not what the member would name (a mesh's face): a union's parts are
      // its members, as a tape's are its leaves.
      HitT<T> hit = a_shape.visit(
        stored, [&](const auto& a_member) noexcept { return RayDetail::leafHit(a_member, a_ray, a_t, a_options); });

      hit.m_primitive = a_shape.getMemberIndex(a_leaf);

      return hit;
    }
  }
};

} // namespace EBGeometry

// The ray forms of the offsets and annuli, which build on these: whoever has the fused operations' ray forms
// has theirs too. Included last, since that header includes this one.
#include "EBGeometry_OffsetRayForms.hpp"

#endif

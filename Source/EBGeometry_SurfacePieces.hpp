// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_SurfacePieces.hpp
 * @brief  The pieces of surface an object with regions has, and how a domain's surface groups cover them.
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_SURFACEPIECES_HPP
#define EBGEOMETRY_SURFACEPIECES_HPP

// Std includes
#include <algorithm>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

// Our includes
#include "EBGeometry_DomainSetup.hpp"
#include "EBGeometry_Expr.hpp"
#include "EBGeometry_Macros.hpp"
#include "EBGeometry_Ray.hpp"
#include "EBGeometry_SurfaceRef.hpp"

namespace EBGeometry {

/**
 * @brief One piece of an object's surface, as found: a shape's surface between two regions (see
 * SurfaceSelector::piece()), with the parts of it seen.
 * @tparam T Floating-point precision.
 */
template <class T>
struct SurfacePiece
{
  /**
   * @brief The piece where it was first crossed: its surface, part and labels, and its two sides, the later region
   * (the one on top in the Overlay) its owner, the earlier its neighbor; with their materials.
   */
  SurfaceRef<T> m_surface;

  /**
   * @brief A point on it, where a ray crossed it first.
   */
  Vec3T<T> m_point = Vec3T<T>::zeros();

  /**
   * @brief The normal there, pointing outside (into m_surface.m_neighborRegion).
   */
  Vec3T<T> m_normal = Vec3T<T>::zeros();

  /**
   * @brief How many rays crossed it: a measure of its size.
   */
  uint32_t m_crossings = 0;

  /**
   * @brief The parts of it the rays crossed (a box's faces, a mesh's faces), sorted.
   */
  std::vector<uint32_t> m_parts;
};

namespace SurfacePiecesDetail {

/**
 * @brief Where the scan rays of findSurfacePieces() and findNearGaps() lie in their cells, as a fraction of a cell:
 * irrational, so that no ray lies in a face aligned with the axes. Ray (i, j) of the grid along an axis lies at
 * (i + ScanJitter) cells along the next axis and (j + 1 - ScanJitter) along the one after.
 */
constexpr double ScanJitter = 0.4142135623730950488;

} // namespace SurfacePiecesDetail

/**
 * @brief The pieces of surface an object with regions has, as rays find them: every surface between every pair of
 * regions they cross, each once, in the order first found.
 * @details Host only. Rays along x, y and z on a grid over the tape's box, a_resolution by a_resolution of each,
 * cross the object, and every change of region they meet (Tape::firstRegionChange(), exact where the shapes have ray
 * forms) is a crossing of a piece; crossings of the same surface between the same two regions, whichever way and
 * through whichever part, are one piece. The grid is offset by an irrational fraction of a cell, so that faces aligned
 * with the axes are not grazed. Every piece found is real; a piece no ray crosses (smaller than a cell, or thinner
 * than one along all three axes) is missed, so the pieces an object may have are possiblePieces(), and these confirm
 * which of them it has. The cost is 3 a_resolution^2 rays.
 * @tparam TapeType A Tape.
 * @param[in] a_tape       The tape.
 * @param[in] a_resolution Rays per side of the grid along each axis.
 * @return The pieces.
 */
template <class TapeType>
[[nodiscard]] EBGEOMETRY_HOST
std::vector<SurfacePiece<ShapePrecision<TapeType>>>
findSurfacePieces(const TapeType& a_tape, const uint32_t a_resolution = 64)
{
  using T = ShapePrecision<TapeType>;

  std::vector<SurfacePiece<T>> pieces;

  const BoundingVolumes::AABBT<T> box = a_tape.computeBoundingVolume();

  const Vec3T<T> low  = box.getLowCorner();
  const Vec3T<T> high = box.getHighCorner();
  const Vec3T<T> size = high - low;

  if (!(size.length() > T(0)) || !(size.length() < Math::Limits<T>::max()) || a_resolution == 0U) {
    return pieces;
  }

  // Past the box on both ends, so that every crossing is inside the interval.
  const T margin = T(0.01) * size.length();

  // The cell offset, irrational so that no ray lies in an axis-aligned face.
  const T jitter = T(SurfacePiecesDetail::ScanJitter);

  for (int axis = 0; axis < 3; axis++) {
    const int u = (axis + 1) % 3;
    const int v = (axis + 2) % 3;

    for (uint32_t i = 0; i < a_resolution; i++) {
      for (uint32_t j = 0; j < a_resolution; j++) {
        Vec3T<T> origin = low;

        origin[axis] = low[axis] - margin;
        origin[u]    = low[u] + (T(i) + jitter) * size[u] / T(a_resolution);
        origin[v]    = low[v] + (T(j) + T(1) - jitter) * size[v] / T(a_resolution);

        Vec3T<T> direction = Vec3T<T>::zeros();

        direction[axis] = T(1);

        const RayT<T> ray{origin, direction};
        const T       tMax = size[axis] + T(2) * margin;

        T t = T(0);

        for (uint32_t crossing = 0; crossing < 4096U; crossing++) {
          const SurfaceHitT<T> change = a_tape.firstRegionChange(ray, t, tMax);

          if (!change.m_hit.hit()) {
            break;
          }

          // On past it: a marched crossing is placed short of the surface, within the march's tolerance.
          t = change.m_hit.m_t + (change.m_hit.m_exact ? T(0) : T(4) * RayOptions<T>().m_tolerance * size.length());

          // The piece the same whichever way it was crossed: the later region the owner, the normal pointing out of it.
          SurfaceRef<T> surface = change.m_surface;
          Vec3T<T>      normal  = change.m_hit.m_normal;

          if (surface.m_ownerRegion < surface.m_neighborRegion) {
            const uint32_t        region   = surface.m_ownerRegion;
            const MaterialLabelId material = surface.m_ownerMaterial;

            surface.m_ownerRegion      = surface.m_neighborRegion;
            surface.m_ownerMaterial    = surface.m_neighborMaterial;
            surface.m_neighborRegion   = region;
            surface.m_neighborMaterial = material;

            // The crossing's normal points into the region entered, here the inside.
            normal = -normal;
          }

          SurfacePiece<T>* known = nullptr;

          for (SurfacePiece<T>& piece : pieces) {
            const SurfaceRef<T>& other = piece.m_surface;

            if (other.m_surface == surface.m_surface && other.m_ownerRegion == surface.m_ownerRegion &&
                other.m_neighborRegion == surface.m_neighborRegion) {
              known = &piece;

              break;
            }
          }

          if (known == nullptr) {
            pieces.push_back(SurfacePiece<T>{surface, change.m_hit.m_point, normal, 0U, {}});

            known = &pieces.back();
          }

          known->m_crossings++;

          const auto at = std::lower_bound(known->m_parts.begin(), known->m_parts.end(), surface.m_part);

          if (at == known->m_parts.end() || *at != surface.m_part) {
            known->m_parts.insert(at, surface.m_part);
          }
        }
      }
    }
  }

  return pieces;
}

/**
 * @brief Two regions that a thin layer of the background separates (findNearGaps()).
 * @tparam T Floating-point precision.
 */
template <class T>
struct NearGap
{
  /**
   * @brief The two regions, m_region <= m_other; equal when one region comes close to itself (two of its operand's
   * parts nearly touching).
   */
  uint32_t m_region = 0;

  /**
   * @brief The other region.
   */
  uint32_t m_other = 0;

  /**
   * @brief The narrowest gap found between them.
   */
  T m_gap = T(0);

  /**
   * @brief Where it was found: in the gap.
   */
  Vec3T<T> m_point = Vec3T<T>::zeros();
};

/**
 * @brief The pairs of regions that a thin layer of the background separates: where they come closer than a_width
 * without touching. Each pair once, with the narrowest gap found. A gap the tape welds shut (narrower than its
 * interface tolerance, Tape::getInterfaceTolerance(), between surfaces that face each other) is region, not background,
 * so it is not reported; a gap as narrow between surfaces that do not face each other may be.
 * @details Host only. The rays of findSurfacePieces() (along x, y and z on a grid over the tape's box, a_resolution by
 * a_resolution of each) are followed through every change of region (Tape::firstRegionChange()). A stretch of the
 * background (region 0) between two regions, no longer than twice the width along the ray (one of the three axes meets
 * a gap within about 55 degrees of its normal), is measured at its middle as the sum of the two regions' functions
 * there: the gap's width across, for regions whose functions are distances. A stretch more than twice as long as that
 * width is not a gap but a ray grazing a curved wall (crossing a bore's edge over a chord far longer than it is deep),
 * and is not reported; for regions whose functions overstate distances, a real gap measured too wide may be skipped
 * the same way. A gap no ray crosses (smaller than a cell of the grid) is missed. The cost is 3 a_resolution^2 rays.
 * @tparam TapeType A Tape.
 * @param[in] a_tape       The tape.
 * @param[in] a_width      The widest gap reported, as a fraction of the diagonal of the tape's box.
 * @param[in] a_resolution Rays per side of the grid along each axis.
 * @return The gaps, sorted by region pair.
 */
template <class TapeType>
[[nodiscard]] EBGEOMETRY_HOST
std::vector<NearGap<ShapePrecision<TapeType>>>
findNearGaps(const TapeType& a_tape, const double a_width = 1e-3, const uint32_t a_resolution = 64)
{
  using T = ShapePrecision<TapeType>;

  std::vector<NearGap<T>> gaps;

  const BoundingVolumes::AABBT<T> box = a_tape.computeBoundingVolume();

  const Vec3T<T> low  = box.getLowCorner();
  const Vec3T<T> high = box.getHighCorner();
  const Vec3T<T> size = high - low;

  if (!(size.length() > T(0)) || !(size.length() < Math::Limits<T>::max()) || a_resolution == 0U || !(a_width > 0.0)) {
    return gaps;
  }

  const T width  = T(a_width) * size.length();
  const T margin = T(0.01) * size.length();

  // What a stretch's length may exceed twice its gap by and still be a gap: the rounding of the two crossings and of
  // a gap measured as nearly zero (two regions all but touching).
  const T slack  = T(1e-6) * size.length();
  const T jitter = T(SurfacePiecesDetail::ScanJitter);

  for (int axis = 0; axis < 3; axis++) {
    const int u = (axis + 1) % 3;
    const int v = (axis + 2) % 3;

    for (uint32_t i = 0; i < a_resolution; i++) {
      for (uint32_t j = 0; j < a_resolution; j++) {
        Vec3T<T> origin = low;

        origin[axis] = low[axis] - margin;
        origin[u]    = low[u] + (T(i) + jitter) * size[u] / T(a_resolution);
        origin[v]    = low[v] + (T(j) + T(1) - jitter) * size[v] / T(a_resolution);

        Vec3T<T> direction = Vec3T<T>::zeros();

        direction[axis] = T(1);

        const RayT<T> ray{origin, direction};
        const T       tMax = size[axis] + T(2) * margin;

        // The region the ray left for the background, and where.
        uint32_t left  = 0U;
        T        leftT = T(0);

        T t = T(0);

        for (uint32_t crossing = 0; crossing < 4096U; crossing++) {
          const SurfaceHitT<T> change = a_tape.firstRegionChange(ray, t, tMax);

          if (!change.m_hit.hit()) {
            break;
          }

          t = change.m_hit.m_t + (change.m_hit.m_exact ? T(0) : T(4) * RayOptions<T>().m_tolerance * size.length());

          const uint32_t from = change.m_surface.m_ownerRegion;
          const uint32_t to   = change.m_surface.m_neighborRegion;

          if (from == 0U && to != 0U && left != 0U && change.m_hit.m_t - leftT <= T(2) * width) {
            const Vec3T<T> middle = ray.m_origin + (T(0.5) * (leftT + change.m_hit.m_t)) * ray.m_direction;
            const T gap = Math::max(T(0), a_tape.signedDistance(middle, left) + a_tape.signedDistance(middle, to));

            // A gap crossed within about 55 degrees of its normal is at most twice as long along the ray as across;
            // a stretch much longer than the background is deep is a ray grazing a curved wall, not a gap.
            if (gap <= width && change.m_hit.m_t - leftT <= T(2) * gap + slack) {
              const uint32_t a = Math::min(left, to);
              const uint32_t b = Math::max(left, to);

              NearGap<T>* known = nullptr;

              for (NearGap<T>& other : gaps) {
                if (other.m_region == a && other.m_other == b) {
                  known = &other;

                  break;
                }
              }

              if (known == nullptr) {
                gaps.push_back(NearGap<T>{a, b, gap, middle});
              }
              else if (gap < known->m_gap) {
                known->m_gap   = gap;
                known->m_point = middle;
              }
            }
          }

          left  = (to == 0U) ? from : 0U;
          leftT = change.m_hit.m_t;
        }
      }
    }
  }

  std::sort(gaps.begin(), gaps.end(), [](const NearGap<T>& a_first, const NearGap<T>& a_second) {
    return (a_first.m_region != a_second.m_region) ? a_first.m_region < a_second.m_region
                                                   : a_first.m_other < a_second.m_other;
  });

  return gaps;
}

/**
 * @brief One level a surface belongs to (SurfaceInventory::levelsOf()): the surface itself, its shape, or a node of the
 * expression above it, with the contiguous range of surfaces it covers.
 */
struct SurfaceLevel
{
  /**
   * @brief No node.
   */
  static constexpr uint32_t None = 0xFFFFFFFFU;

  /**
   * @brief The node of the expression (ExprIndex numbering), the outermost of those covering the same surfaces; None for
   * one member of a collection (an object of a BVH union), which is no node of its own.
   */
  uint32_t m_node = None;

  /**
   * @brief The first surface it covers.
   */
  uint32_t m_firstSurface = 0;

  /**
   * @brief How many surfaces it covers, from m_firstSurface.
   */
  uint32_t m_numSurfaces = 0;

  /**
   * @brief Its own surface label (SurfaceLabel() on the node, or on a node covering the same surfaces), or none.
   */
  SurfaceLabelId m_label;

  /**
   * @brief What it is: the node's operation (ExprIndex::Node::m_operation), or "Member" for one member of a collection.
   */
  std::string m_operation;
};

/**
 * @brief What an expression's index says about its surfaces, kept for checking surface groups against them without the
 * index: each surface's shape (leaf), each shape's parts and their labels, the pairs of regions each may separate,
 * and each region's material.
 * @details Host only. Built from ExprIndex (from the expression alone, no geometry), so it holds every surface and
 * every pair of regions a surface may separate (ExprIndex::getSidesOfLeaf(), conservative: some pairs listed may not
 * meet).
 */
class SurfaceInventory
{
public:
  /**
   * @brief An empty inventory: no surfaces.
   */
  SurfaceInventory() = default;

  /**
   * @brief The inventory of an expression's index.
   * @tparam T Floating-point precision.
   * @param[in] a_index The index.
   */
  template <class T>
  EBGEOMETRY_HOST
  explicit SurfaceInventory(const ExprIndex<T>& a_index)
  {
    for (uint32_t leaf = 0; leaf < a_index.getNumLeaves(); leaf++) {
      m_leafParts.push_back(a_index.getNumPartsOfLeaf(leaf));
      m_leafLabels.push_back(a_index.getSurfaceLabel(leaf));
      m_leafPartLabels.push_back(a_index.getPartSurfaceLabels(leaf));
      m_leafSides.push_back(a_index.getSidesOfLeaf(leaf));
    }

    for (uint32_t surface = 0; surface < a_index.getNumSurfaces(); surface++) {
      m_surfaceLeaves.push_back(a_index.getLeafOfSurface(surface));
    }

    for (uint32_t region = 0; region < a_index.getNumRegions(); region++) {
      m_regionMaterials.push_back(a_index.getMaterialOf(region));
    }

    for (uint32_t node = 0; node < a_index.getNumNodes(); node++) {
      const typename ExprIndex<T>::Node& n = a_index.getNode(node);

      m_nodes.push_back(NodeLevel{n.m_parent, n.m_firstSurface, n.m_numSurfaces, n.m_surfaceLabel, n.m_operation});
    }

    for (uint32_t leaf = 0; leaf < a_index.getNumLeaves(); leaf++) {
      m_leafNodes.push_back(a_index.getLeafNode(leaf));
    }
  }

  /**
   * @brief The levels a surface belongs to, innermost first: the surface (when it is one member of a collection, an
   * object of a BVH union), its shape, then each node up to the root, the whole object. Nested nodes covering the same
   * surfaces (a translated box, a labeled union) are one level, the outermost node's. Each level covers a contiguous
   * range of surfaces, and contains the one before it.
   * @param[in] a_surface The surface (below getNumSurfaces()).
   * @return The levels; empty for an inventory built without an index.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  std::vector<SurfaceLevel>
  levelsOf(const uint32_t a_surface) const
  {
    std::vector<SurfaceLevel> levels;

    if (m_nodes.empty()) {
      return levels;
    }

    const uint32_t leafNode = m_leafNodes[this->getLeaf(a_surface)];

    // One member of a collection is a level below the collection's node.
    if (m_nodes[leafNode].m_numSurfaces > 1U) {
      SurfaceLevel member;

      member.m_firstSurface = a_surface;
      member.m_numSurfaces  = 1U;
      member.m_operation    = "Member";

      levels.push_back(member);
    }

    for (uint32_t node = leafNode; node != SurfaceLevel::None; node = m_nodes[node].m_parent) {
      const NodeLevel& n = m_nodes[node];

      const bool same = !levels.empty() && levels.back().m_node != SurfaceLevel::None &&
                        levels.back().m_firstSurface == n.m_firstSurface &&
                        levels.back().m_numSurfaces == n.m_numSurfaces;

      if (same) {
        // The outermost node of those covering the same surfaces, with its label, or the inner one's.
        SurfaceLevel& level = levels.back();

        level.m_node      = node;
        level.m_operation = n.m_operation;
        level.m_label     = n.m_label.isNone() ? level.m_label : n.m_label;
      }
      else {
        levels.push_back(SurfaceLevel{node, n.m_firstSurface, n.m_numSurfaces, n.m_label, n.m_operation});
      }
    }

    return levels;
  }

  /**
   * @brief How many surfaces there are.
   * @return The count.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  uint32_t
  getNumSurfaces() const noexcept
  {
    return static_cast<uint32_t>(m_surfaceLeaves.size());
  }

  /**
   * @brief A surface's shape.
   * @param[in] a_surface The surface (below getNumSurfaces()).
   * @return Its leaf.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  uint32_t
  getLeaf(const uint32_t a_surface) const
  {
    EBGEOMETRY_REQUIRE(a_surface < m_surfaceLeaves.size(),
                       "SurfaceInventory: surface %u of %zu",
                       unsigned(a_surface),
                       m_surfaceLeaves.size());

    return m_surfaceLeaves[a_surface];
  }

  /**
   * @brief How many parts a surface's shape has (ExprIndex::getNumPartsOfLeaf()): 0 for a collection's member.
   * @param[in] a_surface The surface.
   * @return The count.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  uint32_t
  getNumParts(const uint32_t a_surface) const
  {
    return m_leafParts[this->getLeaf(a_surface)];
  }

  /**
   * @brief A part's surface label: its face group's, or its shape's.
   * @param[in] a_surface The surface.
   * @param[in] a_part    The part.
   * @return The label, or none.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  SurfaceLabelId
  getLabel(const uint32_t a_surface, const uint32_t a_part) const
  {
    const uint32_t                     leaf  = this->getLeaf(a_surface);
    const std::vector<SurfaceLabelId>& parts = m_leafPartLabels[leaf];

    return (a_part < parts.size()) ? parts[a_part] : m_leafLabels[leaf];
  }

  /**
   * @brief Whether a surface's parts have labels of their own (face groups).
   * @param[in] a_surface The surface.
   * @return True if they do.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  bool
  hasPartLabels(const uint32_t a_surface) const
  {
    return !m_leafPartLabels[this->getLeaf(a_surface)].empty();
  }

  /**
   * @brief The pairs of regions a surface may separate, smaller region first.
   * @param[in] a_surface The surface.
   * @return The pairs.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  const std::vector<std::pair<uint32_t, uint32_t>>&
  getSides(const uint32_t a_surface) const
  {
    return m_leafSides[this->getLeaf(a_surface)];
  }

  /**
   * @brief A region's material.
   * @param[in] a_region The region.
   * @return Its material label, or none.
   */
  [[nodiscard]] EBGEOMETRY_HOST
  MaterialLabelId
  getMaterial(const uint32_t a_region) const noexcept
  {
    return (a_region < m_regionMaterials.size()) ? m_regionMaterials[a_region] : MaterialLabelId::none();
  }

private:
  /**
   * @brief Each surface's leaf.
   */
  std::vector<uint32_t> m_surfaceLeaves;

  /**
   * @brief Each leaf's number of parts (0 for a collection).
   */
  std::vector<uint32_t> m_leafParts;

  /**
   * @brief Each leaf's label.
   */
  std::vector<SurfaceLabelId> m_leafLabels;

  /**
   * @brief Each leaf's parts' labels, empty when its parts have none of their own.
   */
  std::vector<std::vector<SurfaceLabelId>> m_leafPartLabels;

  /**
   * @brief Each leaf's pairs of regions.
   */
  std::vector<std::vector<std::pair<uint32_t, uint32_t>>> m_leafSides;

  /**
   * @brief Each region's material.
   */
  std::vector<MaterialLabelId> m_regionMaterials;

  /**
   * @brief What levelsOf() reads of a node.
   */
  struct NodeLevel
  {
    uint32_t       m_parent;
    uint32_t       m_firstSurface;
    uint32_t       m_numSurfaces;
    SurfaceLabelId m_label;
    std::string    m_operation;
  };

  /**
   * @brief The nodes of the index (empty for an inventory built without one).
   */
  std::vector<NodeLevel> m_nodes;

  /**
   * @brief Each leaf's node.
   */
  std::vector<uint32_t> m_leafNodes;
};

/**
 * @brief A piece of surface an object may have: a surface between two regions, the later inside.
 */
struct PossiblePiece
{
  /**
   * @brief The surface.
   */
  uint32_t m_surface = 0;

  /**
   * @brief The later region.
   */
  uint32_t m_ownerRegion = 0;

  /**
   * @brief The earlier region.
   */
  uint32_t m_neighborRegion = 0;
};

/**
 * @brief Every piece of surface an object may have: each surface between each pair of regions its index says it may
 * separate. A superset: every piece the object has is listed (findSurfacePieces() confirms which), and some listed may
 * not occur.
 * @param[in] a_inventory The surfaces (SurfaceInventory of the expression's index).
 * @return The pieces, by surface, then by pair.
 */
[[nodiscard]] EBGEOMETRY_HOST
inline std::vector<PossiblePiece>
possiblePieces(const SurfaceInventory& a_inventory)
{
  std::vector<PossiblePiece> pieces;

  for (uint32_t surface = 0; surface < a_inventory.getNumSurfaces(); surface++) {
    for (const auto& [first, second] : a_inventory.getSides(surface)) {
      pieces.push_back(PossiblePiece{surface, Math::max(first, second), Math::min(first, second)});
    }
  }

  return pieces;
}

/**
 * @brief How much of a piece a domain's surface groups hold.
 */
enum class Coverage : uint8_t
{
  None,   ///< No part of it.
  Partly, ///< Some parts, not all.
  Full    ///< All of it.
};

/**
 * @brief How surface groups cover a piece: how much of it they hold, and the surface group when one holds
 * all of it.
 */
struct PieceCoverage
{
  /**
   * @brief How much.
   */
  Coverage m_coverage = Coverage::None;

  /**
   * @brief The surface group holding all of it, or SurfaceGroups::None (none, or several).
   */
  uint32_t m_surfaceGroup = SurfaceGroups::None;
};

/**
 * @brief How a domain's surface groups cover a piece an object may have, judged on the parts of it found (a
 * SurfacePiece's m_parts): a shape's parts need not all lie between the piece's two regions (a channel's side against
 * the solid it is bored through, its caps against the outside), and a part that does not cannot be in a group there.
 * @details Host only. As coverageOf(const PossiblePiece&, const SurfaceInventory&, const DomainSetup&), but when its
 * selectors tell parts apart, only the listed parts are checked; an empty list, or one naming none of the shape's
 * parts, checks every part.
 * @param[in] a_piece     The piece.
 * @param[in] a_inventory The object's surfaces.
 * @param[in] a_setup     The domain whose surface groups cover it (its setup).
 * @param[in] a_parts     The parts of it found between its two regions (findSurfacePieces()).
 * @return The coverage.
 */
[[nodiscard]] EBGEOMETRY_HOST
inline PieceCoverage
coverageOf(const PossiblePiece&         a_piece,
           const SurfaceInventory&      a_inventory,
           const DomainSetup&           a_setup,
           const std::vector<uint32_t>& a_parts)
{
  bool partConditions  = false;
  bool labelConditions = false;

  for (uint32_t i = 0; i < a_setup.getNumSelectors(); i++) {
    partConditions  = partConditions || a_setup.getSelector(i).m_part != SurfaceSelector::Any;
    labelConditions = labelConditions || a_setup.getSelector(i).m_label != SurfaceSelector::Any;
  }

  const uint32_t parts = a_inventory.getNumParts(a_piece.m_surface);
  const bool     perPart =
    parts > 1U && (partConditions || (labelConditions && a_inventory.hasPartLabels(a_piece.m_surface)));

  // The selectors match surface references; their precision does not enter.
  SurfaceRef<double> surface;

  surface.m_surface          = a_piece.m_surface;
  surface.m_leaf             = a_inventory.getLeaf(a_piece.m_surface);
  surface.m_ownerRegion      = a_piece.m_ownerRegion;
  surface.m_neighborRegion   = a_piece.m_neighborRegion;
  surface.m_ownerMaterial    = a_inventory.getMaterial(a_piece.m_ownerRegion);
  surface.m_neighborMaterial = a_inventory.getMaterial(a_piece.m_neighborRegion);

  // The parts checked: every part, or those listed (when they name any of the shape's). A piece findSurfacePieces()
  // reports lists the parts its samples met, so for a shape with parts it names at least one; an empty or foreign list
  // (the overload without parts) checks them all.
  std::vector<uint32_t> checked;

  if (perPart) {
    for (const uint32_t part : a_parts) {
      if (part < parts) {
        checked.push_back(part);
      }
    }

    if (checked.empty()) {
      for (uint32_t part = 0; part < parts; part++) {
        checked.push_back(part);
      }
    }
  }
  else {
    checked.push_back(0U);
  }

  const uint32_t checks  = static_cast<uint32_t>(checked.size());
  uint32_t       covered = 0;
  uint32_t       group   = SurfaceGroups::None;
  bool           mixed   = false;

  for (const uint32_t part : checked) {
    // A collection's member: a part no part condition matches.
    // (The label's part is named before the call: clang-tidy 18's bugprone-argument-comment crashed on the conditional
    // as an argument.)
    const uint32_t labeled = (parts == 0U) ? 0U : part;

    surface.m_part         = (parts == 0U) ? SurfaceSelector::Any - 1U : part;
    surface.m_surfaceLabel = a_inventory.getLabel(a_piece.m_surface, labeled);

    const uint32_t g = a_setup.surfaceGroupOf(surface);

    if (g != SurfaceGroups::None) {
      mixed = mixed || (covered > 0U && g != group);
      group = g;

      covered++;
    }
  }

  PieceCoverage coverage;

  coverage.m_coverage     = (covered == checks) ? Coverage::Full : (covered > 0U) ? Coverage::Partly : Coverage::None;
  coverage.m_surfaceGroup = (coverage.m_coverage == Coverage::Full && !mixed) ? group : SurfaceGroups::None;

  return coverage;
}

/**
 * @brief How a domain's surface groups cover a piece an object may have: exactly, part by part when its selectors tell
 * parts apart.
 * @details Host only. A piece is checked once when no selector depends on the part (a part, or a label
 * that differs between parts); otherwise every part of its shape is (a mesh's faces: one check each). A member of a
 * collection has parts the inventory does not count: it is checked once, as a part no part condition matches, so
 * only selectors without one cover it. For a piece found, the overload taking its parts judges only those.
 * @param[in] a_piece     The piece.
 * @param[in] a_inventory The object's surfaces.
 * @param[in] a_setup     The domain whose surface groups cover it (its setup).
 * @return The coverage.
 */
[[nodiscard]] EBGEOMETRY_HOST
inline PieceCoverage
coverageOf(const PossiblePiece& a_piece, const SurfaceInventory& a_inventory, const DomainSetup& a_setup)
{
  return coverageOf(a_piece, a_inventory, a_setup, std::vector<uint32_t>());
}

} // namespace EBGeometry

#endif

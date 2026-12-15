// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

/**
 * @file   EBGeometry_PointSoAImplem.hpp
 * @brief  Implementation of EBGeometry_PointSoA.hpp
 * @author Robert Marskar
 */

#ifndef EBGEOMETRY_POINTSOAIMPLEM_HPP
#define EBGEOMETRY_POINTSOAIMPLEM_HPP

// Std includes
#include <cmath>
#include <cstddef>
#include <cstdint>

#include "EBGeometry_Array.hpp"
#include "EBGeometry_Macros.hpp"
#include "EBGeometry_Math.hpp"
#include "EBGeometry_PointSoA.hpp"

namespace EBGeometry {

template <class T, size_t W>
EBGEOMETRY_HOST
void
PointSoAT<T, W>::pack(const Vec3T<T>* a_positions, uint32_t a_count) noexcept
{
  EBGEOMETRY_REQUIRE(a_positions != nullptr, "PointSoAT::pack: the position array must not be null");
  EBGEOMETRY_REQUIRE(a_count >= 1U && a_count <= W,
                     "PointSoAT::pack: the point count must be between 1 and %zu (%u)",
                     W,
                     unsigned(a_count));

  // The distance kernels assume finite stored coordinates (getDistances2() only checks the query
  // point). Catch a non-finite input here, at the point where it enters the SoA, rather than as a
  // silent NaN surfacing in a later query.
  for (uint32_t i = 0; i < a_count; i++) {
    const Vec3T<T>& p = a_positions[i];

    EBGEOMETRY_REQUIRE(std::isfinite(p[0]) && std::isfinite(p[1]) && std::isfinite(p[2]),
                       "PointSoAT::pack: point %u of %u has a non-finite coordinate (%g, %g, %g)",
                       unsigned(i),
                       unsigned(a_count),
                       double(p[0]),
                       double(p[1]),
                       double(p[2]));
  }

  this->packUnchecked(a_positions, a_count);
}

template <class T, size_t W>
EBGEOMETRY_HOST_DEVICE
void
PointSoAT<T, W>::packUnchecked(const Vec3T<T>* a_positions, uint32_t a_count) noexcept
{
  EBGEOMETRY_EXPECT(a_positions != nullptr);
  EBGEOMETRY_EXPECT(a_count >= 1U && a_count <= W);

  m_validCount = a_count;

  // Lanes count..W-1 repeat the last real point; the last index is clamped at 0, as in PointAoSoA::packIds().
  const uint32_t last = (a_count > 0U) ? a_count - 1U : 0U;

  for (uint32_t j = 0; j < W; j++) {
    const uint32_t src = Math::min(j, last);

    const auto& pos = a_positions[src];

    EBGEOMETRY_EXPECT(std::isfinite(pos[0]) && std::isfinite(pos[1]) && std::isfinite(pos[2]));

    m_x[j] = pos[0];
    m_y[j] = pos[1];
    m_z[j] = pos[2];
  }
}

template <class T, size_t W>
EBGEOMETRY_HOST_DEVICE
Array<T, W>
PointSoAT<T, W>::getDistances2(const Vec3T<T>& a_point) const noexcept
{
  // Only m_x carries an explicit alignas in the class declaration: since each array's size (a
  // multiple of W elements) is itself a multiple of the required alignment, m_y and m_z inherit
  // SIMD-safe alignment for free from sequential, padding-free layout. Pinned here (offsetof
  // requires a complete type) so a future reordering/insertion fails to compile instead of
  // segfaulting on a misaligned SIMD load -- mirrors TriangleSoAT::signedDistancesSIMD()'s same checks.
  using SoA = PointSoAT<T, W>;

  static_assert(offsetof(SoA, m_y) % (W * sizeof(T)) == 0, "m_y is not SIMD-aligned");
  static_assert(offsetof(SoA, m_z) % (W * sizeof(T)) == 0, "m_z is not SIMD-aligned");

  EBGEOMETRY_EXPECT(std::isfinite(a_point[0]));
  EBGEOMETRY_EXPECT(std::isfinite(a_point[1]));
  EBGEOMETRY_EXPECT(std::isfinite(a_point[2]));
  EBGEOMETRY_EXPECT(m_validCount >= 1U);
  EBGEOMETRY_EXPECT(m_validCount <= W);

  // Unlike TriangleSoAT::signedDistance(), there is no inside/outside feature classification here
  // -- every branch below is just "squared distance to W points, computed simultaneously, then
  // stored per-lane." The horizontal reductions (min/max) live in the small wrappers below, so this
  // one kernel serves all of them and getDistances2() alike.
  // Every SIMD block is guarded on the compilation pass as well as on the ISA: clang's HIP (and
  // nvcc's) device pass sees the host's ISA macros, but the intrinsics are host-only. Device code
  // takes the scalar path below. See BVH::QueryDetail::pointDistances2().
#if defined(__AVX512F__) && !defined(EBGEOMETRY_DEVICE_COMPILE)
  if constexpr (W == 16 && std::is_same_v<T, float>) {
    static_assert(alignof(SoA) == W * sizeof(T),
                  "PointSoAT alignment mismatch: _mm512_load_ps requires 64-byte alignment");

    const __m512 px = _mm512_set1_ps(a_point[0]);
    const __m512 py = _mm512_set1_ps(a_point[1]);
    const __m512 pz = _mm512_set1_ps(a_point[2]);

    const __m512 dx = _mm512_sub_ps(px, _mm512_load_ps(m_x));
    const __m512 dy = _mm512_sub_ps(py, _mm512_load_ps(m_y));
    const __m512 dz = _mm512_sub_ps(pz, _mm512_load_ps(m_z));

    const __m512 d2 = _mm512_add_ps(_mm512_add_ps(_mm512_mul_ps(dx, dx), _mm512_mul_ps(dy, dy)), _mm512_mul_ps(dz, dz));

    Array<T, W> distances;
    _mm512_storeu_ps(distances.data(), d2);

    return distances;
  }
  if constexpr (W == 8 && std::is_same_v<T, double>) {
    static_assert(alignof(SoA) == W * sizeof(T),
                  "PointSoAT alignment mismatch: _mm512_load_pd requires 64-byte alignment");

    const __m512d px = _mm512_set1_pd(a_point[0]);
    const __m512d py = _mm512_set1_pd(a_point[1]);
    const __m512d pz = _mm512_set1_pd(a_point[2]);

    const __m512d dx = _mm512_sub_pd(px, _mm512_load_pd(m_x));
    const __m512d dy = _mm512_sub_pd(py, _mm512_load_pd(m_y));
    const __m512d dz = _mm512_sub_pd(pz, _mm512_load_pd(m_z));

    const __m512d d2 =
      _mm512_add_pd(_mm512_add_pd(_mm512_mul_pd(dx, dx), _mm512_mul_pd(dy, dy)), _mm512_mul_pd(dz, dz));

    Array<T, W> distances;
    _mm512_storeu_pd(distances.data(), d2);

    return distances;
  }
#endif
#if defined(EBGEOMETRY_SIMD_SSE41) && !defined(EBGEOMETRY_DEVICE_COMPILE)
  if constexpr (W == 4 && std::is_same_v<T, float>) {
    static_assert(alignof(SoA) == W * sizeof(T),
                  "PointSoAT alignment mismatch: _mm_load_ps requires 16-byte alignment");

    const __m128 px = _mm_set1_ps(a_point[0]);
    const __m128 py = _mm_set1_ps(a_point[1]);
    const __m128 pz = _mm_set1_ps(a_point[2]);

    const __m128 dx = _mm_sub_ps(px, _mm_load_ps(m_x));
    const __m128 dy = _mm_sub_ps(py, _mm_load_ps(m_y));
    const __m128 dz = _mm_sub_ps(pz, _mm_load_ps(m_z));

    const __m128 d2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(dx, dx), _mm_mul_ps(dy, dy)), _mm_mul_ps(dz, dz));

    Array<T, W> distances;
    _mm_storeu_ps(distances.data(), d2);

    return distances;
  }
#endif
#if defined(__AVX__) && !defined(EBGEOMETRY_DEVICE_COMPILE)
  if constexpr (W == 8 && std::is_same_v<T, float>) {
    static_assert(alignof(SoA) == W * sizeof(T),
                  "PointSoAT alignment mismatch: _mm256_load_ps requires 32-byte alignment");

    const __m256 px = _mm256_set1_ps(a_point[0]);
    const __m256 py = _mm256_set1_ps(a_point[1]);
    const __m256 pz = _mm256_set1_ps(a_point[2]);

    const __m256 dx = _mm256_sub_ps(px, _mm256_load_ps(m_x));
    const __m256 dy = _mm256_sub_ps(py, _mm256_load_ps(m_y));
    const __m256 dz = _mm256_sub_ps(pz, _mm256_load_ps(m_z));

    const __m256 d2 = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(dx, dx), _mm256_mul_ps(dy, dy)), _mm256_mul_ps(dz, dz));

    Array<T, W> distances;
    _mm256_storeu_ps(distances.data(), d2);

    return distances;
  }
  if constexpr (W == 4 && std::is_same_v<T, double>) {
    static_assert(alignof(SoA) == W * sizeof(T),
                  "PointSoAT alignment mismatch: _mm256_load_pd requires 32-byte alignment");

    const __m256d px = _mm256_set1_pd(a_point[0]);
    const __m256d py = _mm256_set1_pd(a_point[1]);
    const __m256d pz = _mm256_set1_pd(a_point[2]);

    const __m256d dx = _mm256_sub_pd(px, _mm256_load_pd(m_x));
    const __m256d dy = _mm256_sub_pd(py, _mm256_load_pd(m_y));
    const __m256d dz = _mm256_sub_pd(pz, _mm256_load_pd(m_z));

    const __m256d d2 =
      _mm256_add_pd(_mm256_add_pd(_mm256_mul_pd(dx, dx), _mm256_mul_pd(dy, dy)), _mm256_mul_pd(dz, dz));

    Array<T, W> distances;
    _mm256_storeu_pd(distances.data(), d2);

    return distances;
  }
  if constexpr (W == 8 && std::is_same_v<T, double>) {
    static_assert(alignof(SoA) == W * sizeof(T),
                  "PointSoAT alignment mismatch: _mm256_load_pd requires 32-byte alignment");

    // AVX has no 512-bit registers, so W=8 doubles is handled as two independent 256-bit (4-wide)
    // passes -- "lo" (lanes 0-3) and "hi" (lanes 4-7) -- run in parallel.
    const __m256d px = _mm256_set1_pd(a_point[0]);
    const __m256d py = _mm256_set1_pd(a_point[1]);
    const __m256d pz = _mm256_set1_pd(a_point[2]);

    const __m256d dx_lo = _mm256_sub_pd(px, _mm256_load_pd(m_x));
    const __m256d dx_hi = _mm256_sub_pd(px, _mm256_load_pd(m_x + 4));
    const __m256d dy_lo = _mm256_sub_pd(py, _mm256_load_pd(m_y));
    const __m256d dy_hi = _mm256_sub_pd(py, _mm256_load_pd(m_y + 4));
    const __m256d dz_lo = _mm256_sub_pd(pz, _mm256_load_pd(m_z));
    const __m256d dz_hi = _mm256_sub_pd(pz, _mm256_load_pd(m_z + 4));

    const __m256d d2_lo = _mm256_add_pd(_mm256_add_pd(_mm256_mul_pd(dx_lo, dx_lo), _mm256_mul_pd(dy_lo, dy_lo)),
                                        _mm256_mul_pd(dz_lo, dz_lo));
    const __m256d d2_hi = _mm256_add_pd(_mm256_add_pd(_mm256_mul_pd(dx_hi, dx_hi), _mm256_mul_pd(dy_hi, dy_hi)),
                                        _mm256_mul_pd(dz_hi, dz_hi));

    Array<T, W> distances;
    _mm256_storeu_pd(distances.data(), d2_lo);
    _mm256_storeu_pd(distances.data() + 4, d2_hi);

    return distances;
  }
#endif
#if defined(EBGEOMETRY_SIMD_NEON)
  // NEON: four floats in one register, or four doubles as two 2-wide passes. GCC may contract these
  // intrinsics into fused multiply-adds, as it may the scalar loop below.
  if constexpr (W == 4 && std::is_same_v<T, float>) {
    const float32x4_t dx = vsubq_f32(vdupq_n_f32(a_point[0]), vld1q_f32(m_x));
    const float32x4_t dy = vsubq_f32(vdupq_n_f32(a_point[1]), vld1q_f32(m_y));
    const float32x4_t dz = vsubq_f32(vdupq_n_f32(a_point[2]), vld1q_f32(m_z));

    const float32x4_t d2 = vaddq_f32(vaddq_f32(vmulq_f32(dx, dx), vmulq_f32(dy, dy)), vmulq_f32(dz, dz));

    Array<T, W> distances;
    vst1q_f32(distances.data(), d2);

    return distances;
  }
  if constexpr (W == 4 && std::is_same_v<T, double>) {
    const float64x2_t px = vdupq_n_f64(a_point[0]);
    const float64x2_t py = vdupq_n_f64(a_point[1]);
    const float64x2_t pz = vdupq_n_f64(a_point[2]);

    Array<T, W> distances;

    for (size_t half = 0; half < W; half += 2) {
      const float64x2_t dx = vsubq_f64(px, vld1q_f64(m_x + half));
      const float64x2_t dy = vsubq_f64(py, vld1q_f64(m_y + half));
      const float64x2_t dz = vsubq_f64(pz, vld1q_f64(m_z + half));

      vst1q_f64(distances.data() + half, vaddq_f64(vaddq_f64(vmulq_f64(dx, dx), vmulq_f64(dy, dy)), vmulq_f64(dz, dz)));
    }

    return distances;
  }
#endif

  // Scalar fallback for every (T, W) combination not covered above. Computes all W lanes; padded
  // lanes hold the last real position (see pack()), so their squared distance is a valid duplicate.
  Array<T, W> distances;

  for (uint32_t j = 0; j < W; j++) {
    const T dx = a_point[0] - m_x[j];
    const T dy = a_point[1] - m_y[j];
    const T dz = a_point[2] - m_z[j];

    distances[j] = dx * dx + dy * dy + dz * dz;
  }

  return distances;
}

template <class T, size_t W>
EBGEOMETRY_HOST_DEVICE
Array<T, W>
PointSoAT<T, W>::getDistances(const Vec3T<T>& a_point) const noexcept
{
  Array<T, W> distances = this->getDistances2(a_point);

  for (size_t j = 0; j < W; j++) {
    distances[j] = std::sqrt(distances[j]);
  }

  return distances;
}

template <class T, size_t W>
EBGEOMETRY_HOST_DEVICE
T
PointSoAT<T, W>::getMinimumDistance2(const Vec3T<T>& a_point) const noexcept
{
  const Array<T, W> distances = this->getDistances2(a_point);

  T best2 = Math::Limits<T>::max();

  for (uint32_t i = 0; i < m_validCount; i++) {
    best2 = (distances[i] < best2) ? distances[i] : best2;
  }

  return best2;
}

template <class T, size_t W>
EBGEOMETRY_HOST_DEVICE
T
PointSoAT<T, W>::getMinimumDistance(const Vec3T<T>& a_point) const noexcept
{
  return std::sqrt(this->getMinimumDistance2(a_point));
}

template <class T, size_t W>
EBGEOMETRY_HOST_DEVICE
T
PointSoAT<T, W>::getMaximumDistance2(const Vec3T<T>& a_point) const noexcept
{
  const Array<T, W> distances = this->getDistances2(a_point);

  T best2 = Math::Limits<T>::lowest();

  for (uint32_t i = 0; i < m_validCount; i++) {
    best2 = (distances[i] > best2) ? distances[i] : best2;
  }

  return best2;
}

template <class T, size_t W>
EBGEOMETRY_HOST_DEVICE
T
PointSoAT<T, W>::getMaximumDistance(const Vec3T<T>& a_point) const noexcept
{
  return std::sqrt(this->getMaximumDistance2(a_point));
}

template <class T, size_t W>
template <class BV>
EBGEOMETRY_HOST_DEVICE
BV
PointSoAT<T, W>::computeBoundingVolume() const noexcept
{
  EBGEOMETRY_EXPECT(m_validCount >= 1U);
  EBGEOMETRY_EXPECT(m_validCount <= W);

  // Zeroed, since only the first m_validCount entries are set, and the compiler cannot see that BV
  // reads no others.
  Vec3T<T> positions[W]{};

  for (uint32_t j = 0; j < m_validCount; j++) {
    positions[j] = Vec3T<T>(m_x[j], m_y[j], m_z[j]);
  }

  return BV(positions, m_validCount);
}

} // namespace EBGeometry

#endif

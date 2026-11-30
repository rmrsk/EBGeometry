// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// Performance cases for the renderer's section plane: one whole frame of an assembly of 48 regions shown as a view of
// regions (RegionView), cut by the section plane with its contours and fill, with shadows and ambient occlusion, in
// float and double. A host build renders the frame on one thread (Renderer::render()); a CUDA or HIP build shades its
// pixels as a host/device pair, in the row order a device render launches them. The frame without a section plane is
// the Render probe's. See ../README.md and PerformanceTesting.rst.

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include <EBGeometry.hpp>

#include "../Common/PerfHarness.hpp"

namespace {

// The assembly: a grid of Side x Side x Layers blocks, every other one a ball overlapping its neighbors.
constexpr std::size_t Side   = 4;
constexpr std::size_t Layers = 3;

constexpr double        Tolerance = 1e-4;
constexpr std::uint32_t MaxSteps  = 512;

constexpr std::size_t HostSide      = 192;
constexpr std::size_t PairSide      = 512;
constexpr std::size_t SmokeSide     = 16;
constexpr std::size_t FrameSampling = 1;
constexpr std::size_t FrameThreads  = 1;

template <class T>
using Vec3 = EBGeometry::Vec3T<T>;

template <class T>
using View = EBGeometry::RegionView<EBGeometry::Tape<T>>;

// The assembly's regions, in priority order.
template <class T>
EBGeometry::Expr<T>
assembly()
{
  std::vector<EBGeometry::Expr<T>> parts;

  for (std::size_t i = 0; i < Side; i++) {
    for (std::size_t j = 0; j < Layers; j++) {
      for (std::size_t k = 0; k < Side; k++) {
        const Vec3<T> center{T(i), T(j), T(k)};

        if ((i + j + k) % 2 == 0) {
          parts.emplace_back(
            EBGeometry::BoxSDF<T>(center - T(0.45) * Vec3<T>::ones(), center + T(0.45) * Vec3<T>::ones()));
        }
        else {
          parts.emplace_back(EBGeometry::SphereSDF<T>(center, T(0.6)));
        }
      }
    }
  }

  return EBGeometry::Overlay(parts);
}

// The renderer's settings for a frame of a_side x a_side pixels, cut by a plane through the assembly's middle. The plane
// passes just off the point midway between blocks: through it exactly, a block's edge casts its shadow along a row of
// pixels, and a float shadow ray grazing that edge is blocked on one side and not on the other.
template <class T>
EBGeometry::Render::Settings<T>
frameSettings(std::size_t a_side)
{
  EBGeometry::Render::Settings<T> settings;

  const Vec3<T> normal(T(1), T(0.2), T(0.1));

  settings.m_width            = static_cast<std::uint32_t>(a_side);
  settings.m_height           = settings.m_width;
  settings.m_supersampling    = FrameSampling;
  settings.m_threads          = FrameThreads;
  settings.m_rays.m_tolerance = T(Tolerance);
  settings.m_rays.m_maxSteps  = MaxSteps;
  settings.m_section          = true;
  settings.m_sectionPoint     = Vec3<T>(T(1.52), T(1), T(1.5));
  settings.m_sectionNormal    = normal / normal.length();

  return settings;
}

void
frameParams(Perf::Case& c, std::size_t a_side)
{
  c.param("side", a_side);
  c.param("regions", Side * Side * Layers);
  c.param("supersampling", FrameSampling);
  c.param("maxSteps", MaxSteps);
  c.param("toleranceE6", static_cast<std::size_t>(Tolerance * 1e6));
}

// A pixel as a number, for the checksum and the host/device comparison: its red, green and blue channels, each in
// [0, 1], in one value.
template <class T>
EBGEOMETRY_HOST_DEVICE
T
pixelValue(std::uint32_t a_rgba)
{
  const T r = T((a_rgba >> 24) & 0xFFU);
  const T g = T((a_rgba >> 16) & 0xFFU);
  const T b = T((a_rgba >> 8) & 0xFFU);

  return (r * T(65536) + g * T(256) + b) / T(16777215);
}

// The renderer's pixel functor, returning the pixel as a number.
template <class T, class S>
struct Pixel
{
  EBGeometry::Render::PixelQuery<T, S> m_query;

  EBGEOMETRY_HOST_DEVICE
  T
  operator()(const std::uint32_t& a_index) const noexcept
  {
    return pixelValue<T>(m_query(a_index).m_rgba);
  }
};

// Whether a host and a device pixel agree: every channel within a tenth of its range. A ray that grazes an edge can
// hit on one side and miss on the other, and then they differ.
template <class T>
std::pair<double, bool>
agreePixel(T a_host, T a_device)
{
  const auto channels = [](T a_value) {
    const auto v = static_cast<std::uint32_t>(std::lround(static_cast<double>(a_value) * 16777215.0));

    return std::array<int, 3>{int((v >> 16) & 0xFFU), int((v >> 8) & 0xFFU), int(v & 0xFFU)};
  };

  const auto h = channels(a_host);
  const auto d = channels(a_device);

  int worst = 0;

  for (std::size_t i = 0; i < 3; i++) {
    worst = std::max(worst, std::abs(h[i] - d[i]));
  }

  return {double(worst) / 255.0, worst > 25};
}

template <class T>
void
addPrecision(Perf::Suite& a_suite)
{
  const std::string prec = Perf::precisionName<T>();

  a_suite.add(Perf::caseName({"RenderSection", "assembly", "frame-section", prec, "host"}), [=](Perf::Case& c) {
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());

    const EBGeometry::Tape<T> tape(pool, assembly<T>());
    const View<T>             view(tape);
    const std::size_t         side = c.size(HostSide, SmokeSide);

    const EBGeometry::Render::Renderer<T> renderer(frameSettings<T>(side));

    const auto camera = EBGeometry::Render::Camera<T>::fit(view.computeBoundingVolume());

    EBGeometry::Render::Image image;

    c.measure([&] { (void)renderer.render(view, camera, image); });

    // Every pixel enters the checksum.
    std::vector<T> pixels;

    pixels.reserve(image.m_pixels.size());

    for (const std::uint32_t rgba : image.m_pixels) {
      pixels.push_back(pixelValue<T>(rgba));
    }

    c.checksum(Perf::checksumOf(pixels));
    c.poolBytes(pool.usedBytes());
    c.param("threads", FrameThreads);
    frameParams(c, side);
  });

  a_suite.add(Perf::caseName({"RenderSection", "assembly", "frame-section", prec, "hostdevice"}), [=](Perf::Case& c) {
    EBGeometry::Pool pool(EBGeometry::hostMemoryResource());

    const EBGeometry::Tape<T> tape(pool, assembly<T>());
    const View<T>             view(tape);
    const std::size_t         side     = c.size(PairSide, SmokeSide);
    const auto                settings = frameSettings<T>(side);

    const auto camera = EBGeometry::Render::Camera<T>::fit(view.computeBoundingVolume());

    std::vector<std::uint32_t> indices(side * side);

    for (std::size_t i = 0; i < indices.size(); i++) {
      indices[i] = static_cast<std::uint32_t>(i);
    }

    const auto out = Perf::measureHostAndDevice<T>(
      c,
      pool,
      indices,
      [&](const EBGeometry::Pool& a_pool) {
        return Pixel<T, View<T>>{
          EBGeometry::Render::PixelQuery<T, View<T>>{view.rebasedView(a_pool), camera, settings}};
      },
      agreePixel<T>);

    c.checksum(Perf::checksumOf(out));
    frameParams(c, side);
  });
}

} // namespace

int
main(int argc, char** argv)
{
  Perf::Suite suite(argc, argv, "RenderSection");

  addPrecision<float>(suite);
  addPrecision<double>(suite);

  return suite.run();
}

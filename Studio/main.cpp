// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
// SPDX-License-Identifier: BSD-3-Clause

// ebgstudio: check, print, list the params of, render and view a .ebg model (a file, and the files it includes). The language is the library's (Source/EBGeometry_Language.hpp); this program is its command line.

#include "Document.hpp"
#include "EBGeometry.hpp"
#include "Source/EBGeometry_Language.hpp"
#include "Source/EBGeometry_LanguageEdit.hpp"
#include "Writer.hpp"

#ifdef EBGEOMETRY_VIEWER_SDL2
#include "Window.hpp"
#endif

// A CUDA build compiles the render kernels in Kernels.cpp, one translation unit each, and none of them here (see
// Kernels.hpp); the GNUmakefile and CMakeLists.txt define EBGEOMETRY_STUDIO_SPLIT_KERNELS for it. A kernel declared
// here that the build does not use (the window's, without the window) is neither compiled nor needed.
#if defined(EBGEOMETRY_STUDIO_SPLIT_KERNELS)
#include "Kernels.hpp"

EBGEOMETRY_STUDIO_KERNEL_DIRECTIVE(extern, StudioKernels::Kernel0)
EBGEOMETRY_STUDIO_KERNEL_DIRECTIVE(extern, StudioKernels::Kernel1)
EBGEOMETRY_STUDIO_KERNEL_DIRECTIVE(extern, StudioKernels::Kernel2)
EBGEOMETRY_STUDIO_KERNEL_DIRECTIVE(extern, StudioKernels::Kernel3)
EBGEOMETRY_STUDIO_KERNEL_DIRECTIVE(extern, StudioKernels::Kernel4)
EBGEOMETRY_STUDIO_KERNEL_DIRECTIVE(extern, StudioKernels::Kernel5)
#endif

#include <algorithm>
#include <array>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>

namespace {

// The precision models are built in: float unless the build says otherwise (EBGEOMETRY_STUDIO_PRECISION=double), in
// every build, CPU or GPU, so that a model is seen in one precision whatever the build, and the pre-built packages and
// a source build agree. double is for a model whose features are too small for float at their coordinates; which
// precision renders faster depends on the machine.
#ifndef EBGEOMETRY_STUDIO_PRECISION
#define EBGEOMETRY_STUDIO_PRECISION float
#endif

using T = EBGEOMETRY_STUDIO_PRECISION;

using namespace EBGeometry;

// The model's tape: it welds regions closer than the model's interface tolerance (TapeFeature::Weld). The same type as
// StudioKernels::Object, which a split build's kernels are compiled for.
using StudioTape = Tape<T, TapeFeature::Weld>;

#if defined(EBGEOMETRY_STUDIO_SPLIT_KERNELS)
static_assert(std::is_same_v<StudioTape, StudioKernels::Object>, "ebgstudio: its tape is the one its kernels are for");
#endif

const char* const usage =
  R"(usage: ebgstudio [MODEL] [options]           open the model in the viewer (without one, the
                                                   window opens empty: File > New or Open)
       ebgstudio <command> MODEL [options]

MODEL is a .ebg file, read with the files it includes (a setup file that includes its model.ebg, say).

commands:
  check   MODEL [--domain NAME]... [--all-domains] [--inventory] [--components H]
                                                   read the model and report every error and warning; with
                                                   --domain, check that the domain is complete (--all-domains:
                                                   every domain the model has, and what each domain's own
                                                   object keeps); with --components, also find the connected
                                                   components of each domain's subdomains and excluded regions
                                                   at resolution H, warn of a subdomain in several and of an
                                                   enclosed cavity, and list them all; with --inventory, list
                                                   every name the model offers. Exits 1 on an error or an
                                                   incomplete domain.
  print   MODEL [-o FILE] [--flatten]              the model in canonical form (the first file; --flatten
                                                   resolves the includes and the setup file into one text)
  params  MODEL [--json]                           the params, with their values and where they are written
  render  MODEL -o FILE [--size W H]               one frame, as the viewer opens, written as a PPM image (on
                                                   the GPU in a GPU build)
  view    MODEL [--explode F]                      the viewer (as ebgstudio MODEL); --explode opens it with
                                                   the regions moved apart by F (Ctrl + E in the window)

options of every command:
  -D NAME=VALUE                                    a value for a param, written as in a file
)";

// The command line, split.
struct Options
{
  std::string              m_command;
  std::string              m_model;
  std::string              m_output;
  std::vector<std::string> m_domains;
  Language::Overrides      m_overrides;
  bool                     m_inventory  = false;
  bool                     m_allDomains = false;
  bool                     m_flatten    = false;
  bool                     m_json       = false;
  double                   m_components = 0.0;
  uint32_t                 m_width      = 960;
  uint32_t                 m_height     = 960;
  double                   m_explode    = 0.0;
};

// Stop with a message and the usage.
[[noreturn]] void
fail(const std::string& a_message)
{
  std::cerr << "ebgstudio: " << a_message << "\n\n" << usage;

  std::exit(2);
}

Options
parseArguments(const int a_argc, char** a_argv)
{
  Options options;

  // No model: the window, on a new one.
  if (a_argc < 2) {
    options.m_command = "view";

    return options;
  }

  // A first word that is no command is the model, opened in the viewer.
  const std::string first = a_argv[1];
  const bool        command =
    first == "check" || first == "print" || first == "params" || first == "render" || first == "view";

  if (command && a_argc < 3) {
    fail("no model");
  }

  options.m_command = command ? first : "view";
  options.m_model   = command ? a_argv[2] : first;

  for (int i = command ? 3 : 2; i < a_argc; i++) {
    const std::string arg = a_argv[i];

    const auto value = [&]() -> std::string {
      if (i + 1 >= a_argc) {
        fail(arg + " needs a value");
      }

      return a_argv[++i];
    };

    if (arg == "-D" || (arg.rfind("-D", 0) == 0 && arg.size() > 2)) {
      const std::string assignment = arg == "-D" ? value() : arg.substr(2);
      const size_t      equals     = assignment.find('=');

      if (equals == std::string::npos || equals == 0) {
        fail("-D takes NAME=VALUE, got '" + assignment + "'");
      }

      options.m_overrides[assignment.substr(0, equals)] = assignment.substr(equals + 1);
    }
    else if (arg == "--domain") {
      options.m_domains.push_back(value());
    }
    else if (arg == "--inventory") {
      options.m_inventory = true;
    }
    else if (arg == "--components") {
      const std::string h = value();

      try {
        options.m_components = std::stod(h);
      } catch (const std::exception&) {
        fail("--components takes a resolution, got '" + h + "'");
      }

      if (!(options.m_components > 0.0)) {
        fail("--components takes a positive resolution, got '" + h + "'");
      }
    }
    else if (arg == "--all-domains") {
      options.m_allDomains = true;
    }
    else if (arg == "--flatten") {
      options.m_flatten = true;
    }
    else if (arg == "--json") {
      options.m_json = true;
    }
    else if (arg == "-o") {
      options.m_output = value();
    }
    else if (arg == "--explode") {
      const std::string text = value();

      try {
        std::size_t used = 0;

        options.m_explode = std::stod(text, &used);

        if (used != text.size() || !(options.m_explode >= 0.0 && options.m_explode <= 10.0)) {
          throw std::invalid_argument(text);
        }
      } catch (const std::exception&) {
        fail("--explode takes a factor from 0 to 10; got '" + text + "'");
      }
    }
    else if (arg == "--size") {
      const auto size = [&](const std::string& a_text) {
        try {
          const unsigned long n = std::stoul(a_text);

          if (n >= 1 && n <= 16384) {
            return static_cast<uint32_t>(n);
          }
        } catch (const std::exception&) {
        }

        fail("--size takes a width and a height in pixels, 1 to 16384; got '" + a_text + "'");
      };

      options.m_width  = size(value());
      options.m_height = size(value());
    }
    else {
      fail("unknown option '" + arg + "'");
    }
  }

  return options;
}

// A string as JSON.
std::string
json(const std::string& a_text)
{
  std::string out = "\"";

  for (const char c : a_text) {
    switch (c) {
    case '"': {
      out += "\\\"";

      break;
    }
    case '\\': {
      out += "\\\\";

      break;
    }
    case '\n': {
      out += "\\n";

      break;
    }
    default: {
      if (static_cast<unsigned char>(c) < 0x20) {
        char escaped[8];

        std::snprintf(escaped, sizeof(escaped), "\\u%04x", static_cast<unsigned>(c));

        out += escaped;
      }
      else {
        out += c;
      }

      break;
    }
    }
  }

  return out + "\"";
}

// The connected components of a domain's subdomains and of its excluded regions, listed: the components of the regions
// (one search) joined where regions of one group touch. A component is on the object's outer boundary when one of its
// regions' components reaches the box searched or touches the outside there; it is enclosed otherwise, and the regions
// around it are named.
void
printComponents(const Language::Model<T>& a_model, const std::string& a_domain, const ConnectedComponents<T>& a_regions)
{
  const Language::ModelDomain& domain = a_model.domain(a_domain);
  const DomainSetup&           setup  = domain.setup();
  const uint32_t               groups = setup.getNumSubdomains() + 1U;
  const uint32_t               num    = a_regions.getNumComponents();

  const auto groupOf = [&](const uint32_t a_component) {
    const uint32_t subdomain = setup.subdomainOf(a_regions.component(a_component).m_group);

    return subdomain == Subdomains::None ? groups - 1U : subdomain;
  };

  const auto regionName = [&](const uint32_t a_region) {
    const std::string& name = a_model.index().getRegion(a_region).m_name;

    return a_region == 0U ? std::string("outside")
           : name.empty() ? "region " + std::to_string(a_region)
                          : "'" + name + "'";
  };

  std::vector<uint32_t> parent(num);

  for (uint32_t c = 0; c < num; c++) {
    parent[c] = c;
  }

  const auto root = [&](uint32_t a_x) {
    while (parent[a_x] != a_x) {
      a_x = parent[a_x] = parent[parent[a_x]];
    }

    return a_x;
  };

  for (uint32_t c = 0; c < num; c++) {
    for (const uint32_t n : a_regions.neighbors(c)) {
      if (groupOf(c) == groupOf(n)) {
        parent[std::max(root(c), root(n))] = std::min(root(c), root(n));
      }
    }
  }

  // Each joined component: its volume, the seed of its largest part, whether it is open, and the regions around it.
  struct Joined
  {
    uint32_t                 m_group   = 0U;
    double                   m_volume  = 0.0;
    double                   m_largest = -1.0;
    Vec3T<T>                 m_seed;
    bool                     m_open = false;
    std::vector<std::string> m_around;
  };

  std::vector<Joined> joined(num);

  for (uint32_t c = 0; c < num; c++) {
    const ConnectedComponent<T>& component = a_regions.component(c);
    Joined&                      into      = joined[root(c)];

    into.m_group = groupOf(c);
    into.m_volume += double(component.m_volume);
    into.m_open = into.m_open || component.m_reachesBox;

    if (double(component.m_volume) > into.m_largest) {
      into.m_largest = double(component.m_volume);
      into.m_seed    = component.m_seed;
    }

    for (const uint32_t n : a_regions.neighbors(c)) {
      const ConnectedComponent<T>& other = a_regions.component(n);

      into.m_open = into.m_open || (other.m_group == 0U && other.m_reachesBox);

      if (root(n) != root(c)) {
        into.m_around.push_back(regionName(other.m_group));
      }
    }
  }

  // Numbers to three significant digits, as the warnings print them.
  const auto number = [](const double a_value) {
    std::ostringstream out;

    out << std::setprecision(3) << a_value;

    return out.str();
  };

  std::cout << "domain '" << domain.name() << "': connected components at resolution "
            << number(double(a_regions.resolution())) << "\n";

  for (uint32_t g = 0; g < groups; g++) {
    std::vector<const Joined*> members;

    for (uint32_t c = 0; c < num; c++) {
      if (root(c) == c && joined[c].m_group == g) {
        members.push_back(&joined[c]);
      }
    }

    std::stable_sort(members.begin(), members.end(), [](const Joined* a_x, const Joined* a_y) {
      return a_x->m_open != a_y->m_open ? a_x->m_open : a_x->m_volume > a_y->m_volume;
    });

    std::cout << "  "
              << (g + 1U == groups ? std::string("excluded regions") : "subdomain '" + domain.subdomainName(g) + "'")
              << ": " << members.size() << "\n";

    for (const Joined* member : members) {
      std::vector<std::string> around = member->m_around;

      std::sort(around.begin(), around.end());

      around.erase(std::unique(around.begin(), around.end()), around.end());

      // Coordinates within a thousandth of h of zero are written as zero.
      const auto coordinate = [&](const T a_value) {
        return number(std::abs(a_value) < T(1e-3) * a_regions.resolution() ? 0.0 : double(a_value));
      };

      std::cout << "    at (" << coordinate(member->m_seed[0]) << ", " << coordinate(member->m_seed[1]) << ", "
                << coordinate(member->m_seed[2]) << "), volume " << number(member->m_volume);

      if (member->m_open) {
        std::cout << ", on the object's outer boundary\n";
      }
      else {
        std::cout << ", enclosed by";

        for (size_t i = 0; i < around.size(); i++) {
          std::cout << (i == 0 ? " " : ", ") << around[i];
        }

        std::cout << "\n";
      }
    }
  }
}

// The pairs of the model's regions a thin layer of the outside separates (findNearGaps()): parts probably meant to
// touch, wider apart than the tape welds.
void
printNearGaps(const Language::Model<T>& a_model, const StudioTape& a_tape, const uint32_t a_resolution)
{
  if (a_tape.getNumRegions() <= 2U) {
    return;
  }

  const std::vector<NearGap<T>> gaps = findNearGaps(a_tape, 1e-3, a_resolution);

  for (const NearGap<T>& gap : gaps) {
    const Vec3T<T>& p = gap.m_point;

    std::cerr << "regions '" << a_model.index().getRegion(gap.m_region).m_name << "' and '"
              << a_model.index().getRegion(gap.m_other).m_name << "' nearly touch: gap " << gap.m_gap << " at (" << p[0]
              << ", " << p[1] << ", " << p[2] << ")\n";
  }

  if (!gaps.empty()) {
    std::cerr << "(a gap is closed only where the model asks: overlay(weld = <length>) welds the gaps narrower than "
                 "the length, in the model's units)\n";
  }
}

int
check(const Options& a_options, Pool& a_pool)
{
  const auto model = Language::read<T>(a_options.m_model, a_pool, a_options.m_overrides);

  for (const Language::Diagnostic& warning : model.warnings()) {
    std::cerr << warning.str() << "\n";
  }

  if (a_options.m_inventory) {
    std::cout << Language::inventory(model);
  }

  const StudioTape tape(a_pool, model.object(), model.tapeOptions());

  printNearGaps(model, tape, 64U);

  int status = 0;

  std::vector<std::string> domains = a_options.m_domains;

  if (a_options.m_allDomains) {
    for (uint32_t d = 0; d < model.getNumDomains(); d++) {
      if (std::find(domains.begin(), domains.end(), model.domain(d).name()) == domains.end()) {
        domains.push_back(model.domain(d).name());
      }
    }
  }

  if (a_options.m_components > 0.0 && domains.empty()) {
    fail("--components needs --domain or --all-domains: the components are those of a domain's subdomains");
  }

  if (!domains.empty()) {
    // The components are searched for when asked, and only when the object's value is a distance.
    const T    resolution = T(a_options.m_components);
    const bool components = resolution > T(0) && tape.getDistanceQuality() != DistanceQuality::NotADistance;

    std::optional<ConnectedComponents<T>> regions;

    // A search the library refuses (an unbounded object, one too long for the resolution, one reaching the cap on the
    // cells) lists nothing; the completeness check below warns of it.
    if (components) {
      try {
        const ThrowOnRequire checks;

        regions = connectedComponents(tape, ComponentOptions<T>{resolution});
      } catch (const RequireError&) {
        regions.reset();
      }
    }

    for (const std::string& domain : domains) {
      const Language::Completeness result = (resolution > T(0))
                                              ? Language::completeness(model, tape, domain, resolution)
                                              : Language::completeness(model, tape, domain);

      for (const Language::Diagnostic& finding : result.m_findings) {
        std::cerr << finding.str() << "\n";
      }

      // What the domain's own object keeps: its regions and those whose bounding boxes meet theirs.
      const auto own = model.domainObject(domain);

      std::string kept;

      for (uint32_t r = 1; r < own.neighborhood().getNumRegions(); r++) {
        kept += (kept.empty() ? "" : ", ") + model.index().getRegion(own.neighborhood().wholeRegion(r)).m_name;
      }

      std::cout << "domain '" << domain << "': " << (result.m_complete ? "complete" : "incomplete")
                << "; its own object keeps " << own.neighborhood().getNumRegions() - 1U << " of "
                << model.index().getNumRegions() - 1U << " regions (" << kept << ")\n";

      if (regions) {
        printComponents(model, domain, *regions);
      }

      status = result.m_complete ? status : 1;
    }
  }

  return status;
}

int
print(const Options& a_options, Pool& a_pool)
{
  const auto        model = Language::read<T>(a_options.m_model, a_pool, a_options.m_overrides);
  const std::string text  = Language::print(model, a_options.m_flatten);

  if (a_options.m_output.empty()) {
    std::cout << text;

    return 0;
  }

  std::ofstream out(a_options.m_output);

  out << text;
  out.close();

  if (out.fail()) {
    std::cerr << "ebgstudio: cannot write " << a_options.m_output << "\n";

    return 1;
  }

  return 0;
}

int
params(const Options& a_options, Pool& a_pool)
{
  const auto model = Language::read<T>(a_options.m_model, a_pool, a_options.m_overrides);

  if (a_options.m_json) {
    std::cout << "[";

    for (size_t i = 0; i < model.params().size(); i++) {
      const Language::Param& p = model.params()[i];

      std::cout << (i > 0 ? ",\n " : "\n ") << "{\"name\": " << json(p.m_name) << ", \"value\": " << json(p.m_value)
                << ", \"type\": " << json(p.m_type) << ", \"file\": " << json(p.m_span.m_file)
                << ", \"line\": " << p.m_span.m_line << ", \"overridden\": " << (p.m_overridden ? "true" : "false")
                << ", \"group\": " << json(p.m_group) << ", \"description\": " << json(p.m_description) << "}";
    }

    std::cout << (model.params().empty() ? "]\n" : "\n]\n");

    return 0;
  }

  // By group, in the order the groups first appear; each param with its description.
  std::vector<std::string> groups;

  for (const Language::Param& p : model.params()) {
    if (std::find(groups.begin(), groups.end(), p.m_group) == groups.end()) {
      groups.push_back(p.m_group);
    }
  }

  for (const std::string& group : groups) {
    if (!group.empty()) {
      std::cout << "# " << group << "\n";
    }

    for (const Language::Param& p : model.params()) {
      if (p.m_group == group) {
        std::cout << p.m_name << " = " << p.m_value << "  (" << p.m_type << ", " << p.m_span.m_file << ":"
                  << p.m_span.m_line << (p.m_overridden ? ", overridden" : "") << ")"
                  << (p.m_description.empty() ? "" : "  " + p.m_description) << "\n";
      }
    }
  }

  return 0;
}

// Whether a box is bounded: not empty, and with a finite diagonal (a shape unbounded along a direction, a complement or
// a plane, has the largest number there, finite itself).
bool
isBounded(const BoundingVolumes::AABBT<T>& a_box)
{
  const Vec3T<T> lo = a_box.getLowCorner();
  const Vec3T<T> hi = a_box.getHighCorner();

  return lo[0] <= hi[0] && lo[1] <= hi[1] && lo[2] <= hi[2] && std::isfinite(double((hi - lo).length()));
}

// The box the camera frames and the floor goes under, for an object unbounded along a direction: its bounded regions'
// boxes together (empty when it has none). A bounded object needs none: its own box is.
BoundingVolumes::AABBT<T>
boundedPart(const Expr<T>& a_object, const BoundingVolumes::AABBT<T>& a_whole)
{
  BoundingVolumes::AABBT<T> part;

  if (isBounded(a_whole)) {
    return part;
  }

  for (const auto& box : Render::ViewerDetail::regionBoxes(a_object)) {
    const BoundingVolumes::AABBT<T> one(box.m_lo, box.m_hi);

    if (box.m_some && isBounded(one)) {
      Vec3T<T> lo = part.getLowCorner();
      Vec3T<T> hi = part.getHighCorner();

      for (int k = 0; k < 3; k++) {
        lo[k] = std::min(lo[k], box.m_lo[k]);
        hi[k] = std::max(hi[k], box.m_hi[k]);
      }

      part = BoundingVolumes::AABBT<T>(lo, hi);
    }
  }

  return part;
}

// A camera backed off along its line of sight, its target and direction kept, until the whole of a box is in view
// (with a margin); a camera that sees it already, and a box that is not bounded (or whose diagonal overflows), leave
// it as it is. The frame is taken as at least as wide as it is tall, so the vertical field of view decides.
template <class T, class Box>
Render::Camera<T>
seeingAll(Render::Camera<T> a_camera, const Box& a_box)
{
  const Vec3T<T> lo = a_box.getLowCorner();
  const Vec3T<T> hi = a_box.getHighCorner();

  for (int k = 0; k < 3; k++) {
    if (!std::isfinite(double(lo[k])) || !std::isfinite(double(hi[k])) || lo[k] > hi[k]) {
      return a_camera;
    }
  }

  // A shape unbounded along a direction (a complement, a plane) has the largest number there, finite, but its diagonal
  // is not.
  if (!std::isfinite(double((hi - lo).length()))) {
    return a_camera;
  }

  Vec3T<T> forward = a_camera.m_target - a_camera.eye();
  const T  length  = forward.length();
  Vec3T<T> right   = cross(forward, a_camera.m_up);
  const T  wide    = right.length();
  const T  tanHalf = T(std::tan(0.5 * double(a_camera.m_fieldOfView) * 3.14159265358979323846 / 180.0));

  if (!(length > T(0)) || !(wide > T(0)) || !(tanHalf > T(0))) {
    return a_camera;
  }

  forward = forward / length;
  right   = right / wide;

  const Vec3T<T> up = cross(right, forward);

  T needed = T(0);

  for (int k = 0; k < 8; k++) {
    const Vec3T<T> corner((k & 1) != 0 ? hi[0] : lo[0], (k & 2) != 0 ? hi[1] : lo[1], (k & 4) != 0 ? hi[2] : lo[2]);
    const Vec3T<T> q       = corner - a_camera.m_target;
    const T        lateral = T(1.05) * std::max(std::abs(dot(q, right)), std::abs(dot(q, up)));

    needed = std::max(needed, a_camera.m_orthographic ? lateral / tanHalf : lateral / tanHalf - dot(q, forward));
  }

  if (std::isfinite(double(needed))) {
    a_camera.m_distance = std::max(a_camera.m_distance, needed);
  }

  return a_camera;
}

// The camera and settings a model's view block gives, over the viewer's defaults: regions colored by material, and the
// camera fitted to the shape, or to its bounded part (a_part, see boundedPart()) when it has no bounds of its own.
template <class S>
void
viewOf(const Language::Model<T>&        a_model,
       const S&                         a_shape,
       const BoundingVolumes::AABBT<T>& a_part,
       Render::Camera<T>&               a_camera,
       Render::Settings<T>&             a_settings)
{
  const Language::Properties& view = a_model.view();

  a_settings.m_colorBy            = Render::ColorBy::Primitive;
  a_settings.m_regions.m_coloring = RegionColoring::Material;

  // The floor under the shape, or under its bounded part when it has no bounds of its own (a_part, empty otherwise).
  a_settings.m_floorBox = a_part;

  // The view block's camera, or one fitted to the shape, or to its bounded part (the default camera when it has none).
  a_camera = isBounded(a_part) ? Render::Camera<T>::fit(a_part) : Render::ViewerDetail::initialCamera<T>(a_shape);

  // The camera by the eye's position (camera, target, up), or as the window prints it (target, yaw, pitch, distance);
  // not both.
  const bool angles = view.has("yaw") || view.has("pitch") || view.has("distance");

  if (view.has("camera") && angles) {
    throw Language::Error(view.find(view.has("yaw") ? "yaw" : (view.has("pitch") ? "pitch" : "distance"))->m_span,
                          "the view: give the camera as camera = (x, y, z), or as yaw, pitch and distance, not both");
  }

  if (view.has("camera")) {
    const Vec3T<T> target =
      view.vector<T>("target", (isBounded(a_part) ? a_part : a_shape.computeBoundingVolume()).getCentroid());

    a_camera = Render::Camera<T>::lookAt(view.vector<T>("camera"), target, view.vector<T>("up", Vec3T<T>(0, 1, 0)));
  }
  else {
    a_camera.m_target   = view.vector<T>("target", a_camera.m_target);
    a_camera.m_yaw      = T(view.number("yaw", double(a_camera.m_yaw)));
    a_camera.m_pitch    = T(view.number("pitch", double(a_camera.m_pitch)));
    a_camera.m_distance = T(view.number("distance", double(a_camera.m_distance)));
  }

  a_camera.m_fieldOfView  = T(view.number("field_of_view", double(a_camera.m_fieldOfView)));
  a_camera.m_orthographic = view.flag("orthographic", a_camera.m_orthographic);

  // The look of the backdrop and the floor, then a plain background over it, and the floor under the object or not.
  if (view.has("look")) {
    Render::setLook(a_settings,
                    Render::Look(view.code("look",
                                           {"sky",
                                            "dark",
                                            "gradient",
                                            "shadow_only",
                                            "light_grid",
                                            "studio",
                                            "mirror",
                                            "dark_grid",
                                            "blueprint",
                                            "light_mirror"})));
  }
  if (view.has("background")) {
    a_settings.m_backdrop   = Render::Backdrop::Plain;
    a_settings.m_background = view.vector<T>("background");
  }

  a_settings.m_floor = view.flag("floor", a_settings.m_floor);
}

#ifdef EBGEOMETRY_VIEWER_SDL2
// What only the window uses: the backdrop copied, the look named, the view block written.

// The backdrop and the floor of some settings (what a look and the view block's background set) copied into others.
void
copyBackdrop(const Render::Settings<T>& a_from, Render::Settings<T>& a_to)
{
  a_to.m_backdrop         = a_from.m_backdrop;
  a_to.m_skyHorizon       = a_from.m_skyHorizon;
  a_to.m_skyZenith        = a_from.m_skyZenith;
  a_to.m_background       = a_from.m_background;
  a_to.m_gradientFrom     = a_from.m_gradientFrom;
  a_to.m_gradientTo       = a_from.m_gradientTo;
  a_to.m_floor            = a_from.m_floor;
  a_to.m_floorStyle       = a_from.m_floorStyle;
  a_to.m_floorColor       = a_from.m_floorColor;
  a_to.m_floorCellSize    = a_from.m_floorCellSize;
  a_to.m_floorLineColor   = a_from.m_floorLineColor;
  a_to.m_floorMajorEvery  = a_from.m_floorMajorEvery;
  a_to.m_floorFade        = a_from.m_floorFade;
  a_to.m_floorReflectance = a_from.m_floorReflectance;
  a_to.m_lightSize        = a_from.m_lightSize;
}

// The look whose backdrop and floor the settings have, the floor being on or off and the plain background aside; none
// when they were changed by hand.
std::optional<Render::Look>
lookOf(const Render::Settings<T>& a_settings)
{
  for (uint8_t k = 0; k < Render::NumLooks; k++) {
    Render::Settings<T> look = a_settings;

    Render::setLook(look, Render::Look(k));

    look.m_floor      = a_settings.m_floor;
    look.m_background = a_settings.m_background;

    if (a_settings.m_backdrop == Render::Backdrop::Plain) {
      look.m_backdrop = Render::Backdrop::Plain;
    }
    if (Render::toCode(Render::Camera<T>(), look) == Render::toCode(Render::Camera<T>(), a_settings)) {
      return Render::Look(k);
    }
  }

  return std::nullopt;
}

// The current view as a view block to paste into the model: the camera as the window holds it, the background where
// it is not the default, and the model's colors as its view block gives them.
std::string
viewText(const Language::Model<T>& a_model, const Render::Camera<T>& a_camera, const Render::Settings<T>& a_settings)
{
  const auto number = [](const double a_value) {
    char text[32];

    std::snprintf(text, sizeof(text), "%.6g", a_value);

    return std::string(text);
  };
  const auto vector = [&number](const Vec3T<double>& a_v) {
    return "(" + number(a_v[0]) + ", " + number(a_v[1]) + ", " + number(a_v[2]) + ")";
  };
  const auto vectorT = [&vector](const Vec3T<T>& a_v) {
    return vector(Vec3T<double>(double(a_v[0]), double(a_v[1]), double(a_v[2])));
  };

  const Render::Camera<T>   camera;
  const Render::Settings<T> settings;

  std::string text = "view { target = " + vectorT(a_camera.m_target) + ", yaw = " + number(double(a_camera.m_yaw)) +
                     ", pitch = " + number(double(a_camera.m_pitch)) +
                     ", distance = " + number(double(a_camera.m_distance));

  if (a_camera.m_fieldOfView != camera.m_fieldOfView) {
    text += ", field_of_view = " + number(double(a_camera.m_fieldOfView));
  }
  if (a_camera.m_orthographic) {
    text += ", orthographic = true";
  }
  // The look, when it is one (a look changed by hand cannot be written), and a plain background that is not the dark
  // look's own.
  const std::optional<Render::Look> look = lookOf(a_settings);

  const bool ownBackground =
    a_settings.m_backdrop == Render::Backdrop::Plain && !(a_settings.m_background == settings.m_background);

  if (look && *look != Render::Look::Sky && !(*look == Render::Look::Dark && ownBackground)) {
    text += ", look = \"" + std::string(Render::lookName(*look)) + "\"";
  }
  if (ownBackground) {
    text += ", background = " + vectorT(a_settings.m_background);
  }
  if (!a_settings.m_floor) {
    text += ", floor = false";
  }

  const Language::Properties& view = a_model.view();

  for (const std::string& key : view.keys()) {
    const Language::Properties::Value* value = view.find(key);

    if (key.rfind("color.", 0) == 0 && value->m_type == Language::Properties::Type::Vector) {
      text += ", " + key + " = " + vector(value->m_vector);
    }
  }

  return text + " }";
}
#endif

int
render(const Options& a_options, Pool& a_pool)
{
  if (a_options.m_output.empty()) {
    fail("render needs -o FILE");
  }

  const auto model = Language::read<T>(a_options.m_model, a_pool, a_options.m_overrides);

  const StudioTape             tape(a_pool, model.object(), model.tapeOptions());
  const RegionView<StudioTape> regions(tape);

  Render::Camera<T>   camera;
  Render::Settings<T> settings;

  viewOf(model, regions, boundedPart(model.object(), tape.computeBoundingVolume()), camera, settings);

  settings.m_width  = a_options.m_width;
  settings.m_height = a_options.m_height;

  // The names' colors, as the viewer gives them.
  const RegionNames names = model.names();

  for (uint32_t i = 0; i < Render::Settings<T>::PrimitiveColors; i++) {
    Vec3T<double> color;

    if (names.colorOf(settings.m_regions.m_coloring, i, color)) {
      settings.m_primitiveColors[i] = Vec3T<T>(T(color[0]), T(color[1]), T(color[2]));
    }
    if (names.colorOf(RegionColoring::Material, i, color)) {
      settings.m_materialColors[i] = Vec3T<T>(T(color[0]), T(color[1]), T(color[2]));
    }
  }

  Render::Image image;

  // On the device in a GPU build with a GPU: the pool mirrored, the regions viewed there.
  if (GPU::enabled && GPU::deviceAvailable()) {
    a_pool.freeze();

    const Pool device = Pool::mirror(a_pool, GPU::memoryResource());

    Render::Renderer<T>(settings).renderOnDevice(regions.rebasedView(device), camera, image);
  }
  else {
    Render::Renderer<T>(settings).render(regions, camera, image);
  }

  if (!Render::writeImage(image, a_options.m_output)) {
    std::cerr << "ebgstudio: cannot write " << a_options.m_output << "\n";

    return 1;
  }

  return 0;
}

#ifdef EBGEOMETRY_VIEWER_SDL2
// Files and their modification times.
using Stamps = std::vector<std::pair<std::string, std::filesystem::file_time_type>>;

// Each file's modification time now (the earliest time for a file that does not exist).
Stamps
stampsOf(const std::vector<std::string>& a_files)
{
  Stamps stamps;

  for (const std::string& file : a_files) {
    std::error_code ec;

    stamps.emplace_back(file, std::filesystem::last_write_time(file, ec));
  }

  return stamps;
}

// The files a reload watches: the given ones, the model's file, and every file their texts include, resolved as the
// language does. The reader reports none of the
// files of a model that fails, so a file a failing version includes first (one not written yet, or with an error) is
// found here, and fixing or making it reloads.
std::vector<std::string>
watched(const std::string& a_model, std::vector<std::string> a_files)
{
  namespace fs = std::filesystem;

  std::vector<std::string> texts{a_model};

  // The texts grow as their includes are found; only these are parsed (a mesh among a_files is not).
  for (size_t i = 0; i < texts.size(); i++) {
    const auto text = Studio::readFile(texts[i]);

    if (!text.has_value()) {
      continue;
    }

    try {
      for (const Language::Syntax::Statement& s : Language::Syntax::parse(*text, texts[i]).m_statements) {
        const std::string path = (fs::path(texts[i]).parent_path() / s.m_name).string();

        if (s.m_kind == Language::Syntax::StatementKind::Include &&
            std::find(texts.begin(), texts.end(), path) == texts.end()) {
          texts.push_back(path);
        }
      }
    } catch (const Language::Error&) {
    }
  }

  for (const std::string& file : texts) {
    if (std::find(a_files.begin(), a_files.end(), file) == a_files.end()) {
      a_files.push_back(file);
    }
  }

  return a_files;
}

// What the window shows of a model: its object; for an empty model, a shape with no surface (two spheres apart, met
// with each other), since the viewer, the tape and the view of regions need one.
Expr<T>
shownObject(const Language::Model<T>& a_model)
{
  if (a_model.hasObject()) {
    return a_model.object();
  }

  return Intersection(SphereSDF<T>(Vec3T<T>(T(-0.6), T(0), T(0)), T(0.5)),
                      SphereSDF<T>(Vec3T<T>(T(0.6), T(0), T(0)), T(0.5)));
}

// A model read, with what the viewer shows of it: everything lives in the model's own pool.
// How the object holds its bodies: a union written in the object statement (its operands), an overlay (its regions),
// or none (the object, any other expression, is one body); with the object statement and its file.
enum class SceneKind
{
  Empty,
  Union,
  Overlay,
  One
};

struct Scene
{
  SceneKind                          m_kind      = SceneKind::Empty;
  const Language::Syntax::File*      m_file      = nullptr;
  const Language::Syntax::Statement* m_statement = nullptr;
};

Scene
sceneOf(const Language::Model<T>& a_model)
{
  using NK = Language::Syntax::NodeKind;

  Scene scene;

  if (!a_model.hasObject()) {
    return scene;
  }

  for (const Language::Syntax::File& f : a_model.sources()) {
    for (const Language::Syntax::Statement& statement : f.m_statements) {
      if (statement.m_kind != Language::Syntax::StatementKind::Object || scene.m_statement != nullptr) {
        continue;
      }

      const Language::Syntax::Node& expr = statement.m_expr;

      bool keyed = false;

      for (const std::string& key : expr.m_keys) {
        keyed = keyed || !key.empty();
      }

      scene.m_file      = &f;
      scene.m_statement = &statement;
      scene.m_kind      = expr.m_kind == NK::Overlay                                      ? SceneKind::Overlay
                          : (expr.m_kind == NK::Call && expr.m_text == "union" && !keyed) ? SceneKind::Union
                                                                                          : SceneKind::One;
    }
  }

  return scene;
}

// The edits adding a value to the scene as a body: an operand of the object's union, a region of its overlay, or, for an
// object of one body, the object made a union of it and the value. Nothing, with the reason, when it cannot be.
std::vector<Language::TextEdit>
toScene(const Language::Model<T>& a_model, const std::string& a_name, std::string& a_refusal)
{
  const Scene scene = sceneOf(a_model);

  switch (scene.m_kind) {
  case SceneKind::Union: {
    const Language::EditResult result = Language::combine(a_model, {0}, {a_name}, "union", "", {});

    a_refusal = result.m_refusal;

    return result.m_edits;
  }
  case SceneKind::Overlay: {
    const Language::Syntax::Node& overlay = scene.m_statement->m_expr;

    for (const Language::Syntax::Node& region : overlay.m_children) {
      if (region.m_text == a_name) {
        a_refusal = "the object has a region named " + a_name + " already";

        return {};
      }
    }

    if (overlay.m_children.empty()) {
      a_refusal = "the object's overlay has no region to put it after";

      return {};
    }

    const Language::Syntax::Node& last   = overlay.m_children.back();
    const uint32_t                column = last.m_span.m_column > 0 ? last.m_span.m_column - 1 : 2;

    return {Language::TextEdit{scene.m_file->m_name,
                               last.m_span.m_end,
                               last.m_span.m_end,
                               "\n" + std::string(column, ' ') + "region " + a_name + " = " + a_name}};
  }
  case SceneKind::One: {
    const Language::Span& expr = scene.m_statement->m_expr.m_span;
    const std::string     text = scene.m_file->m_text.substr(expr.m_begin, expr.m_end - expr.m_begin);

    return {Language::TextEdit{scene.m_file->m_name, expr.m_begin, expr.m_end, "union(" + text + ", " + a_name + ")"}};
  }
  case SceneKind::Empty:
  default: {
    a_refusal = "the model has no object";

    return {};
  }
  }
}

// A subdomain's or a surface group's properties, each value as its text writes it: those written in a span (the owner's
// line) are its own, the others (a subdomain's regions' materials') inherited.
Studio::PropertyOwner
ownerOf(const Language::Model<T>&   a_model,
        const std::string&          a_name,
        const Language::Properties& a_properties,
        const Language::Span&       a_line)
{
  Studio::PropertyOwner owner;

  owner.m_name = a_name;

  for (const std::string& key : a_properties.keys()) {
    const Language::Properties::Value* value = a_properties.find(key);

    if (value == nullptr) {
      continue;
    }

    const Language::Span& at = value->m_span;

    std::string written;

    for (const Language::Syntax::File& f : a_model.sources()) {
      if (f.m_name == at.m_file && at.m_end <= f.m_text.size() && at.m_begin <= at.m_end) {
        written = f.m_text.substr(at.m_begin, at.m_end - at.m_begin);
      }
    }

    const bool own = at.m_file == a_line.m_file && at.m_begin >= a_line.m_begin && at.m_end <= a_line.m_end;

    (own ? owner.m_own : owner.m_inherited).emplace_back(key, written);
  }

  return owner;
}

// What the window's panes show of a model: its CSG tree (each node of its object, with the names its text gives it and
// where it is written), its files, its number of regions and its params.
Studio::ModelPanes
panesOf(const Language::Model<T>& a_model,
        const uint32_t            a_numRegions,
        const Studio::Session&    a_session,
        const Options&            a_options)
{
  const ExprIndex<T> index(shownObject(a_model));

  Studio::ModelPanes panes;

  // An empty model has no tree and no regions.
  panes.m_tree.resize(a_model.hasObject() ? index.getNumNodes() : 0U);
  panes.m_empty      = !a_model.hasObject();
  panes.m_name       = a_session.m_document.name();
  panes.m_files      = a_model.files();
  panes.m_numRegions = a_model.hasObject() ? a_numRegions : 1U;
  panes.m_parts      = Language::unusedValues(a_model);

  // The view block's units, a string; any other value is passed over with a word.
  try {
    panes.m_units = a_model.view().string("units", "");
  } catch (const Language::Error& e) {
    std::cerr << "ebgstudio: " << e.what() << " (the rulers show no units)\n";
  }

  // The scene: whether the object's top level lists bodies; its regions and their materials; the materials declared.
  const Scene scene = sceneOf(a_model);

  panes.m_scene   = scene.m_kind == SceneKind::Union || scene.m_kind == SceneKind::Overlay;
  panes.m_overlay = scene.m_kind == SceneKind::Overlay;

  if (scene.m_kind == SceneKind::Overlay) {
    for (const Language::Syntax::Node& region : scene.m_statement->m_expr.m_children) {
      panes.m_regions.emplace_back(region.m_text, region.m_material);
    }
  }

  for (const Language::Syntax::File& f : a_model.sources()) {
    for (const Language::Syntax::Statement& statement : f.m_statements) {
      if (statement.m_kind != Language::Syntax::StatementKind::Material) {
        continue;
      }

      Studio::MaterialItem item;

      item.m_name = statement.m_name;

      for (const Language::Syntax::Property& property : statement.m_properties.m_entries) {
        const Language::Span& at = property.m_value.m_span;

        item.m_properties.emplace_back(property.m_key, f.m_text.substr(at.m_begin, at.m_end - at.m_begin));
      }

      panes.m_materials.push_back(item);
    }
  }

  // The domains: their subdomains' and surface groups' properties in words; the couplings.
  for (uint32_t d = 0; d < a_model.getNumDomains(); d++) {
    const Language::ModelDomain& domain = a_model.domain(d);
    Studio::DomainPanes          item;

    item.m_name = domain.name();

    for (uint32_t s = 0; s < domain.getNumSubdomains(); s++) {
      item.m_subdomains.push_back(
        ownerOf(a_model, domain.subdomainName(s), domain.subdomainProperties(s), domain.subdomainSpan(s)));
    }

    for (uint32_t g = 0; g < domain.getNumSurfaceGroups(); g++) {
      item.m_groups.push_back(
        ownerOf(a_model, domain.surfaceGroupName(g), domain.surfaceGroupProperties(g), domain.surfaceGroupSpan(g)));
    }

    panes.m_domains.push_back(item);
  }

  for (const Language::Coupling& coupling : a_model.couplings()) {
    const std::string kind  = coupling.m_kind == Language::Coupling::Kind::Volume ? "volume" : "surface";
    const std::string props = ownerOf(a_model, coupling.m_name, coupling.m_properties, coupling.m_span).text();

    panes.m_couplings.push_back(coupling.m_name + ": " + coupling.m_domainA + "." + coupling.m_partA + " and " +
                                coupling.m_domainB + "." + coupling.m_partB + " (" + kind + ")" +
                                (props.empty() ? "" : ", " + props));
  }

  // The document's own file first (the model reads it from memory, and lists only the files it reads from disk).
  panes.m_files.insert(panes.m_files.begin(), a_session.m_document.path());

  // The params: those written in the document's own file can be changed there, unless the command line sets them.
  for (const Language::Param& param : a_model.params()) {
    Studio::ParamItem item;

    item.m_name  = param.m_name;
    item.m_value = param.m_value;
    item.m_type  = param.m_type;
    item.m_file  = param.m_span.m_file;
    item.m_editable =
      a_session.m_document.isFile(param.m_span.m_file) && a_options.m_overrides.count(param.m_name) == 0;
    item.m_group       = param.m_group;
    item.m_description = param.m_description;

    for (const Language::Span& use : Language::usesOf(a_model, param.m_name)) {
      item.m_uses.emplace_back(use.m_file, use.m_line);
    }

    panes.m_params.push_back(item);
  }

  for (uint32_t leaf = 0; a_model.hasObject() && leaf < index.getNumLeaves(); leaf++) {
    const SurfaceLabelId label = index.getSurfaceLabel(leaf);

    panes.m_leafNodes.push_back(index.getLeafNode(leaf));
    panes.m_leafLabels.push_back(label.isNone() ? std::string() : index.getSurfaceLabelName(label));
    panes.m_leafShapes.push_back(a_model.siteIndexOfLeaf(leaf));
  }

  for (uint32_t l = 0; a_model.hasObject() && l < index.getNumSurfaceLabels(); l++) {
    panes.m_labelNames.push_back(index.getSurfaceLabelName(SurfaceLabelId(l)));
  }

  for (const Language::ShapeSite& site : a_model.shapes()) {
    Studio::ModelPanes::ShapeItem item;

    item.m_shape = site.m_shape;
    item.m_file  = std::filesystem::path(site.m_span.m_file).filename().string();
    item.m_line  = site.m_span.m_line;
    item.m_label = site.m_label;
    item.m_mesh  = !site.m_meshFile.empty();
    item.m_parts = site.m_parts;

    for (size_t p = 0; p < site.m_parts.size(); p++) {
      const bool labeled = p < site.m_partLabeled.size() && site.m_partLabeled[p];

      item.m_partLabels.push_back(labeled && p < site.m_partLabels.size() ? site.m_partLabels[p] : std::string());
    }

    panes.m_shapes.push_back(item);
  }

  for (uint32_t leaf = 0; leaf < panes.m_leafShapes.size(); leaf++) {
    const uint32_t shape = panes.m_leafShapes[leaf];

    if (shape < panes.m_shapes.size()) {
      panes.m_shapes[shape].m_node = panes.m_leafNodes[leaf];
    }
  }

  for (uint32_t n = 0; n < panes.m_tree.size(); n++) {
    const auto&       node = index.getNode(n);
    Studio::TreeNode& item = panes.m_tree[n];

    item.m_parent      = node.m_parent;
    item.m_operation   = node.m_operation;
    item.m_numSurfaces = node.m_numSurfaces;

    if (const Language::NodeSite* site = a_model.siteOfNode(n)) {
      for (const std::string& name : site->m_names) {
        item.m_names += (item.m_names.empty() ? "" : ", ") + name;
      }

      item.m_file  = site->m_span.m_file;
      item.m_begin = site->m_span.m_begin;
      item.m_end   = site->m_span.m_end;
      item.m_line  = site->m_span.m_line;
    }

    if (const auto call = Language::argumentsOf(a_model, n)) {
      const Language::BuiltinSpec& spec = *Language::builtin(call->m_builtin);

      item.m_call = call->m_builtin;

      for (size_t i = 0; i < spec.m_args.size(); i++) {
        item.m_args.push_back(
          Studio::ArgField{spec.m_args[i].m_name, spec.m_args[i].m_kind, spec.m_args[i].m_optional, call->m_values[i]});
      }
    }
  }

  return panes;
}

struct Loaded
{
  std::unique_ptr<Pool>                   m_pool;
  std::unique_ptr<Language::Model<T>>     m_model;
  std::optional<Expr<T>>                  m_shown;
  std::unique_ptr<StudioTape>             m_tape;
  std::unique_ptr<RegionView<StudioTape>> m_regions;
  RegionNames                             m_names;
  Stamps                                  m_stamps;

  // Whether each region (by number) is bounded: a camera inside one can step out of it.
  std::vector<bool> m_bounded;

  // The box of the object's bounded regions when the object itself is unbounded (see boundedPart()), else empty.
  BoundingVolumes::AABBT<T> m_part;

  // The main file's text the model was read from: the text the model's spans index.
  std::string m_text;

  // Each domain's own object, compiled, for the viewer's cost views of a domain shown alone.
  std::vector<std::unique_ptr<StudioTape>>                 m_domainTapes;
  std::vector<Render::DomainShape<RegionView<StudioTape>>> m_domains;
};

// A model open in a tab: for a tab not shown, its document, its writer (with its undo history), its camera, and the text
// its model was last read from (its document's, or the last that read while that one does not). Only the shown model is
// read: another tab's is read again when it is shown.
struct Tab
{
  std::optional<Studio::Document>  m_document;
  std::optional<Studio::Writer<T>> m_writer;
  Render::Camera<T>                m_camera;
  std::string                      m_readText;
};

// A display color (gamma-encoded, as a color picker and a hex code give it) as the linear RGB the renderer and the
// view block's colors take.
double
linearOf(const double a_display)
{
  return a_display <= 0.04045 ? a_display / 12.92 : std::pow((a_display + 0.055) / 1.055, 2.4);
}

// Read a model, the main file's text given (the files it includes read from disk), into a pool of its own; throws
// Language::Error. a_colors: names' colors (display RGB) over the view block's. a_before: the stamps of the files to
// watch, taken before the read, so that a file saved while it is read reloads again.
std::unique_ptr<Loaded>
load(const std::string&                                  a_path,
     const std::string&                                  a_text,
     const Language::Overrides&                          a_overrides,
     const std::map<std::string, std::array<double, 3>>& a_colors,
     const Stamps&                                       a_before)
{
  auto loaded = std::make_unique<Loaded>();

  loaded->m_text = a_text;

  // A model the language reads can still exceed what the tape takes (its call depth, its stack): an error, not the end
  // of the viewer.
  const ThrowOnRequire checks;

  loaded->m_pool = std::make_unique<Pool>(hostMemoryResource());
  loaded->m_model =
    std::make_unique<Language::Model<T>>(Language::parse<T>(a_text, a_path, *loaded->m_pool, a_overrides));
  loaded->m_shown   = shownObject(*loaded->m_model);
  loaded->m_tape    = std::make_unique<StudioTape>(*loaded->m_pool, *loaded->m_shown, loaded->m_model->tapeOptions());
  loaded->m_regions = std::make_unique<RegionView<StudioTape>>(*loaded->m_tape);
  loaded->m_names =
    loaded->m_model->hasObject() ? loaded->m_model->names() : RegionNames(ExprIndex<T>(*loaded->m_shown));

  // Which regions are bounded, and the box of those together when the object itself is not.
  for (const auto& box : Render::ViewerDetail::regionBoxes(*loaded->m_shown)) {
    loaded->m_bounded.push_back(box.m_some && isBounded(BoundingVolumes::AABBT<T>(box.m_lo, box.m_hi)));
  }

  // An object that is not an overlay is one region, as bounded as its box.
  const auto whole = loaded->m_tape->computeBoundingVolume();

  loaded->m_bounded.resize(Math::max<size_t>(loaded->m_bounded.size(), 2U), false);
  loaded->m_bounded[1] = loaded->m_bounded[1] || (loaded->m_regions->getNumRegions() <= 2U && isBounded(whole));
  loaded->m_part       = boundedPart(*loaded->m_shown, whole);

  for (const auto& [name, color] : a_colors) {
    loaded->m_names.setColor(name, Vec3T<double>(linearOf(color[0]), linearOf(color[1]), linearOf(color[2])));
  }

  for (uint32_t d = 0; d < loaded->m_model->getNumDomains(); d++) {
    const auto own = loaded->m_model->domainObject(loaded->m_model->domain(d).name());

    std::vector<uint32_t> wholeRegion;

    for (uint32_t r = 0; r < own.neighborhood().getNumRegions(); r++) {
      wholeRegion.push_back(own.neighborhood().wholeRegion(r));
    }

    loaded->m_domainTapes.push_back(std::make_unique<StudioTape>(*loaded->m_pool, own.object(), own.tapeOptions()));
    loaded->m_domains.push_back({RegionView<StudioTape>(*loaded->m_domainTapes.back()), wholeRegion});
  }

  for (const Language::Diagnostic& warning : loaded->m_model->warnings()) {
    std::cerr << warning.str() << "\n";
  }

  printNearGaps(*loaded->m_model, *loaded->m_tape, 32U);

  // The files stamped before the read, and every other file it read (a mesh first named in this version), as it is now.
  loaded->m_stamps = a_before;

  for (const std::string& file : loaded->m_model->files()) {
    const bool stamped =
      std::any_of(a_before.begin(), a_before.end(), [&file](const auto& a_stamp) { return a_stamp.first == file; });

    if (!stamped) {
      loaded->m_stamps.push_back(stampsOf({file}).front());
    }
  }

  return loaded;
}

// The viewer on a document (Document.hpp): the model's main file held in memory and written when saved, the files it
// includes read from disk. The model is read again whenever the text, a param or color being dragged, or another of
// its files changes: the last good model stays on an error, which the title shows; the camera and what is shown stay
// across a reload. The viewer's edits of a domain's surface groups are written into the text (see Writer.hpp), and
// Ctrl+Z and Ctrl+Y undo and redo them. File > Open and New read another model into a tab of its own, the model shown
// kept in its tab, and read again when its tab is shown.
// How a model's time in the window ended: the window closed, or the model closed (File > Close model), the window left
// empty.
enum class Ended
{
  Quit,
  Closed
};

// The window on the session's document: read (throws Language::Error, or RequireError, when it cannot), shown, and read
// again as it changes, until the window or the model is closed.
Ended
viewModel(const Options& a_options, Studio::Session& session, Studio::Window& window)
{
  // The overrides a read takes: the command line's, and the params being dragged.
  const auto overrides = [&]() {
    Language::Overrides all = a_options.m_overrides;

    for (const auto& [name, value] : session.m_liveParams) {
      all[name] = value;
    }

    return all;
  };

  // A read of a document, timed in the terminal; a read the user's own edit makes (a_what null: a param or a color
  // dragged, the text edited) says only when it fails.
  const auto timed = [&](const char* a_what, const Studio::Document& a_document, const Stamps& a_before) {
    if (a_what != nullptr) {
      std::cout << "ebgstudio: " << a_what << " " << a_document.path() << " ..." << std::flush;
    }

    const auto start = std::chrono::steady_clock::now();

    std::unique_ptr<Loaded> loaded;

    try {
      loaded = load(a_document.path(), a_document.text(), overrides(), session.m_liveColors, a_before);
    } catch (...) {
      std::cout << (a_what != nullptr ? " failed" : "") << std::flush;

      if (a_what != nullptr) {
        std::cout << std::endl;
      }

      throw;
    }

    if (a_what == nullptr) {
      return loaded;
    }

    std::cout << " done in " << std::fixed << std::setprecision(2)
              << std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count() << " s ("
              << loaded->m_model->files().size() + 1U << " file(s), "
              << (loaded->m_model->hasObject()
                    ? std::to_string(loaded->m_model->index().getNumRegions()) + " regions, " +
                        std::to_string(loaded->m_model->index().getNumLeaves()) + " shapes)"
                    : std::string("empty: no object yet)"))
              << std::endl;

    return loaded;
  };

  std::unique_ptr<Loaded> current =
    timed("reading", session.m_document, stampsOf(watched(session.m_document.path(), {})));
  std::unique_ptr<Loaded> next;

  // The document a model read next comes from, when it is another file (Open, New).
  std::optional<Studio::Document> nextDocument;

  std::string note;

  auto     stamps   = current->m_stamps;
  auto     lastPoll = std::chrono::steady_clock::now();
  uint64_t readText = session.m_document.generation();
  uint64_t readLive = session.m_live;

  // The writer edits the main file's text in memory, and other files (a mesh's parts file, a file the model includes)
  // on disk.
  const auto storeOf = [&session]() {
    Studio::Store store;

    store.m_read = [&session](const std::string& a_file) -> std::optional<std::string> {
      return session.m_document.isFile(a_file) ? std::optional<std::string>(session.m_document.text())
                                               : Studio::readFile(a_file);
    };
    store.m_write = [&session](const Studio::Texts& a_files, const Studio::Texts& a_previous) {
      Studio::Texts              files;
      Studio::Texts              previous;
      std::optional<std::string> text;
      bool                       ours = false;

      for (size_t i = 0; i < a_files.size(); i++) {
        if (session.m_document.isFile(a_files[i].first)) {
          text = a_files[i].second;
          ours = true;
        }
        else {
          files.push_back(a_files[i]);
          previous.push_back(a_previous[i]);
        }
      }

      if (!files.empty() && !Studio::Writer<T>::writeFiles(files, previous)) {
        return false;
      }

      if (ours) {
        session.m_document.setText(text.value_or(""));
      }

      return true;
    };

    return store;
  };

  Studio::Writer<T> writer(session.m_document.path());

  writer.setStore(storeOf());
  writer.attach(*current->m_model);

  // The models open: the shown one's tab holds nothing, its document being the session's and its writer this one.
  std::vector<Tab> tabs(1);
  size_t           active = 0;

  // The tab whose model is read next (another tab shown), whether the shown tab is closed when it is, and whether it
  // was asked for by opening its file.
  std::optional<size_t> nextTab;
  bool                  dropShown = false;
  bool                  tabOpened = false;

  const auto listTabs = [&]() {
    session.m_tabs.clear();

    for (size_t i = 0; i < tabs.size(); i++) {
      const Studio::Document& document = (i == active) ? session.m_document : *tabs[i].m_document;

      session.m_tabs.emplace_back(document.name(), document.modified());
    }

    session.m_tab = active;
  };

  listTabs();

  // A name for a new model that no model open has.
  const auto freeUntitled = [&]() {
    for (int k = 1;; k++) {
      const std::string name =
        (k == 1) ? std::string(Studio::Document::Untitled) : "untitled" + std::to_string(k) + ".ebg";

      bool taken = false;

      for (size_t i = 0; i < tabs.size(); i++) {
        const Studio::Document& document = (i == active) ? session.m_document : *tabs[i].m_document;

        taken = taken || document.path() == name;
      }

      if (!taken) {
        return name;
      }
    }
  };

  // A param's value written into the text: the expression of its statement in the main file replaced.
  session.m_writeParam = [&session, &writer](const std::string& a_name, const std::string& a_value) -> std::string {
    const Studio::Document& document = session.m_document;

    try {
      const Language::Syntax::File file = Language::Syntax::parse(document.text(), document.path());

      for (const Language::Syntax::Statement& statement : file.m_statements) {
        if (statement.m_param && statement.m_name == a_name) {
          const Language::Span& span = statement.m_expr.m_span;

          return writer.write({Studio::Edit{document.path(), span.m_begin, span.m_end, a_value}}) ? std::string()
                                                                                                  : writer.note();
        }
      }
    } catch (const Language::Error& e) {
      return e.diagnostics().front().str();
    }

    return "'" + a_name + "' is no param of " + document.name();
  };

  // A name's color written into the main file's view block, as linear RGB: its color.NAME entry's value replaced, or
  // the entry added (and the block, when there is none).
  session.m_writeColor = [&session, &writer](const std::string& a_name, const std::array<double, 3>& a_color) {
    const Studio::Document& document = session.m_document;

    char value[96];

    std::snprintf(
      value, sizeof(value), "(%.3g, %.3g, %.3g)", linearOf(a_color[0]), linearOf(a_color[1]), linearOf(a_color[2]));

    const std::string key = "color." + a_name;

    Studio::Edit edit{document.path(), uint32_t(document.text().size()), uint32_t(document.text().size()), ""};

    try {
      const Language::Syntax::File file = Language::Syntax::parse(document.text(), document.path());

      const Language::Syntax::Statement* view = nullptr;

      for (const Language::Syntax::Statement& statement : file.m_statements) {
        view = (statement.m_kind == Language::Syntax::StatementKind::View) ? &statement : view;
      }

      if (view == nullptr) {
        const bool newline = !document.text().empty() && document.text().back() != '\n';

        edit.m_text = std::string(newline ? "\n" : "") + "\nview { " + key + " = " + value + " }\n";
      }
      else {
        const Language::Syntax::Property* entry = nullptr;

        for (const Language::Syntax::Property& property : view->m_properties.m_entries) {
          entry = (property.m_key == key) ? &property : entry;
        }

        if (entry != nullptr) {
          edit.m_begin = entry->m_value.m_span.m_begin;
          edit.m_end   = entry->m_value.m_span.m_end;
          edit.m_text  = value;
        }
        else if (!view->m_properties.m_entries.empty()) {
          edit.m_begin = view->m_properties.m_entries.back().m_value.m_span.m_end;
          edit.m_end   = edit.m_begin;
          edit.m_text  = std::string(", ") + key + " = " + value;
        }
        else {
          const uint32_t brace = uint32_t(document.text().find('{', view->m_properties.m_span.m_begin));

          if (brace == uint32_t(std::string::npos) || brace >= view->m_properties.m_span.m_end) {
            return std::string("the view block of ") + document.name() + " has no braces to add the color in";
          }

          edit.m_begin = brace + 1U;
          edit.m_end   = edit.m_begin;
          edit.m_text  = std::string(" ") + key + " = " + value + " ";
        }
      }
    } catch (const Language::Error& e) {
      return e.diagnostics().front().str();
    }

    return writer.write({edit}) ? std::string() : writer.note();
  };

  // A name's color taken out of the main file's view block: its color.NAME entry, with the comma or line before it, or
  // the one after it when it is the first.
  session.m_clearColor = [&session, &writer](const std::string& a_name) {
    const Studio::Document& document = session.m_document;
    const std::string       key      = "color." + a_name;

    try {
      const Language::Syntax::File file = Language::Syntax::parse(document.text(), document.path());

      for (const Language::Syntax::Statement& statement : file.m_statements) {
        if (statement.m_kind != Language::Syntax::StatementKind::View) {
          continue;
        }

        const auto& entries = statement.m_properties.m_entries;

        for (size_t i = 0; i < entries.size(); i++) {
          if (entries[i].m_key != key) {
            continue;
          }

          const uint32_t begin = i > 0 ? entries[i - 1].m_value.m_span.m_end : entries[i].m_keySpan.m_begin;
          const uint32_t end =
            (i == 0 && entries.size() > 1) ? entries[1].m_keySpan.m_begin : entries[i].m_value.m_span.m_end;

          return writer.write({Studio::Edit{document.path(), begin, end, ""}}) ? std::string() : writer.note();
        }
      }
    } catch (const Language::Error& e) {
      return e.diagnostics().front().str();
    }

    return "'" + a_name + "' has no color of its own in the view block";
  };

  // A change the window asks for, built into the text from the model as it was read (the edits of
  // EBGeometry_LanguageEdit.hpp), as one step undo takes back.
  // Whether the text was last changed by a build: a change that leaves the model unreadable is then undone.
  bool built = false;

  session.m_build = [&current, &session, &writer, &built](const Studio::Build& a_build) -> std::string {
    using Action = Studio::Build::Action;

    // The edits are made from the model's spans, which index the text it was read from: a model shown while the text
    // does not read, or before a change to it reads, would put them in the wrong places.
    if (current->m_text != session.m_document.text()) {
      return std::string("the text does not read yet (the bar over the frame says why): fix it, or go back to the ") +
             "last text that read, and the change can be made";
    }

    const Language::Model<T>& model = *current->m_model;

    std::vector<Language::TextEdit> edits;
    std::string                     refusal;

    switch (a_build.m_action) {
    case Action::SetArgument: {
      if (const auto edit = Language::setArgument(model, a_build.m_node, a_build.m_name, a_build.m_value)) {
        edits.push_back(*edit);
      }

      refusal = "the call making that node takes no '" + a_build.m_name + "'";

      break;
    }
    case Action::AddShape: {
      edits   = Language::addShape(model, a_build.m_value, a_build.m_name, a_build.m_node);
      refusal = "'" + a_build.m_name + "' cannot name a new shape: it is a value's or a region's already, a word of " +
                "the language, or not a name";

      break;
    }
    case Action::Wrap: {
      refusal = "no call of the text makes that node";

      // Several nodes: each wrapped, once (two picks of one named value change its definition once), none inside
      // another (the edits would overlap).
      const std::vector<uint32_t> nodes =
        a_build.m_nodes.empty() ? std::vector<uint32_t>{a_build.m_node} : a_build.m_nodes;

      for (const uint32_t node : nodes) {
        for (const Language::TextEdit& edit : Language::wrap(model, node, a_build.m_name, a_build.m_arguments)) {
          bool same    = false;
          bool overlap = false;

          for (const Language::TextEdit& other : edits) {
            same = same || (other.m_file == edit.m_file && other.m_begin == edit.m_begin && other.m_end == edit.m_end);
            overlap =
              overlap || (other.m_file == edit.m_file && edit.m_begin < other.m_end && other.m_begin < edit.m_end);
          }

          if (same) {
            continue;
          }
          if (overlap) {
            edits.clear();
            refusal = "one shape picked is inside another: pick one of them";

            return refusal;
          }

          edits.push_back(edit);
        }
      }

      break;
    }
    case Action::Unwrap: {
      const Language::EditResult result = Language::unwrap(model, a_build.m_node);

      edits   = result.m_edits;
      refusal = result.m_refusal;

      break;
    }
    case Action::Remove: {
      // Several nodes: taken out together, or none with the reason.
      if (!a_build.m_nodes.empty()) {
        const Language::EditResult result = Language::remove(model, a_build.m_nodes);

        edits   = result.m_edits;
        refusal = result.m_refusal;

        break;
      }

      edits   = Language::remove(model, a_build.m_node);
      refusal = "that node is not taken out: it is the object, an overlay's last region, the shape a difference "
                "removes from, or an operand of a combination written as a method (a.union(b))";

      break;
    }
    case Action::Rename: {
      using Renamed = Studio::Build::Renamed;

      const Language::NameKind kind = (a_build.m_rename == Renamed::Region)     ? Language::NameKind::Region
                                      : (a_build.m_rename == Renamed::Material) ? Language::NameKind::Material
                                      : (a_build.m_rename == Renamed::Param)    ? Language::NameKind::Param
                                      : (a_build.m_rename == Renamed::Label)    ? Language::NameKind::Label
                                                                                : Language::NameKind::SurfaceGroup;

      // A name is one word: letters, digits and underscores, not starting with a digit (a label is any text). Spaces
      // typed in a name (Outer nozzle) become underscores (Outer_nozzle), as a name cannot hold them.
      std::string to = a_build.m_value;

      if (kind != Language::NameKind::Label) {
        while (!to.empty() && std::isspace(static_cast<unsigned char>(to.back())) != 0) {
          to.pop_back();
        }

        to.erase(0, std::min(to.size(), to.find_first_not_of(" \t")));

        std::replace_if(
          to.begin(), to.end(), [](const char c) { return std::isspace(static_cast<unsigned char>(c)) != 0; }, '_');
      }

      const bool word = !to.empty() && std::isdigit(static_cast<unsigned char>(to.front())) == 0 &&
                        std::all_of(to.begin(), to.end(), [](const char c) {
                          return std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '_';
                        });

      if (kind != Language::NameKind::Label && !word) {
        refusal = "'" + a_build.m_name + "' is not renamed '" + a_build.m_value +
                  "': a name is one word of letters, digits and underscores, not starting with a digit (outer_nozzle, "
                  "say)";

        break;
      }

      edits   = Language::rename(model, kind, a_build.m_name, to);
      refusal = "'" + a_build.m_name + "' is not renamed '" + to + "': the new name is taken or a word of the " +
                "language, or the model's files do not write the old one";

      break;
    }
    case Action::AddParam: {
      if (const auto edit = Language::addParam(model, a_build.m_name, a_build.m_value, a_build.m_group)) {
        edits.push_back(*edit);
      }

      refusal = "'" + a_build.m_name + "' cannot name a new param: it is a value's or a region's already, a word of " +
                "the language, or not a name";

      break;
    }
    case Action::RemoveParam: {
      if (const auto edit = Language::removeParam(model, a_build.m_name)) {
        edits.push_back(*edit);
      }

      refusal = "the param '" + a_build.m_name + "' is read in the model, or written in no file of it";

      break;
    }
    case Action::MakeParam: {
      // The param, and the argument reading it: one step.
      const auto param    = Language::addParam(model, a_build.m_param, a_build.m_value, a_build.m_group);
      const auto argument = Language::setArgument(model, a_build.m_node, a_build.m_name, a_build.m_param);

      if (param.has_value() && argument.has_value()) {
        edits = {*param, *argument};
      }

      refusal = "'" + a_build.m_param + "' cannot name a new param: it is a value's or a region's already, a word of " +
                "the language, or not a name";

      break;
    }
    case Action::MakeRegions: {
      if (const auto edit = Language::makeRegions(model)) {
        edits.push_back(*edit);
      }

      refusal = "the model has no object, or its object is made of regions already";

      break;
    }
    case Action::EditParam: {
      const Language::EditResult result = Language::editParam(
        model, a_build.m_name, a_build.m_param, a_build.m_value, a_build.m_group, a_build.m_description);

      edits   = result.m_edits;
      refusal = result.m_refusal;

      break;
    }
    case Action::MoveParam: {
      const Language::EditResult result = Language::moveParam(model, a_build.m_name, a_build.m_group, a_build.m_param);

      edits   = result.m_edits;
      refusal = result.m_refusal;

      break;
    }
    case Action::TidyParams: {
      const Language::EditResult result = Language::tidyParams(model);

      edits   = result.m_edits;
      refusal = result.m_refusal;

      break;
    }
    case Action::MoveNode: {
      const Language::EditResult result = Language::moveNode(model, a_build.m_node, a_build.m_into, a_build.m_index);

      edits   = result.m_edits;
      refusal = result.m_refusal;

      break;
    }
    case Action::AddValue: {
      if (const auto edit = Language::addValue(model, a_build.m_value, a_build.m_name)) {
        edits.push_back(*edit);
      }

      refusal = "'" + a_build.m_name + "' cannot name a new part: it is a value's or a region's already, a word of " +
                "the language, or not a name";

      break;
    }
    case Action::Combine: {
      const Language::EditResult result = Language::combine(
        model, a_build.m_nodes, a_build.m_parts, a_build.m_name, a_build.m_param, a_build.m_arguments);

      edits   = result.m_edits;
      refusal = result.m_refusal;

      break;
    }
    case Action::AddBody: {
      // Into the object's union or overlay, or the first shape the object: addShape() places it. Else the value, and
      // the object made a union of its body and the new one.
      const SceneKind kind = sceneOf(model).m_kind;

      refusal = "'" + a_build.m_name + "' cannot name a new shape: it is a value's or a region's already, a word of " +
                "the language, or not a name";

      if (kind != SceneKind::One) {
        edits = Language::addShape(model, a_build.m_value, a_build.m_name, Language::NoNode);
      }
      else if (const auto value = Language::addValue(model, a_build.m_value, a_build.m_name)) {
        std::string why;

        edits = toScene(model, a_build.m_name, why);

        if (edits.empty()) {
          refusal = why;
        }
        else {
          edits.push_back(*value);
        }
      }

      break;
    }
    case Action::AddToScene: {
      edits = toScene(model, a_build.m_name, refusal);

      break;
    }
    case Action::AddMaterial: {
      // The material, and the region given it (m_value), in one step.
      if (const auto material = Language::addMaterial(model, a_build.m_name, a_build.m_arguments)) {
        edits.push_back(*material);

        if (!a_build.m_value.empty()) {
          if (const auto region = Language::setMaterial(model, a_build.m_value, a_build.m_name)) {
            edits.push_back(*region);
          }
        }
      }

      refusal = "'" + a_build.m_name +
                "' cannot name a new material: it is one already, a word of the language, or not "
                "a name";

      break;
    }
    case Action::SetMaterial: {
      if (const auto edit = Language::setMaterial(model, a_build.m_name, a_build.m_value)) {
        edits.push_back(*edit);
      }

      refusal = "the region '" + a_build.m_name + "' is not given the material '" + a_build.m_value +
                "': no overlay has the region, or it has that material already";

      break;
    }
    case Action::AddSubdomain: {
      if (const auto edit =
            Studio::subdomainEdit(model, a_build.m_group, a_build.m_name, a_build.m_value, writer.path())) {
        edits.push_back(*edit);
      }

      refusal = "the subdomain '" + a_build.m_name + "' is not written: the domain '" + a_build.m_group +
                "' has no line to put it after, or the file it would be added to is not read";

      break;
    }
    case Action::RemoveSubdomain: {
      if (const auto edit = Studio::subdomainRemoval(model, a_build.m_group, a_build.m_name)) {
        edits.push_back(*edit);
      }

      refusal = "the domain '" + a_build.m_group + "' has no subdomain '" + a_build.m_name + "'";

      break;
    }
    case Action::AddDomain: {
      if (const auto edit = Studio::domainAddition(model, a_build.m_name, writer.path())) {
        edits.push_back(*edit);
      }

      refusal = "the domain '" + a_build.m_name +
                "' is not written: the model has one of that name, or its file is "
                "not read";

      break;
    }
    case Action::LabelSurface: {
      edits   = Studio::surfaceLabelEdit(model, a_build.m_index, a_build.m_param, a_build.m_value);
      refusal = a_build.m_value.empty()
                  ? std::string("the label is not taken off: the surface has none written on its shape's call")
                  : "the label '" + a_build.m_value +
                      "' is not written: a label holds no quote, backslash or line break, "
                      "and a shape the text does not build cannot be labeled";

      break;
    }
    case Action::AddLabelSelector: {
      if (const auto edit = Studio::selectorAddition(model, a_build.m_group, a_build.m_name, a_build.m_value)) {
        edits.push_back(*edit);
      }

      refusal = "the surfaces labeled '" + a_build.m_value + "' are not added: the domain '" + a_build.m_group +
                "' has no line to write the condition '" + a_build.m_name + "' on";

      break;
    }
    case Action::ResetDomain: {
      edits   = Studio::domainReset(model, a_build.m_group, a_build.m_value == "all");
      refusal = "the domain '" + a_build.m_group + "' has nothing to take out";

      break;
    }
    case Action::SetProperty: {
      if (const auto edit = Language::setProperty(model,
                                                  static_cast<Language::PropertyOf>(a_build.m_of),
                                                  a_build.m_group,
                                                  a_build.m_name,
                                                  a_build.m_param,
                                                  a_build.m_value)) {
        edits.push_back(*edit);
      }

      refusal = "the property '" + a_build.m_param + "' of '" + a_build.m_name +
                "' is not set: no such owner, not a "
                "property's name, or nothing to take out";

      break;
    }
    }

    if (edits.empty()) {
      return refusal;
    }

    // Every file the edits touch, as they leave it, must still parse: an edit that does not is not written. (An edit
    // that parses but does not read, a param named nowhere, is written and then taken back once read; see the reload.)
    {
      std::map<std::string, std::vector<Language::TextEdit>> byFile;

      for (const Language::TextEdit& edit : edits) {
        byFile[edit.m_file].push_back(edit);
      }

      for (auto& [path, own] : byFile) {
        const Language::Syntax::File* file = nullptr;

        for (const Language::Syntax::File& f : model.sources()) {
          file = f.m_name == path ? &f : file;
        }

        if (file == nullptr) {
          continue;
        }

        std::string text = file->m_text;

        std::stable_sort(
          own.begin(), own.end(), [](const Language::TextEdit& a_first, const Language::TextEdit& a_second) {
            return a_first.m_begin > a_second.m_begin;
          });

        for (const Language::TextEdit& edit : own) {
          text.replace(edit.m_begin, edit.m_end - edit.m_begin, edit.m_text);
        }

        try {
          (void)Language::Syntax::parse(text, path);
        } catch (const Language::Error& e) {
          return "not changed: the change would not parse (" + e.diagnostics().front().str() + ")";
        }
      }
    }

    std::vector<Studio::Edit> written;

    for (const Language::TextEdit& edit : edits) {
      written.push_back(Studio::Edit{edit.m_file, edit.m_begin, edit.m_end, edit.m_text});
    }

    if (!writer.write(written)) {
      return writer.note();
    }

    built = true;

    return std::string();
  };

  Render::ViewerDetail::Hooks<T> hooks;

  hooks.m_note   = [&note, &writer]() { return note.empty() ? writer.note() : note; };
  hooks.m_edited = [&writer, &session](const RegionNames& a_names, const DomainSetup& a_setup) {
    writer.newDomainName(session.m_newDomain);

    return writer.edited(a_names, a_setup);
  };
  hooks.m_named = [&writer](const std::string& a_name) { return writer.named(a_name); };

  // Faces picked on a mesh (Ctrl + F): the mesh read again from its file for its faces' neighbors, and the faces
  // written as a part into its parts file.
  hooks.m_meshFaces = [&current](const uint32_t a_leaf) -> std::shared_ptr<const Render::ViewerDetail::MeshFaces<T>> {
    const Language::ShapeSite* site = current->m_model->siteOfLeaf(a_leaf);

    if (site == nullptr || site->m_meshFile.empty()) {
      return nullptr;
    }

    try {
      return std::make_shared<const Render::ViewerDetail::MeshFaces<T>>(
        Render::ViewerDetail::meshFacesOf(Parser::readIntoPolygonSoup<T>(site->m_meshFile)));
    } catch (const std::exception& e) {
      std::cout << "ebgstudio: " << e.what() << std::endl;

      return nullptr;
    }
  };
  hooks.m_faceParts = [&writer](const uint32_t               a_leaf,
                                const std::vector<uint32_t>& a_faces,
                                const std::string& a_name) { return writer.faceParts(a_leaf, a_faces, a_name); };
  hooks.m_undo      = [&writer]() { return writer.undo(); };
  hooks.m_redo      = [&writer]() { return writer.redo(); };

  // A picked level is shown with the name of the value making it.
  hooks.m_levelName = [&current](const uint32_t a_node) {
    const Language::NodeSite* site = current->m_model->siteOfNode(a_node);

    return (site != nullptr && !site->m_names.empty()) ? site->m_names.front() : std::string();
  };

  // The exploded view (Ctrl + E) moves the regions by the model's own boxes.
  hooks.m_regionBoxes = [&current]() { return Render::ViewerDetail::regionBoxes(*current->m_shown); };

  // C prints the view as a view block too, to paste into the model.
  hooks.m_viewText = [&current](const Render::Camera<T>& a_camera, const Render::Settings<T>& a_settings) {
    return "ebgstudio: the current view, as the model's view block:\n" +
           viewText(*current->m_model, a_camera, a_settings);
  };
  // Whether a file the model reads from disk (not the document's own, read from memory) changed since it was read.
  const auto othersChanged = [&]() {
    for (const auto& [file, stamp] : stamps) {
      std::error_code ec;

      if (!session.m_document.isFile(file) && std::filesystem::last_write_time(file, ec) != stamp) {
        return true;
      }
    }

    return false;
  };

  // Read a document into next: true when read; else the reason in the note, and the last good model stays. a_files:
  // the files to watch besides the document's and those its text includes (the last good model's, when it is the same
  // document), stamped before the read, so that the next change is seen whatever this read gives.
  // Why the last read failed.
  std::string readError;

  const auto readInto = [&](const Studio::Document& a_document, const char* a_what, std::vector<std::string> a_files) {
    stamps = stampsOf(watched(a_document.path(), std::move(a_files)));

    try {
      next = timed(a_what, a_document, stamps);
      note.clear();

      return true;
    } catch (const Language::Error& e) {
      std::cerr << e.what() << "\n";

      readError = e.diagnostics().front().str();
    } catch (const RequireError& e) {
      std::cerr << e.what() << "\n";

      readError = e.what();
    }

    note = readError + " (showing the last good model)";

    return false;
  };

  // Whether the model is closed (File > Close model).
  bool closing = false;

  hooks.m_reload = [&]() {
    Studio::Document& document = session.m_document;

    // Saved under another name: the writer follows it.
    if (writer.path() != document.path()) {
      writer.moveTo(document.path());
    }

    // The last text that read, put back over text that does not read: one step, which undo takes back.
    if (session.m_request == Studio::Request::Revert) {
      session.m_request = Studio::Request::None;

      if (current->m_text != document.text() && !current->m_model->sources().empty()) {
        const std::string path = current->m_model->sources().front().m_name;

        writer.restore(path, current->m_text);

        note = writer.note();
      }
    }

    // The last model closed: the window is left empty. Another tab's model is shown instead of one closed.
    if (session.m_request == Studio::Request::Close && tabs.size() == 1U) {
      session.m_request = Studio::Request::None;
      closing           = true;

      return true;
    }

    document.backupIfDue();

    // Another tab shown, or a file opened or a new model in a tab of its own (a file open already: its tab shown).
    if (session.m_request != Studio::Request::None) {
      const Studio::Request request = session.m_request;

      session.m_request = Studio::Request::None;

      std::optional<size_t> target;
      bool                  drop = false;

      if (request == Studio::Request::Close) {
        target = (active > 0U) ? active - 1U : 1U;
        drop   = true;
      }
      else if (request == Studio::Request::Switch) {
        if (session.m_requestTab == active || session.m_requestTab >= tabs.size()) {
          return false;
        }

        target = session.m_requestTab;
      }
      else if (request == Studio::Request::Open) {
        for (size_t i = 0; i < tabs.size(); i++) {
          const Studio::Document& open = (i == active) ? session.m_document : *tabs[i].m_document;

          if (open.isFile(session.m_requestPath)) {
            if (i == active) {
              return false;
            }

            target = i;
          }
        }
      }

      session.m_liveParams.clear();
      session.m_liveColors.clear();

      // A build not yet read stays (the shown model leaves): only a build read in the same document is taken back.
      built = false;

      if (target.has_value()) {
        // A tab's model is read from its text, else (its text does not read) from the text it last read, as it was
        // shown when it was put away.
        const Tab& tab = tabs[*target];

        if (!readInto(*tab.m_document, "reading", {})) {
          const std::string why = readError;

          Studio::Document shown = *tab.m_document;

          shown.setText(tab.m_readText);

          if (!readInto(shown, nullptr, {})) {
            return false;
          }

          note = why + " (showing the last good model)";
        }

        nextTab   = target;
        dropShown = drop;
        tabOpened = request == Studio::Request::Open;

        return true;
      }

      Studio::Document other;
      std::string      error;

      const bool opened = (request == Studio::Request::New) ? (other.blank(freeUntitled()), true)
                                                            : other.open(session.m_requestPath, error);

      if (!opened) {
        note = error;

        return false;
      }

      if (!readInto(other, "reading", {})) {
        return false;
      }

      nextDocument = std::move(other);

      return true;
    }

    // An edit is read at once (a drag a few times a second), a change on disk looked for four times a second.
    const auto now    = std::chrono::steady_clock::now();
    const bool edited = document.generation() != readText || session.m_live != readLive;

    if (now - lastPoll < std::chrono::milliseconds(edited ? 80 : 250)) {
      return false;
    }

    lastPoll = now;

    // The document's file changed on disk: taken when nothing is unsaved, else the window asks which to keep.
    bool fromDisk = othersChanged();

    if (document.changedOnDisk()) {
      if (!document.modified()) {
        document.revert();

        fromDisk = true;
      }
      else {
        session.m_conflict = true;
      }
    }

    if (document.generation() == readText && session.m_live == readLive && !othersChanged()) {
      return false;
    }

    readText = document.generation();
    readLive = session.m_live;

    std::vector<std::string> files;

    for (const auto& [file, stamp] : current->m_stamps) {
      files.push_back(file);
    }

    const bool read = readInto(document, fromDisk ? "reloading" : nullptr, files);

    session.m_unread = read ? std::string() : readError;

    // A build that leaves the model unreadable (an argument naming no param, say) is taken back, so that the text stays
    // one the model is read from and the next build has spans to edit.
    if (built) {
      built = false;

      if (!read && !fromDisk && writer.undo()) {
        note = "not changed: " + readError;
      }
    }

    return read;
  };

  Render::Camera<T>   camera;
  Render::Settings<T> settings;

  {
    const ThrowOnRequire checks;

    viewOf(*current->m_model, *current->m_regions, current->m_part, camera, settings);
  }

  // The backdrop and floor the view block gave last: a reload applies the block's only when they changed, so that
  // saving the file keeps what the keys (B, F) set in the window.
  const auto backgroundOf = [](const Render::Settings<T>& a_settings) {
    Render::Settings<T> backdrop;

    copyBackdrop(a_settings, backdrop);

    return Render::toCode(Render::Camera<T>(), backdrop);
  };

  auto viewBackground = backgroundOf(settings);

  std::cout << "ebgstudio: opening the viewer (it finds the model's pieces of surface first)" << std::endl;

  // The window keeps the user's choices of how to render (by default one ray per pixel, with shadows and ambient
  // occlusion), which the viewer starts with.
  window.renderChoices(settings);

  // The backdrop and the floor go with the theme (a dark grid under a dark theme, a light one under a light theme),
  // unless the model's view block gives its own.
  const auto ownLook = [](const Language::Model<T>& a_model) {
    return a_model.view().has("look") || a_model.view().has("background");
  };

  window.followTheme(!ownLook(*current->m_model));

  if (!ownLook(*current->m_model)) {
    Render::setLook(settings, window.themeLook());
  }

  // One viewer for every version of the model: a reload gives it the new one (Viewer::replace()), which keeps what is
  // shown (the camera, the settings, the section plane, the hidden regions, the active domain). A device renders
  // through a mirror of the model's pool, made for each version.
  auto mirror = Render::ViewerDetail::mirrorOf(*current->m_regions, *current->m_pool, current->m_domains);

  Render::Viewer<RegionView<StudioTape>> viewer =
    (mirror.m_shape != nullptr) ? Render::Viewer<RegionView<StudioTape>>(*current->m_regions,
                                                                         *mirror.m_shape,
                                                                         camera,
                                                                         settings,
                                                                         current->m_names,
                                                                         current->m_domains,
                                                                         mirror.m_domains,
                                                                         hooks)
                                : Render::Viewer<RegionView<StudioTape>>(
                                    *current->m_regions, camera, settings, current->m_names, current->m_domains, hooks);

  // The exploded view (Ctrl + E) opens with the factor given.
  viewer.setExplode(T(a_options.m_explode));

  Studio::ModelPanes panes = panesOf(*current->m_model, current->m_regions->getNumRegions(), session, a_options);

  // The region a point is in, for the frame's badge: named as the viewer names it.
  const auto regionAt = [&current, &viewer, &panes](const Vec3T<double>& a_point) {
    Studio::PointRegion where;

    where.m_region = current->m_regions->getTape().region(Vec3T<T>(T(a_point[0]), T(a_point[1]), T(a_point[2])));

    if (where.m_region == 0U) {
      return where;
    }

    where.m_name    = panes.m_overlay ? viewer.names().region(where.m_region, false) : std::string("the solid");
    where.m_bounded = where.m_region < current->m_bounded.size() && current->m_bounded[where.m_region];

    return where;
  };

  panes.m_regionAt = regionAt;

  // The scene's box, which the section plane's grid lines stay inside and new shapes go in the middle of: the bounded
  // part's, for a model with no bounds of its own.
  const auto boxOf = [](Studio::ModelPanes& a_panes, const Loaded& a_loaded) {
    const auto box = isBounded(a_loaded.m_part) ? a_loaded.m_part : a_loaded.m_tape->computeBoundingVolume();

    for (int k = 0; k < 3; k++) {
      a_panes.m_boxLow[k]  = double(box.getLowCorner()[k]);
      a_panes.m_boxHigh[k] = double(box.getHighCorner()[k]);
    }
  };

  boxOf(panes, *current);

  while (window.run(viewer, hooks, panes, session)) {
    if (closing) {
      break;
    }

    // A model of another file (Open, New) or another tab's: the document replaced, and its own view shown.
    const bool another = nextDocument.has_value() || nextTab.has_value();

    // R goes to the new model's own view: its view block's camera, or one fitted to its geometry, backed away when
    // the model no longer fits it. A view block the window cannot use (a value of the wrong type) is reported, and R
    // keeps the camera shown.
    Render::Camera<T>   home = viewer.camera();
    Render::Settings<T> fresh;
    bool                viewRead = false;

    {
      const ThrowOnRequire checks;

      try {
        viewOf(*next->m_model, *next->m_regions, next->m_part, home, fresh);

        // A model that has grown past its own view (a shape scaled up, say): R backs away until it is all in view.
        home = seeingAll(home, isBounded(next->m_part) ? next->m_part : next->m_regions->computeBoundingVolume());

        viewRead = true;

        window.followTheme(!ownLook(*next->m_model));
      } catch (const RequireError&) {
        home = viewer.camera();
      } catch (const Language::Error& e) {
        std::cerr << e.what() << "\n";

        home = viewer.camera();
      }
    }

    // The new version, then the old one freed: the viewer reads it no more once replace() returns. The new one is
    // current before replace(), whose hooks (the exploded view's boxes) read it.
    auto nextMirror = Render::ViewerDetail::mirrorOf(*next->m_regions, *next->m_pool, next->m_domains);
    auto previous   = std::move(current);

    const bool              wasEmpty    = !previous->m_model->hasObject();
    const std::string       shownText   = previous->m_text;
    const Render::Camera<T> shownCamera = viewer.camera();

    // A new model left as it started (nothing in it, nothing typed) gives its tab to the next file opened or made, and
    // is closed when a file opened is shown in its own tab.
    const bool untouched = wasEmpty && session.m_document.untitled() && !session.m_document.modified();
    const bool drop      = dropShown || (untouched && nextTab.has_value() && tabOpened);

    current = std::move(next);

    viewer.replace(
      *current->m_regions, nextMirror.m_shape.get(), current->m_names, current->m_domains, nextMirror.m_domains, home);

    mirror = std::move(nextMirror);
    previous.reset();

    // A model's first shape: the camera goes to it (an empty model's camera looks at nothing in particular).
    if (wasEmpty && current->m_model->hasObject()) {
      viewer.key(Render::Key::R, Render::Modifiers());
    }

    stamps = current->m_stamps;

    if (another) {
      // The shown model put away in its tab (its unsaved text backed up now: it is not looked at while away), unless
      // it is closed, or a new model left as it started.
      Tab shownTab;

      if (!drop && !(untouched && !nextTab.has_value())) {
        session.m_document.backup();

        shownTab.m_document = std::move(session.m_document);
        shownTab.m_writer   = std::move(writer);
        shownTab.m_camera   = shownCamera;
        shownTab.m_readText = shownText;
      }

      if (nextTab.has_value()) {
        size_t to  = *nextTab;
        Tab&   tab = tabs[to];

        session.m_document = std::move(*tab.m_document);
        session.m_backup.reset();
        writer = std::move(*tab.m_writer);

        writer.clearNote();

        viewer.setCamera(tab.m_camera);

        tab = Tab();

        if (drop) {
          tabs.erase(tabs.begin() + std::ptrdiff_t(active));

          to = (to > active) ? to - 1U : to;
        }
        else {
          tabs[active] = std::move(shownTab);
        }

        active = to;
      }
      else {
        session.m_document = std::move(*nextDocument);
        session.m_backup   = session.m_document.leftBackup();

        writer = Studio::Writer<T>(session.m_document.path());

        writer.setStore(storeOf());
        viewer.setCamera(home);

        if (shownTab.m_document.has_value()) {
          tabs[active] = std::move(shownTab);

          tabs.emplace_back();

          active = tabs.size() - 1U;
        }
      }

      nextDocument.reset();
      nextTab.reset();

      dropShown = false;
      tabOpened = false;
      readText  = session.m_document.generation();
      readLive  = session.m_live;

      // The bar over the frame follows the model shown: one shown from the last text that read has text that does not.
      session.m_unread = current->m_text != session.m_document.text()
                           ? std::string("the text changed since the model last read, and does not read")
                           : std::string();

      listTabs();
    }

    panes = panesOf(*current->m_model, current->m_regions->getNumRegions(), session, a_options);

    panes.m_regionAt = regionAt;

    boxOf(panes, *current);

    // The floor under the model's bounded part when it has no bounds of its own, else under its own box.
    {
      Render::Settings<T> shown = viewer.settings();

      const auto& was = shown.m_floorBox;
      const auto& now = current->m_part;

      if (!(was.getLowCorner() == now.getLowCorner() && was.getHighCorner() == now.getHighCorner())) {
        shown.m_floorBox = now;

        viewer.setSettings(shown);
      }
    }

    writer.attach(*current->m_model);

    // The view block's background, when it changed in the file (or the model is another file's).
    if (viewRead && (another || backgroundOf(fresh) != viewBackground)) {
      Render::Settings<T> shown = viewer.settings();

      viewBackground = backgroundOf(fresh);

      // Another file's model without a look of its own takes the theme's.
      if (another && !ownLook(*current->m_model)) {
        Render::setLook(fresh, window.themeLook());
      }

      copyBackdrop(fresh, shown);
      viewer.setSettings(shown);
    }
  }

  return closing ? Ended::Closed : Ended::Quit;
}
#endif

// The window: on the model given, or empty, from which File > New and Open read one; a model closed leaves it empty
// again. A model that does not read leaves it empty, with the reason in the messages.
int
view(const Options& a_options)
{
  // Without a window (a build without the viewer, no display) the viewer says why, and the command fails.
  char  name[] = "ebgstudio";
  char* argv[] = {name, nullptr};

  if (!Render::ViewerDetail::canOpen(1, argv)) {
    return 1;
  }

#ifdef EBGEOMETRY_VIEWER_SDL2
  Studio::Window window(1280, 900);

  if (!window.ok()) {
    return 1;
  }

  Studio::Session session;

  // A document to show: the model given, else none yet.
  const auto open = [&](const Studio::Request a_request, const std::string& a_path) {
    Studio::Document document;
    std::string      error;

    if (a_request == Studio::Request::New) {
      document.blank();
    }
    else if (!document.open(a_path, error)) {
      window.note(error);

      return false;
    }

    session            = Studio::Session();
    session.m_document = std::move(document);
    session.m_backup   = session.m_document.leftBackup();

    return true;
  };

  bool shown = !a_options.m_model.empty() && open(Studio::Request::Open, a_options.m_model);

  for (;;) {
    if (!shown) {
      if (!window.runEmpty(session)) {
        return 0;
      }

      shown = open(session.m_request, session.m_requestPath);

      continue;
    }

    try {
      if (viewModel(a_options, session, window) == Ended::Quit) {
        return 0;
      }
    } catch (const Language::Error& e) {
      std::cerr << e.what() << "\n";

      window.note(e.diagnostics().front().str());
    } catch (const RequireError& e) {
      std::cerr << e.what() << "\n";

      window.note(e.what());
    }

    shown = false;
  }
#else
  (void)a_options;

  return 1;
#endif
}

} // namespace

int
main(int argc, char** argv)
{
  if (argc >= 2 && (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help")) {
    std::cout << usage;

    return 0;
  }

  const Options options = parseArguments(argc, argv);

  Pool pool(hostMemoryResource());

  try {
    if (options.m_command == "view") {
      return view(options);
    }

    // What the library refuses beyond the language (a tape deeper than it takes, a camera at its target) is an error.
    const ThrowOnRequire checks;

    if (options.m_command == "check") {
      return check(options, pool);
    }
    if (options.m_command == "print") {
      return print(options, pool);
    }
    if (options.m_command == "params") {
      return params(options, pool);
    }
    if (options.m_command == "render") {
      return render(options, pool);
    }
  } catch (const Language::Error& e) {
    std::cerr << e.what() << "\n";

    return 1;
  } catch (const RequireError& e) {
    std::cerr << options.m_model << ": error: " << e.what() << "\n";

    return 1;
  }

  fail("unknown command '" + options.m_command + "'");
}

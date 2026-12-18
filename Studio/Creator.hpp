// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// The left panel's modes and the creator's palette: the activity bar's buttons, the built-ins grouped in families, and
// each built-in's tile, an icon drawn with lines (no icon font) over its name. Window.hpp places them.

#ifndef EBGEOMETRY_STUDIO_CREATOR_HPP
#define EBGEOMETRY_STUDIO_CREATOR_HPP

#include <cmath>
#include <string>
#include <string_view>
#include <vector>

#include "imgui.h"

namespace Studio {

// What the left panel shows, in the order a model is made: the params; the creator, which makes shapes and applies
// operations; the CSG tree, where a node made is selected and edited; the regions and their materials over the tree;
// the domain (its subdomains, surface groups and couplings, and what it does not cover yet); every surface with its
// label; the render settings; the section plane and the measures. The mode also says what a click in the frame picks
// (see Window::pickOf()).
enum class Mode : int
{
  Params = 0,
  Create,
  Tree,
  Regions,
  Domain,
  Labels,
  View,
  Analyze,
  Count
};

// What a click in the frame picks: the part of a surface clicked, the whole surface, or the region there.
enum class PickWhat : int
{
  Part = 0,
  Surface,
  Region
};

// A family of built-ins in the palette: its title, the built-ins by name, and whether a tile acts on the selection (an
// operation) rather than making a new shape.
struct Family
{
  const char*              m_title;
  std::vector<const char*> m_names;
  bool                     m_operation;
};

// The palette's families, in the order shown. A shape, combination, transform or modifier of the language that no family
// names is shown in "Other" (see the creator), so that none is left out; the profile pieces are made inside a revolve's
// or an extrude's form, and "mesh", "meshes" and "spheres" open files.
inline const std::vector<Family>&
families()
{
  static const std::vector<Family> list = {
    {"Primitives",
     {"sphere",
      "box",
      "rounded_box",
      "torus",
      "capped_torus",
      "cylinder",
      "rounded_cylinder",
      "tube",
      "capsule",
      "cone",
      "capped_cone",
      "round_cone",
      "pyramid",
      "ellipsoid",
      "superellipsoid",
      "cut_sphere",
      "cut_hollow_sphere",
      "wedge",
      "box_frame"},
     false},
    {"Polyhedra", {"tetrahedron", "octahedron", "dodecahedron", "icosahedron", "convex_polyhedron"}, false},
    {"Quadrics", {"hyperboloid", "hyperboloid_two_sheets", "paraboloid", "vesica", "solid_angle"}, false},
    {"Unbounded", {"plane", "infinite_cylinder", "infinite_cone"}, false},
    {"Sweeps", {"revolve", "extrude", "polygon_prism", "helix"}, false},
    {"Meshes and fields", {"mesh", "meshes", "spheres", "lattice", "perlin"}, false},
    {"Combine",
     {"union",
      "intersection",
      "difference",
      "smooth_union",
      "smooth_intersection",
      "smooth_difference",
      "bvh_union",
      "bvh_difference"},
     true},
    {"Move", {"translate", "rotate", "scale", "reflect"}, true},
    {"Modify", {"offset", "annular", "elongate", "repeat", "blur", "mollify", "complement"}, true}};

  return list;
}

namespace CreatorDetail {

constexpr float Pi = 3.14159265358979F;

inline ImVec2
at(const ImVec2 a_center, const float a_r, const float a_x, const float a_y)
{
  return ImVec2(a_center.x + a_r * a_x, a_center.y + a_r * a_y);
}

// An ellipse's outline, as a closed path.
inline void
ellipse(ImDrawList* a_list, const ImVec2 a_c, const float a_rx, const float a_ry, const ImU32 a_col, const float a_w)
{
  a_list->AddEllipse(a_c, ImVec2(a_rx, a_ry), a_col, 0.0F, 0, a_w);
}

// Half an ellipse, from angle a_from to a_to (screen y down).
inline void
arc(ImDrawList*  a_list,
    const ImVec2 a_c,
    const float  a_rx,
    const float  a_ry,
    const float  a_from,
    const float  a_to,
    const ImU32  a_col,
    const float  a_w)
{
  constexpr int steps = 16;

  for (int i = 0; i < steps; i++) {
    const float t0 = a_from + (a_to - a_from) * float(i) / float(steps);
    const float t1 = a_from + (a_to - a_from) * float(i + 1) / float(steps);

    a_list->AddLine(ImVec2(a_c.x + a_rx * std::cos(t0), a_c.y + a_ry * std::sin(t0)),
                    ImVec2(a_c.x + a_rx * std::cos(t1), a_c.y + a_ry * std::sin(t1)),
                    a_col,
                    a_w);
  }
}

// The lens two circles of radius a_r, centered a_d left and right of a_c, share.
inline void
lens(ImDrawList* a_list, const ImVec2 a_c, const float a_r, const float a_d, const ImU32 a_col)
{
  const float a = std::acos(a_d / a_r);

  a_list->PathArcTo(ImVec2(a_c.x - a_d, a_c.y), a_r, -a, a, 12);
  a_list->PathArcTo(ImVec2(a_c.x + a_d, a_c.y), a_r, Pi - a, Pi + a, 12);
  a_list->PathFillConvex(a_col);
}

// An arrow from a to b with its head at b.
inline void
arrow(ImDrawList* a_list, const ImVec2 a_a, const ImVec2 a_b, const ImU32 a_col, const float a_w)
{
  const float dx = a_b.x - a_a.x;
  const float dy = a_b.y - a_a.y;
  const float n  = std::sqrt(dx * dx + dy * dy);
  const float h  = 3.5F * a_w;
  const float ux = dx / n;
  const float uy = dy / n;

  a_list->AddLine(a_a, a_b, a_col, a_w);
  a_list->AddTriangleFilled(a_b,
                            ImVec2(a_b.x - h * ux + 0.6F * h * uy, a_b.y - h * uy - 0.6F * h * ux),
                            ImVec2(a_b.x - h * ux - 0.6F * h * uy, a_b.y - h * uy + 0.6F * h * ux),
                            a_col);
}

// A regular polygon's corners.
inline std::vector<ImVec2>
polygon(const ImVec2 a_c, const float a_r, const int a_n, const float a_turn)
{
  std::vector<ImVec2> corners;

  for (int i = 0; i < a_n; i++) {
    const float t = a_turn + 2.0F * Pi * float(i) / float(a_n);

    corners.emplace_back(a_c.x + a_r * std::cos(t), a_c.y + a_r * std::sin(t));
  }

  return corners;
}

} // namespace CreatorDetail

// A built-in's icon, drawn in the square of half-side a_r around a_c: a_line for the outlines, a_fill for the solid
// parts, a_back (the tile's background) for what a difference takes away.
inline void
drawIcon(ImDrawList*            a_list,
         const ImVec2           a_c,
         const float            a_r,
         const std::string_view a_name,
         const ImU32            a_line,
         const ImU32            a_fill,
         const ImU32            a_back)
{
  using namespace CreatorDetail;

  // The lines' widths grow with the icon, from one pixel for a tile at the default text size.
  const float thin = a_r > 22.0F ? a_r / 22.0F : 1.0F;
  const float w    = 1.5F * thin;
  const float r    = 0.8F * a_r;

  const auto P = [&](const float a_x, const float a_y) { return at(a_c, r, a_x, a_y); };

  if (a_name == "sphere") {
    a_list->AddCircleFilled(a_c, r, a_fill);
    a_list->AddCircle(a_c, r, a_line, 0, w);
    arc(a_list, a_c, r, 0.3F * r, 0.0F, Pi, a_line, thin);
  }
  else if (a_name == "box" || a_name == "box_frame") {
    const ImVec2 top[4] = {P(0, -1), P(0.87F, -0.5F), P(0, 0), P(-0.87F, -0.5F)};
    const ImVec2 out[6] = {P(0, -1), P(0.87F, -0.5F), P(0.87F, 0.5F), P(0, 1), P(-0.87F, 0.5F), P(-0.87F, -0.5F)};

    if (a_name == "box") {
      a_list->AddConvexPolyFilled(out, 6, a_fill);
      a_list->AddConvexPolyFilled(top, 4, a_fill);
    }

    a_list->AddPolyline(out, 6, a_line, ImDrawFlags_Closed, w);
    a_list->AddLine(P(0, 0), P(0, 1), a_line, w);
    a_list->AddLine(P(0, 0), P(0.87F, -0.5F), a_line, w);
    a_list->AddLine(P(0, 0), P(-0.87F, -0.5F), a_line, w);

    if (a_name == "box_frame") {
      const ImVec2 in[6] = {P(0, -0.6F), P(0.5F, -0.3F), P(0.5F, 0.3F), P(0, 0.6F), P(-0.5F, 0.3F), P(-0.5F, -0.3F)};

      a_list->AddPolyline(in, 6, a_line, ImDrawFlags_Closed, thin);
    }
  }
  else if (a_name == "rounded_box") {
    a_list->AddRectFilled(P(-0.85F, -0.85F), P(0.85F, 0.85F), a_fill, 0.4F * r);
    a_list->AddRect(P(-0.85F, -0.85F), P(0.85F, 0.85F), a_line, 0.4F * r, 0, w);
  }
  else if (a_name == "torus") {
    a_list->AddEllipseFilled(a_c, ImVec2(r, 0.6F * r), a_fill);
    ellipse(a_list, a_c, r, 0.6F * r, a_line, w);
    a_list->AddEllipseFilled(a_c, ImVec2(0.4F * r, 0.18F * r), a_back);
    ellipse(a_list, a_c, 0.4F * r, 0.18F * r, a_line, w);
  }
  else if (a_name == "cylinder" || a_name == "capsule" || a_name == "infinite_cylinder") {
    if (a_name == "capsule") {
      a_list->AddRectFilled(P(-0.5F, -1), P(0.5F, 1), a_fill, 0.5F * r);
      a_list->AddRect(P(-0.5F, -1), P(0.5F, 1), a_line, 0.5F * r, 0, w);
    }
    else if (a_name == "cylinder") {
      a_list->AddRectFilled(P(-0.6F, -0.75F), P(0.6F, 0.75F), a_fill);
      a_list->AddEllipseFilled(P(0, 0.75F), ImVec2(0.6F * r, 0.22F * r), a_fill);
      a_list->AddEllipseFilled(P(0, -0.75F), ImVec2(0.6F * r, 0.22F * r), a_fill);
      ellipse(a_list, P(0, -0.75F), 0.6F * r, 0.22F * r, a_line, w);
      arc(a_list, P(0, 0.75F), 0.6F * r, 0.22F * r, 0.0F, Pi, a_line, w);
      a_list->AddLine(P(-0.6F, -0.75F), P(-0.6F, 0.75F), a_line, w);
      a_list->AddLine(P(0.6F, -0.75F), P(0.6F, 0.75F), a_line, w);
    }
    else {
      a_list->AddRectFilled(P(-0.5F, -1), P(0.5F, 1), a_fill);
      a_list->AddLine(P(-0.5F, -1.1F), P(-0.5F, 1.1F), a_line, w);
      a_list->AddLine(P(0.5F, -1.1F), P(0.5F, 1.1F), a_line, w);
      ellipse(a_list, a_c, 0.5F * r, 0.18F * r, a_line, thin);
    }
  }
  else if (a_name == "cone") {
    const ImVec2 tri[3] = {P(0, -1), P(0.75F, 0.7F), P(-0.75F, 0.7F)};

    a_list->AddConvexPolyFilled(tri, 3, a_fill);
    a_list->AddEllipseFilled(P(0, 0.7F), ImVec2(0.75F * r, 0.25F * r), a_fill);
    arc(a_list, P(0, 0.7F), 0.75F * r, 0.25F * r, 0.0F, Pi, a_line, w);
    a_list->AddLine(tri[0], tri[1], a_line, w);
    a_list->AddLine(tri[0], tri[2], a_line, w);
  }
  else if (a_name == "infinite_cone") {
    const ImVec2 up[3]   = {a_c, P(-0.7F, -1.1F), P(0.7F, -1.1F)};
    const ImVec2 down[3] = {a_c, P(0.7F, 1.1F), P(-0.7F, 1.1F)};

    a_list->AddConvexPolyFilled(up, 3, a_fill);
    a_list->AddConvexPolyFilled(down, 3, a_fill);
    a_list->AddLine(P(-0.7F, -1.1F), P(0.7F, 1.1F), a_line, w);
    a_list->AddLine(P(0.7F, -1.1F), P(-0.7F, 1.1F), a_line, w);
  }
  else if (a_name == "ellipsoid") {
    a_list->AddEllipseFilled(a_c, ImVec2(r, 0.62F * r), a_fill);
    ellipse(a_list, a_c, r, 0.62F * r, a_line, w);
    arc(a_list, a_c, r, 0.2F * r, 0.0F, Pi, a_line, thin);
  }
  else if (a_name == "cut_sphere") {
    a_list->PathArcTo(a_c, r, -0.2F * Pi, 1.2F * Pi, 20);
    a_list->PathFillConvex(a_fill);
    a_list->PathArcTo(a_c, r, -0.2F * Pi, 1.2F * Pi, 20);
    a_list->PathStroke(a_line, ImDrawFlags_Closed, w);
  }
  else if (a_name == "wedge") {
    const ImVec2 front[3] = {P(-0.9F, 0.6F), P(0.3F, 0.6F), P(-0.9F, -0.5F)};
    const ImVec2 back[3]  = {P(-0.3F, 0.2F), P(0.9F, 0.2F), P(-0.3F, -0.9F)};

    a_list->AddConvexPolyFilled(front, 3, a_fill);
    a_list->AddPolyline(front, 3, a_line, ImDrawFlags_Closed, w);
    a_list->AddPolyline(back, 3, a_line, ImDrawFlags_Closed, thin);

    for (int i = 0; i < 3; i++) {
      a_list->AddLine(front[i], back[i], a_line, thin);
    }
  }
  else if (a_name == "tetrahedron" || a_name == "octahedron" || a_name == "dodecahedron" || a_name == "icosahedron" ||
           a_name == "convex_polyhedron") {
    const int   n    = a_name == "tetrahedron" ? 3 : a_name == "octahedron" ? 4 : a_name == "dodecahedron" ? 5 : 6;
    const float turn = a_name == "octahedron" ? 0.0F : -0.5F * Pi;

    std::vector<ImVec2> corners = polygon(a_c, r, n, turn);

    if (a_name == "convex_polyhedron") {
      corners[1] = P(0.6F, -0.8F);
      corners[4] = P(-1.0F, 0.2F);
    }

    a_list->AddConvexPolyFilled(corners.data(), int(corners.size()), a_fill);
    a_list->AddPolyline(corners.data(), int(corners.size()), a_line, ImDrawFlags_Closed, w);

    const std::vector<ImVec2> inner = polygon(a_c, 0.45F * r, n, turn + Pi / float(n));

    for (int i = 0; i < n && a_name != "octahedron"; i++) {
      a_list->AddLine(inner[size_t(i)], inner[size_t((i + 1) % n)], a_line, thin);
      a_list->AddLine(inner[size_t(i)], corners[size_t(i)], a_line, thin);
    }

    if (a_name == "octahedron") {
      a_list->AddLine(corners[0], corners[2], a_line, thin);
      arc(a_list, a_c, r, 0.3F * r, 0.0F, Pi, a_line, thin);
    }
  }
  else if (a_name == "hyperboloid" || a_name == "hyperboloid_two_sheets" || a_name == "paraboloid") {
    constexpr int steps = 12;

    for (int side = -1; side <= 1; side += 2) {
      for (int i = 0; i < steps; i++) {
        const float y0 = -1.0F + 2.0F * float(i) / float(steps);
        const float y1 = -1.0F + 2.0F * float(i + 1) / float(steps);

        const auto x = [&](const float a_y) {
          if (a_name == "hyperboloid") {
            return 0.35F * std::sqrt(1.0F + 5.0F * a_y * a_y);
          }
          if (a_name == "paraboloid") {
            return 0.85F * std::sqrt((a_y + 1.0F) / 2.0F);
          }

          return 0.0F;
        };

        if (a_name != "hyperboloid_two_sheets") {
          a_list->AddLine(P(float(side) * x(y0), y0), P(float(side) * x(y1), y1), a_line, w);
        }
      }
    }

    if (a_name == "hyperboloid") {
      ellipse(a_list, P(0, -1), 0.8F * r, 0.2F * r, a_line, thin);
      arc(a_list, P(0, 1), 0.8F * r, 0.2F * r, 0.0F, Pi, a_line, thin);
    }
    else if (a_name == "paraboloid") {
      ellipse(a_list, P(0, 1), 0.85F * r, 0.2F * r, a_line, thin);
    }
    else {
      arc(a_list, P(0, -1.3F), 0.8F * r, 0.9F * r, 0.15F * Pi, 0.85F * Pi, a_line, w);
      arc(a_list, P(0, 1.3F), 0.8F * r, 0.9F * r, 1.15F * Pi, 1.85F * Pi, a_line, w);
    }
  }
  else if (a_name == "vesica") {
    lens(a_list, a_c, r, 0.5F * r, a_fill);
    a_list->PathArcTo(ImVec2(a_c.x - 0.5F * r, a_c.y), r, -Pi / 3.0F, Pi / 3.0F, 12);
    a_list->PathArcTo(ImVec2(a_c.x + 0.5F * r, a_c.y), r, 2.0F * Pi / 3.0F, 4.0F * Pi / 3.0F, 12);
    a_list->PathStroke(a_line, ImDrawFlags_Closed, w);
  }
  else if (a_name == "solid_angle") {
    a_list->PathLineTo(P(0, 0.8F));
    a_list->PathArcTo(P(0, 0.8F), 1.6F * r, -0.7F * Pi, -0.3F * Pi, 12);
    a_list->PathFillConvex(a_fill);
    a_list->PathLineTo(P(0, 0.8F));
    a_list->PathArcTo(P(0, 0.8F), 1.6F * r, -0.7F * Pi, -0.3F * Pi, 12);
    a_list->PathStroke(a_line, ImDrawFlags_Closed, w);
  }
  else if (a_name == "plane") {
    const ImVec2 quad[4] = {P(-0.5F, -0.5F), P(1, -0.5F), P(0.5F, 0.5F), P(-1, 0.5F)};

    a_list->AddConvexPolyFilled(quad, 4, a_fill);
    a_list->AddPolyline(quad, 4, a_line, ImDrawFlags_Closed, w);
    arrow(a_list, a_c, P(0, -1.1F), a_line, thin);
  }
  else if (a_name == "lattice") {
    for (int i = -1; i <= 1; i++) {
      for (int j = -1; j <= 1; j++) {
        a_list->AddCircleFilled(P(0.7F * float(i), 0.7F * float(j)), 0.22F * r, a_line);
      }
    }

    for (int i = -1; i <= 1; i++) {
      a_list->AddLine(P(-0.7F, 0.7F * float(i)), P(0.7F, 0.7F * float(i)), a_line, thin);
      a_list->AddLine(P(0.7F * float(i), -0.7F), P(0.7F * float(i), 0.7F), a_line, thin);
    }
  }
  else if (a_name == "revolve") {
    const ImVec2 profile[6] = {P(0, -0.7F), P(0.45F, -0.7F), P(0.3F, -0.1F), P(0.75F, 0.5F), P(0.6F, 0.9F), P(0, 0.9F)};

    a_list->AddConvexPolyFilled(profile, 4, a_fill);
    a_list->AddConvexPolyFilled(&profile[2], 4, a_fill);
    a_list->AddPolyline(profile, 6, a_line, ImDrawFlags_Closed, w);

    for (int i = 0; i < 7; i++) {
      a_list->AddLine(P(0, -1.1F + 0.32F * float(i)), P(0, -0.94F + 0.32F * float(i)), a_line, thin);
    }

    arc(a_list, P(0, -0.95F), 0.7F * r, 0.2F * r, 0.6F * Pi, 2.2F * Pi, a_line, thin);
    arrow(a_list, P(-0.45F, -0.83F), P(-0.62F, -0.9F), a_line, thin);
  }
  else if (a_name == "extrude") {
    const std::vector<ImVec2> front = polygon(P(-0.25F, 0.25F), 0.65F * r, 5, -0.5F * Pi);
    const std::vector<ImVec2> back  = polygon(P(0.25F, -0.25F), 0.65F * r, 5, -0.5F * Pi);

    a_list->AddPolyline(back.data(), 5, a_line, ImDrawFlags_Closed, thin);

    for (size_t i = 0; i < 5; i++) {
      a_list->AddLine(front[i], back[i], a_line, thin);
    }

    a_list->AddConvexPolyFilled(front.data(), 5, a_fill);
    a_list->AddPolyline(front.data(), 5, a_line, ImDrawFlags_Closed, w);
  }
  else if (a_name == "mesh") {
    const ImVec2 v[6] = {P(0, -1), P(0.9F, -0.4F), P(0.7F, 0.8F), P(-0.5F, 0.9F), P(-0.95F, -0.2F), P(0.05F, 0.05F)};

    a_list->AddConvexPolyFilled(v, 5, a_fill);
    a_list->AddPolyline(v, 5, a_line, ImDrawFlags_Closed, w);

    for (int i = 0; i < 5; i++) {
      a_list->AddLine(v[5], v[i], a_line, thin);
    }
  }
  else if (a_name == "union" || a_name == "bvh_union") {
    a_list->AddCircleFilled(P(-0.35F, 0), 0.65F * r, a_fill);
    a_list->AddCircleFilled(P(0.35F, 0), 0.65F * r, a_fill);
    a_list->AddCircle(P(-0.35F, 0), 0.65F * r, a_line, 0, thin);
    a_list->AddCircle(P(0.35F, 0), 0.65F * r, a_line, 0, thin);
  }
  else if (a_name == "intersection" || a_name == "smooth_intersection") {
    a_list->AddCircle(P(-0.35F, 0), 0.65F * r, a_line, 0, thin);
    a_list->AddCircle(P(0.35F, 0), 0.65F * r, a_line, 0, thin);
    lens(a_list, a_c, 0.65F * r, 0.35F * r, a_line);
  }
  else if (a_name == "difference" || a_name == "bvh_difference") {
    a_list->AddCircleFilled(P(-0.3F, 0), 0.7F * r, a_line);
    a_list->AddCircleFilled(P(0.4F, 0), 0.6F * r, a_back);
    a_list->AddCircle(P(0.4F, 0), 0.6F * r, a_line, 0, thin);
  }
  else if (a_name == "translate") {
    a_list->AddCircle(P(-0.55F, 0.4F), 0.3F * r, a_line, 0, thin);
    a_list->AddCircleFilled(P(0.55F, -0.4F), 0.3F * r, a_fill);
    a_list->AddCircle(P(0.55F, -0.4F), 0.3F * r, a_line, 0, w);
    arrow(a_list, P(-0.3F, 0.2F), P(0.25F, -0.2F), a_line, w);
  }
  else if (a_name == "rotate") {
    arc(a_list, a_c, 0.75F * r, 0.75F * r, -0.9F * Pi, 0.5F * Pi, a_line, w);
    arrow(a_list, P(-0.3F, 0.72F), P(0.0F, 0.76F), a_line, w);
    a_list->AddCircleFilled(a_c, 0.15F * r, a_line);
  }
  else if (a_name == "scale") {
    a_list->AddRect(P(-0.9F, 0.1F), P(-0.1F, 0.9F), a_line, 0.0F, 0, thin);
    a_list->AddRectFilled(P(-0.9F, -0.9F), P(0.9F, 0.9F), a_fill);
    arrow(a_list, P(-0.2F, 0.2F), P(0.75F, -0.75F), a_line, w);
  }
  else if (a_name == "reflect") {
    const ImVec2 left[3]  = {P(-0.15F, -0.7F), P(-0.15F, 0.7F), P(-0.9F, 0.7F)};
    const ImVec2 right[3] = {P(0.15F, -0.7F), P(0.9F, 0.7F), P(0.15F, 0.7F)};

    a_list->AddConvexPolyFilled(left, 3, a_fill);
    a_list->AddPolyline(left, 3, a_line, ImDrawFlags_Closed, w);
    a_list->AddPolyline(right, 3, a_line, ImDrawFlags_Closed, thin);

    for (int i = 0; i < 6; i++) {
      a_list->AddLine(P(0, -1.0F + 0.36F * float(i)), P(0, -0.82F + 0.36F * float(i)), a_line, thin);
    }
  }
  else if (a_name == "offset") {
    a_list->AddCircleFilled(a_c, 0.55F * r, a_fill);
    a_list->AddCircle(a_c, 0.55F * r, a_line, 0, w);

    for (int i = 0; i < 16; i += 2) {
      a_list->PathArcTo(a_c, r, 2.0F * Pi * float(i) / 16.0F, 2.0F * Pi * float(i + 1) / 16.0F, 3);
      a_list->PathStroke(a_line, 0, thin);
    }
  }
  else if (a_name == "annular") {
    a_list->AddCircle(a_c, 0.75F * r, a_fill, 0, 0.3F * r);
    a_list->AddCircle(a_c, 0.9F * r, a_line, 0, thin);
    a_list->AddCircle(a_c, 0.6F * r, a_line, 0, thin);
  }
  else if (a_name == "elongate") {
    a_list->AddRectFilled(P(-0.9F, -0.45F), P(0.9F, 0.45F), a_fill, 0.45F * r);
    a_list->AddRect(P(-0.9F, -0.45F), P(0.9F, 0.45F), a_line, 0.45F * r, 0, w);
    arrow(a_list, a_c, P(0.6F, 0), a_line, thin);
    arrow(a_list, a_c, P(-0.6F, 0), a_line, thin);
  }
  else if (a_name == "blur" || a_name == "mollify") {
    const ImVec4 fill = ImGui::ColorConvertU32ToFloat4(a_fill);

    for (int i = 4; i >= 1; i--) {
      const ImVec4 soft(fill.x, fill.y, fill.z, fill.w * 0.5F);

      if (a_name == "blur") {
        a_list->AddCircleFilled(a_c, (0.45F + 0.13F * float(i)) * r, ImGui::GetColorU32(soft));
      }
      else {
        const float s = (0.4F + 0.13F * float(i));

        a_list->AddRectFilled(P(-s, -s), P(s, s), ImGui::GetColorU32(soft), 0.25F * float(i) * r);
      }
    }

    if (a_name == "blur") {
      a_list->AddCircle(a_c, 0.5F * r, a_line, 0, w);
    }
    else {
      a_list->AddRect(P(-0.5F, -0.5F), P(0.5F, 0.5F), a_line, 0.15F * r, 0, w);
    }
  }
  else if (a_name == "complement") {
    a_list->AddRectFilled(P(-1, -1), P(1, 1), a_fill);
    a_list->AddCircleFilled(a_c, 0.55F * r, a_back);
    a_list->AddCircle(a_c, 0.55F * r, a_line, 0, w);
  }
  else if (a_name == "capped_torus") {
    a_list->PathArcTo(a_c, 0.8F * r, 0.85F * Pi, 2.15F * Pi, 20);
    a_list->PathStroke(a_fill, 0, 0.35F * r);
    a_list->PathArcTo(a_c, 0.98F * r, 0.85F * Pi, 2.15F * Pi, 20);
    a_list->PathStroke(a_line, 0, thin);
    a_list->PathArcTo(a_c, 0.62F * r, 0.85F * Pi, 2.15F * Pi, 20);
    a_list->PathStroke(a_line, 0, thin);
  }
  else if (a_name == "rounded_cylinder") {
    a_list->AddRectFilled(P(-0.65F, -0.85F), P(0.65F, 0.85F), a_fill, 0.3F * r);
    a_list->AddRect(P(-0.65F, -0.85F), P(0.65F, 0.85F), a_line, 0.3F * r, 0, w);
    arc(a_list, P(0, -0.55F), 0.65F * r, 0.18F * r, 0.0F, Pi, a_line, thin);
  }
  else if (a_name == "tube") {
    a_list->AddRectFilled(P(-0.7F, -0.75F), P(0.7F, 0.75F), a_fill);
    a_list->AddEllipseFilled(P(0, 0.75F), ImVec2(0.7F * r, 0.22F * r), a_fill);
    a_list->AddEllipseFilled(P(0, -0.75F), ImVec2(0.7F * r, 0.22F * r), a_fill);
    ellipse(a_list, P(0, -0.75F), 0.7F * r, 0.22F * r, a_line, w);
    a_list->AddEllipseFilled(P(0, -0.75F), ImVec2(0.4F * r, 0.12F * r), a_back);
    ellipse(a_list, P(0, -0.75F), 0.4F * r, 0.12F * r, a_line, thin);
    arc(a_list, P(0, 0.75F), 0.7F * r, 0.22F * r, 0.0F, Pi, a_line, w);
    a_list->AddLine(P(-0.7F, -0.75F), P(-0.7F, 0.75F), a_line, w);
    a_list->AddLine(P(0.7F, -0.75F), P(0.7F, 0.75F), a_line, w);
  }
  else if (a_name == "capped_cone" || a_name == "round_cone") {
    const bool   round   = a_name == "round_cone";
    const ImVec2 quad[4] = {P(-0.35F, -0.7F), P(0.35F, -0.7F), P(0.8F, 0.7F), P(-0.8F, 0.7F)};

    if (round) {
      a_list->AddCircleFilled(P(0, -0.65F), 0.32F * r, a_fill);
      a_list->AddCircleFilled(P(0, 0.45F), 0.55F * r, a_fill);
      a_list->AddCircle(P(0, -0.65F), 0.32F * r, a_line, 0, w);
      a_list->AddCircle(P(0, 0.45F), 0.55F * r, a_line, 0, w);
      a_list->AddLine(P(-0.31F, -0.7F), P(-0.54F, 0.37F), a_line, w);
      a_list->AddLine(P(0.31F, -0.7F), P(0.54F, 0.37F), a_line, w);
    }
    else {
      a_list->AddConvexPolyFilled(quad, 4, a_fill);
      a_list->AddEllipseFilled(P(0, 0.7F), ImVec2(0.8F * r, 0.22F * r), a_fill);
      ellipse(a_list, P(0, -0.7F), 0.35F * r, 0.1F * r, a_line, w);
      arc(a_list, P(0, 0.7F), 0.8F * r, 0.22F * r, 0.0F, Pi, a_line, w);
      a_list->AddLine(quad[0], quad[3], a_line, w);
      a_list->AddLine(quad[1], quad[2], a_line, w);
    }
  }
  else if (a_name == "pyramid") {
    const ImVec2 apex    = P(0, -1);
    const ImVec2 base[4] = {P(-0.9F, 0.5F), P(0.2F, 0.85F), P(0.9F, 0.45F), P(-0.2F, 0.2F)};
    const ImVec2 face[3] = {apex, base[0], base[1]};
    const ImVec2 side[3] = {apex, base[1], base[2]};

    a_list->AddConvexPolyFilled(face, 3, a_fill);
    a_list->AddConvexPolyFilled(side, 3, a_fill);
    a_list->AddLine(base[0], base[1], a_line, w);
    a_list->AddLine(base[1], base[2], a_line, w);
    a_list->AddLine(base[2], base[3], a_line, thin);
    a_list->AddLine(base[3], base[0], a_line, thin);

    for (const ImVec2& corner : base) {
      a_list->AddLine(apex, corner, a_line, &corner == &base[3] ? thin : w);
    }
  }
  else if (a_name == "superellipsoid") {
    a_list->AddRectFilled(P(-0.85F, -0.85F), P(0.85F, 0.85F), a_fill, 0.6F * r);
    a_list->AddRect(P(-0.85F, -0.85F), P(0.85F, 0.85F), a_line, 0.6F * r, 0, w);
    arc(a_list, a_c, 0.85F * r, 0.25F * r, 0.0F, Pi, a_line, thin);
  }
  else if (a_name == "cut_hollow_sphere") {
    a_list->PathArcTo(a_c, r, -0.2F * Pi, 1.2F * Pi, 20);
    a_list->PathStroke(a_fill, 0, 0.25F * r);
    a_list->PathArcTo(a_c, 1.1F * r, -0.2F * Pi, 1.2F * Pi, 20);
    a_list->PathStroke(a_line, 0, w);
    a_list->PathArcTo(a_c, 0.88F * r, -0.2F * Pi, 1.2F * Pi, 20);
    a_list->PathStroke(a_line, 0, thin);
  }
  else if (a_name == "polygon_prism") {
    const std::vector<ImVec2> top    = polygon(P(0, -0.55F), 0.75F * r, 6, 0.0F);
    const std::vector<ImVec2> bottom = polygon(P(0, 0.55F), 0.75F * r, 6, 0.0F);

    for (size_t i = 0; i < 6; i++) {
      const ImVec2 squashTop(top[i].x, a_c.y - 0.55F * r + 0.35F * (top[i].y - (a_c.y - 0.55F * r)));
      const ImVec2 squashBottom(bottom[i].x, a_c.y + 0.55F * r + 0.35F * (bottom[i].y - (a_c.y + 0.55F * r)));
      const size_t j = (i + 1) % 6;
      const ImVec2 nextTop(top[j].x, a_c.y - 0.55F * r + 0.35F * (top[j].y - (a_c.y - 0.55F * r)));
      const ImVec2 nextBottom(bottom[j].x, a_c.y + 0.55F * r + 0.35F * (bottom[j].y - (a_c.y + 0.55F * r)));
      const ImVec2 quad[4] = {squashTop, nextTop, nextBottom, squashBottom};

      a_list->AddConvexPolyFilled(quad, 4, a_fill);
      a_list->AddLine(squashTop, nextTop, a_line, w);

      if (squashBottom.y >= a_c.y + 0.55F * r) {
        a_list->AddLine(squashBottom, nextBottom, a_line, w);
      }
      if (i == 0 || i == 3) {
        a_list->AddLine(squashTop, squashBottom, a_line, w);
      }
    }
  }
  else if (a_name == "helix") {
    constexpr int steps = 48;

    for (int i = 0; i < steps; i++) {
      const float t0    = 6.0F * Pi * float(i) / float(steps);
      const float t1    = 6.0F * Pi * float(i + 1) / float(steps);
      const bool  front = std::sin(0.5F * (t0 + t1)) > 0.0F;

      a_list->AddLine(P(0.75F * std::cos(t0), -0.9F + 1.8F * float(i) / float(steps) + 0.2F * std::sin(t0)),
                      P(0.75F * std::cos(t1), -0.9F + 1.8F * float(i + 1) / float(steps) + 0.2F * std::sin(t1)),
                      front ? a_line : a_fill,
                      front ? w : thin);
    }
  }
  else if (a_name == "perlin") {
    a_list->PathLineTo(P(-1.0F, 0.9F));

    for (int i = 0; i <= 16; i++) {
      const float x = -1.0F + 2.0F * float(i) / 16.0F;
      const float y = 0.1F * std::sin(5.0F * x) + 0.25F * std::sin(2.3F * x + 1.0F) - 0.15F * std::cos(9.0F * x);

      a_list->PathLineTo(P(x, y));
    }

    a_list->PathLineTo(P(1.0F, 0.9F));
    a_list->PathFillConcave(a_fill);

    for (int i = 0; i < 16; i++) {
      const float x0 = -1.0F + 2.0F * float(i) / 16.0F;
      const float x1 = -1.0F + 2.0F * float(i + 1) / 16.0F;
      const auto  y  = [](const float a_x) {
        return 0.1F * std::sin(5.0F * a_x) + 0.25F * std::sin(2.3F * a_x + 1.0F) - 0.15F * std::cos(9.0F * a_x);
      };

      a_list->AddLine(P(x0, y(x0)), P(x1, y(x1)), a_line, w);
    }
  }
  else if (a_name == "meshes") {
    for (int k = 1; k >= 0; k--) {
      const float  dx   = 0.35F * float(k) - 0.15F;
      const float  dy   = -0.35F * float(k) + 0.15F;
      const ImVec2 v[4] = {
        P(dx - 0.1F, dy - 0.75F), P(dx + 0.65F, dy - 0.2F), P(dx + 0.25F, dy + 0.7F), P(dx - 0.7F, dy + 0.3F)};

      a_list->AddConvexPolyFilled(v, 4, k == 0 ? a_fill : a_back);
      a_list->AddPolyline(v, 4, a_line, ImDrawFlags_Closed, k == 0 ? w : thin);
      a_list->AddLine(v[0], v[2], a_line, thin);
    }
  }
  else if (a_name == "spheres") {
    // A small pile of balls: the back ones first, so that the front ones overlap them.
    const ImVec2 c[5] = {P(-0.45F, -0.35F), P(0.4F, -0.4F), P(0, 0.05F), P(-0.5F, 0.5F), P(0.45F, 0.45F)};
    const float  s[5] = {0.38F, 0.36F, 0.42F, 0.34F, 0.36F};

    for (int i = 0; i < 5; i++) {
      a_list->AddCircleFilled(c[i], s[i] * r, i == 2 ? a_fill : a_back);
      a_list->AddCircle(c[i], s[i] * r, a_line, 0, i == 2 ? w : thin);
    }
  }
  else if (a_name == "smooth_union" || a_name == "smooth_difference") {
    const bool cut = a_name == "smooth_difference";

    a_list->AddCircleFilled(P(-0.35F, 0), 0.65F * r, cut ? a_line : a_fill);

    if (cut) {
      a_list->AddCircleFilled(P(0.45F, 0), 0.6F * r, a_back);
      a_list->AddCircle(P(0.45F, 0), 0.6F * r, a_line, 0, thin);
      a_list->AddCircleFilled(P(-0.17F, -0.48F), 0.12F * r, a_back);
      a_list->AddCircleFilled(P(-0.17F, 0.48F), 0.12F * r, a_back);
    }
    else {
      a_list->AddCircleFilled(P(0.35F, 0), 0.65F * r, a_fill);
      a_list->AddRectFilled(P(-0.2F, -0.62F), P(0.2F, 0.62F), a_fill);
      arc(a_list, P(-0.35F, 0), 0.65F * r, 0.65F * r, 0.6F * Pi, 1.4F * Pi, a_line, thin);
      arc(a_list, P(0.35F, 0), 0.65F * r, 0.65F * r, -0.4F * Pi, 0.4F * Pi, a_line, thin);
      arc(a_list, P(0, -1.0F), 0.45F * r, 0.4F * r, 0.15F * Pi, 0.85F * Pi, a_line, thin);
      arc(a_list, P(0, 1.0F), 0.45F * r, 0.4F * r, 1.15F * Pi, 1.85F * Pi, a_line, thin);
    }
  }
  else if (a_name == "repeat") {
    for (int i = -1; i <= 1; i++) {
      a_list->AddCircleFilled(P(0.65F * float(i), 0.35F * float(i)), 0.28F * r, i == 0 ? a_fill : a_back);
      a_list->AddCircle(P(0.65F * float(i), 0.35F * float(i)), 0.28F * r, a_line, 0, i == 0 ? w : thin);
    }
  }
  else {
    a_list->AddCircle(a_c, r, a_line, 0, w);
  }
}

// The activity bar's icon of a mode.
inline void
drawModeIcon(ImDrawList* a_list, const ImVec2 a_c, const float a_r, const Mode a_mode, const ImU32 a_line)
{
  using namespace CreatorDetail;

  const float w = a_r > 11.0F ? 1.6F * a_r / 11.0F : 1.6F;

  const auto P = [&](const float a_x, const float a_y) { return at(a_c, a_r, a_x, a_y); };

  switch (a_mode) {
  case Mode::Create: {
    a_list->AddCircle(P(-0.25F, 0.2F), 0.55F * a_r, a_line, 0, w);
    a_list->AddRect(P(-0.1F, -0.85F), P(0.75F, 0.0F), a_line, 0.0F, 0, w);
    a_list->AddLine(P(0.45F, 0.45F), P(0.45F, 1.0F), a_line, w);
    a_list->AddLine(P(0.17F, 0.72F), P(0.73F, 0.72F), a_line, w);

    break;
  }
  case Mode::Tree: {
    // A tree: a root over two nodes, the left one over two leaves.
    const ImVec2 root = P(0.0F, -0.75F);
    const ImVec2 a    = P(-0.5F, 0.0F);
    const ImVec2 b    = P(0.55F, 0.0F);
    const ImVec2 c    = P(-0.8F, 0.75F);
    const ImVec2 d    = P(-0.2F, 0.75F);

    a_list->AddLine(root, a, a_line, w);
    a_list->AddLine(root, b, a_line, w);
    a_list->AddLine(a, c, a_line, w);
    a_list->AddLine(a, d, a_line, w);

    for (const ImVec2 node : {root, a, b, c, d}) {
      a_list->AddCircleFilled(node, 0.2F * a_r, a_line);
    }

    break;
  }
  case Mode::Labels: {
    // A tag: a surface's label.
    const ImVec2 tag[5] = {P(-0.9F, 0.0F), P(-0.35F, -0.6F), P(0.85F, -0.6F), P(0.85F, 0.6F), P(-0.35F, 0.6F)};

    a_list->AddPolyline(tag, 5, a_line, ImDrawFlags_Closed, w);
    a_list->AddCircle(P(-0.3F, 0.0F), 0.16F * a_r, a_line, 0, w);

    break;
  }
  case Mode::Domain: {
    // A box (the domain) holding a body (a subdomain), one side drawn bold (a surface group).
    a_list->AddRect(P(-0.85F, -0.85F), P(0.85F, 0.85F), a_line, 0.0F, 0, w);
    a_list->AddLine(P(-0.85F, -0.85F), P(-0.85F, 0.85F), a_line, 2.6F * w);
    a_list->AddCircleFilled(P(0.15F, 0.1F), 0.42F * a_r, a_line);

    break;
  }
  case Mode::Regions: {
    // A block: the bulk a region fills.
    const ImVec2 top[4]   = {P(0, -0.9F), P(0.85F, -0.45F), P(0, 0.0F), P(-0.85F, -0.45F)};
    const ImVec2 left[4]  = {P(-0.85F, -0.45F), P(0, 0.0F), P(0, 0.95F), P(-0.85F, 0.5F)};
    const ImVec2 right[4] = {P(0, 0.0F), P(0.85F, -0.45F), P(0.85F, 0.5F), P(0, 0.95F)};
    const ImVec4 line     = ImGui::ColorConvertU32ToFloat4(a_line);

    a_list->AddConvexPolyFilled(left, 4, ImGui::GetColorU32(ImVec4(line.x, line.y, line.z, 0.55F * line.w)));
    a_list->AddConvexPolyFilled(right, 4, ImGui::GetColorU32(ImVec4(line.x, line.y, line.z, 0.3F * line.w)));
    a_list->AddConvexPolyFilled(top, 4, ImGui::GetColorU32(ImVec4(line.x, line.y, line.z, 0.8F * line.w)));
    a_list->AddPolyline(top, 4, a_line, ImDrawFlags_Closed, w);
    a_list->AddPolyline(left, 4, a_line, ImDrawFlags_Closed, w);
    a_list->AddPolyline(right, 4, a_line, ImDrawFlags_Closed, w);

    break;
  }
  case Mode::Params: {
    const float knob[3] = {-0.3F, 0.4F, -0.1F};

    for (int i = 0; i < 3; i++) {
      const float y = -0.6F + 0.6F * float(i);

      a_list->AddLine(P(-0.85F, y), P(0.85F, y), a_line, w);
      a_list->AddCircleFilled(P(knob[i], y), 0.18F * a_r, a_line);
    }

    break;
  }
  case Mode::View: {
    a_list->PathArcTo(P(0, 0.9F), 1.3F * a_r, -0.78F * Pi, -0.22F * Pi, 12);
    a_list->PathArcTo(P(0, -0.9F), 1.3F * a_r, 0.22F * Pi, 0.78F * Pi, 12);
    a_list->PathStroke(a_line, ImDrawFlags_Closed, w);
    a_list->AddCircleFilled(a_c, 0.3F * a_r, a_line);

    break;
  }
  case Mode::Analyze: {
    // A cube cut by a plane: the section through the model.
    const ImVec4 line     = ImGui::ColorConvertU32ToFloat4(a_line);
    const ImVec2 plane[4] = {P(-1.0F, 0.35F), P(0.25F, -0.95F), P(1.0F, -0.35F), P(-0.25F, 0.95F)};

    a_list->AddRect(P(-0.7F, -0.7F), P(0.7F, 0.7F), a_line, 0.0F, 0, w);
    a_list->AddConvexPolyFilled(plane, 4, ImGui::GetColorU32(ImVec4(line.x, line.y, line.z, 0.45F * line.w)));
    a_list->AddPolyline(plane, 4, a_line, ImDrawFlags_Closed, w);

    break;
  }
  default: {
    break;
  }
  }
}

// A built-in's name as the palette shows it: words, not underscores.
inline std::string
tileName(const std::string_view a_name)
{
  std::string name(a_name);

  for (char& c : name) {
    c = c == '_' ? ' ' : c;
  }

  return name;
}

// A tile of the palette: the built-in's icon over its name, a_size square, grayed when not enabled; with a_drag, it can
// be dragged, carrying its name as a payload of that type. Returns whether it was clicked.
inline bool
tile(const char* a_name, const bool a_enabled, const float a_size, const char* a_drag = nullptr)
{
  ImGui::PushID(a_name);

  const ImVec2 lo = ImGui::GetCursorScreenPos();
  const ImVec2 hi(lo.x + a_size, lo.y + a_size);

  ImGui::BeginDisabled(!a_enabled);

  const bool clicked = ImGui::InvisibleButton("tile", ImVec2(a_size, a_size));
  const bool hovered = ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled);
  const bool held    = ImGui::IsItemActive();

  if (a_drag != nullptr && a_enabled && ImGui::BeginDragDropSource()) {
    ImGui::SetDragDropPayload(a_drag, a_name, std::char_traits<char>::length(a_name) + 1U);
    ImGui::Text("%s", tileName(a_name).c_str());
    ImGui::EndDragDropSource();
  }

  ImGui::EndDisabled();

  ImDrawList*  list  = ImGui::GetWindowDrawList();
  const ImU32  back  = ImGui::GetColorU32(held      ? ImGuiCol_ButtonActive
                                        : hovered ? ImGuiCol_ButtonHovered
                                                  : ImGuiCol_Button);
  const float  alpha = a_enabled ? 1.0F : 0.35F;
  const ImVec4 text  = ImGui::GetStyleColorVec4(ImGuiCol_Text);
  const ImVec4 tint  = ImGui::GetStyleColorVec4(ImGuiCol_CheckMark);
  const ImU32  line  = ImGui::GetColorU32(ImVec4(text.x, text.y, text.z, alpha));
  const ImU32  fill  = ImGui::GetColorU32(ImVec4(tint.x, tint.y, tint.z, 0.45F * alpha));

  list->AddRectFilled(lo, hi, back, ImGui::GetStyle().FrameRounding);

  const float  font = ImGui::GetFontSize();
  const float  icon = 0.5F * (a_size - 1.7F * font);
  const ImVec2 c(0.5F * (lo.x + hi.x), lo.y + 0.08F * a_size + icon);

  drawIcon(list, c, icon, a_name, line, fill, back);

  // The name under the icon, small enough to fit, two lines at most.
  const std::string name = tileName(a_name);
  const float       wrap = a_size - 6.0F;
  ImFont*           f    = ImGui::GetFont();

  // Small enough that its longest word fits the tile's width.
  float  scale = 0.8F;
  size_t start = 0;

  while (start < name.size()) {
    const size_t end  = name.find(' ', start) == std::string::npos ? name.size() : name.find(' ', start);
    const float  full = f->CalcTextSizeA(font, 1.0e6F, 0.0F, name.c_str() + start, name.c_str() + end).x;

    scale = full * scale > 0.95F * wrap ? 0.95F * wrap / full : scale;
    start = end + 1;
  }

  const ImVec2 size = f->CalcTextSizeA(scale * font, wrap, wrap, name.c_str());
  const ImVec2 where(lo.x + 0.5F * (a_size - size.x), hi.y - size.y - 3.0F);

  list->AddText(f, scale * font, where, line, name.c_str(), nullptr, wrap);

  ImGui::PopID();

  return clicked && a_enabled;
}

} // namespace Studio

#endif

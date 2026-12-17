// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// The viewer without a window (Render::Viewer): input events and panel actions change the camera, the section plane,
// what is picked and what is shown, as the window's keys and clicks do, and update() renders the frames.

#include "EBGeometry.hpp"
#include "TestFloatingPointUtils.hpp"
#include "TestUtilities.hpp"

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <string>
#include <thread>
#include <vector>

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

using namespace EBGeometry;

namespace {

// Small frames, so that a render takes no time.
template <class T>
Render::Settings<T>
smallFrame()
{
  Render::Settings<T> settings;

  settings.m_width  = 64;
  settings.m_height = 48;

  return settings;
}

// Whether any message holds a text.
inline bool
said(const std::vector<std::string>& a_messages, const std::string& a_text)
{
  for (const std::string& message : a_messages) {
    if (message.find(a_text) != std::string::npos) {
      return true;
    }
  }

  return false;
}

} // namespace

TEMPLATE_TEST_CASE("Viewer: update() renders a preview, and the refined frame once nothing moves",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const SphereSDF<T> sphere(Vec3T<T>::zeros(), T(1));

  Render::Viewer<SphereSDF<T>> viewer(sphere, Render::Camera<T>::fit(sphere.computeBoundingVolume()), smallFrame<T>());

  CHECK(viewer.frameNumber() == 0U);

  // The first update renders a preview, at most the frame's size.
  CHECK(viewer.update());
  CHECK(viewer.frameNumber() == 1U);
  CHECK(viewer.frame().m_width <= 64U);
  CHECK(viewer.frame().m_height <= 48U);
  CHECK(!viewer.status().empty());
  CHECK(viewer.title().find("preview") != std::string::npos);

  // Left alone, the refinement on the background thread ends in the full frame at the frame's size.
  for (int pass = 0;
       pass < 2000 && !(viewer.frame().m_width == 64U && viewer.title().find("full frame") != std::string::npos);
       pass++) {
    std::this_thread::sleep_for(std::chrono::milliseconds(2));

    (void)viewer.update();
  }

  CHECK(viewer.frame().m_width == 64U);
  CHECK(viewer.frame().m_height == 48U);
  CHECK(viewer.frameNumber() >= 2U);

  // A new size renders again, at it.
  viewer.resize(32, 24);

  CHECK(viewer.update());
  CHECK(viewer.settings().m_width == 32U);
  CHECK(viewer.settings().m_height == 24U);
  CHECK(viewer.frame().m_width <= 32U);
}

TEMPLATE_TEST_CASE("Viewer: a drag orbits the camera, a middle drag pans it, the wheel zooms",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const SphereSDF<T>      sphere(Vec3T<T>::zeros(), T(1));
  const Render::Camera<T> start = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  Render::Viewer<SphereSDF<T>> viewer(sphere, start, smallFrame<T>());

  (void)viewer.update();

  // 0.4 degrees per unit of pointer motion: 20 to the right turns the camera 8 degrees, 10 down tilts it 4.
  viewer.pointerDown(10, 10, Render::Button::Left, Render::Modifiers());
  viewer.pointerMove(30, 20, Render::Modifiers());
  viewer.pointerUp(30, 20, Render::Button::Left, Render::Modifiers());

  CHECK_THAT(viewer.camera().m_yaw, withinAbsT<T>(start.m_yaw - T(8), looseMargin<T>()));
  CHECK_THAT(viewer.camera().m_pitch, withinAbsT<T>(start.m_pitch + T(4), looseMargin<T>()));
  CHECK_THAT(viewer.camera().m_distance, withinAbsT<T>(start.m_distance, looseMargin<T>()));

  // A drag (not a click) picks nothing.
  CHECK(!viewer.selection().m_picked);

  // On a high-DPI display, twice the pixels turn the camera as far.
  viewer.setCamera(start);
  viewer.resize(64, 48, 2.0F);
  viewer.pointerDown(10, 10, Render::Button::Left, Render::Modifiers());
  viewer.pointerMove(50, 10, Render::Modifiers());
  viewer.pointerUp(50, 10, Render::Button::Left, Render::Modifiers());

  CHECK_THAT(viewer.camera().m_yaw, withinAbsT<T>(start.m_yaw - T(8), looseMargin<T>()));

  // A middle drag moves the target, not the angles.
  viewer.setCamera(start);
  viewer.pointerDown(10, 10, Render::Button::Middle, Render::Modifiers());
  viewer.pointerMove(30, 10, Render::Modifiers());
  viewer.pointerUp(30, 10, Render::Button::Middle, Render::Modifiers());

  CHECK(viewer.camera().m_yaw == start.m_yaw);
  CHECK((viewer.camera().m_target - start.m_target).length() > T(0));

  // The wheel rolled up over the background zooms in by a tenth.
  viewer.setCamera(start);
  viewer.wheel(1, 1, 1, Render::Modifiers());

  CHECK_THAT(viewer.camera().m_distance, withinAbsT<T>(T(0.9) * start.m_distance, looseMargin<T>()));

  // A right drag draws a rectangle the view zooms to. Over the sphere, the camera aims at the surface under the
  // rectangle's middle and comes half as far from it as the surface was (the rectangle one half as wide and high as the
  // 64 x 48 frame), from outside the sphere. With Ctrl held it moves the light instead, and the camera stays.
  viewer.setCamera(start);

  (void)viewer.update();

  viewer.pointerDown(16, 12, Render::Button::Right, Render::Modifiers());
  viewer.pointerMove(48, 36, Render::Modifiers());
  viewer.pointerUp(48, 36, Render::Button::Right, Render::Modifiers());

  {
    Vec3T<T> forward;
    Vec3T<T> right;
    Vec3T<T> up;

    start.frame(forward, right, up);

    const Render::Camera<T>& zoomed = viewer.camera();

    CHECK_THAT(zoomed.m_target.length(), withinAbsT<T>(T(1), 1e-2));
    CHECK_THAT(zoomed.m_distance,
               withinAbsT<T>(T(0.5) * dot(zoomed.m_target - start.eye(), forward), looseMargin<T>()));
    CHECK(sphere.signedDistance(zoomed.eye()) > T(0));
  }

  // Off the middle: what lay under the rectangle's middle, at the target's depth, is in the middle of the frame after.
  viewer.setCamera(start);

  Vec3T<T> origin;
  Vec3T<T> along;

  viewer.ray(16.0F, 12.0F, origin, along);

  Vec3T<T> forward;
  Vec3T<T> right;
  Vec3T<T> up;

  start.frame(forward, right, up);

  const Vec3T<T> framed = origin + (dot(start.m_target - origin, forward) / dot(along, forward)) * along;

  viewer.pointerDown(0, 0, Render::Button::Right, Render::Modifiers());
  viewer.pointerMove(32, 24, Render::Modifiers());
  viewer.pointerUp(32, 24, Render::Button::Right, Render::Modifiers());

  float x = 0.0F;
  float y = 0.0F;

  REQUIRE(viewer.project(framed, x, y));
  CHECK_THAT(double(x), Catch::Matchers::WithinAbs(32.0, 1e-2));
  CHECK_THAT(double(y), Catch::Matchers::WithinAbs(24.0, 1e-2));

  viewer.setCamera(start);

  Render::Modifiers ctrl;

  ctrl.m_ctrl = true;

  const Vec3T<T> light = viewer.settings().m_light;

  viewer.pointerDown(30, 40, Render::Button::Right, ctrl);
  viewer.pointerMove(50, 20, ctrl);
  viewer.pointerUp(50, 20, Render::Button::Right, ctrl);

  CHECK(viewer.camera().m_distance == start.m_distance);
  CHECK((viewer.settings().m_light - light).length() > T(0));

  // 1, 2, 3 look from the front (yaw 0), the right (yaw 90) and the top (pitch 90); pressed again, from the other
  // side; a third time, back.
  const Render::Modifiers none;

  viewer.setCamera(start);
  viewer.key(Render::Key::Digit1, none);

  CHECK(viewer.camera().m_yaw == T(0));
  CHECK(viewer.camera().m_pitch == T(0));

  viewer.key(Render::Key::Digit1, none);

  CHECK(viewer.camera().m_yaw == T(180));
  CHECK(viewer.camera().m_pitch == T(0));

  viewer.key(Render::Key::Digit1, none);

  CHECK(viewer.camera().m_yaw == T(0));

  viewer.key(Render::Key::Digit2, none);
  viewer.key(Render::Key::Digit2, none);

  CHECK(viewer.camera().m_yaw == T(270));

  viewer.key(Render::Key::Digit3, none);

  CHECK(viewer.camera().m_pitch == T(90));

  viewer.key(Render::Key::Digit3, none);

  CHECK(viewer.camera().m_pitch == T(-90));
}

TEMPLATE_TEST_CASE("Viewer: M steps through the views, the depth view after the costs, and Shift + M back",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const SphereSDF<T> sphere(Vec3T<T>::zeros(), T(1));

  Render::Viewer<SphereSDF<T>> viewer(sphere, Render::Camera<T>::fit(sphere.computeBoundingVolume()), smallFrame<T>());

  Render::Modifiers none;
  Render::Modifiers shift;

  shift.m_shift = true;

  const Render::ViewMode forward[] = {Render::ViewMode::XRay,
                                      Render::ViewMode::CostHit,
                                      Render::ViewMode::CostCrossing,
                                      Render::ViewMode::Depth,
                                      Render::ViewMode::Shaded};

  REQUIRE(viewer.settings().m_viewMode == Render::ViewMode::Shaded);

  for (const Render::ViewMode mode : forward) {
    viewer.key(Render::Key::M, none);

    CHECK(viewer.settings().m_viewMode == mode);
  }

  viewer.key(Render::Key::M, shift);

  CHECK(viewer.settings().m_viewMode == Render::ViewMode::Depth);
}

TEMPLATE_TEST_CASE("Viewer: B steps through the looks from the one the settings have, given or set in the panel",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const SphereSDF<T> sphere(Vec3T<T>::zeros(), T(1));

  // Settings given with the dark grid look, as a front end's theme gives them.
  Render::Settings<T> given = smallFrame<T>();

  Render::setLook(given, Render::Look::DarkGrid);

  Render::Viewer<SphereSDF<T>> viewer(sphere, Render::Camera<T>::fit(sphere.computeBoundingVolume()), given);

  Render::Modifiers none;
  Render::Modifiers shift;

  shift.m_shift = true;

  // The look B gives a copy of the settings, to compare the viewer's with.
  const auto looksAs = [&](const Render::Look a_look) {
    Render::Settings<T> expected = viewer.settings();

    Render::setLook(expected, a_look);

    return Render::toCode(Render::Camera<T>(), expected) == Render::toCode(Render::Camera<T>(), viewer.settings());
  };

  // Shift and B go back from the dark grid to the mirror, B forward to the blueprint.
  viewer.key(Render::Key::B, shift);

  CHECK(looksAs(Render::Look::Mirror));

  viewer.key(Render::Key::B, none);
  viewer.key(Render::Key::B, none);

  CHECK(looksAs(Render::Look::Blueprint));

  // A look set from outside (a panel's widgets) is where the next step starts.
  Render::Settings<T> panel = viewer.settings();

  Render::setLook(panel, Render::Look::Studio);

  viewer.setSettings(panel);
  viewer.key(Render::Key::B, none);

  CHECK(looksAs(Render::Look::Mirror));
}

TEMPLATE_TEST_CASE("Viewer: project() draws a point where ray() looks, and sectionPlane() is the plane drawn",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const SphereSDF<T>      sphere(Vec3T<T>::zeros(), T(1));
  const Render::Camera<T> start = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  Render::Viewer<SphereSDF<T>> viewer(sphere, start, smallFrame<T>());

  for (const bool orthographic : {false, true}) {
    Render::Camera<T> camera = start;

    camera.m_orthographic = orthographic;

    viewer.setCamera(camera);

    // The target is drawn in the middle of the 64 x 48 frame.
    float x = -1.0F;
    float y = -1.0F;

    REQUIRE(viewer.project(camera.m_target, x, y));
    CHECK_THAT(double(x), Catch::Matchers::WithinAbs(32.0, 1e-3));
    CHECK_THAT(double(y), Catch::Matchers::WithinAbs(24.0, 1e-3));

    // A point along a pixel's ray is drawn at that pixel.
    Vec3T<T> origin;
    Vec3T<T> direction;

    viewer.ray(10.0F, 40.0F, origin, direction);

    CHECK_THAT(direction.length(), withinAbsT<T>(T(1), looseMargin<T>()));
    REQUIRE(viewer.project(origin + T(3) * direction, x, y));
    CHECK_THAT(double(x), Catch::Matchers::WithinAbs(10.0, 1e-2));
    CHECK_THAT(double(y), Catch::Matchers::WithinAbs(40.0, 1e-2));
  }

  // A point behind the eye is not drawn.
  float x = 0.0F;
  float y = 0.0F;

  viewer.setCamera(start);

  CHECK(!viewer.project(start.eye() + (start.eye() - start.m_target), x, y));

  // No plane until X cuts across x, through the middle of the sphere's box.
  Vec3T<T> point;
  Vec3T<T> normal;

  CHECK(!viewer.sectionPlane(point, normal));

  viewer.key(Render::Key::X, Render::Modifiers());

  REQUIRE(viewer.sectionPlane(point, normal));
  CHECK_THAT(std::abs(normal[0]), withinAbsT<T>(T(1), looseMargin<T>()));
  CHECK_THAT(point[0], withinAbsT<T>(T(0), looseMargin<T>()));

  // A plane given at an angle, moved along its normal by the offset.
  Render::SectionState<T> tilted = viewer.section();

  tilted.m_plane    = Render::SectionState<T>::Plane::AsGiven;
  tilted.m_point    = Vec3T<T>(T(0.25), T(0), T(0));
  tilted.m_normal   = Vec3T<T>(T(1), T(1), T(0));
  tilted.m_offset   = T(0.5);
  tilted.m_reversed = false;

  viewer.setSection(tilted);

  REQUIRE(viewer.sectionPlane(point, normal));

  const T half = std::sqrt(T(0.5));

  CHECK_THAT(normal[0], withinAbsT<T>(half, looseMargin<T>()));
  CHECK_THAT(normal[1], withinAbsT<T>(half, looseMargin<T>()));
  CHECK_THAT(point[0], withinAbsT<T>(T(0.25) + T(0.5) * half, looseMargin<T>()));
  CHECK_THAT(point[1], withinAbsT<T>(T(0.5) * half, looseMargin<T>()));
  CHECK(viewer.section().m_point == tilted.m_point);
}

TEMPLATE_TEST_CASE("Viewer: keys step the section plane, its side and its lines",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T       = TestType;
  using Section = Render::SectionState<T>;

  const SphereSDF<T> sphere(Vec3T<T>::zeros(), T(1));

  Render::Viewer<SphereSDF<T>> viewer(sphere, Render::Camera<T>::fit(sphere.computeBoundingVolume()), smallFrame<T>());

  Render::Modifiers ctrl;

  ctrl.m_ctrl = true;

  CHECK(viewer.section().m_plane == Section::Plane::Off);

  // X across x, then y, z and x again; Ctrl + X takes it away.
  viewer.key(Render::Key::X, Render::Modifiers());
  CHECK(viewer.section().m_plane == Section::Plane::AcrossX);

  viewer.key(Render::Key::X, Render::Modifiers());
  CHECK(viewer.section().m_plane == Section::Plane::AcrossY);

  viewer.key(Render::Key::X, Render::Modifiers());
  CHECK(viewer.section().m_plane == Section::Plane::AcrossZ);

  viewer.key(Render::Key::X, Render::Modifiers());
  CHECK(viewer.section().m_plane == Section::Plane::AcrossX);

  // N keeps the other side; Page Up moves the plane.
  viewer.key(Render::Key::N, Render::Modifiers());
  CHECK(viewer.section().m_reversed);

  viewer.key(Render::Key::PageUp, Render::Modifiers());
  CHECK(viewer.section().m_offset != T(0));

  // I steps the lines of equal distance (none given: past "as given").
  viewer.key(Render::Key::I, Render::Modifiers());
  CHECK(viewer.section().m_lines == Section::Lines::Coarse);

  // Shift + N: the clean cutaway, with no lines of equal distance and the side kept as it was; again, back.
  Render::Modifiers shift;

  shift.m_shift = true;

  viewer.key(Render::Key::N, shift);
  CHECK(viewer.section().m_lines == Section::Lines::Off);
  CHECK(viewer.section().m_reversed);

  viewer.key(Render::Key::N, shift);
  CHECK(viewer.section().m_lines == Section::Lines::Coarse);

  // The frame draws the plane the keys placed.
  (void)viewer.update();
  CHECK(viewer.title().find("preview") != std::string::npos);

  viewer.key(Render::Key::X, ctrl);
  CHECK(viewer.section().m_plane == Section::Plane::Off);

  // setSection() places it as the keys would.
  Section across;

  across.m_plane  = Section::Plane::AcrossZ;
  across.m_offset = T(0.25);

  viewer.setSection(across);

  CHECK(viewer.section().m_plane == Section::Plane::AcrossZ);
  CHECK(viewer.section().m_offset == T(0.25));
  CHECK(!viewer.section().m_reversed);
}

TEMPLATE_TEST_CASE("Viewer: the section plane steps by a fraction of the view, at most of the shape's size",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T       = TestType;
  using Section = Render::SectionState<T>;

  const SphereSDF<T>      sphere(Vec3T<T>::zeros(), T(1));
  const Render::Camera<T> start = Render::Camera<T>::fit(sphere.computeBoundingVolume());
  const T                 size  = T(2) * std::sqrt(T(3));

  Render::Viewer<SphereSDF<T>> viewer(sphere, start, smallFrame<T>());

  Section across;

  across.m_plane = Section::Plane::AcrossX;

  Render::Modifiers ctrl;

  ctrl.m_ctrl = true;

  Render::Modifiers ctrlShift = ctrl;

  ctrlShift.m_shift = true;

  // The view of the whole sphere is taller than its box's diagonal: Page Up and Ctrl and the wheel move the plane by a
  // fiftieth of that diagonal, with Shift too by a two-hundredth.
  viewer.setSection(across);
  viewer.key(Render::Key::PageUp, Render::Modifiers());

  CHECK_THAT(std::abs(viewer.section().m_offset), withinAbsT<T>(T(0.02) * size, looseMargin<T>()));

  viewer.setSection(across);
  viewer.wheel(1, 1, 1, ctrl);

  CHECK_THAT(std::abs(viewer.section().m_offset), withinAbsT<T>(T(0.02) * size, looseMargin<T>()));

  viewer.setSection(across);
  viewer.wheel(1, 1, 1, ctrlShift);

  CHECK_THAT(std::abs(viewer.section().m_offset), withinAbsT<T>(T(0.005) * size, looseMargin<T>()));

  // A hundred times closer, the view is a hundred times smaller, and so are the steps, by the same fractions of the
  // view's height at the target.
  Render::Camera<T> close = start;

  close.m_distance = start.m_distance / T(100);

  viewer.setCamera(close);

  const T height = T(2) * close.m_distance * std::tan(T(0.5) * close.m_fieldOfView * pi<T> / T(180));

  REQUIRE(height < size / T(10));

  viewer.setSection(across);
  viewer.key(Render::Key::PageUp, Render::Modifiers());

  CHECK_THAT(std::abs(viewer.section().m_offset), withinAbsT<T>(T(0.02) * height, looseMargin<T>()));

  viewer.setSection(across);
  viewer.wheel(1, 1, 1, ctrlShift);

  CHECK_THAT(std::abs(viewer.section().m_offset), withinAbsT<T>(T(0.005) * height, looseMargin<T>()));

  // A narrower field of view (+) is a smaller view too.
  viewer.key(Render::Key::Plus, Render::Modifiers());
  viewer.setSection(across);
  viewer.wheel(1, 1, 1, ctrlShift);

  CHECK(std::abs(viewer.section().m_offset) < T(0.005) * height);
  CHECK(std::abs(viewer.section().m_offset) > T(0));
}

TEMPLATE_TEST_CASE("Viewer: a drag orbits about the pivot, which . and a grabbing drag set without moving the view",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const SphereSDF<T>      sphere(Vec3T<T>::zeros(), T(1));
  const Render::Camera<T> start = Render::Camera<T>::fit(sphere.computeBoundingVolume());

  Render::Viewer<SphereSDF<T>> viewer(sphere, start, smallFrame<T>());

  (void)viewer.update();

  // Without a pivot, a drag orbits about the target.
  CHECK(!viewer.pivoted());
  CHECK(viewer.pivot() == start.m_target);
  CHECK(viewer.center() == sphere.computeBoundingVolume().getCentroid());

  // A pivot set: the view does not move, and a drag turns it about the pivot, which stays where it is drawn while the
  // target moves.
  const Vec3T<T> pivot(T(0.5), T(0.3), T(0.2));

  viewer.setPivot(pivot);

  CHECK(viewer.pivoted());
  CHECK(viewer.pivot() == pivot);
  CHECK(viewer.camera().m_target == start.m_target);

  float x0 = 0.0F;
  float y0 = 0.0F;

  REQUIRE(viewer.project(pivot, x0, y0));

  viewer.pointerDown(10, 10, Render::Button::Left, Render::Modifiers());
  viewer.pointerMove(30, 20, Render::Modifiers());
  viewer.pointerUp(30, 20, Render::Button::Left, Render::Modifiers());

  float x1 = 0.0F;
  float y1 = 0.0F;

  REQUIRE(viewer.project(pivot, x1, y1));
  CHECK_THAT(double(x1), Catch::Matchers::WithinAbs(double(x0), 1e-2));
  CHECK_THAT(double(y1), Catch::Matchers::WithinAbs(double(y0), 1e-2));
  CHECK_THAT(viewer.camera().m_yaw, withinAbsT<T>(start.m_yaw - T(8), looseMargin<T>()));
  CHECK((viewer.camera().m_target - start.m_target).length() > T(0.01));
  CHECK_THAT((viewer.camera().eye() - pivot).length(), withinAbsT<T>((start.eye() - pivot).length(), looseMargin<T>()));

  // While it is set, the pivot is marked where it is drawn.
  (void)viewer.update();

  bool marked = false;

  for (const Render::ViewerMark& mark : viewer.marks()) {
    marked = marked || (mark.m_marker && std::abs(mark.m_x0 - x1) < 1.0F && std::abs(mark.m_y0 - y1) < 1.0F);
  }

  CHECK(marked);

  // Placing the camera sets the pivot back to the target, and the mark goes.
  viewer.key(Render::Key::R, Render::Modifiers());

  CHECK(!viewer.pivoted());

  (void)viewer.update();

  for (const Render::ViewerMark& mark : viewer.marks()) {
    CHECK(!mark.m_marker);
  }

  // . sets the pivot to the point of the surface under the cursor, without moving the view; over the background,
  // back to the target.
  viewer.pointerMove(32, 24, Render::Modifiers());
  viewer.key(Render::Key::Period, Render::Modifiers());

  REQUIRE(viewer.pivoted());
  CHECK_THAT(viewer.pivot().length(), withinAbsT<T>(T(1), 1e-2));
  CHECK(viewer.camera().m_target == start.m_target);
  CHECK(viewer.camera().m_yaw == start.m_yaw);

  viewer.pointerMove(1, 1, Render::Modifiers());
  viewer.key(Render::Key::Period, Render::Modifiers());

  CHECK(!viewer.pivoted());

  // Orbiting about the point grabbed: a click leaves the pivot as it was, a drag from the sphere turns about the point
  // it grabbed, which becomes the pivot and stays where it was drawn.
  viewer.setCamera(start);
  viewer.setOrbitAboutGrab(true);

  CHECK(viewer.orbitsAboutGrab());

  viewer.pointerDown(32, 24, Render::Button::Left, Render::Modifiers());
  viewer.pointerUp(32, 24, Render::Button::Left, Render::Modifiers());

  CHECK(!viewer.pivoted());

  viewer.setCamera(start);
  viewer.pointerDown(32, 24, Render::Button::Left, Render::Modifiers());
  viewer.pointerMove(52, 30, Render::Modifiers());
  viewer.pointerUp(52, 30, Render::Button::Left, Render::Modifiers());

  REQUIRE(viewer.pivoted());
  CHECK_THAT(viewer.pivot().length(), withinAbsT<T>(T(1), 1e-2));

  float gx = 0.0F;
  float gy = 0.0F;

  REQUIRE(viewer.project(viewer.pivot(), gx, gy));
  CHECK_THAT(double(gx), Catch::Matchers::WithinAbs(32.0, 1.0));
  CHECK_THAT(double(gy), Catch::Matchers::WithinAbs(24.0, 1.0));

  // A drag from the background keeps the pivot.
  const Vec3T<T> grabbed = viewer.pivot();

  viewer.pointerDown(1, 1, Render::Button::Left, Render::Modifiers());
  viewer.pointerMove(11, 1, Render::Modifiers());
  viewer.pointerUp(11, 1, Render::Button::Left, Render::Modifiers());

  CHECK(viewer.pivot() == grabbed);

  // The pivot set back to the target.
  viewer.resetPivot();

  CHECK(!viewer.pivoted());
  CHECK(viewer.pivot() == viewer.camera().m_target);
}

TEMPLATE_TEST_CASE("Viewer: a click picks the surface under it, Shift and two clicks measure, a right click probes",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const SphereSDF<T> sphere(Vec3T<T>::zeros(), T(1));

  Render::Viewer<SphereSDF<T>> viewer(sphere, Render::Camera<T>::fit(sphere.computeBoundingVolume()), smallFrame<T>());

  (void)viewer.update();

  // The middle of the frame looks at the sphere: the point picked is on it.
  viewer.pointerDown(32, 24, Render::Button::Left, Render::Modifiers());
  viewer.pointerUp(32, 24, Render::Button::Left, Render::Modifiers());

  REQUIRE(viewer.selection().m_picked);
  CHECK_THAT(viewer.selection().m_hit.m_point.length(), withinAbsT<T>(T(1), 1e-3));
  CHECK(said(viewer.takeMessages(), "picked object 0"));

  // A click on the background picks nothing.
  viewer.pointerDown(0, 0, Render::Button::Left, Render::Modifiers());
  viewer.pointerUp(0, 0, Render::Button::Left, Render::Modifiers());

  CHECK(!viewer.selection().m_picked);

  // Shift and a click on each of two points measures between them, and marks them over the frame.
  Render::Modifiers shift;

  shift.m_shift = true;

  for (const float x : {28.0F, 36.0F}) {
    viewer.pointerDown(x, 24, Render::Button::Left, shift);
    viewer.pointerUp(x, 24, Render::Button::Left, shift);
  }

  CHECK(said(viewer.takeMessages(), "measured "));
  CHECK(!viewer.selection().m_picked);

  (void)viewer.update();

  bool markers = false;

  for (const Render::ViewerMark& mark : viewer.marks()) {
    markers = markers || mark.m_marker;
  }

  CHECK(markers);

  // A right click probes.
  viewer.pointerDown(32, 24, Render::Button::Right, Render::Modifiers());
  viewer.pointerUp(32, 24, Render::Button::Right, Render::Modifiers());

  CHECK(said(viewer.takeMessages(), "probe at "));
}

TEMPLATE_TEST_CASE("Viewer: the list of pieces gives each as its surface, the regions it is between and its coverage",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Tape = Tape<T>;
  using View = RegionView<Tape>;

  Pool pool(hostMemoryResource());

  const Tape tape(pool, cable<T>());
  const View regions(tape);

  Render::Viewer<View> viewer(regions, Render::Camera<T>::fit(regions.computeBoundingVolume()), smallFrame<T>());

  (void)viewer.update();

  viewer.act(Render::PanelAction::ListPieces);

  (void)viewer.update();

  // Under the heading, each piece's row reads "    <surface>, between <region> and <region>: <coverage>", the regions
  // as the names give them without their numbers: programs read the rows so (ebgstudio's domain steps).
  const RegionNames& names = viewer.names();

  bool   heading = false;
  size_t pieces  = 0;

  for (const Render::PanelRow& row : viewer.panel()) {
    if (!row.m_text.empty() && row.m_text.front() != ' ') {
      heading = row.m_text.rfind("Pieces of surface", 0) == 0;

      continue;
    }

    const size_t between = row.m_text.find(", between ");
    const size_t colon   = row.m_text.rfind(": ");

    if (!heading || row.m_text.rfind("    ", 0) != 0 || between == std::string::npos) {
      continue;
    }

    REQUIRE(colon != std::string::npos);
    REQUIRE(colon > between);

    const std::string pair = row.m_text.substr(between + 10U, colon - between - 10U);

    bool named = false;

    for (uint32_t a = 0; a < regions.getNumRegions(); a++) {
      for (uint32_t b = 0; b < regions.getNumRegions(); b++) {
        named = named || (a != b && names.region(a, false) + " and " + names.region(b, false) == pair);
      }
    }

    INFO(row.m_text);
    CHECK(named);
    CHECK(row.m_text.substr(colon + 2U).rfind("none", 0) == 0);

    pieces++;
  }

  CHECK(pieces >= 2U);
}

TEMPLATE_TEST_CASE("Viewer: a long list of pieces ends with how many more there are",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Tape = Tape<T>;
  using View = RegionView<Tape>;
  using Vec3 = Vec3T<T>;

  Pool pool(hostMemoryResource());

  // Thirty unit boxes in a row, each a region touching the next: their outer surfaces and contacts are far more pieces
  // than the list shows.
  std::vector<Expr<T>> boxes;

  for (int i = 0; i < 30; i++) {
    boxes.push_back(Expr<T>(BoxSDF<T>(Vec3(T(i), T(0), T(0)), Vec3(T(i + 1), T(1), T(1)))));
  }

  const Tape tape(pool, Overlay(boxes));
  const View regions(tape);

  Render::Viewer<View> viewer(regions, Render::Camera<T>::fit(regions.computeBoundingVolume()), smallFrame<T>());

  (void)viewer.update();

  viewer.act(Render::PanelAction::ListPieces);

  (void)viewer.update();

  // The rows of pieces, and the last: "    And <n> more", which programs read so (ebgstudio's domain steps).
  bool        heading = false;
  size_t      listed  = 0;
  std::string more;

  for (const Render::PanelRow& row : viewer.panel()) {
    if (!row.m_text.empty() && row.m_text.front() != ' ') {
      heading = row.m_text.rfind("Pieces of surface", 0) == 0;

      continue;
    }

    if (heading && row.m_text.find(", between ") != std::string::npos) {
      listed++;
    }
    else if (heading && row.m_text.rfind("    And ", 0) == 0) {
      more = row.m_text;
    }
  }

  INFO(more);
  REQUIRE(listed > 0U);
  REQUIRE(more.size() > 13U);
  CHECK(more.compare(more.size() - 5U, 5U, " more") == 0);
  CHECK(std::strtoul(more.c_str() + 8, nullptr, 10) > 0U);
}

TEMPLATE_TEST_CASE("Viewer: the panel of a view of regions shows, hides and names",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Tape = Tape<T>;
  using View = RegionView<Tape>;

  Pool pool(hostMemoryResource());

  const Tape tape(pool, cable<T>());
  const View regions(tape);

  REQUIRE(regions.getNumRegions() == 3U);

  Render::Viewer<View> viewer(regions, Render::Camera<T>::fit(regions.computeBoundingVolume()), smallFrame<T>());

  (void)viewer.update();

  // The panel lists the regions, each with its box.
  bool listed = false;

  for (const Render::PanelRow& row : viewer.panel()) {
    for (const Render::PanelSpan& span : row.m_spans) {
      listed = listed || (span.m_action == Render::PanelAction::ToggleRegion && span.m_value == 2U);
    }
  }

  CHECK(listed);

  // A click picks the part of a surface, until the panel's Region asks for regions.
  CHECK(!viewer.selection().m_pickRegions);

  viewer.act(Render::PanelAction::PickMode, 1U);

  CHECK(viewer.selection().m_pickRegions);

  viewer.act(Render::PanelAction::PickMode, 0U);

  CHECK(!viewer.selection().m_pickRegions);

  // A region's box cycles: shown, translucent, hidden, shown again.
  CHECK(viewer.settings().m_regions.isVisible(2U, 3U));

  viewer.act(Render::PanelAction::ToggleRegion, 2U);
  CHECK(viewer.settings().m_regions.isVisible(2U, 3U));
  CHECK(viewer.settings().m_regions.isRegionSeenThrough(2U));

  viewer.act(Render::PanelAction::ToggleRegion, 2U);
  CHECK(!viewer.settings().m_regions.isVisible(2U, 3U));

  viewer.act(Render::PanelAction::ToggleRegion, 2U);
  CHECK(viewer.settings().m_regions.isVisible(2U, 3U));

  // A new surface group is named first: the text typed, and Enter keeps it.
  viewer.act(Render::PanelAction::NewGroup);

  CHECK(viewer.wantsText());
  CHECK(viewer.setup().getNumSurfaceGroups() == 1U);

  viewer.text("inlet");
  viewer.key(Render::Key::Enter, Render::Modifiers());

  CHECK(!viewer.wantsText());
  CHECK(viewer.names().surfaceGroup(0U, false) == "inlet");

  // A click on the jacket picks it; Enter adds it to the current surface group.
  viewer.pointerDown(32, 24, Render::Button::Left, Render::Modifiers());
  viewer.pointerUp(32, 24, Render::Button::Left, Render::Modifiers());

  REQUIRE(viewer.selection().m_pieces.size() == 1U);

  viewer.key(Render::Key::Enter, Render::Modifiers());

  CHECK(viewer.setup().getNumSelectors() == 1U);

  // V shows one region at a time, Ctrl + V all again.
  Render::Modifiers ctrl;

  ctrl.m_ctrl = true;

  viewer.key(Render::Key::V, Render::Modifiers());
  CHECK(viewer.settings().m_regions.isVisible(1U, 3U));
  CHECK(!viewer.settings().m_regions.isVisible(2U, 3U));

  viewer.key(Render::Key::V, ctrl);
  CHECK(viewer.settings().m_regions.isVisible(2U, 3U));
}

TEMPLATE_TEST_CASE("Viewer: PickNode picks an expression node's surfaces, as stepping out to it would",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Tape = Tape<T>;
  using View = RegionView<Tape>;

  // Two spheres, one moved (a node covering the same surface as the sphere inside it), in one material, over a box.
  const Expr<T> pair =
    MaterialLabel(Union(Translate(SphereSDF<T>(Vec3T<T>::zeros(), T(0.5)), Vec3T<T>(T(-1), T(0), T(0))),
                        SphereSDF<T>(Vec3T<T>(T(1), T(0), T(0)), T(0.5))),
                  "a");
  const Expr<T> expr =
    Overlay(pair, MaterialLabel(BoxSDF<T>(Vec3T<T>(T(-2), T(-1), T(-1)), Vec3T<T>(T(2), T(1), T(1))), "b"));

  Pool pool(hostMemoryResource());

  const Tape         tape(pool, expr);
  const View         regions(tape);
  const ExprIndex<T> index(expr);
  const RegionNames  names(index);

  Render::Viewer<View> viewer(regions, Render::Camera<T>::fit(regions.computeBoundingVolume()), smallFrame<T>(), names);

  // A node is its own level unless its parent covers the same surfaces (then the parent's level is the node's).
  const auto ownLevel = [&](const uint32_t a_node) {
    const auto&    node   = index.getNode(a_node);
    const uint32_t parent = node.m_parent;

    return parent == SurfaceLevel::None || index.getNode(parent).m_firstSurface != node.m_firstSurface ||
           index.getNode(parent).m_numSurfaces != node.m_numSurfaces;
  };

  uint32_t picked = 0;

  for (uint32_t n = 0; n < index.getNumNodes(); n++) {
    const auto& node = index.getNode(n);

    viewer.act(Render::PanelAction::PickNode, n);

    const auto selection = viewer.selection();

    INFO("node " << n);

    if (ownLevel(n) && node.m_numSurfaces > 0U) {
      REQUIRE(selection.m_pieces.size() == 1U);
      CHECK(selection.m_pieces[0].m_node == n);
      CHECK(selection.m_pieces[0].m_selector.m_surface == node.m_firstSurface);
      CHECK(selection.m_pieces[0].m_selector.m_numSurfaces == node.m_numSurfaces);
      CHECK(viewer.settings().m_regions.m_numSelected == 1U);

      picked++;
    }
    else {
      CHECK(selection.m_pieces.empty());
    }
  }

  // The moved sphere is deduplicated into the Translate; the union, the box, the overlay and the moved and plain
  // spheres are levels.
  CHECK(picked >= 4U);

  // An index no node has picks nothing.
  viewer.act(Render::PanelAction::PickNode, index.getNumNodes());

  CHECK(viewer.selection().m_pieces.empty());
  CHECK(viewer.settings().m_regions.m_numSelected == 0U);

  // From the plain sphere, ] steps out to the union holding it.
  uint32_t sphere = SurfaceLevel::None;

  for (uint32_t n = 0; n < index.getNumNodes(); n++) {
    const auto& node = index.getNode(n);

    sphere = (node.m_numSurfaces == 1U && ownLevel(n) && node.m_parent != SurfaceLevel::None &&
              index.getNode(node.m_parent).m_numSurfaces == 2U)
               ? n
               : sphere;
  }

  REQUIRE(sphere != SurfaceLevel::None);

  viewer.act(Render::PanelAction::PickNode, sphere);
  viewer.key(Render::Key::BracketRight, Render::Modifiers());

  REQUIRE(viewer.selection().m_pieces.size() == 1U);
  CHECK(viewer.selection().m_pieces[0].m_selector.m_numSurfaces == 2U);

  // No point was clicked, before the step or after it: the status reads the pick as a node's, with its level, and
  // names no piece at a point.
  viewer.update();

  size_t pickLines = 0;

  for (const std::string& line : viewer.status()) {
    INFO(line);

    CHECK(line.rfind("Picked: ", 0) == std::string::npos);

    pickLines += (line.rfind("Picked; level ", 0) == 0) ? 1U : 0U;
  }

  CHECK(pickLines == 1U);

  for (const Render::PanelRow& row : viewer.panel()) {
    INFO(row.m_text);

    CHECK(row.m_text.find("Picked at") == std::string::npos);
  }

  // Picking regions, a node picks nothing and what was picked stays.
  viewer.act(Render::PanelAction::PickMode, 1U);
  viewer.act(Render::PanelAction::PickNode, sphere);

  CHECK(viewer.selection().m_pieces.size() == 1U);
}

TEMPLATE_TEST_CASE("Viewer: replace() keeps the camera, the section plane and the hidden regions, and drops the pick",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Tape = Tape<T>;
  using View = RegionView<Tape>;

  Pool pool(hostMemoryResource());

  const Tape tape(pool, cable<T>());
  const View regions(tape);

  Render::Viewer<View> viewer(regions, Render::Camera<T>::fit(regions.computeBoundingVolume()), smallFrame<T>());

  (void)viewer.update();

  viewer.key(Render::Key::X, Render::Modifiers());
  viewer.act(Render::PanelAction::ToggleRegion, 2U);
  viewer.act(Render::PanelAction::ToggleRegion, 2U);
  viewer.pointerDown(10, 10, Render::Button::Left, Render::Modifiers());
  viewer.pointerMove(30, 10, Render::Modifiers());
  viewer.pointerUp(30, 10, Render::Button::Left, Render::Modifiers());
  viewer.pointerDown(32, 24, Render::Button::Left, Render::Modifiers());
  viewer.pointerUp(32, 24, Render::Button::Left, Render::Modifiers());

  REQUIRE(viewer.selection().m_picked);
  REQUIRE(!viewer.settings().m_regions.isVisible(2U, 3U));

  const Render::Camera<T> camera = viewer.camera();

  // A new version of the model, in a pool of its own: the old one may go once replace() returns.
  Pool       next(hostMemoryResource());
  const Tape again(next, cable<T>());

  viewer.replace(View(again), nullptr, RegionNames(), {}, {}, Render::Camera<T>());

  CHECK(viewer.camera().m_yaw == camera.m_yaw);
  CHECK(viewer.section().m_plane == Render::SectionState<T>::Plane::AcrossX);
  CHECK(!viewer.settings().m_regions.isVisible(2U, 3U));
  CHECK(viewer.settings().m_regions.isVisible(1U, 3U));
  CHECK(!viewer.selection().m_picked);
  CHECK(viewer.selection().m_pieces.empty());

  // It renders the new shape.
  const uint64_t before = viewer.frameNumber();

  CHECK(viewer.update());
  CHECK(viewer.frameNumber() > before);

  // R returns to the camera replace() was given.
  viewer.key(Render::Key::R, Render::Modifiers());

  CHECK(viewer.camera().m_distance == Render::Camera<T>().m_distance);
}

TEMPLATE_TEST_CASE("Viewer: explode() reads the exploded view's factor, as setExplode() and the panel leave it",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T    = TestType;
  using Tape = Tape<T>;
  using View = RegionView<Tape>;

  Pool pool(hostMemoryResource());

  const Tape tape(pool, cable<T>());
  const View regions(tape);

  Render::Viewer<View> viewer(regions, Render::Camera<T>::fit(regions.computeBoundingVolume()), smallFrame<T>());

  CHECK(viewer.explode() == T(0));

  viewer.setExplode(T(0.75));

  CHECK(viewer.explode() == T(0.75));

  // Kept within 0 to 10.
  viewer.setExplode(T(20));

  CHECK(viewer.explode() == T(10));

  // The panel's toggle turns it off, and on again at the last factor.
  viewer.act(Render::PanelAction::Explode);

  CHECK(viewer.explode() == T(0));

  viewer.act(Render::PanelAction::Explode);

  CHECK(viewer.explode() == T(10));

  // A shape with no regions has no exploded view.
  const SphereSDF<T>           sphere(Vec3T<T>::zeros(), T(1));
  Render::Viewer<SphereSDF<T>> plain(sphere, Render::Camera<T>::fit(sphere.computeBoundingVolume()), smallFrame<T>());

  plain.setExplode(T(0.5));

  CHECK(plain.explode() == T(0));
}

TEMPLATE_TEST_CASE(
  "Viewer: Ctrl, Shift and the wheel explode the regions, or step a section plane finely when one is on",
  "[Viewer]",
  EBGEOMETRY_TEST_PRECISIONS)
{
  using T       = TestType;
  using Tape    = Tape<T>;
  using View    = RegionView<Tape>;
  using Section = Render::SectionState<T>;

  Pool pool(hostMemoryResource());

  const Tape tape(pool, cable<T>());
  const View regions(tape);

  Render::Viewer<View> viewer(regions, Render::Camera<T>::fit(regions.computeBoundingVolume()), smallFrame<T>());

  Render::Modifiers ctrlShift;

  ctrlShift.m_ctrl  = true;
  ctrlShift.m_shift = true;

  // With no section plane, the regions move farther apart.
  viewer.setExplode(T(0.5));
  viewer.wheel(1, 1, 1, ctrlShift);

  CHECK_THAT(viewer.explode(), withinAbsT<T>(T(0.55), looseMargin<T>()));

  // With one, the plane moves and the regions stay where they are.
  Section across;

  across.m_plane = Section::Plane::AcrossX;

  viewer.setSection(across);
  viewer.wheel(1, 1, 1, ctrlShift);

  CHECK(std::abs(viewer.section().m_offset) > T(0));
  CHECK_THAT(viewer.explode(), withinAbsT<T>(T(0.55), looseMargin<T>()));
}

TEMPLATE_TEST_CASE("Viewer: Escape closes, C says the view as C++, and the key menus list the bindings",
                   "[Viewer]",
                   EBGEOMETRY_TEST_PRECISIONS)
{
  using T = TestType;

  const SphereSDF<T> sphere(Vec3T<T>::zeros(), T(1));

  Render::Viewer<SphereSDF<T>> viewer(sphere, Render::Camera<T>::fit(sphere.computeBoundingVolume()), smallFrame<T>());

  CHECK(viewer.menus().size() == 5U);
  CHECK(std::string(viewer.menus().front().m_short) == "Camera");

  viewer.key(Render::Key::C, Render::Modifiers());

  CHECK(said(viewer.takeMessages(), "Camera<"));

  // S turns the shadows off; the settings say so.
  const bool shadows = viewer.settings().m_shadows;

  viewer.key(Render::Key::S, Render::Modifiers());

  CHECK(viewer.settings().m_shadows != shadows);

  CHECK(viewer.running());

  viewer.key(Render::Key::Escape, Render::Modifiers());

  CHECK(!viewer.running());
}

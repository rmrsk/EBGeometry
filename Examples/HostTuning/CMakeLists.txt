# SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
#
# SPDX-License-Identifier: BSD-3-Clause

# Standalone build file for the HostTuning example. It can be built on its own
# (e.g. copied out as a template for a new project) or as part of the top-level
# EBGeometry build.
cmake_minimum_required(VERSION 3.16)
project(HostTuning CXX)

# Built on its own, the example defaults to an optimized build. Inside the EBGeometry project it
# follows that project's build type, and its SIMD flags come from the EBGeometry target
# (EBGEOMETRY_SIMD).
set(HOSTTUNING_STANDALONE OFF)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  set(HOSTTUNING_STANDALONE ON)
endif()

if(HOSTTUNING_STANDALONE AND NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Locate the header-only library. EBGEOMETRY_HOME is the directory that contains
# EBGeometry.hpp (the repository root); it defaults to the in-tree location two
# levels up. When built from the top-level EBGeometry project the
# EBGeometry::EBGeometry target already exists and is used as-is.
if(NOT TARGET EBGeometry::EBGeometry)
  set(EBGEOMETRY_HOME "${CMAKE_CURRENT_SOURCE_DIR}/../.." CACHE PATH
      "Path to the directory containing EBGeometry.hpp")
  add_library(EBGeometry::EBGeometry INTERFACE IMPORTED)
  target_include_directories(EBGeometry::EBGeometry INTERFACE "${EBGEOMETRY_HOME}")
  target_compile_features(EBGeometry::EBGeometry INTERFACE cxx_std_17)
endif()

add_executable(HostTuning main.cpp)

# Give the binary a .ex extension so it's covered by the repo-wide *.ex .gitignore rule,
# without needing a per-example ignore entry (.exe on Windows, which runs only programs
# named so, and which the .gitignore covers too). Always place it directly in this
# source directory (not wherever -B/--preset pointed the build tree), so all three
# documented build methods (direct compile, GNU make, CMake) produce the binary in
# the same place: ./HostTuning.ex.
if(WIN32)
  set(_example_suffix ".exe")
else()
  set(_example_suffix ".ex")
endif()

set_target_properties(HostTuning PROPERTIES
  SUFFIX "${_example_suffix}"
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(HostTuning PRIVATE EBGeometry::EBGeometry)

# MSVC spells the warnings its own way. On Windows, on its own (the EBGeometry project sets these on its target):
# objects past 2^16 sections, for MSVC standard conformance, UTF-8 sources, a truthful __cplusplus and no min/max
# macros from <windows.h>, and the 8 MB stack of Linux and macOS, which the .ebg language's depth limits are set for.
if(MSVC)
  target_compile_options(HostTuning PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/W3 /wd4244 /wd4267 /wd4305>)
else()
  target_compile_options(HostTuning PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif()

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR AND MSVC)
  target_compile_options(HostTuning PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/bigobj /permissive- /utf-8 /Zc:__cplusplus>)
  target_compile_definitions(HostTuning PRIVATE NOMINMAX _CRT_SECURE_NO_WARNINGS)
  target_link_options(HostTuning PRIVATE /STACK:8388608)
elseif(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR AND MINGW)
  target_compile_options(HostTuning PRIVATE -Wa,-mbig-obj)
  target_link_options(HostTuning PRIVATE -Wl,--stack,8388608)
endif()

# This example compares the portable K and W with the ones tuned to the host's SIMD flags, so built
# on its own it tunes for this machine. Inside the EBGeometry project the flags are EBGEOMETRY_SIMD's.
if(HOSTTUNING_STANDALONE)
  target_compile_options(HostTuning PRIVATE -march=native)
endif()

# ---------------------------------------------------------------------------
# Floating-point precision for this example.
#
# Cache variable, overridable at configure time with
# -DEBGEOMETRY_PRECISION=float. It is handed to the compiler as
# EBGEOMETRY_PRECISION and picked up in main.cpp by `using T = EBGEOMETRY_PRECISION`.
# ---------------------------------------------------------------------------
set(EBGEOMETRY_PRECISION double CACHE STRING "Floating-point precision (float or double)")
set_property(CACHE EBGEOMETRY_PRECISION PROPERTY STRINGS float double)
target_compile_definitions(HostTuning PRIVATE EBGEOMETRY_PRECISION=${EBGEOMETRY_PRECISION})

# ---------------------------------------------------------------------------
# EBGEOMETRY_EXPECT() runtime assertions for this example.
#
# OFF by default. Enable at configure time with -DEBGEOMETRY_ENABLE_ASSERTIONS=ON.
# When built from the top-level EBGeometry project, this option already exists
# (defined by the root CMakeLists.txt) and its value is inherited as-is.
# ---------------------------------------------------------------------------
option(EBGEOMETRY_ENABLE_ASSERTIONS "Enable EBGEOMETRY_EXPECT() runtime assertion checks" OFF)
if(EBGEOMETRY_ENABLE_ASSERTIONS)
  target_compile_definitions(HostTuning PRIVATE EBGEOMETRY_ENABLE_ASSERTIONS)
endif()

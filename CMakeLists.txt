cmake_minimum_required(VERSION 3.16)
project(EBGeometry VERSION 1.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Whether EBGeometry is the project being configured, rather than one pulled in by another project
# through add_subdirectory or FetchContent. (PROJECT_IS_TOP_LEVEL needs CMake 3.21.)
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
  set(EBGEOMETRY_IS_TOP_LEVEL ON)
else()
  set(EBGEOMETRY_IS_TOP_LEVEL OFF)
endif()

# ── Interface / header-only library target ────────────────────────────────────
include(GNUInstallDirs)

add_library(EBGeometry INTERFACE)
add_library(EBGeometry::EBGeometry ALIAS EBGeometry)
target_include_directories(EBGeometry INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/EBGeometry>
)
target_compile_features(EBGeometry INTERFACE cxx_std_17)

# Render::Renderer::render() runs on std::thread; older C libraries need -pthread to link it.
find_package(Threads REQUIRED)
target_link_libraries(EBGeometry INTERFACE Threads::Threads)

# ── Options ───────────────────────────────────────────────────────────────────
option(EBGEOMETRY_BUILD_TESTS
  "Build the EBGeometry unit-test suite (requires Catch2, fetched automatically)" OFF)

option(EBGEOMETRY_BUILD_EXAMPLES
  "Build the standalone EBGeometry examples" OFF)

option(EBGEOMETRY_BUILD_STUDIO
  "Build ebgstudio, the command line of the .ebg language (check, print, params, render, view); on with the tests"
  ${EBGEOMETRY_BUILD_TESTS})
option(EBGEOMETRY_BUILD_PERFORMANCE
  "Build the performance probes under Performance/ (see Performance/README.md)" OFF)

option(EBGEOMETRY_ENABLE_ASSERTIONS
  "Enable EBGEOMETRY_EXPECT() runtime assertion checks" OFF)

option(EBGEOMETRY_ENABLE_SANITIZERS
  "Enable AddressSanitizer and UndefinedBehaviorSanitizer for tests and examples" OFF)

# Compile flags for EBGEOMETRY_ENABLE_SANITIZERS, shared by Tests/ and Examples/. GCC additionally
# gets its use-after-return instrumentation switched off: that check moves stack frames onto ASan's
# "fake stack", whose slots GCC 13 only aligns to 32 bytes while still spilling AVX-512 temporaries
# with 64-byte-aligned stores -- a general-protection fault (reported as a SEGV) on any AVX-512 host,
# in code that is correct. Clang aligns its fake-stack frames properly and keeps the check.
set(EBGEOMETRY_SANITIZER_COMPILE_OPTIONS -fsanitize=address,undefined -fno-omit-frame-pointer)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  list(APPEND EBGEOMETRY_SANITIZER_COMPILE_OPTIONS --param=asan-use-after-return=0)
endif()

option(EBGEOMETRY_ENABLE_CUDA
  "Compile the CUDA device-portability smoke test (requires a CUDA toolkit / nvcc)" OFF)

option(EBGEOMETRY_ENABLE_HIP
  "Compile the HIP device-portability smoke test (requires a ROCm/HIP toolchain)" OFF)

# The SIMD levels a target processor offers: sse41, avx and avx512 on x86-64, neon on aarch64. Every
# aarch64 compiler enables NEON on its own, so neon adds no flag, and an aarch64 build takes the NEON code
# paths whichever of the two it names.
string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" _ebgeometry_processor)

if(_ebgeometry_processor MATCHES "^(x86_64|amd64|x64)$")
  set(_ebgeometry_simd_levels avx512 avx sse41 none)
  set(_ebgeometry_native_simd "avx")
elseif(_ebgeometry_processor MATCHES "^(aarch64|arm64)$")
  set(_ebgeometry_simd_levels neon none)
  set(_ebgeometry_native_simd "neon")
else()
  set(_ebgeometry_simd_levels none)
  set(_ebgeometry_native_simd "none")
endif()

# SIMD flags are only a default when EBGeometry is the project being built (its tests, examples and
# benchmarks). A project that pulls EBGeometry in gets none unless it asks for them: -mavx and
# friends produce binaries that crash on older CPUs, which is the consuming project's call to make.
if(EBGEOMETRY_IS_TOP_LEVEL)
  set(_ebgeometry_default_simd "${_ebgeometry_native_simd}")
else()
  set(_ebgeometry_default_simd "none")
endif()

set(EBGEOMETRY_SIMD "${_ebgeometry_default_simd}" CACHE STRING
  "SIMD level to compile against: avx512 | avx | sse41 (x86-64), neon (aarch64), or none")
set_property(CACHE EBGEOMETRY_SIMD PROPERTY STRINGS ${_ebgeometry_simd_levels})

if(NOT EBGEOMETRY_SIMD IN_LIST _ebgeometry_simd_levels)
  string(REPLACE ";" ", " _ebgeometry_simd_list "${_ebgeometry_simd_levels}")
  message(FATAL_ERROR "EBGEOMETRY_SIMD=${EBGEOMETRY_SIMD} does not exist for the target processor "
    "'${CMAKE_SYSTEM_PROCESSOR}'; choose one of: ${_ebgeometry_simd_list}")
endif()

# ── Propagate options to consumers in this build via the interface target ─────
# Both are BUILD_INTERFACE only: they apply to targets in the same build (add_subdirectory,
# FetchContent), but an installed EBGeometry carries neither, so the settings chosen when installing
# are not imposed on every project that later calls find_package(EBGeometry).
if(EBGEOMETRY_ENABLE_ASSERTIONS)
  target_compile_definitions(EBGeometry INTERFACE $<BUILD_INTERFACE:EBGEOMETRY_ENABLE_ASSERTIONS>)
endif()

# The interactive viewer (Render::view(), EBGeometry_Viewer.hpp) needs SDL2. OFF keeps it out: view()
# then prints a line and returns. SDL2 compiles the window into every target of this build that uses
# EBGeometry; like the settings above it is not carried by an installed EBGeometry.
set(EBGEOMETRY_VIEWER OFF CACHE STRING "Interactive viewer for Render::view(): OFF or SDL2")
set_property(CACHE EBGEOMETRY_VIEWER PROPERTY STRINGS OFF SDL2)

if(EBGEOMETRY_VIEWER STREQUAL "SDL2")
  find_package(SDL2 REQUIRED)
  target_compile_definitions(EBGeometry INTERFACE $<BUILD_INTERFACE:EBGEOMETRY_VIEWER_SDL2>)
  # A static SDL2 (vcpkg's x64-windows-static) has only SDL2::SDL2-static.
  set(_sdl2 $<IF:$<TARGET_EXISTS:SDL2::SDL2>,SDL2::SDL2,SDL2::SDL2-static>)
  target_link_libraries(EBGeometry INTERFACE $<BUILD_INTERFACE:${_sdl2}>)

  # SDL's x86 intrinsics headers do not get through nvcc.
  target_compile_definitions(EBGeometry INTERFACE $<BUILD_INTERFACE:$<$<COMPILE_LANGUAGE:CUDA>:SDL_DISABLE_IMMINTRIN_H>>)
elseif(NOT EBGEOMETRY_VIEWER STREQUAL "OFF")
  message(FATAL_ERROR "EBGEOMETRY_VIEWER must be OFF or SDL2 (got '${EBGEOMETRY_VIEWER}')")
endif()

# SIMD flags are host-compiler flags, so scope them to C++ compilation only ($<COMPILE_LANGUAGE:CXX>).
# This is identical for ordinary C++ consumers, but keeps -mavx/-msse4.1 from leaking onto a CUDA
# (or other offload) compile of a translation unit that links EBGeometry, where nvcc would reject them.
# MSVC names a whole instruction set instead (/arch:AVX2 is the first that includes FMA), and has no level that
# defines __SSE4_1__, which the SSE4.1 code paths are keyed on.
if(MSVC)
  if(EBGEOMETRY_SIMD STREQUAL "avx512")
    set(EBGEOMETRY_SIMD_FLAGS /arch:AVX512)
  elseif(EBGEOMETRY_SIMD STREQUAL "avx")
    set(EBGEOMETRY_SIMD_FLAGS /arch:AVX2)
  elseif(EBGEOMETRY_SIMD STREQUAL "sse41")
    message(FATAL_ERROR "EBGEOMETRY_SIMD=sse41 does not exist with MSVC; choose avx, avx512 or none")
  endif()
elseif(EBGEOMETRY_SIMD STREQUAL "avx512")
  set(EBGEOMETRY_SIMD_FLAGS -mavx512f -mavx2 -mavx -mfma -msse4.1)
elseif(EBGEOMETRY_SIMD STREQUAL "avx")
  set(EBGEOMETRY_SIMD_FLAGS -mavx -mfma -msse4.1)
elseif(EBGEOMETRY_SIMD STREQUAL "sse41")
  set(EBGEOMETRY_SIMD_FLAGS -msse4.1)
endif()

if(EBGEOMETRY_SIMD_FLAGS)
  target_compile_options(EBGeometry INTERFACE "$<BUILD_INTERFACE:$<$<COMPILE_LANGUAGE:CXX>:${EBGEOMETRY_SIMD_FLAGS}>>")
endif()

# Windows. The tests and the studio are large translation units: past 2^16 sections an object file needs the big
# format (MSVC's /bigobj, MinGW's -mbig-obj). MSVC also gets standard conformance (/permissive-), source files read
# as UTF-8, a __cplusplus that tells the truth, no min/max macros from <windows.h>, and no warnings that the C
# library's getenv() and fopen() are unsafe.
#
# A Windows program's main thread gets a 1 MB stack (MinGW's 2 MB), against 8 MB on Linux and macOS. The language's
# depth limits are set so that a model as deep as they allow compiles on the larger one, so this project's programs
# ask for it too.
#
# Both are for this project's own programs (tests, examples, ebgstudio, probes), and are set only when one of them is
# built. A project that pulls EBGeometry in for its own programs gets neither: the macros change what <windows.h> and
# the C library declare to its code, and the stack size is its program's to choose. The headers compile without them.
if(EBGEOMETRY_BUILD_TESTS OR EBGEOMETRY_BUILD_EXAMPLES OR EBGEOMETRY_BUILD_STUDIO OR EBGEOMETRY_BUILD_PERFORMANCE)
  if(MSVC)
    set(EBGEOMETRY_PLATFORM_FLAGS /bigobj /permissive- /utf-8 /Zc:__cplusplus /DNOMINMAX /D_CRT_SECURE_NO_WARNINGS)
    target_link_options(EBGeometry INTERFACE "$<BUILD_INTERFACE:/STACK:8388608>")
  elseif(MINGW)
    set(EBGEOMETRY_PLATFORM_FLAGS -Wa,-mbig-obj)
    target_link_options(EBGeometry INTERFACE "$<BUILD_INTERFACE:-Wl,--stack,8388608>")
  endif()

  if(EBGEOMETRY_PLATFORM_FLAGS)
    target_compile_options(EBGeometry INTERFACE "$<BUILD_INTERFACE:$<$<COMPILE_LANGUAGE:CXX>:${EBGEOMETRY_PLATFORM_FLAGS}>>")
  endif()
endif()

# The warnings this project's own tests and studio fail on, and none for other projects' code built with them.
# MSVC's /W3 is its recommended level for production code, without its warnings on narrowing conversions
# (C4244, C4267, C4305), which GCC's set leaves alone too (-Wconversion is not on).
if(MSVC)
  set(EBGEOMETRY_STRICT_WARNINGS /W3 /WX /wd4244 /wd4267 /wd4305)
  set(EBGEOMETRY_NO_WARNINGS /w)
else()
  set(EBGEOMETRY_STRICT_WARNINGS -Wall -Wextra -Wpedantic -Wcast-qual -Wcast-align -Wnon-virtual-dtor
      -Wdouble-promotion -Woverloaded-virtual -Wnull-dereference -Wno-unused-parameter -Werror)
  set(EBGEOMETRY_NO_WARNINGS -w)
endif()

# Host-tuned defaults: TriangleSoA::DefaultWidth returns TriangleSoA::HostWidth, which follows the SIMD
# flags above (8 for float under AVX), so TriMeshSDF evaluates a full register of triangles at once.
# The branching factor and the point-group width stay 4: widening them measured no faster. A type
# then has one layout for the whole build, as long as every translation unit sees the same flags,
# which this build guarantees.
# On by default only where that holds and nothing is mirrored to a device: when EBGeometry is the
# top-level project (its tests, examples and benchmarks) and no GPU backend is enabled. A GPU build
# compiles host and device passes with different ISA macros, so the headers reject the macro there.
# BUILD_INTERFACE only, like the options above: a consuming project opts in itself.
if(EBGEOMETRY_IS_TOP_LEVEL AND NOT EBGEOMETRY_ENABLE_CUDA AND NOT EBGEOMETRY_ENABLE_HIP)
  set(_ebgeometry_default_host_tuned ON)
else()
  set(_ebgeometry_default_host_tuned OFF)
endif()

option(EBGEOMETRY_HOST_TUNED_DEFAULTS
  "Default triangle-group width follows the SIMD flags (host-only builds)" ${_ebgeometry_default_host_tuned})

if(EBGEOMETRY_HOST_TUNED_DEFAULTS AND (EBGEOMETRY_ENABLE_CUDA OR EBGEOMETRY_ENABLE_HIP))
  message(FATAL_ERROR
    "EBGEOMETRY_HOST_TUNED_DEFAULTS cannot be combined with a GPU backend: the host and device passes "
    "of a CUDA or HIP compile see different SIMD macros. Set EBGEOMETRY_HOST_TUNED_DEFAULTS=OFF.")
endif()

if(EBGEOMETRY_HOST_TUNED_DEFAULTS)
  target_compile_definitions(EBGeometry INTERFACE $<BUILD_INTERFACE:EBGEOMETRY_HOST_TUNED_DEFAULTS>)
endif()

# ── Installation: headers plus a CMake package for find_package(EBGeometry) ───
option(EBGEOMETRY_INSTALL "Generate the install target" ${EBGEOMETRY_IS_TOP_LEVEL})

if(EBGEOMETRY_INSTALL)
  include(CMakePackageConfigHelpers)

  set(EBGEOMETRY_INSTALL_CMAKEDIR "${CMAKE_INSTALL_DATADIR}/cmake/EBGeometry")

  install(TARGETS EBGeometry EXPORT EBGeometryTargets)
  install(FILES EBGeometry.hpp DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/EBGeometry")
  install(DIRECTORY Source DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/EBGeometry" FILES_MATCHING PATTERN "*.hpp")
  install(EXPORT EBGeometryTargets NAMESPACE EBGeometry:: DESTINATION "${EBGEOMETRY_INSTALL_CMAKEDIR}")

  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/EBGeometryConfig.cmake"
    "include(CMakeFindDependencyMacro)\n"
    "find_dependency(Threads)\n"
    "include(\"\${CMAKE_CURRENT_LIST_DIR}/EBGeometryTargets.cmake\")\n")
  write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/EBGeometryConfigVersion.cmake"
    COMPATIBILITY SameMajorVersion ARCH_INDEPENDENT)
  install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/EBGeometryConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/EBGeometryConfigVersion.cmake"
    DESTINATION "${EBGEOMETRY_INSTALL_CMAKEDIR}")
endif()

# ── Optional GPU device-portability checks (CUDA or HIP) ──────────────────────
# Header-only EBGeometry compiles nothing itself, so the GPU port's host/device annotations are
# exercised by compiling the per-class test files that carry a device block (Tests/Test*.cpp,
# guarded by EBGEOMETRY_CUDA / EBGEOMETRY_HIP) with the backend compiler; Tests/CMakeLists.txt sets
# their per-file LANGUAGE when a backend is enabled. This is a compile-only check: no GPU is required
# to build them. Off by default so a plain host configure never needs a GPU compiler.
if(EBGEOMETRY_ENABLE_CUDA AND EBGEOMETRY_ENABLE_HIP)
  message(FATAL_ERROR
    "EBGEOMETRY_ENABLE_CUDA and EBGEOMETRY_ENABLE_HIP are mutually exclusive: configure one "
    "GPU backend per build directory (each preset already has its own build/<preset> dir).")
endif()

if(EBGEOMETRY_ENABLE_CUDA OR EBGEOMETRY_ENABLE_HIP)
  if(EBGEOMETRY_ENABLE_CUDA)
    # The default architecture must be chosen BEFORE enable_language: CMake's compiler
    # determination otherwise caches its own detected/toolchain default first, making a later
    # if(NOT DEFINED ...) guard dead code.
    if(NOT DEFINED CMAKE_CUDA_ARCHITECTURES)
      # The GPU in this machine, so that the binary carries its machine code; 70 when none is visible.
      execute_process(COMMAND nvidia-smi --query-gpu=compute_cap --format=csv,noheader
                      OUTPUT_VARIABLE _cuda_cap RESULT_VARIABLE _cuda_smi ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)
      string(REGEX MATCH "^[0-9]+\\.[0-9]+" _cuda_cap "${_cuda_cap}")

      if(_cuda_smi EQUAL 0 AND _cuda_cap)
        string(REPLACE "." "" CMAKE_CUDA_ARCHITECTURES "${_cuda_cap}")
      else()
        set(CMAKE_CUDA_ARCHITECTURES 70)
      endif()
    endif()
    enable_language(CUDA)
    set(CMAKE_CUDA_STANDARD 17)
    set(CMAKE_CUDA_STANDARD_REQUIRED ON)
  else()
    # enable_language(HIP) exists from CMake 3.21; driving it with hipcc needs 3.28. The
    # project floor is 3.16 (host-only); make the HIP-specific floor explicit here.
    if(CMAKE_VERSION VERSION_LESS 3.21)
      message(FATAL_ERROR "EBGEOMETRY_ENABLE_HIP requires CMake >= 3.21 (>= 3.28 for hipcc)")
    endif()

    # Set before enable_language for the same reason as the CUDA default above; without this the
    # effective default is whatever rocm_agent_enumerator or the compiler reports (gfx906, a
    # deprecated Vega part, on a GPU-less box with the Ubuntu-archive hipcc).
    if(NOT DEFINED CMAKE_HIP_ARCHITECTURES)
      set(CMAKE_HIP_ARCHITECTURES gfx90a)
    endif()
    enable_language(HIP)
    set(CMAKE_HIP_STANDARD 17)
    set(CMAKE_HIP_STANDARD_REQUIRED ON)
  endif()

  # The device-portability checks live inside the per-class Catch2 test files (Tests/Test*.cpp),
  # behind an #if defined(EBGEOMETRY_CUDA) || defined(EBGEOMETRY_HIP) guard. When a GPU backend is
  # enabled, Tests/CMakeLists.txt compiles those files with the backend compiler (per-file LANGUAGE)
  # so the guarded device blocks are built; see the EBGEOMETRY_GPU_TESTS list there.
endif()

# ── Tests ─────────────────────────────────────────────────────────────────────
if(EBGEOMETRY_BUILD_TESTS)
  enable_testing()
  add_subdirectory(Tests)
endif()

# ── Examples ──────────────────────────────────────────────────────────────────
if(EBGEOMETRY_BUILD_EXAMPLES)
  if(NOT EBGEOMETRY_BUILD_TESTS)
    # enable_testing is needed for add_test even when tests are not built
    enable_testing()
  endif()
  add_subdirectory(Examples)
endif()

# ── ebgstudio ─────────────────────────────────────────────────────────────────
if(EBGEOMETRY_BUILD_STUDIO)
  if(NOT EBGEOMETRY_BUILD_TESTS AND NOT EBGEOMETRY_BUILD_EXAMPLES)
    enable_testing()
  endif()
  add_subdirectory(Studio)
endif()

# ── Performance probes ────────────────────────────────────────────────────────
if(EBGEOMETRY_BUILD_PERFORMANCE)
  if(NOT EBGEOMETRY_BUILD_TESTS AND NOT EBGEOMETRY_BUILD_EXAMPLES)
    enable_testing()
  endif()
  add_subdirectory(Performance)
endif()

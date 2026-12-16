include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.7.1
)
FetchContent_MakeAvailable(Catch2)

# Catch2's WithinAbs/WithinRel matchers always operate on `double` internally
# (MatcherBase<double>), regardless of which type-specific overload built them -- so
# REQUIRE_THAT(<float value>, WithinRel(...)/WithinAbs(...)) triggers an implicit
# float->double promotion *inside Catch2's own header*, which -Wdouble-promotion flags under
# Clang (not GCC) once EBGEOMETRY_TEST_BOTH_PRECISIONS actually instantiates a TEMPLATE_TEST_CASE
# with T=float. This isn't a bug in EBGeometry's own code, so mark Catch2's headers as system
# includes (-isystem) instead of chasing every call site.
foreach(_ebgeometry_catch2_target Catch2 Catch2WithMain)
  get_target_property(_ebgeometry_catch2_includes ${_ebgeometry_catch2_target} INTERFACE_INCLUDE_DIRECTORIES)
  set_target_properties(${_ebgeometry_catch2_target} PROPERTIES
    INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${_ebgeometry_catch2_includes}")
endforeach()

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(CTest)
include(Catch)

# Tests written with TEMPLATE_TEST_CASE(..., EBGEOMETRY_TEST_PRECISIONS) (see
# TestFloatingPointUtils.hpp) instantiate over `double` only by default, for fast local
# iteration. CI turns this on to additionally verify `float` behaviorally (not just that it
# compiles, via InstantiateAll.cpp) -- see the Unit-Tests/Sanitizers/Release-Test jobs in
# .github/workflows/CI.yml.
option(EBGEOMETRY_TEST_BOTH_PRECISIONS "Run the unit test suite under both float and double" OFF)

# ── Helper: register one test executable ──────────────────────────────────────
function(ebgeometry_add_test name)
  add_executable(${name} ${name}.cpp)
  target_link_libraries(${name} PRIVATE EBGeometry::EBGeometry Catch2::Catch2WithMain)
  # Strong warning set for the library's real template instantiations. -Wconversion,
  # -Wsign-conversion, -Wshadow and -Wold-style-cast are deliberately not enabled yet;
  # they have a review backlog (see the narrowing-conversion clang-tidy findings).
  # Gated to CXX so that a test compiled as CUDA/HIP (the GPU device blocks below) does not
  # forward these host-compiler flags straight to nvcc/hipcc, which do not understand them.
  # The set is EBGEOMETRY_STRICT_WARNINGS (the top-level CMakeLists.txt), MSVC's own there.
  target_compile_options(${name} PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:${EBGEOMETRY_STRICT_WARNINGS}>"
    # GCC's -Wnull-dereference has confirmed false positives in heavily-inlined
    # shared_ptr/Vec3T template code that only surface at -O2/-O3 (Release);
    # Clang does not warn on the same code at the same optimization level. Not an
    # issue at -O0 (Debug), so only suppressed for Release-type configs.
    $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CONFIG:Release>,$<NOT:$<CXX_COMPILER_ID:MSVC>>>:-Wno-null-dereference>
    # A test compiled as CUDA fails on any nvcc warning, so that a device path needing a flag the library does
    # not require of its users (a constexpr host function called from host-device code, which nvcc allows only
    # with --expt-relaxed-constexpr) breaks the build instead of passing with a warning.
    $<$<COMPILE_LANGUAGE:CUDA>:SHELL:-Werror all-warnings>)
  # Expose the test-data directory as a compile-time string so tests can load files.
  target_compile_definitions(${name} PRIVATE
    EBGEOMETRY_TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data"
  )

  if(EBGEOMETRY_TEST_BOTH_PRECISIONS)
    target_compile_definitions(${name} PRIVATE EBGEOMETRY_TEST_BOTH_PRECISIONS)
  endif()

  if(EBGEOMETRY_ENABLE_SANITIZERS)
    target_compile_options(${name} PRIVATE ${EBGEOMETRY_SANITIZER_COMPILE_OPTIONS})
    target_link_options(${name} PRIVATE -fsanitize=address,undefined)
  endif()

  catch_discover_tests(${name} TEST_SPEC "*" PROPERTIES LABELS "unit")
endfunction()

ebgeometry_add_test(TestVec)
ebgeometry_add_test(TestMath)
ebgeometry_add_test(TestBoundingVolumes)
ebgeometry_add_test(TestAnalyticSDF)
ebgeometry_add_test(TestAnalyticShapeFamilies)
ebgeometry_add_test(TestAnalyticShapeFamiliesDevice)
ebgeometry_add_test(TestDCEL)
ebgeometry_add_test(TestDCELDevice)
ebgeometry_add_test(TestSFC)
ebgeometry_add_test(TestTriangle)
ebgeometry_add_test(TestPolygonSoup)
ebgeometry_add_test(TestParser)
ebgeometry_add_test(TestFaceParts)
ebgeometry_add_test(TestBVH)
ebgeometry_add_test(TestBVHBuild)
ebgeometry_add_test(TestBVHLayout)
ebgeometry_add_test(TestBVHRefit)
ebgeometry_add_test(TestMeshSDF)
ebgeometry_add_test(TestBVHDevice)
ebgeometry_add_test(TestCSG)
ebgeometry_add_test(TestCSGDevice)
ebgeometry_add_test(TestTransform)
ebgeometry_add_test(TestTape)
ebgeometry_add_test(TestThreads)
ebgeometry_add_test(TestTapeClosest)
ebgeometry_add_test(TestTapeClosestDevice)
ebgeometry_add_test(TestTapeSurfaces)
ebgeometry_add_test(TestTapeSurfacesDevice)
ebgeometry_add_test(TestSurfaceParts)
ebgeometry_add_test(TestSurfacePartsDevice)
ebgeometry_add_test(TestRegions)
ebgeometry_add_test(TestRegionViews)
ebgeometry_add_test(TestRegionsDevice)
ebgeometry_add_test(TestConnectedComponents)
ebgeometry_add_test(TestLanguage)
ebgeometry_add_test(TestLanguageDevice)
ebgeometry_add_test(TestLanguageEdit)
ebgeometry_add_test(TestFused)
ebgeometry_add_test(TestFusedDevice)
ebgeometry_add_test(TestRayAnalytic)
ebgeometry_add_test(TestRayMesh)
ebgeometry_add_test(TestRayMeshDevice)
ebgeometry_add_test(TestRayCSG)
ebgeometry_add_test(TestRayOffsets)
ebgeometry_add_test(TestIncludeFused)
ebgeometry_add_test(TestIncludeBVHUnion)
ebgeometry_add_test(TestRender)
ebgeometry_add_test(TestRenderShading)
ebgeometry_add_test(TestRenderDevice)
ebgeometry_add_test(TestExplodedView)
ebgeometry_add_test(TestViewerCore)
ebgeometry_add_test(TestFunctionQueries)
ebgeometry_add_test(TestTriangleSoA)
ebgeometry_add_test(TestPointSoA)
ebgeometry_add_test(TestPointAoSoA)
ebgeometry_add_test(TestPointCloud)
ebgeometry_add_test(TestPointCloudBVH)
ebgeometry_add_test(TestPointCloudHashGrid)
ebgeometry_add_test(TestSphereCloudBVH)
ebgeometry_add_test(TestSphereCloudBVHDevice)
ebgeometry_add_test(TestSimpleTimer)
ebgeometry_add_test(TestRandom)
ebgeometry_add_test(TestMemoryResource)
ebgeometry_add_test(TestGPUTransform)
ebgeometry_add_test(TestPool)
ebgeometry_add_test(TestPODVector)
ebgeometry_add_test(TestPoolRebase)

# ── GPU device blocks in the per-class tests ──────────────────────────────────
# Several per-class test files carry a [gpu]-tagged device check (see TestGPU.hpp). On an ordinary
# host build those checks run in emulation: the "device" is host memory that reports itself
# device-accessible, and the kernel is a host loop. When a GPU backend is enabled we compile just
# those files with the backend compiler (per-file LANGUAGE) so the checks run as real kernels. The
# device compiler is much slower than the host's, so a component with many host tests keeps its
# device checks in Test<Component>Device.cpp, and only that file is listed here.
if(EBGEOMETRY_ENABLE_CUDA OR EBGEOMETRY_ENABLE_HIP)
  set(EBGEOMETRY_GPU_TESTS TestGPUTransform TestVec TestBoundingVolumes TestPool TestPointAoSoA TestTriangleSoA TestDCELDevice TestBVHDevice TestPointCloudBVH TestPointCloudHashGrid TestSphereCloudBVHDevice TestAnalyticSDF TestAnalyticShapeFamiliesDevice TestCSGDevice TestFunctionQueries TestTape TestTapeClosestDevice TestTapeSurfacesDevice TestSurfacePartsDevice TestRegionsDevice TestLanguageDevice TestFusedDevice TestRayAnalytic TestRayMeshDevice TestRayCSG TestRayOffsets TestRenderDevice TestExplodedView)

  foreach(_ebgeometry_gpu_test ${EBGEOMETRY_GPU_TESTS})
    if(EBGEOMETRY_ENABLE_CUDA)
      # Deliberately without --expt-relaxed-constexpr: the library does not require it of its users
      # (Scripts/CheckDeviceMath.py), and building the tests without it is what checks that.
      set_source_files_properties(${_ebgeometry_gpu_test}.cpp PROPERTIES LANGUAGE CUDA)
    else()
      set_source_files_properties(${_ebgeometry_gpu_test}.cpp PROPERTIES LANGUAGE HIP)
    endif()

    # Re-register just this binary's [gpu]-tagged Catch2 cases (every device-portability check
    # across these files carries that tag, regardless of its own name) under a "gpu:"-prefixed name
    # and a "gpu-device" CTest label, alongside the normal "unit"-labeled registration from
    # ebgeometry_add_test() above. This lets CI run exactly the device-callable surface via
    # `ctest -L gpu-device` without duplicating this file's EBGEOMETRY_GPU_TESTS list in the
    # workflow YAML. On a runner with no physical GPU these SKIP() cleanly (see TestGPU.hpp's
    # deviceAvailable()) rather than failing; the host builds have already run them in emulation.
    catch_discover_tests(${_ebgeometry_gpu_test}
      TEST_SPEC "[gpu]"
      TEST_PREFIX "gpu:"
      PROPERTIES LABELS "gpu-device")
  endforeach()

  # Aggregate target so the GPU CI lanes can build every device-bearing test with one stable name,
  # keeping the device-test list here as the single source of truth rather than duplicating it in CI.
  add_custom_target(EBGeometry_GPUDeviceTests)
  add_dependencies(EBGeometry_GPUDeviceTests ${EBGEOMETRY_GPU_TESTS})
endif()

# Compile-only target that explicitly instantiates every public class template so
# clang-tidy (and the strong warning set) analyze them all regardless of what the
# tests exercise. Built for its compile command, never run. Add new public classes
# to InstantiateAll.cpp so the analysis keeps full coverage.
add_library(InstantiateAll OBJECT InstantiateAll.cpp)
target_link_libraries(InstantiateAll PRIVATE EBGeometry::EBGeometry)
target_compile_options(InstantiateAll PRIVATE
  ${EBGEOMETRY_STRICT_WARNINGS}
  # See the matching comment in ebgeometry_add_test() above.
  $<$<AND:$<CONFIG:Release>,$<NOT:$<CXX_COMPILER_ID:MSVC>>>:-Wno-null-dereference>)

# Compile-only on Windows: EBGeometry.hpp after <windows.h> and its min, max and interface macros, compiled as a
# project that pulls EBGeometry in compiles it. So it does not link EBGeometry::EBGeometry, which carries this
# project's own platform flags (/permissive-, /utf-8, NOMINMAX, _CRT_SECURE_NO_WARNINGS, ...): only C++17 and the
# warnings as errors.
if(WIN32)
  add_library(WindowsHeaders OBJECT WindowsHeaders.cpp)
  target_compile_features(WindowsHeaders PRIVATE cxx_std_17)
  target_compile_options(WindowsHeaders PRIVATE ${EBGEOMETRY_STRICT_WARNINGS})
endif()

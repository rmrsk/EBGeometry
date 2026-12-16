# SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
#
# SPDX-License-Identifier: BSD-3-Clause

# ebgstudio, the command line of the .ebg language. It builds on its own, here in Studio/ (the binary is
# Studio/ebgstudio, as the GNUmakefile builds it), or as part of the EBGeometry project with
# EBGEOMETRY_BUILD_STUDIO (on whenever the tests are built), which installs it with the library.
cmake_minimum_required(VERSION 3.16)
project(ebgstudio CXX)

# Whether it is built on its own, not from the EBGeometry project.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  set(_studio_alone ON)
else()
  set(_studio_alone OFF)
endif()

# On its own it defaults to an optimized build.
if(_studio_alone AND NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# The header-only library: the EBGeometry project's target, or the directory that contains EBGeometry.hpp
# (EBGEOMETRY_HOME, by default the repository root one level up).
if(NOT TARGET EBGeometry::EBGeometry)
  set(EBGEOMETRY_HOME "${CMAKE_CURRENT_SOURCE_DIR}/.." CACHE PATH "Path to the directory containing EBGeometry.hpp")
  add_library(EBGeometry::EBGeometry INTERFACE IMPORTED)
  target_include_directories(EBGeometry::EBGeometry INTERFACE "${EBGEOMETRY_HOME}")
  target_compile_features(EBGeometry::EBGeometry INTERFACE cxx_std_17)
endif()

# Where render and view draw: on its own, EBGEOMETRY_STUDIO_GPU (OFF, CUDA or HIP; CMAKE_CUDA_ARCHITECTURES by
# default the GPU in this machine, CMAKE_HIP_ARCHITECTURES gfx90a); in the EBGeometry project, its
# EBGEOMETRY_ENABLE_CUDA or EBGEOMETRY_ENABLE_HIP.
set(EBGEOMETRY_STUDIO_GPU OFF CACHE STRING "Compile ebgstudio for a GPU: OFF, CUDA or HIP")
set_property(CACHE EBGEOMETRY_STUDIO_GPU PROPERTY STRINGS OFF CUDA HIP)

if(EBGEOMETRY_ENABLE_HIP)
  set(_studio_gpu HIP)
elseif(EBGEOMETRY_ENABLE_CUDA)
  set(_studio_gpu CUDA)
else()
  set(_studio_gpu ${EBGEOMETRY_STUDIO_GPU})
endif()

if(_studio_gpu STREQUAL "HIP" OR _studio_gpu STREQUAL "CUDA")
  get_property(_studio_languages GLOBAL PROPERTY ENABLED_LANGUAGES)

  if(NOT _studio_gpu IN_LIST _studio_languages)
    if(NOT DEFINED CMAKE_HIP_ARCHITECTURES)
      set(CMAKE_HIP_ARCHITECTURES gfx90a)
    endif()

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

    enable_language(${_studio_gpu})
  endif()
elseif(NOT _studio_gpu STREQUAL "OFF")
  message(FATAL_ERROR "EBGEOMETRY_STUDIO_GPU must be OFF, CUDA or HIP (got '${_studio_gpu}')")
endif()

add_executable(ebgstudio main.cpp)
target_link_libraries(ebgstudio PRIVATE EBGeometry::EBGeometry)

if(_studio_gpu STREQUAL "HIP" OR _studio_gpu STREQUAL "CUDA")
  set_source_files_properties(main.cpp PROPERTIES LANGUAGE ${_studio_gpu})
  set_target_properties(ebgstudio PROPERTIES ${_studio_gpu}_STANDARD 17 ${_studio_gpu}_STANDARD_REQUIRED ON)
endif()

# On its own, the binary goes here in Studio/, where the GNUmakefile puts it too.
if(_studio_alone)
  set_target_properties(ebgstudio PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
endif()

# The renderer draws on std::thread; older C libraries need -pthread for it.
find_package(Threads REQUIRED)
target_link_libraries(ebgstudio PRIVATE Threads::Threads)

set(EBGEOMETRY_STUDIO_PRECISION float CACHE STRING "Precision ebgstudio builds models in (float or double)")
set_property(CACHE EBGEOMETRY_STUDIO_PRECISION PROPERTY STRINGS float double)
target_compile_definitions(ebgstudio PRIVATE EBGEOMETRY_STUDIO_PRECISION=${EBGEOMETRY_STUDIO_PRECISION})

# The compiler's spelling of the warning sets and of an unoptimized compile: MSVC's, or GCC's and Clang's.
if(MSVC)
  # Without the warnings on narrowing conversions, which GCC's set leaves alone too.
  set(_studio_strict /W3 /WX /wd4244 /wd4267 /wd4305)
  set(_studio_warnings /W3 /wd4244 /wd4267 /wd4305)
  set(_studio_quiet /w)
  set(_studio_unoptimized /Od)
else()
  set(_studio_strict -Wall -Wextra -Wpedantic -Wdouble-promotion -Werror)
  set(_studio_warnings -Wall -Wextra)
  set(_studio_quiet -w)
  set(_studio_unoptimized -O0)
endif()

# On Windows, on its own (the EBGeometry project sets these on its target): objects past 2^16 sections, and for MSVC
# standard conformance, UTF-8 sources, a truthful __cplusplus, no min/max macros from <windows.h> and no warnings
# that getenv() and fopen() are unsafe.
if(_studio_alone AND MSVC)
  target_compile_options(ebgstudio PRIVATE /bigobj /permissive- /utf-8 /Zc:__cplusplus)
  target_compile_definitions(ebgstudio PRIVATE NOMINMAX _CRT_SECURE_NO_WARNINGS)
elseif(_studio_alone AND MINGW)
  target_compile_options(ebgstudio PRIVATE -Wa,-mbig-obj)
endif()

# On Windows, on its own: the 8 MB stack of Linux and macOS, which the language's depth limits are set for (Windows
# gives a program's main thread 1 MB).
if(_studio_alone AND MSVC)
  target_link_options(ebgstudio PRIVATE /STACK:8388608)
elseif(_studio_alone AND MINGW)
  target_link_options(ebgstudio PRIVATE -Wl,--stack,8388608)
endif()

# On Windows, the program's code page is UTF-8 (its manifest), as on Linux and macOS: the C and C++ libraries then
# read the paths it is given (on the command line, from the file dialogs, which return UTF-8) as UTF-8, so a model in
# a folder named outside the system's code page opens. MSVC merges a .manifest source into the program's own;
# MinGW-w64 compiles it into the program through a resource file.
if(MSVC)
  target_sources(ebgstudio PRIVATE ebgstudio.manifest)
elseif(MINGW)
  enable_language(RC)
  target_sources(ebgstudio PRIVATE ebgstudio.rc)
endif()

# ebgstudio is a console program on Windows, as its commands print to the console it is started from. SDL2's MinGW
# packages link a program as a window-only one (-mwindows), whose output a console never shows; -mconsole wins over it
# wherever the two stand on the link line.
if(MINGW)
  target_link_options(ebgstudio PRIVATE -mconsole)
endif()

# Warnings fail the build only with the tests (CI and development): an install with a newer compiler warns.
if(EBGEOMETRY_BUILD_TESTS)
  target_compile_options(ebgstudio PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:${_studio_strict}>")
else()
  target_compile_options(ebgstudio PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:${_studio_warnings}>")
endif()

if(EBGEOMETRY_ENABLE_SANITIZERS)
  target_compile_options(ebgstudio PRIVATE ${EBGEOMETRY_SANITIZER_COMPILE_OPTIONS})
  target_link_options(ebgstudio PRIVATE -fsanitize=address,undefined)
endif()

# The window of `ebgstudio view`: in the EBGeometry project the EBGeometry target carries EBGEOMETRY_VIEWER; on its
# own, EBGEOMETRY_VIEWER is SDL2 when SDL2 is found (OFF builds no window: view says so and exits 1).
if(_studio_alone)
  find_package(SDL2 QUIET)

  if(SDL2_FOUND)
    set(_studio_viewer SDL2)
  else()
    set(_studio_viewer OFF)
  endif()

  set(EBGEOMETRY_VIEWER ${_studio_viewer} CACHE STRING "The window of ebgstudio view: OFF or SDL2")
  set_property(CACHE EBGEOMETRY_VIEWER PROPERTY STRINGS OFF SDL2)

  if(EBGEOMETRY_VIEWER STREQUAL "SDL2")
    find_package(SDL2 REQUIRED)
    target_compile_definitions(ebgstudio PRIVATE EBGEOMETRY_VIEWER_SDL2
                                                 $<$<COMPILE_LANGUAGE:CUDA>:SDL_DISABLE_IMMINTRIN_H>)
    # A static SDL2 (vcpkg's x64-windows-static, which makes a self-contained executable) has only
    # SDL2::SDL2-static.
    target_link_libraries(ebgstudio PRIVATE $<IF:$<TARGET_EXISTS:SDL2::SDL2>,SDL2::SDL2,SDL2::SDL2-static>)
  elseif(NOT EBGEOMETRY_VIEWER STREQUAL "OFF")
    message(FATAL_ERROR "EBGEOMETRY_VIEWER must be OFF or SDL2 (got '${EBGEOMETRY_VIEWER}')")
  endif()
endif()

# The window's panes are Dear ImGui's, fetched at the GNUmakefile's tag on the first configure (git and the network
# needed then) and compiled with the C++ compiler, whatever compiles main.cpp; with its SDL2 backends, as a library of
# their own. Its fonts (SIL Open Font License 1.1) are downloaded and checked against their SHA-256, as the GNUmakefile
# does, and compiled into the binary through ImGui's own tool: Inter for the panes, JetBrains Mono for the model's text.
if(EBGEOMETRY_VIEWER STREQUAL "SDL2")
  include(FetchContent)

  FetchContent_Declare(ebgstudio_imgui
                       GIT_REPOSITORY https://github.com/ocornut/imgui.git
                       GIT_TAG v1.93.0
                       GIT_SHALLOW TRUE)
  # ImGui has no CMakeLists.txt: making it available only fetches it.
  FetchContent_MakeAvailable(ebgstudio_imgui)

  set(_imgui "${ebgstudio_imgui_SOURCE_DIR}")

  add_library(ebgstudio_imgui STATIC
              "${_imgui}/imgui.cpp" "${_imgui}/imgui_draw.cpp" "${_imgui}/imgui_tables.cpp"
              "${_imgui}/imgui_widgets.cpp" "${_imgui}/backends/imgui_impl_sdl2.cpp"
              "${_imgui}/backends/imgui_impl_sdlrenderer2.cpp")
  target_include_directories(ebgstudio_imgui SYSTEM PUBLIC "${_imgui}" "${_imgui}/backends")
  target_link_libraries(ebgstudio_imgui PUBLIC $<IF:$<TARGET_EXISTS:SDL2::SDL2>,SDL2::SDL2,SDL2::SDL2-static>)
  target_compile_features(ebgstudio_imgui PUBLIC cxx_std_17)
  # Another project's code: its warnings are its own (a build with -Werror in CMAKE_CXX_FLAGS still builds it).
  target_compile_options(ebgstudio_imgui PRIVATE ${_studio_quiet})

  # The fonts, checked, and ImGui's tool that writes a font as a compressed C array.
  set(_fonts "${CMAKE_CURRENT_BINARY_DIR}/fonts")

  foreach(_font IN ITEMS
          "sans|https://raw.githubusercontent.com/rsms/inter/v4.1/docs/font-files/InterVariable.ttf|4989b125924991b90d05b2d16e0e388c48f7d5bb8b30539bbf9c755278d0ccaf"
          "mono|https://raw.githubusercontent.com/JetBrains/JetBrainsMono/v2.304/fonts/ttf/JetBrainsMono-Regular.ttf|a0bf60ef0f83c5ed4d7a75d45838548b1f6873372dfac88f71804491898d138f")
    string(REPLACE "|" ";" _font "${_font}")
    list(GET _font 0 _name)
    list(GET _font 1 _url)
    list(GET _font 2 _sha)

    if(NOT EXISTS "${_fonts}/${_name}.ttf")
      file(DOWNLOAD "${_url}" "${_fonts}/${_name}.ttf" EXPECTED_HASH SHA256=${_sha} STATUS _status)
      list(GET _status 0 _code)

      if(NOT _code EQUAL 0)
        file(REMOVE "${_fonts}/${_name}.ttf")
        message(FATAL_ERROR "ebgstudio: could not download its font ${_url}: ${_status}")
      endif()
    endif()
  endforeach()

  add_executable(ebgstudio_binary_to_compressed_c "${_imgui}/misc/fonts/binary_to_compressed_c.cpp")
  target_compile_options(ebgstudio_binary_to_compressed_c PRIVATE ${_studio_quiet})

  add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/studio-fonts.cpp"
                     COMMAND "${CMAKE_COMMAND}" -DTOOL=$<TARGET_FILE:ebgstudio_binary_to_compressed_c>
                             -DFONTS=${_fonts} -DOUT=${CMAKE_CURRENT_BINARY_DIR}/studio-fonts.cpp
                             -P "${CMAKE_CURRENT_SOURCE_DIR}/Fonts.cmake"
                     DEPENDS ebgstudio_binary_to_compressed_c "${_fonts}/sans.ttf" "${_fonts}/mono.ttf"
                             "${CMAKE_CURRENT_SOURCE_DIR}/Fonts.cmake"
                     COMMENT "ebgstudio: compiling its fonts in"
                     VERBATIM)

  add_library(ebgstudio_fonts OBJECT "${CMAKE_CURRENT_BINARY_DIR}/studio-fonts.cpp")
  target_compile_options(ebgstudio_fonts PRIVATE ${_studio_quiet} ${_studio_unoptimized})

  target_sources(ebgstudio PRIVATE $<TARGET_OBJECTS:ebgstudio_fonts>)
  target_link_libraries(ebgstudio PRIVATE ebgstudio_imgui)

  # The file dialogs (portable-file-dialogs, one header, WTFPL), downloaded at a commit and checked, as the
  # GNUmakefile does.
  set(_pfd "${CMAKE_CURRENT_BINARY_DIR}/pfd/portable-file-dialogs.h")

  if(NOT EXISTS "${_pfd}")
    file(DOWNLOAD
         "https://raw.githubusercontent.com/samhocevar/portable-file-dialogs/c12ea8c9a727f5320a2b4570aee863bbede2a204/portable-file-dialogs.h"
         "${_pfd}"
         EXPECTED_HASH SHA256=5cb1e6e63af588a274c676519be4cd763ce77904632c58a5b1393b438d1c7c6a
         STATUS _status)
    list(GET _status 0 _code)

    if(NOT _code EQUAL 0)
      file(REMOVE "${_pfd}")
      message(FATAL_ERROR "ebgstudio: could not download portable-file-dialogs: ${_status}")
    endif()
  endif()

  target_include_directories(ebgstudio SYSTEM PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/pfd")

  # The gallery of models the empty window offers, where the binary is not beside it (a build in the project's tree).
  target_compile_definitions(ebgstudio PRIVATE EBGEOMETRY_STUDIO_MODELS="${CMAKE_CURRENT_SOURCE_DIR}/Models")
endif()

# A CUDA build compiles the render kernels in translation units of their own, so that they compile in parallel (see
# Kernels.hpp, which gives how many, and how many without the window): Kernels.cpp once per index, through a
# generated file that sets it (rewritten only when it changes, so a reconfigure rebuilds nothing).
if(_studio_gpu STREQUAL "CUDA")
  file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/Kernels.hpp" _counts REGEX "constexpr int Count(WithoutViewer)? *= *[0-9]+;")

  foreach(_line IN LISTS _counts)
    string(REGEX REPLACE ".*constexpr int (Count[A-Za-z]*) *= *([0-9]+);.*" "\\1;\\2" _pair "${_line}")
    list(GET _pair 0 _key)
    list(GET _pair 1 _studio_kernels_${_key})
  endforeach()

  if(EBGEOMETRY_VIEWER STREQUAL "SDL2")
    math(EXPR _last "${_studio_kernels_Count} - 1")
  else()
    math(EXPR _last "${_studio_kernels_CountWithoutViewer} - 1")
  endif()

  set_source_files_properties(main.cpp PROPERTIES COMPILE_DEFINITIONS EBGEOMETRY_STUDIO_SPLIT_KERNELS)

  foreach(_kernel RANGE ${_last})
    set(_source "${CMAKE_CURRENT_BINARY_DIR}/ebgstudio_kernel${_kernel}.cpp")
    file(WRITE "${_source}.in"
         "#define EBGEOMETRY_STUDIO_KERNEL ${_kernel}\n#include \"${CMAKE_CURRENT_SOURCE_DIR}/Kernels.cpp\"\n")
    configure_file("${_source}.in" "${_source}" COPYONLY)
    set_source_files_properties("${_source}" PROPERTIES LANGUAGE CUDA)
    target_sources(ebgstudio PRIVATE "${_source}")
  endforeach()
endif()

if(_studio_alone OR EBGEOMETRY_INSTALL)
  include(GNUInstallDirs)
  install(TARGETS ebgstudio RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
endif()

# The tests, with the EBGeometry project's.
if(_studio_alone)
  return()
endif()

set(_studio_repo "${CMAKE_CURRENT_SOURCE_DIR}/..")

# Every model in Studio/Models reads with no error and no warning, every domain it has is complete, and it renders:
# they are users' starting points. A model's files are those of a folder: each that no other file there includes (the
# model, or its whole setup) is checked, and each that includes model.ebg (a setup of its own).
file(GLOB _studio_models LIST_DIRECTORIES true "${CMAKE_CURRENT_SOURCE_DIR}/Models/*")

foreach(_model IN LISTS _studio_models)
  if(NOT IS_DIRECTORY "${_model}")
    continue()
  endif()

  get_filename_component(_name "${_model}" NAME)
  file(GLOB _files "${_model}/*.ebg")

  set(_included)

  foreach(_file IN LISTS _files)
    file(STRINGS "${_file}" _includes REGEX "include\\(\"[^\"]*\"\\)")

    foreach(_line IN LISTS _includes)
      string(REGEX REPLACE ".*include\\(\"([^\"]*)\"\\).*" "\\1" _target "${_line}")
      list(APPEND _included "${_target}")
    endforeach()
  endforeach()

  foreach(_file IN LISTS _files)
    get_filename_component(_base "${_file}" NAME)
    get_filename_component(_stem "${_file}" NAME_WE)
    file(STRINGS "${_file}" _setup REGEX "include\\(\"model\\.ebg\"\\)")

    if(NOT _base IN_LIST _included OR _setup)
      set(_test ebgstudio-model-${_name}-${_stem})

      add_test(NAME ${_test} COMMAND ebgstudio check "${_file}" --all-domains)
      add_test(NAME ${_test}-render
               COMMAND ebgstudio render "${_file}" -o "${CMAKE_CURRENT_BINARY_DIR}/${_name}-${_stem}.ppm" --size 64 64)
      set_tests_properties(${_test} ${_test}-render PROPERTIES
                           LABELS "unit;studio" FAIL_REGULAR_EXPRESSION "warning|error|incomplete")
    endif()
  endforeach()
endforeach()

set(_studio_data "${_studio_repo}/Tests/data/language")

add_test(NAME ebgstudio-check-cubes COMMAND ebgstudio check "${_studio_data}/cubes/setup.ebg" --inventory)
add_test(NAME ebgstudio-print-cubes COMMAND ebgstudio print "${_studio_data}/cubes/setup.ebg" --flatten)
add_test(NAME ebgstudio-params-cubes COMMAND ebgstudio params "${_studio_data}/cubes/setup.ebg" --json -D "shift=(0, 2, 0)")
add_test(NAME ebgstudio-render-cubes
         COMMAND ebgstudio render "${_studio_data}/cubes/setup.ebg" -o "${CMAKE_CURRENT_BINARY_DIR}/cubes.ppm" --size 64 64)
add_test(NAME ebgstudio-check-example
         COMMAND ebgstudio check "${_studio_repo}/Examples/LanguageDomains/cable/setup.ebg" --domain cfd --domain electrostatics)
set_tests_properties(ebgstudio-check-cubes ebgstudio-print-cubes ebgstudio-params-cubes ebgstudio-render-cubes
                     ebgstudio-check-example PROPERTIES LABELS "unit;studio")

# The writer's tests, with the unit tests.
if(TARGET Catch2::Catch2WithMain)
  add_executable(TestStudioWriter TestWriter.cpp)
  target_link_libraries(TestStudioWriter PRIVATE EBGeometry::EBGeometry Catch2::Catch2WithMain)
  target_compile_options(TestStudioWriter PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:${_studio_strict}>")
  target_compile_definitions(TestStudioWriter PRIVATE EBGEOMETRY_TEST_DATA_DIR="${_studio_repo}/Tests/data")
  # One label: Catch2's discovery splits a list of them into the properties, and loses what follows the first,
  # Catch2's own code for a skipped test among them.
  catch_discover_tests(TestStudioWriter TEST_SPEC "*" PROPERTIES LABELS "unit")
endif()

# SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
#
# SPDX-License-Identifier: BSD-3-Clause

# ebgstudio's fonts as C arrays, for its CMake build: ImGui's binary_to_compressed_c (TOOL) run on FONTS/sans.ttf and
# FONTS/mono.ttf, written to OUT with each array made extern (a const array at namespace scope is local to its file in
# C++), as the GNUmakefile does with sed.
set(_text "")

foreach(_pair IN ITEMS "sans;StudioInter" "mono;StudioMono")
  list(GET _pair 0 _file)
  list(GET _pair 1 _symbol)

  execute_process(COMMAND "${TOOL}" -nostatic -base85 "${FONTS}/${_file}.ttf" ${_symbol}
                  OUTPUT_VARIABLE _array RESULT_VARIABLE _result)

  if(NOT _result EQUAL 0)
    message(FATAL_ERROR "ebgstudio: binary_to_compressed_c failed on ${_file}.ttf")
  endif()

  string(APPEND _text "${_array}")
endforeach()

string(REGEX REPLACE "(^|\n)const " "\\1extern const " _text "${_text}")
file(WRITE "${OUT}.part" "${_text}")
file(RENAME "${OUT}.part" "${OUT}")

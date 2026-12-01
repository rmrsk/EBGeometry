# SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
#
# SPDX-License-Identifier: BSD-3-Clause

# Checks PerfCompare's smoke comparison (Tools/PerfCompare.cpp, --smoke) on results written here: a case only the
# candidate has is new and passes, as in the full comparison, while a new pair whose host and device answers disagree
# and a case the candidate lost both fail. Run by ctest with
#   cmake -DPERF_COMPARE=<PerfCompare.ex> -DDIR=<an empty directory> -P TestSmokeCompare.cmake
cmake_minimum_required(VERSION 3.16)

foreach(var PERF_COMPARE DIR)
  if(NOT ${var})
    message(FATAL_ERROR "TestSmokeCompare.cmake: set ${var}")
  endif()
endforeach()

file(REMOVE_RECURSE "${DIR}")
file(MAKE_DIRECTORY "${DIR}")

set(header [[{"suite":"Fake","git":"0000000","reps":1,"smoke":true}]])
set(old [[{"case":"Fake/old/query/float/host","times_ms":[1.0],"checksum":1.5}]])
set(new [[{"case":"Fake/new/query/float/host","times_ms":[1.0],"checksum":2.5}]])
set(agreeing [[{"case":"Fake/new/query/float/hostdevice","times_ms":[1.0],"checksum":3.5,"host_over_device":2.0,"mismatches":0,"max_diff":0}]])
set(differing [[{"case":"Fake/new/query/float/hostdevice","times_ms":[1.0],"checksum":3.5,"host_over_device":2.0,"mismatches":1,"max_diff":0.5}]])

# Compares a_base with a_head (lists of result lines) and checks the exit status and the verdict line.
function(smoke_case a_label a_base a_head a_status a_verdict)
  list(JOIN a_base "\n" base)
  list(JOIN a_head "\n" head)
  file(WRITE "${DIR}/base.jsonl" "${header}\n${base}\n")
  file(WRITE "${DIR}/head.jsonl" "${header}\n${head}\n")

  execute_process(COMMAND "${PERF_COMPARE}" --base "${DIR}/base.jsonl" --head "${DIR}/head.jsonl" --smoke --verdict-only
                  RESULT_VARIABLE rc OUTPUT_VARIABLE out ERROR_VARIABLE err)

  if(NOT rc EQUAL a_status)
    message(FATAL_ERROR "TestSmokeCompare.cmake: ${a_label}: exit ${rc}, expected ${a_status}\n${out}${err}")
  endif()

  string(FIND "${out}" "${a_verdict}" at)

  if(at EQUAL -1)
    message(FATAL_ERROR "TestSmokeCompare.cmake: ${a_label}: the verdict lacks \"${a_verdict}\"\n${out}${err}")
  endif()
endfunction()

smoke_case("same cases" "${old}" "${old}" 0 "passed; all 1 case ran on both sides")
smoke_case("a new case" "${old}" "${old};${new};${agreeing}" 0 "1 case ran on both sides with the same answers, and 2 new")
smoke_case("a new pair that disagrees" "${old}" "${old};${differing}" 2 "host and device answers differ in 1 case")
smoke_case("a lost case" "${old};${new}" "${old}" 2 "1 case missing or skipped on one side")

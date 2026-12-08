cmake_minimum_required(VERSION 3.29)
function(capture)
  execute_process(COMMAND ${ARGN} OUTPUT_VARIABLE out ERROR_VARIABLE err RESULT_VARIABLE code)
  if(CMAKE_HOST_WIN32)
    string(REPLACE "\r\n" "\n" out "${out}")
    string(REPLACE "\r\n" "\n" err "${err}")
  endif()
  set(out "${out}" PARENT_SCOPE)
  set(err "${err}" PARENT_SCOPE)
  set(code "${code}" PARENT_SCOPE)
endfunction()

function(expect stdout stderr exit)
  capture(${ARGN})
  if(NOT out STREQUAL stdout OR NOT err STREQUAL stderr OR NOT code STREQUAL exit)
    message(SEND_ERROR "${ARGN}\n"
      " stdout [${out}]\n   want [${stdout}]\n"
      " stderr [${err}]\n   want [${stderr}]\n"
      " exit ${code}, want ${exit}")
  endif()
endfunction()

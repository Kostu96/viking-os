# Usage: cmake -DSUCCESS_EXIT_CODE=<n> [-DTIMEOUT=<seconds>] -P check_qemu_exit.cmake -- <qemu command...>

if(NOT DEFINED SUCCESS_EXIT_CODE)
    message(FATAL_ERROR "SUCCESS_EXIT_CODE is not set")
endif()

set(command "")
set(collecting FALSE)
math(EXPR last_index "${CMAKE_ARGC} - 1")
foreach(index RANGE ${last_index})
    if(collecting)
        list(APPEND command "${CMAKE_ARGV${index}}")
    elseif("${CMAKE_ARGV${index}}" STREQUAL "--")
        set(collecting TRUE)
    endif()
endforeach()

if(NOT command)
    message(FATAL_ERROR "No command given after --")
endif()

set(timeout_args "")
if(DEFINED TIMEOUT)
    set(timeout_args TIMEOUT ${TIMEOUT})
endif()

execute_process(COMMAND ${command} RESULT_VARIABLE result ${timeout_args})

if(result STREQUAL SUCCESS_EXIT_CODE)
    return()
endif()

if(result STREQUAL "0")
    message(FATAL_ERROR "QEMU exited with 0: the kernel never reported a result (triple fault?)")
elseif(result MATCHES "^[0-9]+$")
    math(EXPR is_odd "${result} % 2")
    if(is_odd AND result GREATER 1)
        math(EXPR guest_value "${result} >> 1" OUTPUT_FORMAT HEXADECIMAL)
        message(FATAL_ERROR "Kernel reported failure: exit code ${result} (debug-exit value ${guest_value})")
    endif()
    message(FATAL_ERROR "QEMU failed with exit code ${result}")
else()
    message(FATAL_ERROR "QEMU did not finish: ${result}")
endif()

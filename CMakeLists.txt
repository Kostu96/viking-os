cmake_minimum_required(VERSION 3.21)

project(viking-os LANGUAGES CXX C ASM)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

option(CLANG_TIDY_WARNINGS_AS_ERRORS "Require clang-tidy and fail the build on its warnings" OFF)

find_program(CLANG_TIDY_EXECUTABLE clang-tidy)
if (CLANG_TIDY_EXECUTABLE)
    set(CLANG_TIDY_COMMAND ${CLANG_TIDY_EXECUTABLE})
    if (CLANG_TIDY_WARNINGS_AS_ERRORS)
        list(APPEND CLANG_TIDY_COMMAND "--warnings-as-errors=*")
    endif()
    set(CMAKE_CXX_CLANG_TIDY ${CLANG_TIDY_COMMAND})
    set(CMAKE_C_CLANG_TIDY ${CLANG_TIDY_COMMAND})
elseif (CLANG_TIDY_WARNINGS_AS_ERRORS)
    message(FATAL_ERROR "clang-tidy not found but CLANG_TIDY_WARNINGS_AS_ERRORS is ON.")
else()
    message(STATUS "clang-tidy not found.")
endif()

include(cmake/limine.cmake)

set(VIKING_DEBUG_EXIT_PORT 0xF4)
set(VIKING_DEBUG_EXIT_SUCCESS 0x10)
set(VIKING_DEBUG_EXIT_FAILURE 0x11)
math(EXPR QEMU_SUCCESS_EXIT_CODE "(${VIKING_DEBUG_EXIT_SUCCESS} << 1) | 1")

add_subdirectory(kernel)
add_subdirectory(iso)

include(cmake/qemu.cmake)
include(cmake/run_qemu.cmake)
include(cmake/run_qemu_tests.cmake)

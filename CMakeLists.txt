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

# Ordered like console::Level; the index is passed to the kernel.
set(VIKING_LOG_LEVELS debug info warn error)
set(VIKING_LOG_MIN_LEVEL debug CACHE STRING "Lowest log level compiled into the kernel (${VIKING_LOG_LEVELS})")
set_property(CACHE VIKING_LOG_MIN_LEVEL PROPERTY STRINGS ${VIKING_LOG_LEVELS})
list(FIND VIKING_LOG_LEVELS "${VIKING_LOG_MIN_LEVEL}" VIKING_LOG_MIN_LEVEL_INDEX)
if(VIKING_LOG_MIN_LEVEL_INDEX EQUAL -1)
    message(FATAL_ERROR "VIKING_LOG_MIN_LEVEL must be one of: ${VIKING_LOG_LEVELS}")
endif()

set(VIKING_KERNEL_CMDLINE "loglevel=info" CACHE STRING "Command line Limine passes to the kernel")
set(VIKING_TESTS_CMDLINE "loglevel=warn" CACHE STRING "Command line Limine passes to the test kernel")

add_subdirectory(kernel)
add_subdirectory(iso)

include(cmake/qemu.cmake)

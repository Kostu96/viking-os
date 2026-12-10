cmake_minimum_required(VERSION 3.21)

project(viking-os LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_program(CLANG_TIDY_EXECUTABLE clang-tidy)
if (CLANG_TIDY_EXECUTABLE)
    set(CMAKE_CXX_CLANG_TIDY ${CLANG_TIDY_EXECUTABLE})
    set(CMAKE_C_CLANG_TIDY ${CLANG_TIDY_EXECUTABLE})
else()
    message(STATUS "clang-tidy not found.")
endif()

include(cmake/limine.cmake)

add_subdirectory(kernel)
add_subdirectory(iso)

include(cmake/run_qemu.cmake)

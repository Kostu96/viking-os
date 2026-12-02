cmake_minimum_required(VERSION 3.21)

project(viking-os LANGUAGES CXX C ASM)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(cmake/limine.cmake)

add_subdirectory(kernel)
add_subdirectory(libc)
add_subdirectory(iso)

include(cmake/run_qemu.cmake)

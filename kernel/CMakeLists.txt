add_executable(kernel
    include/framebuffer.hpp
    src/arch/x86_64/io.hpp
    src/drivers/uart16550.cpp
    src/drivers/uart16550.hpp
    src/framebuffer.cpp
    src/halt.cpp
    src/halt.hpp
    src/kernel_main.cpp
    src/limine_requests.cpp
    src/limine_requests.hpp
)

target_include_directories(kernel PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/boot/include
)

set_target_properties(kernel PROPERTIES
    OUTPUT_NAME kernel.elf
)

target_compile_options(kernel PRIVATE
    -mcmodel=kernel
    -mno-red-zone
    -fno-rtti
)

target_link_options(kernel PRIVATE
    -nostdlib
    -nostdlib++
    -static
    -T ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
)

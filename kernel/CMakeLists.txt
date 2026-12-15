add_executable(kernel
    include/kstd/array.hpp
    include/kstd/span.hpp
    src/arch/x86_64/gdt.cpp
    src/arch/x86_64/gdt.hpp
    src/arch/x86_64/halt.hpp
    src/arch/x86_64/idt.cpp
    src/arch/x86_64/idt.hpp
    src/arch/x86_64/interrupts.S
    src/arch/x86_64/io.hpp
    src/drivers/uart16550.cpp
    src/drivers/uart16550.hpp
    src/libk/string.c
    src/libk/string.h
    src/console.cpp
    src/console.hpp
    src/debug.cpp
    src/debug.hpp
    src/framebuffer.cpp
    src/framebuffer.hpp
    src/kernel_main.cpp
    src/limine_requests.cpp
    src/limine_requests.hpp
    src/physical_memory_manager.cpp
    src/physical_memory_manager.hpp
)

target_include_directories(kernel PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_include_directories(kernel SYSTEM PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/boot/include
)

set_target_properties(kernel PROPERTIES
    OUTPUT_NAME kernel.elf
    LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
)

target_compile_definitions(kernel PRIVATE
    ISA_DEBUG_EXIT_PORT=${ISA_DEBUG_EXIT_PORT}
)

target_compile_options(kernel PRIVATE
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Werror
    -mcmodel=kernel
    -mno-red-zone
    -mgeneral-regs-only
    -fno-omit-frame-pointer
    $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti -fno-threadsafe-statics -fno-c++-static-destructors -Wglobal-constructors>
)

target_link_options(kernel PRIVATE
    -fuse-ld=lld
    -nostdlib
    -static
    -T ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
)

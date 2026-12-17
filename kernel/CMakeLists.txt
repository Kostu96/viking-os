# --- kernel_core --- #
add_library(kernel_core OBJECT
    include/arch/x86_64/halt.hpp
    include/kstd/array.hpp
    include/kstd/span.hpp
    include/console.hpp
    include/core.hpp
    include/debug.hpp
    src/arch/x86_64/gdt.cpp
    src/arch/x86_64/gdt.hpp
    src/arch/x86_64/idt.cpp
    src/arch/x86_64/idt.hpp
    src/arch/x86_64/interrupts.S
    src/arch/x86_64/io.hpp
    src/drivers/uart16550.cpp
    src/drivers/uart16550.hpp
    src/libk/string.c
    src/libk/string.h
    src/console.cpp
    src/core.cpp
    src/debug.cpp
    src/framebuffer.cpp
    src/framebuffer.hpp
    src/limine_requests.cpp
    src/limine_requests.hpp
    src/physical_memory_manager.cpp
    src/physical_memory_manager.hpp
)

target_include_directories(kernel_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_include_directories(kernel_core PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_include_directories(kernel_core SYSTEM PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/boot/include
)

target_compile_definitions(kernel_core PUBLIC
    VIKING_DEBUG_EXIT_SUCCESS=${VIKING_DEBUG_EXIT_SUCCESS}
    VIKING_DEBUG_EXIT_FAILURE=${VIKING_DEBUG_EXIT_FAILURE}
)

target_compile_definitions(kernel_core PRIVATE
    VIKING_DEBUG_EXIT_PORT=${VIKING_DEBUG_EXIT_PORT}
)

target_compile_options(kernel_core PUBLIC
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Werror
    -mcmodel=kernel
    -mno-red-zone
    -mgeneral-regs-only
    -fno-omit-frame-pointer
    $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti -fno-threadsafe-statics -fno-c++-static-destructors -Wglobal-constructors>
)

set_target_properties(kernel_core PROPERTIES
    INTERFACE_LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
)


target_link_options(kernel_core INTERFACE
    -fuse-ld=lld
    -nostdlib
    -static
    -T ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
)

# --- kernel --- #
add_executable(kernel src/kernel_main.cpp)

target_link_libraries(kernel PRIVATE kernel_core)

set_target_properties(kernel PROPERTIES
    OUTPUT_NAME kernel.elf
)

# --- kernel_tests --- #
add_executable(kernel_tests
    test/arch/x86_64/gdt_tests.cpp
    test/arch/x86_64/idt_tests.cpp
    test/arch/x86_64/interrupt_tests.cpp
    test/console_tests.cpp
    test/ktest.hpp
    test/test_main.cpp
)

target_include_directories(kernel_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/test
)

target_link_libraries(kernel_tests PRIVATE kernel_core)

set_target_properties(kernel_tests PROPERTIES
    OUTPUT_NAME kernel_tests.elf
)

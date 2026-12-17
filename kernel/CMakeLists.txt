# --- kernel_core --- #
add_library(kernel_core OBJECT
    src/kernel/arch/x86_64/gdt.cpp
    src/kernel/arch/x86_64/gdt.hpp
    src/kernel/arch/x86_64/halt.hpp
    src/kernel/arch/x86_64/idt.cpp
    src/kernel/arch/x86_64/idt.hpp
    src/kernel/arch/x86_64/interrupts.S
    src/kernel/arch/x86_64/io.hpp
    src/kernel/drivers/uart16550.cpp
    src/kernel/drivers/uart16550.hpp
    src/kernel/kstd/array.hpp
    src/kernel/kstd/span.hpp
    src/kernel/libk/string.c
    src/kernel/libk/string.h
    src/kernel/cmdline.cpp
    src/kernel/cmdline.hpp
    src/kernel/console.cpp
    src/kernel/console.hpp
    src/kernel/core.cpp
    src/kernel/core.hpp
    src/kernel/debug.cpp
    src/kernel/debug.hpp
    src/kernel/framebuffer.cpp
    src/kernel/framebuffer.hpp
    src/kernel/limine_requests.cpp
    src/kernel/limine_requests.hpp
    src/kernel/physical_memory_manager.cpp
    src/kernel/physical_memory_manager.hpp
)

target_include_directories(kernel_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_include_directories(kernel_core SYSTEM PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/boot/include
)

target_compile_definitions(kernel_core PUBLIC
    VIKING_DEBUG_EXIT_SUCCESS=${VIKING_DEBUG_EXIT_SUCCESS}
    VIKING_DEBUG_EXIT_FAILURE=${VIKING_DEBUG_EXIT_FAILURE}
    VIKING_LOG_MIN_LEVEL=${VIKING_LOG_MIN_LEVEL_INDEX}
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
add_executable(kernel src/kernel/kernel_main.cpp)

target_link_libraries(kernel PRIVATE kernel_core)

set_target_properties(kernel PROPERTIES
    OUTPUT_NAME kernel.elf
)

# --- kernel_tests --- #
add_executable(kernel_tests
    test/arch/x86_64/descriptor_tables.hpp
    test/arch/x86_64/gdt_tests.cpp
    test/arch/x86_64/idt_tests.cpp
    test/arch/x86_64/interrupt_tests.cpp
    test/common/ktest.hpp
    test/common/test_main.cpp
    test/cmdline_tests.cpp
    test/console_tests.cpp
    test/libk/string_tests.cpp
)

target_include_directories(kernel_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(kernel_tests PRIVATE kernel_core)

set_target_properties(kernel_tests PROPERTIES
    OUTPUT_NAME kernel_tests.elf
)

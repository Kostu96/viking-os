set(LIMINE_CONF "${CMAKE_CURRENT_SOURCE_DIR}/limine.conf")
set(LIMINE_BOOT_FILES
    "${LIMINE_DIR}/limine-bios.sys"
    "${LIMINE_DIR}/limine-bios-cd.bin"
    "${LIMINE_DIR}/limine-uefi-cd.bin"
)
set(LIMINE_EFI_FILE "${LIMINE_DIR}/BOOTX64.EFI")

find_program(XORRISO_EXECUTABLE xorriso REQUIRED)

function(add_limine_iso target)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "" "KERNEL;OUTPUT" "")
    if(NOT ARG_KERNEL OR NOT ARG_OUTPUT)
        message(FATAL_ERROR "add_limine_iso(${target}): KERNEL and OUTPUT are required")
    endif()

    set(ISO_ROOT "${CMAKE_CURRENT_BINARY_DIR}/${target}_root")
    set(ISO_TMP "${ARG_OUTPUT}.tmp")

    add_custom_command(OUTPUT ${ARG_OUTPUT}
        DEPENDS
            ${ARG_KERNEL}
            ${LIMINE_CONF}
            ${LIMINE_BOOT_FILES}
            ${LIMINE_EFI_FILE}

        COMMAND ${CMAKE_COMMAND} -E rm -rf "${ISO_ROOT}"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${ISO_ROOT}/boot/limine" "${ISO_ROOT}/EFI/BOOT"
        COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE:${ARG_KERNEL}>" "${ISO_ROOT}/boot/kernel.elf"
        COMMAND ${CMAKE_COMMAND} -E copy "${LIMINE_CONF}" "${ISO_ROOT}/limine.conf"
        COMMAND ${CMAKE_COMMAND} -E copy ${LIMINE_BOOT_FILES} "${ISO_ROOT}/boot/limine/"
        COMMAND ${CMAKE_COMMAND} -E copy "${LIMINE_EFI_FILE}" "${ISO_ROOT}/EFI/BOOT/"

        COMMAND ${XORRISO_EXECUTABLE} -report_about WARNING
           -as mkisofs -R -r -J --hfsplus -apm-block-size 2048
           -b boot/limine/limine-bios-cd.bin
           -no-emul-boot -boot-load-size 4 -boot-info-table
           --efi-boot boot/limine/limine-uefi-cd.bin
           -efi-boot-part --efi-boot-image --protective-msdos-label
           "${ISO_ROOT}" -o "${ISO_TMP}"

        COMMAND ${LIMINE_BIN} bios-install "${ISO_TMP}"

        COMMAND ${CMAKE_COMMAND} -E rename ${ISO_TMP} ${ARG_OUTPUT}

        COMMENT "Building ${target} from ${ARG_KERNEL}"
        VERBATIM
    )

    add_custom_target(${target} ALL DEPENDS ${ARG_OUTPUT})
endfunction()

add_limine_iso(kernel_iso
    KERNEL kernel
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/viking_os.iso"
)

add_limine_iso(kernel_tests_iso
    KERNEL kernel_tests
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/viking_os_tests.iso"
)

set(ISO_FILE "${CMAKE_CURRENT_BINARY_DIR}/viking_os.iso" PARENT_SCOPE)
set(TESTS_ISO_FILE "${CMAKE_CURRENT_BINARY_DIR}/viking_os_tests.iso" PARENT_SCOPE)

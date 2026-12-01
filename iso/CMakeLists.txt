set(ISO_ROOT "${CMAKE_CURRENT_BINARY_DIR}/root")
set(ISO_FILE "${CMAKE_CURRENT_BINARY_DIR}/viking_os.iso")
set(ISO_TMP "${ISO_FILE}.tmp")

set(LIMINE_CONF "${CMAKE_CURRENT_SOURCE_DIR}/limine.conf")
set(LIMINE_BOOT_FILES
    "${LIMINE_DIR}/limine-bios.sys"
    "${LIMINE_DIR}/limine-bios-cd.bin"
    "${LIMINE_DIR}/limine-uefi-cd.bin"
)
set(LIMINE_EFI_FILE "${LIMINE_DIR}/BOOTX64.EFI")

find_program(XORRISO_EXECUTABLE xorriso REQUIRED)

add_custom_command(OUTPUT ${ISO_FILE}
    DEPENDS
        kernel
        ${LIMINE_CONF}
        ${LIMINE_BOOT_FILES}
        ${LIMINE_EFI_FILE}

    COMMAND ${CMAKE_COMMAND} -E rm -rf "${ISO_ROOT}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${ISO_ROOT}/boot/limine" "${ISO_ROOT}/EFI/BOOT"
    COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE:kernel>" "${ISO_ROOT}/boot/kernel.elf"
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
    
    COMMAND ${CMAKE_COMMAND} -E rename ${ISO_TMP} ${ISO_FILE}

    COMMENT "Building bootable ISO with Limine"
    VERBATIM
)

add_custom_target(iso ALL DEPENDS ${ISO_FILE})

set(ISO_FILE "${ISO_FILE}" PARENT_SCOPE)

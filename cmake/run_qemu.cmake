add_custom_target(run_qemu
    COMMAND ${QEMU_EXECUTABLE}
        ${QEMU_COMMON_ARGS}
        -cdrom "${ISO_FILE}"
        -serial stdio
    DEPENDS iso
    COMMENT "Booting ${ISO_FILE} under UEFI in QEMU"
    USES_TERMINAL
    VERBATIM
)

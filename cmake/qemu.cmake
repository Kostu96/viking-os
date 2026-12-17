# Split (CODE + VARS) OVMF pairs — the modern default. Try the 4M variants
# first because they're what current distros ship and support Secure Boot.
set(OVMF_SPLIT_HINTS
    "/usr/share/OVMF/OVMF_CODE_4M.fd|/usr/share/OVMF/OVMF_VARS_4M.fd"
    "/usr/share/OVMF/OVMF_CODE.fd|/usr/share/OVMF/OVMF_VARS.fd"
    "/usr/share/edk2/x64/OVMF_CODE.4m.fd|/usr/share/edk2/x64/OVMF_VARS.4m.fd"
    "/usr/share/edk2/x64/OVMF_CODE.fd|/usr/share/edk2/x64/OVMF_VARS.fd"
    "/usr/share/edk2/ovmf/OVMF_CODE.fd|/usr/share/edk2/ovmf/OVMF_VARS.fd"
    "/usr/share/edk2-ovmf/x64/OVMF_CODE.fd|/usr/share/edk2-ovmf/x64/OVMF_VARS.fd"
)

# Combined single-file firmware (rare nowadays; Arch ships one at this path).
set(OVMF_COMBINED_HINTS
    /usr/share/qemu/OVMF.fd
)

set(OVMF_CODE "")
set(OVMF_VARS "")
set(OVMF_FIRMWARE "")   # "split" | "/path/to/combined" | ""

# 1) Prefer a split CODE+VARS pair.
foreach(pair IN LISTS OVMF_SPLIT_HINTS)
    string(REPLACE "|" ";" parts "${pair}")
    list(GET parts 0 code)
    list(GET parts 1 vars)
    if(EXISTS "${code}" AND EXISTS "${vars}")
        set(OVMF_CODE "${code}")
        set(OVMF_VARS "${vars}")
        set(OVMF_FIRMWARE "split")
        break()
    endif()
endforeach()

# 2) Fall back to combined firmware only if no pair was found.
if(NOT OVMF_FIRMWARE)
    foreach(fw IN LISTS OVMF_COMBINED_HINTS)
        if(EXISTS "${fw}")
            set(OVMF_FIRMWARE "${fw}")
            break()
        endif()
    endforeach()
endif()

if(NOT OVMF_FIRMWARE)
    message(WARNING "OVMF firmware not found. Install 'ovmf' (Debian/Ubuntu)")
endif()

if(OVMF_FIRMWARE STREQUAL "split")
    set(QEMU_FIRMWARE_ARGS
        -drive "if=pflash,format=raw,readonly=on,file=${OVMF_CODE}"
        -drive "if=pflash,format=raw,snapshot=on,file=${OVMF_VARS}"
    )
    message(STATUS "OVMF: split firmware — CODE=${OVMF_CODE}, VARS=${OVMF_VARS}")
elseif(OVMF_FIRMWARE)
    set(QEMU_FIRMWARE_ARGS -bios "${OVMF_FIRMWARE}")
    message(STATUS "OVMF: combined firmware — ${OVMF_FIRMWARE}")
endif()

set(QEMU_ACCEL "")
if(EXISTS "/dev/kvm" AND (EXISTS "/sys/module/kvm_amd" OR EXISTS "/sys/module/kvm_intel"))
    set(QEMU_ACCEL -enable-kvm -cpu host)
    message(STATUS "QEMU: KVM acceleration enabled")
else()
    set(QEMU_ACCEL -cpu max)
    message(STATUS "QEMU: KVM unavailable, using TCG emulation")
endif()

find_program(QEMU_EXECUTABLE qemu-system-x86_64)
if(NOT QEMU_EXECUTABLE)
    message(WARNING "qemu-system-x86_64 not found. QEMU targets and tests will fail.")
endif()

set(QEMU_COMMON_ARGS
    ${QEMU_ACCEL}
    -m 512M
    ${QEMU_FIRMWARE_ARGS}
    -device isa-debug-exit,iobase=${VIKING_DEBUG_EXIT_PORT},iosize=0x01
    -no-reboot
)

add_custom_target(run_qemu
    COMMAND ${QEMU_EXECUTABLE}
        ${QEMU_COMMON_ARGS}
        -cdrom "${ISO_FILE}"
        -serial stdio
        -no-shutdown
    DEPENDS kernel_iso
    COMMENT "Booting ${ISO_FILE} under UEFI in QEMU"
    USES_TERMINAL
    VERBATIM
)

set(QEMU_TESTS_TIMEOUT 90)
math(EXPR QEMU_TESTS_SUCCESS_EXIT_CODE "(${VIKING_DEBUG_EXIT_SUCCESS} << 1) | 1")
math(EXPR QEMU_TESTS_CTEST_TIMEOUT "${QEMU_TESTS_TIMEOUT} + 30")

add_test(NAME kernel_tests
    COMMAND ${CMAKE_COMMAND}
        -DSUCCESS_EXIT_CODE=${QEMU_TESTS_SUCCESS_EXIT_CODE}
        -DTIMEOUT=${QEMU_TESTS_TIMEOUT}
        -P ${CMAKE_CURRENT_LIST_DIR}/scripts/check_qemu_exit.cmake
        --
        ${QEMU_EXECUTABLE}
        ${QEMU_COMMON_ARGS}
        -cdrom "${TESTS_ISO_FILE}"
        -display none
        -serial stdio
)
set_tests_properties(kernel_tests PROPERTIES TIMEOUT ${QEMU_TESTS_CTEST_TIMEOUT})

add_custom_target(run_qemu_tests
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS kernel_tests_iso
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    USES_TERMINAL
    VERBATIM
)

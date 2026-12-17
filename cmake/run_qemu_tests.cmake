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

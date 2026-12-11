set(LIMINE_VERSION "12.9.2")
set(LIMINE_SHA256 "07d01fd0139f76afd510d9a8d7805af730ef7f6a55eb5cf23500f132283829de")
set(LIMINE_ROOT "${CMAKE_BINARY_DIR}/external/limine-${LIMINE_VERSION}")
set(LIMINE_ARCHIVE "${LIMINE_ROOT}/limine-binary.tar.xz")
set(LIMINE_DIR "${LIMINE_ROOT}/limine-binary")
set(LIMINE_BIN "${LIMINE_DIR}/limine")
set(LIMINE_URL
    "https://github.com/Limine-Bootloader/Limine/releases/download/v${LIMINE_VERSION}/limine-binary.tar.xz"
)

if (NOT EXISTS "${LIMINE_BIN}")
    if(NOT EXISTS "${LIMINE_DIR}")
        message(STATUS "Downloading Limine ${LIMINE_VERSION}...")

        file(DOWNLOAD
            "${LIMINE_URL}"
            "${LIMINE_ARCHIVE}"
            EXPECTED_HASH SHA256=${LIMINE_SHA256}
            STATUS LIMINE_DOWNLOAD_STATUS
        )

        list(GET LIMINE_DOWNLOAD_STATUS 0 LIMINE_DOWNLOAD_CODE)

        if(NOT LIMINE_DOWNLOAD_CODE EQUAL 0)
            list(GET LIMINE_DOWNLOAD_STATUS 1 LIMINE_DOWNLOAD_ERROR)
            message(FATAL_ERROR
                "Failed to download Limine: ${LIMINE_DOWNLOAD_ERROR}"
            )
        endif()

        message(STATUS "Extracting Limine...")

        execute_process(
            COMMAND "${CMAKE_COMMAND}" -E tar xf "${LIMINE_ARCHIVE}"
            WORKING_DIRECTORY "${LIMINE_ROOT}"
            RESULT_VARIABLE LIMINE_EXTRACT_RESULT
        )

        if(NOT LIMINE_EXTRACT_RESULT EQUAL 0)
            message(FATAL_ERROR "Failed to extract Limine")
        endif()
    endif()

    find_program(MAKE_EXECUTABLE make REQUIRED)

    message(STATUS "Building Limine...")

    execute_process(
        COMMAND "${MAKE_EXECUTABLE}"
        WORKING_DIRECTORY "${LIMINE_DIR}"
        RESULT_VARIABLE LIMINE_BUILD_RESULT
    )

    if(NOT LIMINE_BUILD_RESULT EQUAL 0)
        message(FATAL_ERROR "Failed to build Limine")
    endif()
endif()

message(STATUS "Limine: ${LIMINE_BIN}")

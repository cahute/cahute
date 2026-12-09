# Script and module to produce the Cahute configuration header.
cmake_minimum_required(VERSION 3.16)

function(cahute_get_git_info SOURCE_DIR PROJECT_VERSION)
    set(CAHUTE_GIT_HASH "not-versioned")
    set(CAHUTE_GIT_HASH "${CAHUTE_GIT_HASH}" PARENT_SCOPE)
    unset(CAHUTE_GIT_COMMIT)
    unset(CAHUTE_GIT_DATE)
    unset(CAHUTE_GIT_BRANCH)
    unset(CAHUTE_GIT_TAGS)
    unset(CAHUTE_GIT_TAGGED)
    unset(CAHUTE_GIT_DIRTY)

    if(NOT GIT_EXECUTABLE)
        find_package(Git QUIET)
    endif()

    if(GIT_EXECUTABLE)
        execute_process(
            COMMAND
                ${GIT_EXECUTABLE} -C "${SOURCE_DIR}" --git-dir=.git
                log -1 --format=%h
            OUTPUT_VARIABLE CAHUTE_GIT_COMMIT
            RESULT_VARIABLE CAHUTE_GIT_RET
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
        )
        if(CAHUTE_GIT_RET EQUAL 0)
            set(CAHUTE_GIT_COMMIT ${CAHUTE_GIT_COMMIT} PARENT_SCOPE)

            execute_process(
                COMMAND
                    ${CMAKE_COMMAND} -E env TZ=UTC
                    ${GIT_EXECUTABLE} -C "${SOURCE_DIR}" --git-dir=.git
                    log -1 --date=format-local:%Y%m%d --format=%cd
                OUTPUT_VARIABLE CAHUTE_GIT_DATE
                OUTPUT_STRIP_TRAILING_WHITESPACE
            )
            set(CAHUTE_GIT_DATE ${CAHUTE_GIT_DATE} PARENT_SCOPE)

            execute_process(
                COMMAND
                    ${GIT_EXECUTABLE} -C "${SOURCE_DIR}" --git-dir=.git
                    rev-parse --abbrev-ref HEAD
                OUTPUT_VARIABLE CAHUTE_GIT_BRANCH
                OUTPUT_STRIP_TRAILING_WHITESPACE
            )
            set(CAHUTE_GIT_BRANCH ${CAHUTE_GIT_BRANCH} PARENT_SCOPE)

            execute_process(
                COMMAND
                    ${GIT_EXECUTABLE} -C "${SOURCE_DIR}" --git-dir=.git
                    tag --points-at HEAD
                OUTPUT_VARIABLE CAHUTE_GIT_TAGS
                OUTPUT_STRIP_TRAILING_WHITESPACE
            )
            string(REPLACE "\n" ";" CAHUTE_GIT_TAGS "${CAHUTE_GIT_TAGS}")

            if("${PROJECT_VERSION}" IN_LIST CAHUTE_GIT_TAGS)
                set(CAHUTE_GIT_TAGGED 1 PARENT_SCOPE)
            else()
                set(CAHUTE_GIT_TAGGED 0 PARENT_SCOPE)
            endif()

            execute_process(
                COMMAND
                    ${GIT_EXECUTABLE} -C "${SOURCE_DIR}" --git-dir=.git
                    status --porcelain=v1
                OUTPUT_VARIABLE CAHUTE_UNCOMMITED_FILES
                OUTPUT_STRIP_TRAILING_WHITESPACE
            )
            if(NOT "${CAHUTE_UNCOMMITED_FILES}" STREQUAL "")
                set(CAHUTE_GIT_DIRTY 1)
            else()
                set(CAHUTE_GIT_DIRTY 0)
            endif()
            set(CAHUTE_GIT_DIRTY ${CAHUTE_GIT_DIRTY} PARENT_SCOPE)

            # Compute the hash.
            list(JOIN CAHUTE_GIT_TAGS "\n" CAHUTE_GIT_TAGS_LIST)
            string(SHA1 CAHUTE_GIT_HASH
                "${CAHUTE_GIT_COMMIT}\n${CAHUTE_GIT_BRANCH}\n${CAHUTE_GIT_DIRTY}\n${CAHUTE_GIT_TAGS_LIST}")
            set(CAHUTE_GIT_HASH ${CAHUTE_GIT_HASH} PARENT_SCOPE)
        endif()
    endif()
endfunction()

if(CAHUTE_GENERATE_VERSION_DATA)
    if(CAHUTE_GIT)
        cahute_get_git_info("${CAHUTE_SOURCE_DIR}" "${PROJECT_VERSION}")
    else()
        set(CAHUTE_GIT_HASH "not-versioned")
    endif()

    if(
        EXISTS "${CAHUTE_VERSION_DATA_BUILD_PATH}"
        AND "${CAHUTE_VERSION_DATA_BUILD_PATH}"
            IS_NEWER_THAN "${CAHUTE_SOURCE_DIR}/common/version_data.h.in"
        AND EXISTS "${CAHUTE_GIT_CACHE_PATH}"
    )
        file(READ "${CAHUTE_GIT_CACHE_PATH}" CAHUTE_GIT_STORED_HASH)
    else()
        set(CAHUTE_GIT_STORED_HASH "")
    endif()

    if(NOT CAHUTE_GIT_STORED_HASH STREQUAL CAHUTE_GIT_HASH)
        file(WRITE "${CAHUTE_GIT_CACHE_PATH}" "${CAHUTE_GIT_HASH}")

        # In addition to PROJECT_VERSION*, we define PROJECT_VERSION_HEX as
        # the "0x" prefixed hexadecimal version of the number, so that
        # <cahute/config.h> can include it.
        execute_process(
            COMMAND printf
                "0x%02X%02X0000"
                ${PROJECT_VERSION_MAJOR} ${PROJECT_VERSION_MINOR}
            OUTPUT_VARIABLE PROJECT_VERSION_HEX
        )

        configure_file(
            "${CAHUTE_SOURCE_DIR}/common/version_data.h.in"
            "${CAHUTE_VERSION_DATA_BUILD_PATH}"
            ESCAPE_QUOTES
            @ONLY
        )
    endif()
endif()

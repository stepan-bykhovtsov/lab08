cmake_minimum_required(VERSION 3.16)
project(lab08 C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(ENABLE_MULL "Enable Mull LLVM IR mutation testing instrumentation" OFF)
set(MULL_PLUGIN_PATH "" CACHE FILEPATH "Path to libmull-ir-frontend plugin")

set(LAB08_PROJECT_SOURCES
    main.c
    matrix.c
    tests.c
    integration_runner.c
    experiment.c
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    set_source_files_properties(${LAB08_PROJECT_SOURCES} PROPERTIES
        COMPILE_OPTIONS "-Wall;-Wextra;-Wpedantic;-Werror"
    )
endif()

if(CMAKE_C_COMPILER_ID MATCHES "Clang")
    set_property(SOURCE tests.c APPEND PROPERTY
        COMPILE_OPTIONS "-Wno-strict-prototypes"
    )
endif()

if(ENABLE_MULL)
    if(NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
        message(FATAL_ERROR "ENABLE_MULL=ON requires Clang (e.g. -DCMAKE_C_COMPILER=clang-19).")
    endif()

    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    if(NOT MULL_PLUGIN_PATH)
        string(REGEX MATCH "^[0-9]+" MULL_CLANG_MAJOR "${CMAKE_C_COMPILER_VERSION}")
        if(EXISTS "/usr/lib/mull-ir-frontend-${MULL_CLANG_MAJOR}")
            set(MULL_PLUGIN_PATH "/usr/lib/mull-ir-frontend-${MULL_CLANG_MAJOR}")
        elseif(EXISTS "/usr/lib/mull-ir-frontend-19")
            set(MULL_PLUGIN_PATH "/usr/lib/mull-ir-frontend-19")
        else()
            message(FATAL_ERROR
                "Mull IR frontend plugin not found for Clang ${CMAKE_C_COMPILER_VERSION}. "
                "Install mull-${MULL_CLANG_MAJOR} or set -DMULL_PLUGIN_PATH=/usr/lib/mull-ir-frontend-<major>.")
        endif()
    elseif(NOT EXISTS "${MULL_PLUGIN_PATH}")
        message(FATAL_ERROR "MULL_PLUGIN_PATH does not exist: ${MULL_PLUGIN_PATH}")
    endif()

    message(STATUS "Mull instrumentation enabled with plugin: ${MULL_PLUGIN_PATH}")
    set_property(SOURCE main.c matrix.c APPEND PROPERTY COMPILE_OPTIONS
        "-fpass-plugin=${MULL_PLUGIN_PATH}"
        "-g"
        "-grecord-command-line"
    )
endif()

add_executable(lab08
    main.c
    matrix.c
    matrix.h
)

add_executable(unit_tests
    tests.c
    matrix.c
    matrix.h
    testing_lib/unit_tests.c
    testing_lib/unit_tests.h
)

add_executable(integration_tests
    integration_runner.c
    testing_lib/integration_tests.c
    testing_lib/integration_tests.h
)

add_executable(experiment
    experiment.c
    matrix.c
    matrix.h
)

if(UNIX)
    target_link_libraries(unit_tests PRIVATE m)
    target_compile_definitions(integration_tests PRIVATE _POSIX_C_SOURCE=200809L)
endif()

enable_testing()

add_test(NAME unit_tests COMMAND unit_tests)
add_test(
    NAME integration_tests
    COMMAND integration_tests $<TARGET_FILE:lab08> ${CMAKE_CURRENT_SOURCE_DIR}/integration_cases
)
add_test(NAME experiment COMMAND experiment)

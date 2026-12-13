cmake_minimum_required(VERSION 3.16)
project(lab08 C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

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

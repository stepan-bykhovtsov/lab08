cmake_minimum_required(VERSION 3.16)
project(lab08 C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(lab08 main.c matrix.c matrix.h)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(lab08 PRIVATE -Wall -Wextra -Wpedantic)
endif()

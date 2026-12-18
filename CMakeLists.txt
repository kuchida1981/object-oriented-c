cmake_minimum_required(VERSION 3.16)

project(object_oriented_c
    VERSION 0.1.0
    DESCRIPTION "Nostalgic Object-Oriented Programming patterns in C11"
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Shared strict warning flags for all C targets
add_library(ooc_warnings INTERFACE)
if(MSVC)
    target_compile_options(ooc_warnings INTERFACE /W4)
else()
    target_compile_options(ooc_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

# Zero-dependency C test harness interface
add_library(ooc_test_harness INTERFACE)
target_include_directories(ooc_test_harness INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/common/include"
)

enable_testing()

add_subdirectory(partial)
add_subdirectory(full)

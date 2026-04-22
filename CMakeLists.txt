cmake_minimum_required(VERSION 3.16)
project(forge-cpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -O2)
endif()

# Source files
file(GLOB_RECURSE CORE_SOURCES   src/core/*.cpp)
file(GLOB_RECURSE UTIL_SOURCES   src/util/*.cpp)
file(GLOB_RECURSE GAME_SOURCES   src/game/*.cpp)
file(GLOB_RECURSE AI_SOURCES     src/ai/*.cpp)

add_executable(forge-cpp
    src/main.cpp
    ${CORE_SOURCES}
    ${UTIL_SOURCES}
    ${GAME_SOURCES}
    ${AI_SOURCES}
)

target_include_directories(forge-cpp PRIVATE src)

# Testing
option(BUILD_TESTS "Build tests" OFF)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

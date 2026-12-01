cmake_minimum_required(VERSION 4.0)

if(APPLE)
  execute_process(
    COMMAND "xcrun" "--sdk" "macosx" "--show-sdk-path"
    OUTPUT_VARIABLE SDKROOT_PATH
    OUTPUT_STRIP_TRAILING_WHITESPACE)
  set(ENV{SDKROOT} "${SDKROOT_PATH}")
endif()

project(
  AdventOfCode
  VERSION 1.0.0
  DESCRIPTION "Advent of Code Solutions"
  LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(CREATE_LINK ${CMAKE_BINARY_DIR}/compile_commands.json
     ${CMAKE_SOURCE_DIR}/compile_commands.json SYMBOLIC)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_subdirectory(2026)

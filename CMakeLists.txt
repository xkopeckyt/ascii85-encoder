cmake_minimum_required(VERSION 3.18)


# Project configuration
project(ascii85)
set(SOURCES    ascii85.c)
set(EXECUTABLE ascii85)
set(EXECUTABLE_TESTS ascii85-tests-cut)

# Executable
add_executable(${EXECUTABLE} ${SOURCES})

# CUT Test files
file(GLOB TESTS_CUT "tests-cut/*.c")

# Test utility files
file(GLOB TESTS_LIBS_CUT "tests-cut/libs/*.c")

set(TEST_SOURCES
        ${TESTS_LIBS_CUT}
        ${TESTS_CUT})

add_executable(${EXECUTABLE_TESTS} ${TEST_SOURCES})

# CLI Test Files
file(GLOB TESTS_CLI_SH "tests-cli/*.sh")
file(GLOB TESTS_CLI_DATA "tests-cli/data/*")

file(COPY ${TESTS_CLI_SH} "tests-cli/ascii85-tests-cli" DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${TESTS_CLI_DATA} DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/data)


# Configure compiler warnings
if (CMAKE_C_COMPILER_ID MATCHES Clang OR ${CMAKE_C_COMPILER_ID} STREQUAL GNU)
    # Using regular Clang, AppleClang or GCC
    # Strongly suggested: enable -Werror
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -std=c99 -Wall -Wextra -pedantic -g -Og")
elseif (${CMAKE_C_COMPILER_ID} STREQUAL MSVC)
    # Using Visual Studio C++
    target_compile_definitions(${EXECUTABLE} PRIVATE _CRT_SECURE_NO_DEPRECATE)
    target_compile_definitions(${EXECUTABLE_TESTS} PRIVATE _CRT_SECURE_NO_DEPRECATE)
    set(CMAKE_CXX_FLAGS "/permissive- /W4 /EHsc")
endif ()

if (MINGW)
    target_compile_definitions(${EXECUTABLE} PRIVATE __USE_MINGW_ANSI_STDIO=1)
    target_compile_definitions(${EXECUTABLE_TESTS} PRIVATE _CRT_SECURE_NO_DEPRECATE)
endif ()

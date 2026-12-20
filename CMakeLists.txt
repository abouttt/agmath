cmake_minimum_required(VERSION 3.28)

project(agmath VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CXX_COMPILER_ID:MSVC>:$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(AGMATH_MASTER_PROJECT ON)
else()
    set(AGMATH_MASTER_PROJECT OFF)
endif()

option(AGMATH_BUILD_TESTS    "Build agmath tests"    ${AGMATH_MASTER_PROJECT})
option(AGMATH_BUILD_EXAMPLES "Build agmath examples" ${AGMATH_MASTER_PROJECT})

add_library(agmath INTERFACE)
add_library(agmath::agmath ALIAS agmath)

target_include_directories(agmath INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(agmath INTERFACE cxx_std_20)

target_compile_options(agmath INTERFACE
    $<$<CXX_COMPILER_ID:MSVC>:/Zc:preprocessor /permissive- /utf-8 /W4>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
)

if(AGMATH_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(AGMATH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
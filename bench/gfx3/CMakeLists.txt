cmake_minimum_required(VERSION 3.24)
# gfx3 bench. Builds gfx3 from this repository's gfx/ folder, so it always
# measures the working tree. gfx 2.x is the parent project (..): the two share
# the gfx namespace and can't link into one program, so they are separate
# builds that print the same collatable CSV (../common/bench_report.hpp,
# ../collate.py).
project(gfx3_bench VERSION 0.1)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../gfx" gfx3)

add_executable(gfx3_bench src/main.cpp)
if(MSVC)
    target_compile_options(gfx3_bench PRIVATE /Zc:__cplusplus)
endif()
target_link_libraries(gfx3_bench htcw_gfx)
target_include_directories(gfx3_bench PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../common")

cmake_minimum_required(VERSION 3.24)
# Espmon's screen in gfx3. The parent project (..) builds this as an external
# project next to gfx2_espmon: the two libraries can't be in one program.
project(gfx3_espmon VERSION 0.1)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# (the root project has added it already)
if(NOT TARGET htcw_gfx)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../gfx" gfx3)
endif()

set(BENCH "${CMAKE_CURRENT_SOURCE_DIR}/../../bench")
add_executable(gfx3_espmon src/main.cpp src/bench_cases.hpp ../common/espmon_scene.hpp ../common/monoxbold_data.hpp)
if(MSVC)
    target_compile_options(gfx3_espmon PRIVATE /Zc:__cplusplus)
    target_compile_definitions(gfx3_espmon PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
target_link_libraries(gfx3_espmon htcw_gfx)
target_include_directories(gfx3_espmon PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/../common" "${BENCH}/common")

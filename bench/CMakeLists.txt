cmake_minimum_required(VERSION 3.24)
# Comparison bench, kept apart from gfx3_test on purpose: it measures gfx 2.x
# only (its aa_ distance-field routines against its canvas / FreeType-derived
# rasterizer) to inform the gfx3 rasterizer design.
project(gfx_bench VERSION 0.1)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_STATIC_LIBRARY_PREFIX "")
set(CMAKE_SHARED_LIBRARY_PREFIX "")
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

include(FetchContent)
FetchContent_Declare(htcw_gfx
    GIT_REPOSITORY https://github.com/codewitch-honey-crisis/gfx.git
    GIT_TAG 2.11.9
    GIT_SHALLOW ON
    FIND_PACKAGE_ARGS 2.11.9
)
FetchContent_MakeAvailable(htcw_gfx)

add_executable(gfx_bench src/main.cpp)
if(MSVC)
    target_compile_options(gfx_bench PRIVATE /Zc:__cplusplus)
endif()
target_link_libraries(gfx_bench htcw_gfx)

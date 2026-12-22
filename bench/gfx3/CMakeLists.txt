cmake_minimum_required(VERSION 3.24)
# gfx3 bench. Builds gfx3 from this repository's gfx/ folder, so it always
# measures the working tree. You normally don't build this directly: the
# parent project (..) builds it as an external project next to gfx2_bench, and
# its compare target runs both. It stands alone too. The two libraries share
# the gfx namespace and can't link into one program.
project(gfx3_bench VERSION 0.1)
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

add_executable(gfx3_bench src/main.cpp src/bench_cases.hpp ../common/bench_report.hpp ../common/bench_ram.hpp ../common/bench_stack.hpp ../common/bench_desktop.hpp)
if(MSVC)
    target_compile_options(gfx3_bench PRIVATE /Zc:__cplusplus)
    target_compile_definitions(gfx3_bench PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
target_link_libraries(gfx3_bench htcw_gfx)
target_include_directories(gfx3_bench PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/../common")

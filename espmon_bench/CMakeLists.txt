cmake_minimum_required(VERSION 3.24)
# Espmon's screen, gfx 2.x against gfx3 (see README.md).
#
#   cmake -S . -B build
#   cmake --build build --config Release --target compare
#
# Laid out as ../bench is: gfx2_espmon is built here and gfx3_espmon as an
# external project, since the libraries can't be in one program (or project).
project(gfx_espmon_bench VERSION 0.1)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()
set(BENCH "${CMAKE_CURRENT_SOURCE_DIR}/../bench")

include(FetchContent)
FetchContent_Declare(htcw_gfx2
    GIT_REPOSITORY https://github.com/codewitch-honey-crisis/gfx.git
    GIT_TAG 2.11.10
    GIT_SHALLOW ON
)
FetchContent_MakeAvailable(htcw_gfx2)
add_executable(gfx2_espmon gfx2/main.cpp gfx2/bench_cases.hpp common/espmon_scene.hpp common/monoxbold_data.hpp common/desktop_main.hpp "${BENCH}/src/bench_malloc.cpp")
# every malloc() in 2.x is counted, for the ram column
foreach(t htcw_gfx gfx2_espmon)
    if(MSVC)
        target_compile_options(${t} PRIVATE "/FI${BENCH}/common/bench_malloc.h")
    else()
        target_compile_options(${t} PRIVATE "SHELL:-include \"${BENCH}/common/bench_malloc.h\"")
    endif()
endforeach()
target_compile_definitions(gfx2_espmon PRIVATE BENCH_COUNT_MALLOC)
if(MSVC)
    target_compile_options(gfx2_espmon PRIVATE /Zc:__cplusplus)
    target_compile_definitions(gfx2_espmon PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
target_link_libraries(gfx2_espmon htcw_gfx)
target_include_directories(gfx2_espmon PRIVATE gfx2 common "${BENCH}/common")

include(ExternalProject)
set(GFX3_DIR "${CMAKE_BINARY_DIR}/gfx3")
if(CMAKE_CONFIGURATION_TYPES)
    set(gfx3_config_args "")
    set(gfx3_exe "${GFX3_DIR}/$<CONFIG>/gfx3_espmon${CMAKE_EXECUTABLE_SUFFIX}")
else()
    set(gfx3_config_args "-DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}")
    set(gfx3_exe "${GFX3_DIR}/gfx3_espmon${CMAKE_EXECUTABLE_SUFFIX}")
endif()
ExternalProject_Add(gfx3_espmon
    SOURCE_DIR "${PROJECT_SOURCE_DIR}/gfx3"
    BINARY_DIR "${GFX3_DIR}"
    CMAKE_ARGS ${gfx3_config_args}
        "-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
        "-DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}"
    BUILD_COMMAND ${CMAKE_COMMAND} --build "${GFX3_DIR}" --config $<CONFIG>
    BUILD_ALWAYS ON  # so edits to gfx/ are picked up (it's incremental)
    INSTALL_COMMAND ""
)

set(BENCH_MS 300 CACHE STRING "milliseconds per bench case")
find_package(Python3 COMPONENTS Interpreter REQUIRED)
add_custom_target(compare
    COMMAND $<TARGET_FILE:gfx2_espmon> ${BENCH_MS}
    COMMAND "${gfx3_exe}" ${BENCH_MS}
    COMMAND "${Python3_EXECUTABLE}" "${BENCH}/collate.py" out/bench_gfx2.csv out/bench_gfx3.csv -o out/bench.md
    COMMAND ${CMAKE_COMMAND} -E cat out/bench.md
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    DEPENDS gfx2_espmon gfx3_espmon
    USES_TERMINAL
    COMMENT "Running gfx2_espmon and gfx3_espmon, then joining the results"
    VERBATIM)

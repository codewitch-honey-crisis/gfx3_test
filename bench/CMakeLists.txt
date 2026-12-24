cmake_minimum_required(VERSION 3.24)
# gfx_bench: gfx 2.x against gfx3.
#
#   cmake -S . -B build
#   cmake --build build --config Release                     builds both programs
#   cmake --build build --config Release --target compare    runs both, prints the table
#
# Programs (in build/, or build/Release/ and build/gfx3/Release/ with Visual Studio):
#   gfx2_bench   gfx 2.11.10, fetched from https://github.com/codewitch-honey-crisis/gfx
#   gfx3_bench   gfx3 from this repository's gfx/ folder (built in build/gfx3)
#
# The two libraries share the gfx namespace (and the htcw_gfx target name), so
# they can't be one program, or even one CMake project. gfx3_bench is its own
# project (gfx3/), built from here as an external project. Both print the same
# CSV rows, and the compare target joins them with collate.py.
project(gfx_bench VERSION 0.1)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_STATIC_LIBRARY_PREFIX "")
set(CMAKE_SHARED_LIBRARY_PREFIX "")
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# ---- gfx2_bench ---------------------------------------------------------------
include(FetchContent)
# gfx 2.x, from its own repository. Its CMakeLists.txt fetches htcw_data and htcw_ml (with FetchContent, included
# above), and through them htcw_io and htcw_bits.
FetchContent_Declare(htcw_gfx2
    GIT_REPOSITORY https://github.com/codewitch-honey-crisis/gfx.git
    GIT_TAG 2.11.10
    GIT_SHALLOW ON
)
FetchContent_MakeAvailable(htcw_gfx2)

# the headers are listed so the editor knows how to parse them (CMake Tools only
# answers for files that belong to a target)
add_executable(gfx2_bench src/main.cpp src/bench_malloc.cpp src/bench_cases.hpp common/bench_report.hpp common/bench_ram.hpp common/bench_stack.hpp common/bench_malloc.h common/bench_desktop.hpp)
# every malloc() in 2.x and its cases is counted, for the ram column
foreach(t htcw_gfx gfx2_bench)
    if(MSVC)
        target_compile_options(${t} PRIVATE "/FI${PROJECT_SOURCE_DIR}/common/bench_malloc.h")
    else()
        target_compile_options(${t} PRIVATE "SHELL:-include \"${PROJECT_SOURCE_DIR}/common/bench_malloc.h\"")
    endif()
endforeach()
target_compile_definitions(gfx2_bench PRIVATE BENCH_COUNT_MALLOC)
if(MSVC)
    target_compile_options(gfx2_bench PRIVATE /Zc:__cplusplus)
    target_compile_definitions(gfx2_bench PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
target_link_libraries(gfx2_bench htcw_gfx)
target_include_directories(gfx2_bench PRIVATE "${PROJECT_SOURCE_DIR}/src" "${PROJECT_SOURCE_DIR}/common")

# ---- gfx3_bench (separate project in gfx3/) --------------------------------------
include(ExternalProject)
set(GFX3_BENCH_DIR "${CMAKE_BINARY_DIR}/gfx3")
if(CMAKE_CONFIGURATION_TYPES)
    set(gfx3_config_args "")
    set(gfx3_exe "${GFX3_BENCH_DIR}/$<CONFIG>/gfx3_bench${CMAKE_EXECUTABLE_SUFFIX}")
else()
    set(gfx3_config_args "-DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}")
    set(gfx3_exe "${GFX3_BENCH_DIR}/gfx3_bench${CMAKE_EXECUTABLE_SUFFIX}")
endif()
ExternalProject_Add(gfx3_bench
    SOURCE_DIR "${PROJECT_SOURCE_DIR}/gfx3"
    BINARY_DIR "${GFX3_BENCH_DIR}"
    CMAKE_ARGS ${gfx3_config_args}
        "-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
        "-DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}"
    BUILD_COMMAND ${CMAKE_COMMAND} --build "${GFX3_BENCH_DIR}" --config $<CONFIG>
    # always rebuild, so edits to gfx/ are picked up (it's incremental)
    BUILD_ALWAYS ON
    INSTALL_COMMAND ""
)

# For the editor only, never built: gfx3_bench is an external project, so its
# files aren't in this project's code model and IntelliSense couldn't find
# gfx.hpp in them. The dependencies' headers are the ones that build fetched,
# so build once before opening those files.
add_library(gfx3_bench_editor OBJECT EXCLUDE_FROM_ALL gfx3/src/main.cpp gfx3/src/bench_cases.hpp)
target_include_directories(gfx3_bench_editor PRIVATE
    "${PROJECT_SOURCE_DIR}/gfx3/src" "${PROJECT_SOURCE_DIR}/common" "${PROJECT_SOURCE_DIR}/../gfx/src"
    "${GFX3_BENCH_DIR}/_deps/htcw_io-src" "${GFX3_BENCH_DIR}/_deps/htcw_io-src/src" "${GFX3_BENCH_DIR}/_deps/htcw_bits-src")

# ---- compare: run both, join the results ------------------------------------------
# BENCH_MS is milliseconds per case; BENCH_FILTER keeps only cases whose group or
# name contains it, e.g. cmake -B build -DBENCH_FILTER=fill
set(BENCH_MS 300 CACHE STRING "milliseconds per bench case")
set(BENCH_FILTER "" CACHE STRING "only run bench cases whose group or name contains this")
set(bench_args ${BENCH_MS})
if(BENCH_FILTER)
    list(APPEND bench_args "${BENCH_FILTER}")
endif()
find_package(Python3 COMPONENTS Interpreter)
# GFX_BENCH_COMPARE hides each program's "this was one library" hint
set(compare_commands
    COMMAND ${CMAKE_COMMAND} -E env GFX_BENCH_COMPARE=1 $<TARGET_FILE:gfx2_bench> ${bench_args}
    COMMAND ${CMAKE_COMMAND} -E env GFX_BENCH_COMPARE=1 "${gfx3_exe}" ${bench_args})
if(Python3_FOUND)
    list(APPEND compare_commands
        COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/collate.py"
            out/bench_gfx2.csv out/bench_gfx3.csv -o out/bench.md
        COMMAND ${CMAKE_COMMAND} -E cat out/bench.md)
else()
    list(APPEND compare_commands
        COMMAND ${CMAKE_COMMAND} -E echo "Python 3 not found: run collate.py on out/bench_gfx2.csv and out/bench_gfx3.csv to join them")
endif()
add_custom_target(compare
    ${compare_commands}
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    DEPENDS gfx2_bench gfx3_bench
    USES_TERMINAL
    COMMENT "Running gfx2_bench and gfx3_bench, then joining the results"
    VERBATIM)

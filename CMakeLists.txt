cmake_minimum_required(VERSION 3.24)
# Everything that uses gfx3, in one project: open the repository's root in
# VS Code and every gfx3 source and header here gets IntelliSense. It's also a
# one-step build of all of it:
#
#   cmake -S . -B build && cmake --build build && ctest --test-dir build
#
# tests/, scratch/ and bench/gfx3/ are still projects of their own. Not included:
# bench/ (it builds gfx2 as well, and both libraries are named htcw_gfx) and
# esp32/ (PlatformIO). Open those folders on their own.
project(gfx3_workspace)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()
enable_testing()
add_subdirectory(gfx)
add_subdirectory(tests)
add_subdirectory(scratch)
add_subdirectory(bench/gfx3 bench_gfx3)

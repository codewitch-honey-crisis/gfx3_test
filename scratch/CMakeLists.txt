cmake_minimum_required(VERSION 3.24)
# Scratch program for trying gfx3 by hand. Builds against this repository's
# gfx/ folder (the working tree). Open the repository's root in VS Code (its
# CMakeLists.txt includes this one), or this folder on its own.
project(gfx3_scratch VERSION 0.1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# gfx/ is outside this folder, so it needs a binary folder of its own
# (the root project has added it already)
if(NOT TARGET htcw_gfx)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../gfx" "${CMAKE_CURRENT_BINARY_DIR}/gfx3")
endif()

add_executable(gfx3_scratch src/main.cpp)
if(MSVC)
    target_compile_definitions(gfx3_scratch PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
# htcw_gfx carries its include folder, C++17 and /Zc:__cplusplus to us
target_link_libraries(gfx3_scratch PRIVATE htcw_gfx)
target_include_directories(gfx3_scratch PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

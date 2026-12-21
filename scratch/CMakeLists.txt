cmake_minimum_required(VERSION 3.24)
# gfx3 bench. Builds gfx3 from this repository's gfx/ folder, so it always
# measures the working tree. You normally don't build this directly: the
# parent project (..) builds it as an external project next to gfx2_bench, and
# its compare target runs both. It stands alone too. The two libraries share
# the gfx namespace and can't link into one program.
project(gfx3_scratch VERSION 0.1)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../gfx" gfx3)

add_executable(gfx3_scratch src/main.cpp)
if(MSVC)
    target_compile_options(gfx3_scratch PRIVATE /Zc:__cplusplus)
    target_compile_definitions(gfx3_scratch PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
target_link_libraries(gfx3_scratch htcw_gfx)
target_include_directories(gfx3_scratch PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/../gfx/include")

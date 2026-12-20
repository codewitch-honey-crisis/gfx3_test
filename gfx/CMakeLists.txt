cmake_minimum_required(VERSION 3.24)
# gfx3 (in development). Lives under the test project for now; this file is
# written so it can become the library's own top-level CMakeLists.txt later.
project(htcw_gfx VERSION 3.0.0)

include(FetchContent)
# htcw_io brings in htcw_bits (1.4.7) on its own
FetchContent_Declare(htcw_io
    GIT_REPOSITORY https://github.com/codewitch-honey-crisis/htcw_io.git
    GIT_TAG 2.0.0
    GIT_SHALLOW ON
    FIND_PACKAGE_ARGS 2.0.0
)
FetchContent_MakeAvailable(htcw_io)

add_library(htcw_gfx STATIC
    source/gfx_core.cpp
)
target_compile_features(htcw_gfx PUBLIC cxx_std_17)
if(MSVC)
    target_compile_options(htcw_gfx PUBLIC /Zc:__cplusplus)
endif()
target_link_libraries(htcw_gfx PUBLIC htcw_bits htcw_io)
target_include_directories(htcw_gfx PUBLIC
    "${PROJECT_SOURCE_DIR}/include"
)

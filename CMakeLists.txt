cmake_minimum_required(VERSION 3.24)

project(gfx3_test VERSION 0.1)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_STATIC_LIBRARY_PREFIX "")
set(CMAKE_SHARED_LIBRARY_PREFIX "")

# the in-tree gfx3 library (gfx/), which pulls htcw_io and htcw_bits
add_subdirectory(gfx)

add_executable(gfx3_test
    src/main.cpp
    src/test_positioning.cpp
    src/test_pixel.cpp
    src/test_bitmap.cpp
    src/test_draw_fast.cpp
    src/test_math.cpp
    src/test_draw_copy.cpp
    src/test_iterators.cpp
    src/test_memory.cpp
)

if(MSVC)
    # /Zc:__cplusplus so __cplusplus reports the real language level.
    # C4127 (constant condition) fires on CHECK() of compile-time values in tests.
    target_compile_options(gfx3_test PRIVATE /W4 /Zc:__cplusplus /wd4127)
    target_compile_definitions(gfx3_test PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
    target_compile_options(gfx3_test PRIVATE -Wall -Wextra)
endif()

target_link_libraries(gfx3_test htcw_gfx)
target_include_directories(gfx3_test PRIVATE
    "${PROJECT_SOURCE_DIR}/src"
)

enable_testing()
add_test(NAME gfx3_test COMMAND gfx3_test WORKING_DIRECTORY "${PROJECT_BINARY_DIR}")

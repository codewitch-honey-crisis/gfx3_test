cmake_minimum_required(VERSION 3.24)
# gfx3 (in development). Lives under the test project for now; this file is
# written so it can become the library's own top-level CMakeLists.txt later.
project(htcw_gfx VERSION 3.0.0)

include(FetchContent)
# htcw_io brings in htcw_bits (1.4.7) on its own
FetchContent_Declare(htcw_io
    GIT_REPOSITORY https://github.com/codewitch-honey-crisis/htcw_io.git
    GIT_TAG 2.0.1
    GIT_SHALLOW ON
    FIND_PACKAGE_ARGS 2.0.1
)
FetchContent_MakeAvailable(htcw_io)
# the markup reader, for svg
FetchContent_Declare(htcw_ml
    GIT_REPOSITORY https://github.com/codewitch-honey-crisis/htcw_ml.git
    GIT_TAG 0.3.1
    GIT_SHALLOW ON
    FIND_PACKAGE_ARGS 0.3.1
)
FetchContent_MakeAvailable(htcw_ml)

add_library(htcw_gfx STATIC
    source/gfx_compression.cpp
    source/gfx_core.cpp
    source/gfx_draw_cache.cpp
    source/gfx_draw_image.cpp
    source/gfx_draw_shadow.cpp
    source/gfx_encoding.cpp
    source/gfx_font.cpp
    source/gfx_image.cpp
    source/gfx_jpg_image.cpp
    source/gfx_png_image.cpp
    source/gfx_svg_fonts.cpp
    source/gfx_svg_image.cpp
    source/gfx_svg_images.cpp
    source/gfx_svg_raster_fonts.cpp
    source/gfx_text.cpp
    source/gfx_ttf_font.cpp
    source/gfx_tvg_image.cpp
    source/gfx_vector_font.cpp
    source/gfx_vector_image.cpp
    source/gfx_vlw_font.cpp
    source/gfx_win_font.cpp
    # The headers, for the editor: VS Code's CMake Tools only tells IntelliSense
    # how to parse files that belong to a target. Unlisted, a header loses its
    # include path as soon as CMake has configured. They aren't compiled.
    include/gfx.hpp
    include/gfx_auto_image.hpp
    include/gfx_bitmap.hpp
    include/gfx_color.hpp
    include/gfx_compression.hpp
    include/gfx_core.hpp
    include/gfx_dither.hpp
    include/gfx_draw_cache.hpp
    include/gfx_draw_common.hpp
    include/gfx_draw_copy.hpp
    include/gfx_draw_fast.hpp
    include/gfx_draw_icon.hpp
    include/gfx_draw_image.hpp
    include/gfx_draw_paint.hpp
    include/gfx_draw_raster.hpp
    include/gfx_draw_shadow.hpp
    include/gfx_draw_shapes.hpp
    include/gfx_draw_stroke.hpp
    include/gfx_draw_text.hpp
    include/gfx_edges.hpp
    include/gfx_encoding.hpp
    include/gfx_font.hpp
    include/gfx_geometry.hpp
    include/gfx_image.hpp
    include/gfx_jpg_image.hpp
    include/gfx_math.hpp
    include/gfx_matrix.hpp
    include/gfx_memory.hpp
    include/gfx_palette.hpp
    include/gfx_pixel.hpp
    include/gfx_png_image.hpp
    include/gfx_positioning.hpp
    include/gfx_surface.hpp
    include/gfx_svg_image.hpp
    include/gfx_target.hpp
    include/gfx_text.hpp
    include/gfx_ttf_font.hpp
    include/gfx_tvg_image.hpp
    include/gfx_vector_font.hpp
    include/gfx_vector_image.hpp
    include/gfx_vlw_font.hpp
    include/gfx_win_font.hpp
)
target_compile_features(htcw_gfx PUBLIC cxx_std_17)
if(MSVC)
    target_compile_options(htcw_gfx PUBLIC /Zc:__cplusplus)
endif()
target_link_libraries(htcw_gfx PUBLIC htcw_bits htcw_io PRIVATE htcw_ml)
target_include_directories(htcw_gfx PUBLIC
    "${PROJECT_SOURCE_DIR}/include"
)

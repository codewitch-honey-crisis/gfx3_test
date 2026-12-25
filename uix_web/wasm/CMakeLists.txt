cmake_minimum_required(VERSION 3.24)
# What draws the designer's surface: uix itself, as WebAssembly. There's a module for each
# pixel format, and the browser only loads the one that's being used.
#
# build-web.ps1, in the folder above, gets Emscripten and builds this. By hand:
#
#   emcmake cmake -S wasm -B wasm/build -G Ninja -DCMAKE_BUILD_TYPE=Release
#   cmake --build wasm/build
#
# Without Emscripten, it builds src/ as an ordinary library, so that it can be edited in an IDE.
project(uix_designer VERSION 0.1 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()
if(EMSCRIPTEN)
    # it's downloaded, so small matters more than fast, and it's fast enough
    set(CMAKE_C_FLAGS_RELEASE "-Os -DNDEBUG")
    set(CMAKE_CXX_FLAGS_RELEASE "-Os -DNDEBUG -fno-exceptions")
endif()

# uix: the folder beside uix_web while it's part of gfx3_test, or else one from GitHub.
# If either folder moves, this is the only thing to set.
set(UIX_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../uix" CACHE PATH "The folder with uix's CMakeLists.txt in it")
set(UIX_GIT_TAG "2.0.0" CACHE STRING "The release of uix to get, if UIX_DIR isn't there")
if(EXISTS "${UIX_DIR}/src/uix.hpp")
    # (uix finds gfx beside it by itself)
    add_subdirectory("${UIX_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/uix")
else()
    include(FetchContent)
    FetchContent_Declare(htcw_uix
        GIT_REPOSITORY https://github.com/codewitch-honey-crisis/uix.git
        GIT_TAG ${UIX_GIT_TAG}
        GIT_SHALLOW ON
    )
    FetchContent_MakeAvailable(htcw_uix)
endif()

# name, and the pixel. To add one, add it here, and to FORMATS in src/designer/formats.js
set(UIX_FORMATS
    "rgb16=gfx::rgb_pixel<16>"
    "rgb18=gfx::rgb666_pixel<>"
    "rgb24=gfx::rgb_pixel<24>"
    "rgb8=gfx::rgb_pixel<8>"
    "gsc8=gfx::gsc_pixel<8>"
    "gsc4=gfx::gsc_pixel<4>"
    "gsc2=gfx::gsc_pixel<2>"
    "gsc1=gfx::gsc_pixel<1>"
    "indexed4=gfx::indexed_pixel<4>"
    "indexed8=gfx::indexed_pixel<8>"
)
# (uix 2's first version can't draw on a display with a palette. The one that can has to_pixel())
get_target_property(UIX_SOURCE_DIR htcw_uix SOURCE_DIR)
file(STRINGS "${UIX_SOURCE_DIR}/src/uix_control.hpp" UIX_HAS_PALETTES REGEX "to_pixel\\(")
if(NOT UIX_HAS_PALETTES)
    message(WARNING "This uix can't draw on displays with a palette, so the indexed formats are left out. See uix_palette_displays.patch")
    list(FILTER UIX_FORMATS EXCLUDE REGEX "^indexed")
endif()

if(EMSCRIPTEN)
    foreach(format IN LISTS UIX_FORMATS)
        string(REGEX MATCH "^([a-z0-9]+)=(.*)$" _ "${format}")
        set(target "uix_${CMAKE_MATCH_1}")
        set(pixel "${CMAKE_MATCH_2}")
        add_executable(${target} src/designer.cpp)
        # (in quotes, for the shell)
        target_compile_definitions(${target} PRIVATE "DESIGNER_PIXEL=${pixel}")
        target_link_libraries(${target} PRIVATE htcw_uix)
        set_target_properties(${target} PROPERTIES SUFFIX ".js")
        target_link_options(${target} PRIVATE
            "-Os"
            "-sMODULARIZE=1" "-sEXPORT_ES6=1" "-sEXPORT_NAME=createUix"
            "-sALLOW_MEMORY_GROWTH=1" "-sENVIRONMENT=web" "-sFILESYSTEM=0"
            "-sEXPORTED_FUNCTIONS=_malloc,_free"
            "-sEXPORTED_RUNTIME_METHODS=HEAPU8,HEAP32")
    endforeach()
else()
    add_library(uix_designer STATIC src/designer.cpp)
    target_compile_definitions(uix_designer PRIVATE "DESIGNER_PIXEL=gfx::rgb_pixel<16>")
    target_link_libraries(uix_designer PRIVATE htcw_uix)
endif()

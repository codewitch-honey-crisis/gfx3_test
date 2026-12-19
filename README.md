# gfx3_test

Test harness for gfx 3.0 development. The in-progress library lives in `gfx/`
(its own CMake project, target `htcw_gfx`) and pulls `htcw_io` / `htcw_bits` via FetchContent.

## Layout

```
CMakeLists.txt          harness project (C++17)
gfx/                    gfx3 library under development
  CMakeLists.txt
  include/
    gfx.hpp             umbrella header
    gfx_core.hpp        language checks, gfx_result, endian, PROGMEM and memory_space, allocator, small traits
    gfx_positioning.hpp point/size/rect (copy + _in_place), basic_path views, 16/32-bit/float aliases
    gfx_pixel.hpp       pixel<Endian, Channels...>, channel access, convert<>, blend
    gfx_color.hpp       named colors (color<P>::cornflower_blue)
    gfx_palette.hpp     palette, const_palette, cga/ega/gsc palettes, convert_palette*
    gfx_target.hpp      draw target contract and checks (is_draw_source_v, has_span_v, ...)
    gfx_bitmap.hpp      bitmap, const_bitmap, static_bitmap, create_bitmap(_from)
    gfx_surface.hpp     surface<Target>: a rectangle of any draw target
    gfx_draw_common.hpp clipping and the solid-color run writer shared by the draws
    gfx_draw_fast.hpp   draw::fast_* : aliased, solid-color, integer-only shapes
    gfx_draw_cache.hpp  draw_cache: scratch memory for the anti-aliased draws
    gfx_draw_raster.hpp the anti-aliased cell rasterizer, draw::rasterize, filled_polygon
    gfx_draw_shapes.hpp ellipse, pie-wedge and rounded-rectangle edge sources and their AA fills
    gfx_matrix.hpp      matrix (16.16) and matrixr (float) transforms for the rasterized draws
    gfx_geometry.hpp    geometry: SVG-style paths and shapes, recorded and drawn as an edge source
  source/gfx_core.cpp
src/
  main.cpp              runner + phase 0 tests
  test_positioning.cpp  phase 1
  test_pixel.cpp        phase 1 (pinned layouts, conversions, palettes)
  test_bitmap.cpp       phase 1 (fill/clear/point at every depth, row alignment, surfaces, copies, images)
  test_draw_fast.cpp    phase 3a (each pixel written once, clip equivalence, outline = edge of fill, alpha, targets)
  test_draw_copy.cpp    phase 3a draw::copy (every path against a pixel-by-pixel reference, overlap, copy_from hook, surfaces)
  test_math.cpp         gfx_math (division, isqrt, fixed point, trig)
  test_progmem.cpp      flash-aware types read and draw the same as their RAM twins
  test_draw_raster.cpp  phase 2/4: draw_cache and the cell rasterizer
  test_draw_shapes.cpp  phase 4: the shape generators and shape clips
  test_matrix.cpp       matrix, matrixr and transformed draws
  test_geometry.cpp     geometry: commands, arcs, shapes, memory, transforms and clips
  test_harness.hpp      tiny TEST/CHECK runner, no heap
  bmp_out.hpp           gfx-independent .bmp writer for eyeballing output
test_avr/               gfx3 on an 8-bit AVR (ATmega1284) in simavr: far flash, 32-bit offsets
  run.sh                builds the three AVR test programs with avr-g++ and runs them (needs gcc-avr, avr-libc, simavr)
```

## Build and run

Windows (Visual Studio generator):

```
cmake -S . -B build
cmake --build build --config Debug
cd build && Debug\gfx3_test.exe
```

Linux / Ninja:

```
cmake -S . -B build -G Ninja && cmake --build build && (cd build && ./gfx3_test)
```

Pass a substring to run a subset: `gfx3_test bitmap`. Images go to `out/` under the
working directory. `ctest` in the build dir runs everything.

Optional defines: `GFX_NO_FLOATING_POINT` (drop float APIs), `GFX_STRICT` (warn on every ignored gfx_result), `GFX_BIG_ENDIAN` /
`GFX_LITTLE_ENDIAN` (override the detected byte order), `GFX_NO_PROGMEM` / `GFX_HAS_PROGMEM` (override
the PROGMEM detection; see gfx_core.hpp).

To run the PROGMEM code paths on a desktop (as on ESP8266 or AVR), use a second build folder:

```
cmake -S . -B build_pgm -DGFX3_TEST_PROGMEM_EMULATE=ON && cmake --build build_pgm && (cd build_pgm && ./gfx3_test)
```

# gfx 2.11.9, patched for this repository

This is https://github.com/codewitch-honey-crisis/gfx at tag 2.11.9 (its `src/`, build files and
license; no examples, docs or tests), kept here as the bench's gfx 2.x. Both routes build it:
`bench/CMakeLists.txt` with `add_subdirectory`, `embedded_bench/platformio.ini` with `symlink://../gfx2`.

The changes are to what happens when an allocation fails, plus the EGA palette on ESP8266 and AVR.
Each is marked `FIX (gfx3_test)`. With enough memory it draws exactly what 2.11.9 draws (all 91 of the bench's images are identical).

| File (`src/source/`) | 2.11.9 | here |
| --- | --- | --- |
| `plutovg-ft-stroker.cpp`, `ft_stroke_border_grow` | a failed `realloc` nulled the buffers, leaked the old ones and returned success; the caller then wrote through null | keeps the old buffers, returns an error |
| `plutovg-ft-stroker.cpp`, `PVG_FT_Stroker_New` | returned success with a null stroker | returns an error |
| `plutovg-rasterize.cpp`, `ft_outline_convert_stroke` | checked none of the stroker's results, nor the outline it exports to | checks them all and frees what it holds |
| `plutovg-rasterize.cpp`, `spans_generation_callback` | leaked the span buffer when it couldn't grow, and left its size set | keeps it. Tries a smaller step when doubling fails, so some draws fit that didn't |
| `plutovg-canvas.cpp`, `plutovg_canvas_create` | returned a canvas with no path or no state | returns null |
| `plutovg-canvas.cpp`, `plutovg_canvas_fill`, `_stroke` | a failed draw left its path, so the next draw added to it and failed as well | always starts a new path |
| `plutovg-path.cpp`, `clone`, `clone_flatten`, `clone_dashed` | leaked the clone, or used a null one | free it, return null |
| `../gfx_palette.hpp`, `ega_palette` | read its PROGMEM table with a plain load: Exception 3 on ESP8266, garbage on AVR | reads it with `pgm_read_byte` |

`canvas::render()` then returns `gfx_result::out_of_memory`, and the canvas can be used again.

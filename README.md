# gfx3_test

Test harness for gfx 3.0 development. The in-progress library lives in `gfx/`
(its own CMake project, target `htcw_gfx`) and pulls `htcw_io` / `htcw_bits` via FetchContent.

## Layout

Open the root in VS Code: its CMake project includes everything that uses gfx3
(gfx, tests, scratch and gfx3's bench), so IntelliSense works in all of it. Each
folder is still a project of its own too. `bench/` has to be opened on its own (it
builds gfx2 as well, and both libraries are named `htcw_gfx`), and so does `embedded_bench/`
(PlatformIO). When you add a header to `gfx/include/`, add it to `gfx/CMakeLists.txt`:
CMake Tools only knows how to parse files that a target lists.

```
gfx/                    gfx3 library under development (CMake target htcw_gfx)
  include/              the headers (gfx.hpp is the umbrella header)
  source/
  docs/                 the documentation: start at docs/index.md. samples/ draws its pictures
uix/                    uix 2, the user interface library on gfx3 (CMake target htcw_uix; see `uix 2.0 plan.md`)
  src/, tests/          as gfx's
  docs/                 the documentation: start at docs/index.md. samples/ draws its pictures, and tests/docs/check_docs.py compiles what's in it
uix_web/                uix's website: the designer, and the documentation, read from uix/docs on GitHub (React and Vite)
gfx2/                   gfx 2.11.9, patched to survive running out of memory; the bench's other half (see gfx2/CHANGES.md)
tests/                  the test program (gfx3_test)
  CMakeLists.txt
  src/                  runner (main.cpp), test_*.cpp, test_harness.hpp, bmp_out.hpp
test_avr/               gfx3 on an 8-bit AVR (ATmega1284) in simavr; run.sh (run.ps1 on Windows) builds and runs the eleven programs
                        (needs gcc-avr, avr-libc, simavr, and a configured tests/build for htcw_io/htcw_bits)
scratch/                a small program for trying gfx3 by hand
bench/                  gfx 2.x against gfx3 on the desktop (see bench/README.md)
espmon_bench/           a whole screen (Espmon's), gfx 2.x against gfx3: desktop, Teensy 4.1 and ESP32 (see its README.md)
embedded_bench/         the same bench on ESP32, ESP8266 and Teensy 4.1 boards (PlatformIO)
bench_lvgl_cmp/         LVGL 9.6 against gfx3 on Teensy 4.1 and ESP32 boards (PlatformIO; see its README.md)
```

## Build and run

Windows (Visual Studio generator):

```
cmake -S tests -B tests/build
cmake --build tests/build --config Debug
cd tests/build && Debug\gfx3_test.exe
```

Linux / Ninja:

```
cmake -S tests -B tests/build -G Ninja && cmake --build tests/build && (cd tests/build && ./gfx3_test)
```

Pass a substring to run a subset: `gfx3_test bitmap`. Images go to `out/` under the
working directory. `ctest` in the build dir runs everything.

Optional defines: `GFX_NO_FLOATING_POINT` (drop float APIs), `GFX_NO_DIRECT_ROWS` (smaller and slower: see session 26 in the handoff), `GFX_STRICT` (warn on every ignored gfx_result), `GFX_BIG_ENDIAN` /
`GFX_LITTLE_ENDIAN` (override the detected byte order), `GFX_STATIC_HEAP=<bytes>` (gfx's memory comes from a static array of that size) and `GFX_DEFAULT_ALLOCATOR` (or from an allocator of yours: see gfx/docs/memory.md 11.7), `GFX_NO_PROGMEM` / `GFX_HAS_PROGMEM` (override
the PROGMEM detection; see gfx_core.hpp).

To run all of the tests on a static heap, and then with a default allocator of their own beside one:

```
cmake -S tests -B tests/build_heap -DGFX3_TEST_STATIC_HEAP=268435456 && cmake --build tests/build_heap && (cd tests/build_heap && ./gfx3_test)
cmake -S tests -B tests/build_other -DGFX3_TEST_STATIC_HEAP=65536 -DGFX3_TEST_OTHER_DEFAULT=ON && cmake --build tests/build_other && (cd tests/build_other && ./gfx3_test)
```

To run the PROGMEM code paths on a desktop (as on ESP8266 or AVR), use a second build folder:

```
cmake -S tests -B tests/build_pgm -DGFX3_TEST_PROGMEM_EMULATE=ON && cmake --build tests/build_pgm && (cd tests/build_pgm && ./gfx3_test)
```

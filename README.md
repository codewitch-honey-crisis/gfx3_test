# gfx3_test

Test harness for gfx 3.0 development. The in-progress library lives in `gfx/`
(its own CMake project, target `htcw_gfx`) and pulls `htcw_io` / `htcw_bits` via FetchContent.

## Layout

The root holds no CMake project. Each project is a folder of its own, so open
the one you want (in VS Code with CMake Tools: open that folder, or set
`cmake.sourceDirectory` to it).

```
gfx/                    gfx3 library under development (CMake target htcw_gfx)
  include/              the headers (gfx.hpp is the umbrella header)
  source/gfx_core.cpp
tests/                  the test program (gfx3_test)
  CMakeLists.txt
  src/                  runner (main.cpp), test_*.cpp, test_harness.hpp, bmp_out.hpp
test_avr/               gfx3 on an 8-bit AVR (ATmega1284) in simavr; run.sh builds and runs the five programs
                        (needs gcc-avr, avr-libc, simavr, and a configured tests/build for htcw_io/htcw_bits)
scratch/                a small program for trying gfx3 by hand
bench/                  gfx 2.x against gfx3 on the desktop (see bench/README.md)
esp32/                  the same bench on ESP32 and ESP8266 boards (PlatformIO)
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

Optional defines: `GFX_NO_FLOATING_POINT` (drop float APIs), `GFX_STRICT` (warn on every ignored gfx_result), `GFX_BIG_ENDIAN` /
`GFX_LITTLE_ENDIAN` (override the detected byte order), `GFX_NO_PROGMEM` / `GFX_HAS_PROGMEM` (override
the PROGMEM detection; see gfx_core.hpp).

To run the PROGMEM code paths on a desktop (as on ESP8266 or AVR), use a second build folder:

```
cmake -S tests -B tests/build_pgm -DGFX3_TEST_PROGMEM_EMULATE=ON && cmake --build tests/build_pgm && (cd tests/build_pgm && ./gfx3_test)
```

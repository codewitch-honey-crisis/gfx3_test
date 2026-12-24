# uix

A user interface library for embedded and IoT devices, drawn with [gfx](https://github.com/codewitch-honey-crisis/gfx) 3.

**This is uix 2, and it's only just been started.** So far there's the package and its tests, with nothing to use yet. What it will be is in [the plan](../uix%202.0%20plan.md).

## Getting it

The library is `htcw_uix` everywhere, and depends on `htcw_gfx` 3. It needs a C++17 compiler.

Until gfx 3.0.0 is published, the package managers can't find it, so point your project at both folders:

- **CMake:** `add_subdirectory()` this folder. It uses the `gfx` folder beside it.
- **PlatformIO:** `lib_extra_dirs = <path to gfx3_test>`, and `lib_deps = htcw_gfx` and `htcw_uix`.
- **ESP-IDF:** name both in your project's `idf_component.yml`, with their folders:
  ```yaml
  dependencies:
    codewitch-honey-crisis/htcw_gfx:
      version: "^3.0.0"
      override_path: "<path to gfx3_test>/gfx"
    codewitch-honey-crisis/htcw_uix:
      version: "^2.0.0"
      override_path: "<path to gfx3_test>/uix"
  ```
- **Zephyr:** list both in `ZEPHYR_EXTRA_MODULES`, with gfx's own dependencies, and set `CONFIG_HTCW_GFX=y` and `CONFIG_HTCW_UIX=y`.
- **Arduino:** copy both into the sketchbook's `libraries` folder.

## Tests

```
cmake -S tests -B tests/build && cmake --build tests/build && ctest --test-dir tests/build --output-on-failure
```

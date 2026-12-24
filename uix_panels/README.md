# uix 2 on real panels

Espmon's app (`../espmon/espmon.hpp`, on uix 2) on the panels it has to run on, sent made-up packets. `../uix/tests` has the
display against simulated panels. This is what those can't say: whether a real one shows it
right, how fast it goes, and how long `update()` keeps the CPU.

```
pio run -e matouch-43 -t upload -t monitor
```

| env | panel | mode | what's drawn in |
|---|---|---|---|
| `ttgo-t1` | 240x135, SPI | partial | 2 buffers of 6,480 bytes |
| `cyd` | 320x240, SPI | partial | 2 of 15,360 |
| `m5stack-core2` | 320x240, SPI | partial | 2 of 15,360 |
| `matouch-35` | 480x320, I8080 | partial | 2 of 30,720 |
| `matouch-4` | 480x480, RGB | direct | the driver's 2 frame buffers |
| `matouch-43` | 800x480, RGB | direct | the same |
| `matouch-7` | 1024x600, RGB | direct | the same |
| `waveshare-p4-smart86box` | 720x720, MIPI, little endian | direct | the same |

Partial buffers are a tenth of a frame, and at most 32 KB. Nothing on the ESP32 boards uses PSRAM.

It goes round for ever, from the least work to the most: `[ disconnected ]` once, a still picture, 10 packets a second, and then as fast as it goes. It prints tables. **Look at the panel too:** tearing, flicker or a stale patch is
what the numbers can't show. The graph should slide smoothly, and nothing else should move but the readouts and bars.

- **frames a second**: finished ones, as fast as it goes. An RGB or MIPI panel's can't be more than its refresh rate.
- **CPU a frame**: drawing, and starting the transfers. Not waiting: there isn't any.
- **longest update()**: what something else in the loop, like audio, has to put up with. `update(false)` does one flush at most and, in direct mode, 16384 pixels or so.
- **CPU busy** at 10 packets a second: what's left for the application.

**Every control there is:** add `-DCONTROLS_DEMO` to `build_flags` in `platformio.ini`, for `src/controls_demo.hpp` in place of the tests. It's one long page: scroll it.

**Touch it**, on a board that has a touch panel: it prints what was touched, and a tap changes the screen, as Espmon's does. Reading the touch controller is in the times too, as it's done in `update()`.

## If an RGB panel jumps about

RGB boards start with five tests of the panel alone, without uix or gfx: colored bars that should never move, 5 seconds each. "Slips" counts the frames in which the driver's interrupt was late, which moves the picture.

- It jumps in test 1, with no slips: it's the panel's timing, polarity or pins.
- It jumps in test 1, with slips: it's the settings (`sdkconfig`), or the ESP-IDF version.
- It starts in 2 or 3: it's changing frame buffers. In 3 the driver writes all of a frame back from the cache at once, with interrupts off, which ESP-IDF 6's does and 5.5's doesn't.
- It starts in 4 or 5: it's drawing in PSRAM.
- Those are all steady, and it jumps after them: it's uix, or this test.

The picture starting somewhere else in each frame means that the panel's interrupt didn't fill a bounce
buffer in time. What Espmon does, and this does too:

- **Draw on the core that called `panel_lcd_init()`.** The interrupt is on that one. If the other core is drawing in PSRAM, they share it, and the interrupt is late.
- **`CONFIG_SPIRAM_XIP_FROM_PSRAM=y`**, so that code isn't fetched from flash, which is on the same bus.
- **Not `CONFIG_LCD_RGB_RESTART_IN_VSYNC`.** The driver restarts by itself when it finds it has lost its place.

**PlatformIO keeps `sdkconfig.<env>` once it's there**, and doesn't look at `sdkconfig.defaults` again. Delete it
after a change to them. (The RGB boards won't build with the old one.)

It's ESP-IDF, as Arduino's `esp_lcd` is too old for RGB panels. The panels are
[htcw_esp_panel](https://github.com/codewitch-honey-crisis/htcw_esp_panel)'s.

## When a frame buffer is free

An RGB panel is done with its old frame buffer when the driver has moved on to the new one, and that
isn't always the next vsync. With bounce buffers (htcw_esp_panel always has them) the driver copies ahead of the
panel, and chooses the next frame's buffer when it's copied the last of this one. A buffer that it's
given between then and vsync is shown a frame later, though vsync comes first. So this waits for
`on_frame_buf_complete`, from ESP-IDF 5.4 on. Before that it's vsync, and it can tear now and then.

The P4's MIPI driver says so as it goes to the next buffer, and htcw_esp_panel passes that on as `panel_lcd_on_vsync()`, so there it's right already.

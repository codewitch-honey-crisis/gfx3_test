# uix 2's controls

Every control there is, on one long page. **Scroll it with a finger.** Left alone for 6 seconds, it scrolls by itself.

```
pio run -e matouch-43 -t upload -t monitor
```

The environments are `ttgo-t1`, `cyd`, `m5stack-core2`, `matouch-35`, `matouch-4`, `matouch-43`, `matouch-7` and `waveshare-p4-smart86box`. Set the ports for yours in `platformio.ini`.

- **The top:** buttons, switches, sliders, a knob, a gauge, progress bars and batteries. The sliders and the knob set the others, the gauge among them. The switch at the left turns on the "Off" button, and the upright one charges the batteries.
- **The middle:** a graph (one of its lines is half as long as the other), a QR code, barcodes, a picture, and labels that run up and down.
- **The bottom:** a list of 1000 rows, two drop-downs (the first changes the theme: "Glossy" has gradients, shadows and square handles), and a row of buttons that scrolls sideways.

`src/controls_demo.hpp` is the page, and `src/main.cpp` is the board. It prints the frame rate every 5 seconds. That's 0 or so while nothing moves but the graph is off the screen.

If you change `sdkconfig.defaults`, delete the `sdkconfig.<env>` files, as PlatformIO keeps them otherwise. The RGB boards are explained in `../espmon_panels/README.md`.

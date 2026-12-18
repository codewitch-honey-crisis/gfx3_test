## esp8266@160MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 249.3 us | 289.2 us | 0.86x |
| sram | point x1000 |  | 1.23 ms | 1.04 ms | 1.19x |
| sram | line vertical 40 |  | 8032 ns | 4763 ns | 1.69x |
| sram | line diagonal 300x40 |  | 166.4 us | 110.2 us | 1.51x |
| sram | rectangle 200x40 |  | 30.7 us | 17.9 us | 1.71x |
| sram | filled rectangle 200x40 |  | 134.1 us | 156.7 us | 0.86x |
| sram | filled rectangle 200x40 alpha |  | 2.37 ms | 1.33 ms | 1.78x |
| sram | ellipse 120x40 |  | 187.2 us | 144.3 us | 1.30x |
| sram | filled ellipse 120x40 |  | 244.1 us | 174.8 us | 1.40x |
| sram | filled ellipse 120x40 alpha |  | 1.33 ms | 733.0 us | 1.82x |
| sram | rounded rectangle 200x40 r20x4 |  | 600.4 us | 43.2 us | 13.91x |
| sram | filled rounded rect 200x40 r20x4 |  | 553.8 us | 205.0 us | 2.70x |
| sram | arc quarter 60x20 |  | 386.4 us | 103.2 us | 3.74x |
| sram | filled arc quarter 60x20 |  | 329.8 us | 104.5 us | 3.16x |
| sram | polygon star 10pt small |  | 225.2 us | 103.7 us | 2.17x |
| sram | filled polygon star 10pt small evenodd |  | 824.3 us | 280.0 us | 2.94x |
| sram | 1bpp point x1000 |  | 1.09 ms | 871.7 us | 1.25x |
| sram | copy 565 to 565 64x40 |  | 62.9 us | 40.4 us | 1.56x |
| sram | copy 888 to 565 64x40 |  | 5.70 ms | 419.9 us | 13.57x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 953.8 us | 910.3 us | 1.05x |
| sram | copy scroll 300x40 within |  | 158.4 us | 135.7 us | 1.17x |
| sram | ega 4bpp point x1000 |  |  | 6.35 ms |  |
| sram | ega 4bpp ellipse 120x40 |  |  | 287.2 us |  |
| sram | ega 4bpp filled ellipse 120x40 |  |  | 216.8 us |  |


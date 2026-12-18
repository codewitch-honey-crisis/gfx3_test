## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.1 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5759 ns | 5444 ns | 1.06x |
| sram | line diagonal 300x40 |  | 82.8 us | 75.5 us | 1.10x |
| sram | rectangle 200x40 |  | 17.2 us | 13.1 us | 1.31x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.98x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 1.56 ms | 0.91x |
| sram | ellipse 120x40 |  | 145.2 us | 80.9 us | 1.80x |
| sram | filled ellipse 120x40 |  | 111.7 us | 66.2 us | 1.69x |
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 785.8 us | 0.99x |
| sram | rounded rectangle 200x40 r20x4 |  | 110.5 us | 27.1 us | 4.08x |
| sram | filled rounded rect 200x40 r20x4 |  | 112.1 us | 67.4 us | 1.66x |
| sram | arc quarter 60x20 |  | 66.9 us | 51.7 us | 1.29x |
| sram | filled arc quarter 60x20 |  | 59.6 us | 48.2 us | 1.24x |
| sram | polygon star 10pt small |  | 108.8 us | 68.2 us | 1.60x |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 152.9 us | 2.36x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 183.6 us | 5.85x |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 242.1 us | 1.76x |
| sram | 1bpp point x1000 |  | 447.7 us | 330.4 us | 1.35x |
| sram | copy 565 to 565 64x40 |  | 47.9 us | 31.9 us | 1.50x |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 434.1 us | 4.34x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 653.6 us | 657.6 us | 0.99x |
| sram | copy scroll 300x40 within |  | 145.5 us | 103.3 us | 1.41x |
| draw | point x1000 |  | 1.12 ms | 1.01 ms | 1.11x |
| draw | line horizontal 300 |  | 3132 ns | 2286 ns | 1.37x |
| draw | line vertical 220 |  | 24.8 us | 26.8 us | 0.92x |
| draw | line diagonal 290x190 |  | 268.2 us | 179.6 us | 1.49x |
| draw | line short 20x6 |  | 11.9 us | 9005 ns | 1.32x |
| draw | line mostly offscreen |  | 303.0 us | 202.1 us | 1.50x |
| draw | rectangle 200x150 |  | 42.2 us | 38.7 us | 1.09x |
| draw | filled rectangle 200x150 |  | 4.71 ms | 4.73 ms | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1502 ns | 1598 ns | 0.94x |
| draw | filled rectangle 320x240 |  | 10.84 ms | 10.83 ms | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 9.94 ms | 10.44 ms | 0.95x |
| draw | ellipse 200x150 |  | 381.6 us | 363.3 us | 1.05x |
| draw | filled ellipse 200x150 |  | 3.52 ms | 3.42 ms | 1.03x |
| draw | filled ellipse 16x16 |  | 34.6 us | 19.6 us | 1.76x |
| draw | filled ellipse 200x150 clipped |  | 292.3 us | 125.7 us | 2.32x |
| draw | filled ellipse 200x150 alpha |  | 7.64 ms | 7.89 ms | 0.97x |
| draw | rounded rectangle 200x150 r24x18 |  | 171.4 us | 107.1 us | 1.60x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.80 ms | 4.74 ms | 1.01x |
| draw | arc quarter 100x75 |  | 115.0 us | 162.3 us | 0.71x |
| draw | filled arc quarter 100x75 |  | 202.9 us | 170.2 us | 1.19x |
| draw | polygon star 10pt |  | 666.7 us | 514.7 us | 1.30x |
| draw | filled polygon star 10pt evenodd |  | 2.80 ms | 1.83 ms | 1.53x |
| draw | copy 565 to 565 64x40 |  | 50.6 us | 31.6 us | 1.60x |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 434.1 us | 4.34x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 662.7 us | 657.6 us | 1.01x |
| draw | copy scroll 300x200 within |  | 9.15 ms | 8.90 ms | 1.03x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.8 us | 77.3 us | 0.99x |
| fmt | 1bpp filled ellipse 200x150 |  | 383.3 us | 273.1 us | 1.40x |
| fmt | 1bpp line diagonal 290x190 |  | 294.3 us | 226.3 us | 1.30x |
| fmt | rgb888 filled rectangle 200x150 |  | 14.52 ms | 6.73 ms | 2.16x |
| fmt | rgb888 filled ellipse 200x150 |  | 11.61 ms | 5.62 ms | 2.07x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 290.2 us | 1.60x |
| pixel | bitmap fill 320x240 |  | 10.96 ms | 10.83 ms | 1.01x |
| pixel | bitmap clear 320x240 |  | 10.86 ms | 10.83 ms | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 467.2 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.13 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 185.1 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.91 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 819.6 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 1.83 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.47 ms |  |
| gfx3 | math isqrt x1024 |  |  | 868.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 201.4 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 666.9 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 744.2 us |  |
| gfx3 | math sin_deg x1024 |  |  | 211.2 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.27 ms |  |
| aa | line w1 290x190 | aa | 17.62 ms |  |  |
| aa | line w1 290x190 | aa+cache | 17.61 ms |  |  |
| aa | line w1 290x190 | canvas | 3.39 ms |  |  |
| aa | line w5 290x190 | aa | 18.58 ms |  |  |
| aa | line w5 290x190 | aa+cache | 18.57 ms |  |  |
| aa | line w5 290x190 | canvas | 4.67 ms |  |  |
| aa | line w3 short 20x6 | aa | 164.0 us |  |  |
| aa | line w3 short 20x6 | aa+cache | 153.0 us |  |  |
| aa | line w3 short 20x6 | canvas | 434.7 us |  |  |
| aa | polyline 32pt w3 round | aa | 22.76 ms |  |  |
| aa | polyline 32pt w3 round | aa+cache | 22.74 ms |  |  |
| aa | polyline 32pt w3 round | canvas | 119.74 ms |  |  |
| aa | polygon star w2 miter | aa | 7.54 ms |  |  |
| aa | polygon star w2 miter | aa+cache | 7.52 ms |  |  |
| aa | polygon star w2 miter | canvas | 14.65 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 560.2 us |  |  |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us |  |  |
| aa | filled rrect 24x24 r6 | canvas | 464.5 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.70 ms |  |  |
| aa | filled rrect 200x150 r24 | aa+cache | 12.73 ms |  |  |
| aa | filled rrect 200x150 r24 | canvas | 13.09 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 21.36 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 21.38 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.95 ms |  |  |
| aa | filled circle r8 | aa | 218.4 us |  |  |
| aa | filled circle r8 | aa+cache | 208.1 us |  |  |
| aa | filled circle r8 | canvas | 350.0 us |  |  |
| aa | filled circle r100 | aa | 16.70 ms |  |  |
| aa | filled circle r100 | aa+cache | 16.77 ms |  |  |
| aa | filled circle r100 | canvas | 16.34 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 5.72 ms |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 5.71 ms |  |  |
| aa | arc 270deg r60 w4 | canvas | 4.54 ms |  |  |


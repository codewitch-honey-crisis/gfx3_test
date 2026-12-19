## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.2 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5768 ns | 5457 ns | 1.06x |
| sram | line diagonal 300x40 |  | 82.8 us | 75.5 us | 1.10x |
| sram | rectangle 200x40 |  | 17.2 us | 13.2 us | 1.31x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.98x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x |
| sram | ellipse 120x40 |  | 145.2 us | 79.2 us | 1.83x |
| sram | filled ellipse 120x40 |  | 111.7 us | 66.2 us | 1.69x |
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 485.7 us | 1.60x |
| sram | rounded rectangle 200x40 r20x4 |  | 110.6 us | 26.7 us | 4.13x |
| sram | filled rounded rect 200x40 r20x4 |  | 112.1 us | 67.4 us | 1.66x |
| sram | arc quarter 60x20 |  | 66.9 us | 52.0 us | 1.29x |
| sram | filled arc quarter 60x20 |  | 59.6 us | 48.7 us | 1.22x |
| sram | polygon star 10pt small |  | 108.8 us | 69.3 us | 1.57x |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 189.2 us | 1.91x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 183.6 us | 5.85x |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 242.1 us | 1.76x |
| sram | 1bpp point x1000 |  | 447.7 us | 330.4 us | 1.35x |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 35.5 us | 1.33x |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 434.1 us | 4.34x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 653.6 us | 657.6 us | 0.99x |
| sram | copy scroll 300x40 within |  | 144.6 us | 133.0 us | 1.09x |
| draw | point x1000 |  | 1.17 ms | 1.03 ms | 1.13x |
| draw | line horizontal 300 |  | 3136 ns | 2290 ns | 1.37x |
| draw | line vertical 220 |  | 24.8 us | 27.0 us | 0.92x |
| draw | line diagonal 290x190 |  | 266.7 us | 177.5 us | 1.50x |
| draw | line short 20x6 |  | 11.9 us | 9009 ns | 1.32x |
| draw | line mostly offscreen |  | 296.5 us | 197.5 us | 1.50x |
| draw | rectangle 200x150 |  | 41.6 us | 38.5 us | 1.08x |
| draw | filled rectangle 200x150 |  | 4.71 ms | 4.71 ms | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1490 ns | 1603 ns | 0.93x |
| draw | filled rectangle 320x240 |  | 10.83 ms | 10.81 ms | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 9.93 ms | 8.04 ms | 1.23x |
| draw | ellipse 200x150 |  | 373.1 us | 360.6 us | 1.03x |
| draw | filled ellipse 200x150 |  | 3.53 ms | 3.41 ms | 1.03x |
| draw | filled ellipse 16x16 |  | 34.5 us | 19.7 us | 1.75x |
| draw | filled ellipse 200x150 clipped |  | 288.5 us | 124.2 us | 2.32x |
| draw | filled ellipse 200x150 alpha |  | 7.65 ms | 6.02 ms | 1.27x |
| draw | rounded rectangle 200x150 r24x18 |  | 169.8 us | 105.6 us | 1.61x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.80 ms | 4.73 ms | 1.02x |
| draw | arc quarter 100x75 |  | 114.4 us | 163.3 us | 0.70x |
| draw | filled arc quarter 100x75 |  | 200.0 us | 170.7 us | 1.17x |
| draw | polygon star 10pt |  | 678.0 us | 511.5 us | 1.33x |
| draw | filled polygon star 10pt evenodd |  | 2.84 ms | 1.95 ms | 1.45x |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 38.7 us | 1.29x |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 434.1 us | 4.34x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 662.7 us | 657.6 us | 1.01x |
| draw | copy scroll 300x200 within |  | 9.15 ms | 9.03 ms | 1.01x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.8 us | 77.3 us | 0.99x |
| fmt | 1bpp filled ellipse 200x150 |  | 383.3 us | 273.1 us | 1.40x |
| fmt | 1bpp line diagonal 290x190 |  | 294.3 us | 226.3 us | 1.30x |
| fmt | rgb888 filled rectangle 200x150 |  | 14.66 ms | 6.72 ms | 2.18x |
| fmt | rgb888 filled ellipse 200x150 |  | 11.62 ms | 5.61 ms | 2.07x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 319.9 us | 1.46x |
| pixel | bitmap fill 320x240 |  | 10.96 ms | 10.81 ms | 1.01x |
| pixel | bitmap clear 320x240 |  | 10.84 ms | 10.81 ms | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 474.5 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.15 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 170.9 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.90 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 744.3 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 1.95 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.46 ms |  |
| gfx3 | math isqrt x1024 |  |  | 868.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 201.4 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 666.9 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 761.3 us |  |
| gfx3 | math sin_deg x1024 |  |  | 183.7 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.26 ms |  |
| aa | line w1 290x190 | aa | 17.62 ms |  |  |
| aa | line w1 290x190 | aa+cache | 17.61 ms |  |  |
| aa | line w1 290x190 | canvas | 3.46 ms |  |  |
| aa | line w5 290x190 | aa | 18.57 ms |  |  |
| aa | line w5 290x190 | aa+cache | 18.56 ms |  |  |
| aa | line w5 290x190 | canvas | 4.72 ms |  |  |
| aa | line w3 short 20x6 | aa | 163.9 us |  |  |
| aa | line w3 short 20x6 | aa+cache | 153.0 us |  |  |
| aa | line w3 short 20x6 | canvas | 479.8 us |  |  |
| aa | polyline 32pt w3 round | aa | 22.74 ms |  |  |
| aa | polyline 32pt w3 round | aa+cache | 22.74 ms |  |  |
| aa | polyline 32pt w3 round | canvas | 120.26 ms |  |  |
| aa | polygon star w2 miter | aa | 7.47 ms |  |  |
| aa | polygon star w2 miter | aa+cache | 7.45 ms |  |  |
| aa | polygon star w2 miter | canvas | 14.83 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 560.2 us |  |  |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us |  |  |
| aa | filled rrect 24x24 r6 | canvas | 529.6 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.69 ms |  |  |
| aa | filled rrect 200x150 r24 | aa+cache | 12.72 ms |  |  |
| aa | filled rrect 200x150 r24 | canvas | 13.13 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 21.37 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 21.38 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.94 ms |  |  |
| aa | filled circle r8 | aa | 217.9 us | 117.1 us | 1.86x |
| aa | filled circle r8 | aa+cache | 207.0 us | 106.3 us | 1.95x |
| aa | filled circle r8 | canvas | 441.7 us |  |  |
| aa | filled circle r100 | aa | 16.70 ms | 7.90 ms | 2.11x |
| aa | filled circle r100 | aa+cache | 16.77 ms | 6.99 ms | 2.40x |
| aa | filled circle r100 | canvas | 16.46 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 5.71 ms |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 5.70 ms |  |  |
| aa | arc 270deg r60 w4 | canvas | 4.64 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 4.09 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 5.18 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 4.14 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 5.23 ms |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 6.75 ms |  |


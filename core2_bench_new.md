## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.2 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5768 ns | 5465 ns | 1.06x |
| sram | line diagonal 300x40 |  | 82.8 us | 59.9 us | 1.38x |
| sram | rectangle 200x40 |  | 17.2 us | 13.2 us | 1.31x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.97x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x |
| sram | ellipse 120x40 |  | 145.2 us | 84.6 us | 1.72x |
| sram | filled ellipse 120x40 |  | 111.7 us | 70.6 us | 1.58x |
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 488.3 us | 1.59x |
| sram | rounded rectangle 200x40 r20x4 |  | 110.6 us | 28.0 us | 3.95x |
| sram | filled rounded rect 200x40 r20x4 |  | 112.1 us | 69.1 us | 1.62x |
| sram | arc quarter 60x20 |  | 66.9 us | 39.7 us | 1.69x |
| sram | filled arc quarter 60x20 |  | 59.6 us | 36.2 us | 1.65x |
| sram | polygon star 10pt small |  | 108.8 us | 58.6 us | 1.86x |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 189.2 us | 1.91x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 188.9 us | 5.68x |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 245.9 us | 1.73x |
| sram | 1bpp point x1000 |  | 447.7 us | 330.4 us | 1.35x |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 36.5 us | 1.29x |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 653.6 us | 602.3 us | 1.09x |
| sram | copy scroll 300x40 within |  | 144.6 us | 134.0 us | 1.08x |
| draw | point x1000 |  | 1.17 ms | 1.04 ms | 1.12x |
| draw | line horizontal 300 |  | 3136 ns | 2232 ns | 1.40x |
| draw | line vertical 220 |  | 24.8 us | 27.1 us | 0.91x |
| draw | line diagonal 290x190 |  | 266.7 us | 147.0 us | 1.81x |
| draw | line short 20x6 |  | 11.9 us | 7390 ns | 1.61x |
| draw | line mostly offscreen |  | 296.5 us | 165.8 us | 1.79x |
| draw | rectangle 200x150 |  | 41.6 us | 39.5 us | 1.05x |
| draw | filled rectangle 200x150 |  | 4.71 ms | 4.72 ms | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1490 ns | 1603 ns | 0.93x |
| draw | filled rectangle 320x240 |  | 10.83 ms | 10.82 ms | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 9.93 ms | 8.06 ms | 1.23x |
| draw | ellipse 200x150 |  | 373.1 us | 379.4 us | 0.98x |
| draw | filled ellipse 200x150 |  | 3.53 ms | 3.43 ms | 1.03x |
| draw | filled ellipse 16x16 |  | 34.5 us | 21.2 us | 1.63x |
| draw | filled ellipse 200x150 clipped |  | 288.5 us | 137.2 us | 2.10x |
| draw | filled ellipse 200x150 alpha |  | 7.65 ms | 6.03 ms | 1.27x |
| draw | rounded rectangle 200x150 r24x18 |  | 169.8 us | 110.9 us | 1.53x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.80 ms | 4.75 ms | 1.01x |
| draw | arc quarter 100x75 |  | 114.4 us | 125.6 us | 0.91x |
| draw | filled arc quarter 100x75 |  | 200.0 us | 132.3 us | 1.51x |
| draw | polygon star 10pt |  | 678.0 us | 452.9 us | 1.50x |
| draw | filled polygon star 10pt evenodd |  | 2.84 ms | 1.99 ms | 1.43x |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 39.0 us | 1.28x |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 662.7 us | 602.3 us | 1.10x |
| draw | copy scroll 300x200 within |  | 9.15 ms | 9.05 ms | 1.01x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.8 us | 77.3 us | 0.99x |
| fmt | 1bpp filled ellipse 200x150 |  | 383.3 us | 282.0 us | 1.36x |
| fmt | 1bpp line diagonal 290x190 |  | 294.3 us | 192.4 us | 1.53x |
| fmt | rgb888 filled rectangle 200x150 |  | 14.66 ms | 6.73 ms | 2.18x |
| fmt | rgb888 filled ellipse 200x150 |  | 11.62 ms | 5.64 ms | 2.06x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 332.6 us | 1.40x |
| pixel | bitmap fill 320x240 |  | 10.96 ms | 10.82 ms | 1.01x |
| pixel | bitmap clear 320x240 |  | 10.84 ms | 10.82 ms | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 335.8 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.05 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 165.9 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.75 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 687.5 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 1.98 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.47 ms |  |
| gfx3 | math isqrt x1024 |  |  | 868.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 201.4 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 666.9 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 761.3 us |  |
| gfx3 | math sin_deg x1024 |  |  | 183.7 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.28 ms |  |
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
| aa | filled rrect 24x24 r6 | aa | 560.2 us | 172.1 us | 3.25x |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us | 164.1 us | 3.35x |
| aa | filled rrect 24x24 r6 | canvas | 529.6 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.69 ms | 5.86 ms | 2.17x |
| aa | filled rrect 200x150 r24 | aa+cache | 12.72 ms | 5.68 ms | 2.24x |
| aa | filled rrect 200x150 r24 | canvas | 13.13 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 21.37 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 21.38 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.94 ms |  |  |
| aa | filled circle r8 | aa | 217.9 us | 189.7 us | 1.15x |
| aa | filled circle r8 | aa+cache | 207.0 us | 182.4 us | 1.13x |
| aa | filled circle r8 | canvas | 441.7 us |  |  |
| aa | filled circle r100 | aa | 16.70 ms | 8.25 ms | 2.02x |
| aa | filled circle r100 | aa+cache | 16.77 ms | 7.57 ms | 2.22x |
| aa | filled circle r100 | canvas | 16.46 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 5.71 ms |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 5.70 ms |  |  |
| aa | arc 270deg r60 w4 | canvas | 4.64 ms |  |  |
| aa | filled arc 270deg r60 | aa |  | 2.08 ms |  |
| aa | filled arc 270deg r60 | aa+cache |  | 1.59 ms |  |
| aa | filled polygon star 10pt | aa |  | 4.12 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 5.18 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 4.17 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 5.23 ms |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 6.76 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 10.99 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.58 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 5.17 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 7.47 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 7.49 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.23 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw yet (gfx3 strokes come later; 2.x has no clip shapes or matrices on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.62 ms | 17.61 ms | 3.46 ms |  |  |  |  |  |
| line w5 290x190 | 18.57 ms | 18.56 ms | 4.72 ms |  |  |  |  |  |
| line w3 short 20x6 | 163.9 us | 153.0 us | 479.8 us |  |  |  |  |  |
| polyline 32pt w3 round | 22.74 ms | 22.74 ms | 120.26 ms |  |  |  |  |  |
| polygon star w2 miter | 7.47 ms | 7.45 ms | 14.83 ms |  |  |  |  |  |
| filled rrect 24x24 r6 | 560.2 us | 549.2 us | 529.6 us | 172.1 us | 164.1 us | 3.25x | 3.35x | 3.23x |
| filled rrect 200x150 r24 | 12.69 ms | 12.72 ms | 13.13 ms | 5.86 ms | 5.68 ms | 2.17x | 2.24x | 2.31x |
| rrect stroke 200x150 r24 w3 | 21.37 ms | 21.38 ms | 4.94 ms |  |  |  |  |  |
| filled circle r8 | 217.9 us | 207.0 us | 441.7 us | 189.7 us | 182.4 us | 1.15x | 1.13x | 2.42x |
| filled circle r100 | 16.70 ms | 16.77 ms | 16.46 ms | 8.25 ms | 7.57 ms | 2.02x | 2.22x | 2.17x |
| arc 270deg r60 w4 | 5.71 ms | 5.70 ms | 4.64 ms |  |  |  |  |  |
| filled arc 270deg r60 |  |  |  | 2.08 ms | 1.59 ms |  |  |  |
| filled polygon star 10pt |  |  |  | 4.12 ms | 5.18 ms |  |  |  |
| filled polygon star 10pt evenodd |  |  |  | 4.17 ms | 5.23 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 6.76 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 10.99 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.58 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 5.17 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 7.47 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 7.49 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.23 ms |  |  |  |


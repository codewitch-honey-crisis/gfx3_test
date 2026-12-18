## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| draw | point x1000 |  | 1.13 ms | 1.25 ms | 0.90x |
| draw | line horizontal 300 |  | 3175 ns | 2463 ns | 1.29x |
| draw | line vertical 220 |  | 25.2 us | 36.1 us | 0.70x |
| draw | line diagonal 290x190 |  | 268.5 us | 222.0 us | 1.21x |
| draw | line short 20x6 |  | 12.0 us | 10.3 us | 1.16x |
| draw | line mostly offscreen |  | 303.2 us | 251.8 us | 1.20x |
| draw | rectangle 200x150 |  | 41.8 us | 45.2 us | 0.92x |
| draw | filled rectangle 200x150 |  | 4.70 ms | 4.73 ms | 0.99x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1502 ns | 1356 ns | 1.11x |
| draw | filled rectangle 320x240 |  | 10.82 ms | 10.84 ms | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 9.93 ms | 26.85 ms | 0.37x |
| draw | ellipse 200x150 |  | 381.2 us | 560.1 us | 0.68x |
| draw | filled ellipse 200x150 |  | 3.54 ms | 3.55 ms | 1.00x |
| draw | filled ellipse 16x16 |  | 35.2 us | 31.4 us | 1.12x |
| draw | filled ellipse 200x150 clipped |  | 277.8 us | 206.7 us | 1.34x |
| draw | filled ellipse 200x150 alpha |  | 7.64 ms | 20.86 ms | 0.37x |
| draw | rounded rectangle 200x150 r24x18 |  | 171.3 us | 354.8 us | 0.48x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.80 ms | 4.80 ms | 1.00x |
| draw | arc quarter 100x75 |  | 115.8 us | 729.6 us | 0.16x |
| draw | filled arc quarter 100x75 |  | 200.0 us | 807.6 us | 0.25x |
| draw | polygon star 10pt |  | 667.9 us | 590.9 us | 1.13x |
| draw | filled polygon star 10pt evenodd |  | 2.56 ms | 3.21 ms | 0.80x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.9 us | 78.5 us | 0.98x |
| fmt | 1bpp filled ellipse 200x150 |  | 389.3 us | 377.3 us | 1.03x |
| fmt | 1bpp line diagonal 290x190 |  | 295.9 us | 228.2 us | 1.30x |
| fmt | rgb888 filled rectangle 200x150 |  | 15.04 ms | 6.87 ms | 2.19x |
| fmt | rgb888 filled ellipse 200x150 |  | 11.62 ms | 6.00 ms | 1.94x |
| pixel | convert rgb888 to rgb565 x1024 |  | 274.2 us | 270.0 us | 1.02x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 470.0 us | 997.6 us | 0.47x |
| pixel | bitmap fill 320x240 |  | 10.94 ms | 10.84 ms | 1.01x |
| pixel | bitmap clear 320x240 |  | 10.82 ms | 10.84 ms | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 934.6 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.60 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 601.8 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 6.05 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 983.3 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 3.20 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.61 ms |  |
| gfx3 | math isqrt x1024 |  |  | 3.31 ms |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 162.9 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 660.1 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 748.4 us |  |
| gfx3 | math sin_deg x1024 |  |  | 219.7 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.35 ms |  |
| aa | line w1 290x190 | aa | 17.62 ms |  |  |
| aa | line w1 290x190 | aa+cache | 17.61 ms |  |  |
| aa | line w1 290x190 | canvas | 3.37 ms |  |  |
| aa | line w5 290x190 | aa | 18.57 ms |  |  |
| aa | line w5 290x190 | aa+cache | 18.56 ms |  |  |
| aa | line w5 290x190 | canvas | 4.68 ms |  |  |
| aa | line w3 short 20x6 | aa | 164.0 us |  |  |
| aa | line w3 short 20x6 | aa+cache | 153.0 us |  |  |
| aa | line w3 short 20x6 | canvas | 428.3 us |  |  |
| aa | polyline 32pt w3 round | aa | 24.40 ms |  |  |
| aa | polyline 32pt w3 round | aa+cache | 24.41 ms |  |  |
| aa | polyline 32pt w3 round | canvas | 119.84 ms |  |  |
| aa | polygon star w2 miter | aa | 7.55 ms |  |  |
| aa | polygon star w2 miter | aa+cache | 7.53 ms |  |  |
| aa | polygon star w2 miter | canvas | 14.60 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 554.2 us |  |  |
| aa | filled rrect 24x24 r6 | aa+cache | 543.4 us |  |  |
| aa | filled rrect 24x24 r6 | canvas | 439.1 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.55 ms |  |  |
| aa | filled rrect 200x150 r24 | aa+cache | 12.58 ms |  |  |
| aa | filled rrect 200x150 r24 | canvas | 12.99 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 21.37 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 21.38 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.73 ms |  |  |
| aa | filled circle r8 | aa | 218.0 us |  |  |
| aa | filled circle r8 | aa+cache | 207.1 us |  |  |
| aa | filled circle r8 | canvas | 358.8 us |  |  |
| aa | filled circle r100 | aa | 16.70 ms |  |  |
| aa | filled circle r100 | aa+cache | 16.76 ms |  |  |
| aa | filled circle r100 | canvas | 16.28 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 6.37 ms |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 6.36 ms |  |  |
| aa | arc 270deg r60 w4 | canvas | 4.38 ms |  |  |


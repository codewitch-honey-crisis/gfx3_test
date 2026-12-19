## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.2 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5772 ns | 5457 ns | 1.06x |
| sram | line diagonal 300x40 |  | 82.8 us | 59.9 us | 1.38x |
| sram | rectangle 200x40 |  | 17.2 us | 13.1 us | 1.31x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.98x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x |
| sram | ellipse 120x40 |  | 145.2 us | 85.0 us | 1.71x |
| sram | filled ellipse 120x40 |  | 111.7 us | 71.0 us | 1.57x |
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 488.6 us | 1.59x |
| sram | rounded rectangle 200x40 r20x4 |  | 110.6 us | 28.0 us | 3.95x |
| sram | filled rounded rect 200x40 r20x4 |  | 112.1 us | 69.0 us | 1.63x |
| sram | arc quarter 60x20 |  | 66.9 us | 39.8 us | 1.68x |
| sram | filled arc quarter 60x20 |  | 59.6 us | 36.4 us | 1.64x |
| sram | polygon star 10pt small |  | 108.8 us | 58.6 us | 1.86x |
| sram | filled polygon star 10pt small evenodd |  | 361.0 us | 189.2 us | 1.91x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.3 us | 5.67x |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.3 us | 1.73x |
| sram | 1bpp point x1000 |  | 443.5 us | 330.4 us | 1.34x |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 36.4 us | 1.29x |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 653.6 us | 602.3 us | 1.09x |
| sram | copy scroll 300x40 within |  | 144.6 us | 134.0 us | 1.08x |
| sram | aa line w1 300x40 | aa |  | 1.42 ms |  |
| sram | aa line w1 300x40 | aa+cache |  | 972.5 us |  |
| sram | aa line w3 short 20x6 | aa |  | 383.8 us |  |
| sram | aa line w3 short 20x6 | aa+cache |  | 234.8 us |  |
| sram | aa polyline 32pt w3 round | aa |  | 32.36 ms |  |
| sram | aa polyline 32pt w3 round | aa+cache |  | 8.86 ms |  |
| sram | aa polygon star small w2 miter | aa |  | 3.03 ms |  |
| sram | aa polygon star small w2 miter | aa+cache |  | 995.4 us |  |
| sram | aa rrect stroke 200x40 r12 w3 | aa |  | 1.05 ms |  |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache |  | 805.6 us |  |
| sram | aa arc 270deg r20 w4 | aa |  | 2.35 ms |  |
| sram | aa arc 270deg r20 w4 | aa+cache |  | 785.9 us |  |
| sram | aa filled circle r8 | aa |  | 230.2 us |  |
| sram | aa filled circle r8 | aa+cache |  | 178.0 us |  |
| sram | aa filled rrect 200x40 r12 | aa |  | 453.8 us |  |
| sram | aa filled rrect 200x40 r12 | aa+cache |  | 465.8 us |  |
| draw | point x1000 |  | 1.13 ms | 1.02 ms | 1.10x |
| draw | line horizontal 300 |  | 3120 ns | 2228 ns | 1.40x |
| draw | line vertical 220 |  | 25.1 us | 26.6 us | 0.94x |
| draw | line diagonal 290x190 |  | 265.3 us | 147.9 us | 1.79x |
| draw | line short 20x6 |  | 11.9 us | 7386 ns | 1.61x |
| draw | line mostly offscreen |  | 296.5 us | 164.7 us | 1.80x |
| draw | rectangle 200x150 |  | 42.1 us | 38.2 us | 1.10x |
| draw | filled rectangle 200x150 |  | 4.71 ms | 4.72 ms | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1490 ns | 1599 ns | 0.93x |
| draw | filled rectangle 320x240 |  | 10.81 ms | 10.82 ms | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 9.93 ms | 8.05 ms | 1.23x |
| draw | ellipse 200x150 |  | 377.0 us | 381.0 us | 0.99x |
| draw | filled ellipse 200x150 |  | 3.53 ms | 3.44 ms | 1.03x |
| draw | filled ellipse 16x16 |  | 34.5 us | 21.3 us | 1.62x |
| draw | filled ellipse 200x150 clipped |  | 286.8 us | 138.2 us | 2.08x |
| draw | filled ellipse 200x150 alpha |  | 7.65 ms | 6.04 ms | 1.27x |
| draw | rounded rectangle 200x150 r24x18 |  | 169.9 us | 110.8 us | 1.53x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.80 ms | 4.74 ms | 1.01x |
| draw | arc quarter 100x75 |  | 114.4 us | 132.6 us | 0.86x |
| draw | filled arc quarter 100x75 |  | 198.5 us | 132.3 us | 1.50x |
| draw | polygon star 10pt |  | 672.4 us | 463.2 us | 1.45x |
| draw | filled polygon star 10pt evenodd |  | 2.81 ms | 1.97 ms | 1.43x |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 39.0 us | 1.28x |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 662.7 us | 602.3 us | 1.10x |
| draw | copy scroll 300x200 within |  | 9.14 ms | 9.04 ms | 1.01x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.9 us | 77.3 us | 1.00x |
| fmt | 1bpp filled ellipse 200x150 |  | 383.3 us | 283.8 us | 1.35x |
| fmt | 1bpp line diagonal 290x190 |  | 294.3 us | 192.4 us | 1.53x |
| fmt | rgb888 filled rectangle 200x150 |  | 14.50 ms | 6.73 ms | 2.15x |
| fmt | rgb888 filled ellipse 200x150 |  | 11.60 ms | 5.63 ms | 2.06x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 332.6 us | 1.40x |
| pixel | bitmap fill 320x240 |  | 10.93 ms | 10.82 ms | 1.01x |
| pixel | bitmap clear 320x240 |  | 10.82 ms | 10.83 ms | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 339.3 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.07 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 224.5 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.75 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 703.3 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 1.97 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.49 ms |  |
| gfx3 | math isqrt x1024 |  |  | 868.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 201.4 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 666.9 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 761.3 us |  |
| gfx3 | math sin_deg x1024 |  |  | 183.7 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.27 ms |  |
| aa | line w1 290x190 | aa | 17.61 ms | 2.12 ms | 8.31x |
| aa | line w1 290x190 | aa+cache | 17.60 ms | 1.95 ms | 9.04x |
| aa | line w1 290x190 | canvas | 3.40 ms |  |  |
| aa | line w5 290x190 | aa | 18.56 ms | 2.63 ms | 7.05x |
| aa | line w5 290x190 | aa+cache | 18.55 ms | 2.54 ms | 7.31x |
| aa | line w5 290x190 | canvas | 4.70 ms |  |  |
| aa | line w3 short 20x6 | aa | 163.9 us | 389.8 us | 0.42x |
| aa | line w3 short 20x6 | aa+cache | 153.0 us | 231.4 us | 0.66x |
| aa | line w3 short 20x6 | canvas | 419.4 us |  |  |
| aa | polyline 32pt w3 round | aa | 22.72 ms | 81.84 ms | 0.28x |
| aa | polyline 32pt w3 round | aa+cache | 22.70 ms | 26.99 ms | 0.84x |
| aa | polyline 32pt w3 round | canvas | 119.56 ms |  |  |
| aa | polygon star w2 miter | aa | 7.49 ms | 13.44 ms | 0.56x |
| aa | polygon star w2 miter | aa+cache | 7.47 ms | 4.73 ms | 1.58x |
| aa | polygon star w2 miter | canvas | 14.61 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 560.2 us | 241.9 us | 2.32x |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us | 248.2 us | 2.21x |
| aa | filled rrect 24x24 r6 | canvas | 381.9 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.69 ms | 6.00 ms | 2.11x |
| aa | filled rrect 200x150 r24 | aa+cache | 12.73 ms | 5.83 ms | 2.18x |
| aa | filled rrect 200x150 r24 | canvas | 12.97 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 21.37 ms | 4.35 ms | 4.92x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 21.39 ms | 2.56 ms | 8.37x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.78 ms |  |  |
| aa | filled circle r8 | aa | 224.0 us | 230.3 us | 0.97x |
| aa | filled circle r8 | aa+cache | 213.1 us | 178.9 us | 1.19x |
| aa | filled circle r8 | canvas | 321.9 us |  |  |
| aa | filled circle r100 | aa | 16.70 ms | 9.00 ms | 1.86x |
| aa | filled circle r100 | aa+cache | 16.75 ms | 7.34 ms | 2.28x |
| aa | filled circle r100 | canvas | 16.26 ms |  |  |
| aa | filled arc 270deg r60 | aa | 9.13 ms | 2.40 ms | 3.80x |
| aa | filled arc 270deg r60 | aa+cache | 9.16 ms | 1.42 ms | 6.46x |
| aa | filled arc 270deg r60 | canvas | 4.73 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 5.72 ms | 7.81 ms | 0.73x |
| aa | arc 270deg r60 w4 | aa+cache | 5.71 ms | 2.08 ms | 2.74x |
| aa | arc 270deg r60 w4 | canvas | 4.46 ms |  |  |
| aa | filled polygon star 10pt | canvas | 11.45 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.50 ms |  |  |
| aa | filled path heart 2 cubics | canvas | 9.99 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 16.41 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 8.46 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 4.25 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 3.79 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 4.29 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 3.86 ms |  |
| aa | stroke circle r100 w3 | aa |  | 10.86 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 4.58 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 407.13 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 63.59 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 27.85 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 5.53 ms |  |
| aa | filled path heart 2 cubics | aa |  | 6.58 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 3.84 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 9.09 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 20.81 ms |  |
| aa | filled path cloud 7 quads | aa |  | 3.57 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 12.01 ms |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 20.82 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 23.85 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 3.94 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 20.59 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.76 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 4.19 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 7.11 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 7.07 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.00 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.61 ms | 17.60 ms | 3.40 ms | 2.12 ms | 1.95 ms | 8.31x | 9.04x | 1.75x |
| line w5 290x190 | 18.56 ms | 18.55 ms | 4.70 ms | 2.63 ms | 2.54 ms | 7.05x | 7.31x | 1.85x |
| line w3 short 20x6 | 163.9 us | 153.0 us | 419.4 us | 389.8 us | 231.4 us | 0.42x | 0.66x | 1.81x |
| polyline 32pt w3 round | 22.72 ms | 22.70 ms | 119.56 ms | 81.84 ms | 26.99 ms | 0.28x | 0.84x | 4.43x |
| polygon star w2 miter | 7.49 ms | 7.47 ms | 14.61 ms | 13.44 ms | 4.73 ms | 0.56x | 1.58x | 3.09x |
| filled rrect 24x24 r6 | 560.2 us | 549.2 us | 381.9 us | 241.9 us | 248.2 us | 2.32x | 2.21x | 1.54x |
| filled rrect 200x150 r24 | 12.69 ms | 12.73 ms | 12.97 ms | 6.00 ms | 5.83 ms | 2.11x | 2.18x | 2.22x |
| rrect stroke 200x150 r24 w3 | 21.37 ms | 21.39 ms | 4.78 ms | 4.35 ms | 2.56 ms | 4.92x | 8.37x | 1.87x |
| filled circle r8 | 224.0 us | 213.1 us | 321.9 us | 230.3 us | 178.9 us | 0.97x | 1.19x | 1.80x |
| filled circle r100 | 16.70 ms | 16.75 ms | 16.26 ms | 9.00 ms | 7.34 ms | 1.86x | 2.28x | 2.21x |
| filled arc 270deg r60 | 9.13 ms | 9.16 ms | 4.73 ms | 2.40 ms | 1.42 ms | 3.80x | 6.46x | 3.33x |
| arc 270deg r60 w4 | 5.72 ms | 5.71 ms | 4.46 ms | 7.81 ms | 2.08 ms | 0.73x | 2.74x | 2.14x |
| filled polygon star 10pt |  |  | 11.45 ms | 4.25 ms | 3.79 ms |  |  | 3.02x |
| filled polygon star 10pt evenodd |  |  | 11.50 ms | 4.29 ms | 3.86 ms |  |  | 2.98x |
| filled path heart 2 cubics |  |  | 9.99 ms | 6.58 ms | 3.84 ms |  |  | 2.60x |
| filled path circle r100 2 arcs |  |  | 16.41 ms | 9.09 ms | 20.81 ms |  |  | 0.79x |
| filled path cloud 7 quads |  |  | 8.46 ms | 3.57 ms | 12.01 ms |  |  | 0.70x |
| stroke circle r100 w3 |  |  |  | 10.86 ms | 4.58 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 407.13 ms | 63.59 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 27.85 ms | 5.53 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 20.82 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 23.85 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 3.94 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 20.59 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.76 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 4.19 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 7.11 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 7.07 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.00 ms |  |  |  |


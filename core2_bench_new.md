## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.1 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5742 ns | 5436 ns | 1.06x |
| sram | line diagonal 300x40 |  | 82.7 us | 59.9 us | 1.38x |
| sram | rectangle 200x40 |  | 17.1 us | 13.0 us | 1.32x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.97x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x |
| sram | ellipse 120x40 |  | 148.3 us | 84.8 us | 1.75x |
| sram | filled ellipse 120x40 |  | 111.9 us | 70.8 us | 1.58x |
| sram | filled ellipse 120x40 alpha |  | 775.0 us | 488.4 us | 1.59x |
| sram | rounded rectangle 200x40 r20x4 |  | 114.0 us | 27.8 us | 4.09x |
| sram | filled rounded rect 200x40 r20x4 |  | 111.3 us | 68.8 us | 1.62x |
| sram | arc quarter 60x20 |  | 68.4 us | 39.8 us | 1.72x |
| sram | filled arc quarter 60x20 |  | 59.2 us | 36.4 us | 1.62x |
| sram | polygon star 10pt small |  | 108.8 us | 58.6 us | 1.86x |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 189.1 us | 1.91x |
| sram | aa line w1 300x40 | aa | 4.12 ms | 1.25 ms | 3.28x |
| sram | aa line w1 300x40 | aa+cache | 4.11 ms | 611.3 us | 6.72x |
| sram | aa line w3 short 20x6 | aa | 163.9 us | 203.4 us | 0.81x |
| sram | aa line w3 short 20x6 | aa+cache | 152.9 us | 203.6 us | 0.75x |
| sram | aa polyline 32pt w3 round | aa | 6.77 ms | 28.47 ms | 0.24x |
| sram | aa polyline 32pt w3 round | aa+cache | 6.76 ms | 4.35 ms | 1.55x |
| sram | aa polygon star small w2 miter | aa | 1.65 ms | 2.04 ms | 0.81x |
| sram | aa polygon star small w2 miter | aa+cache | 1.64 ms | 681.3 us | 2.40x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 7.67 ms | 1.63 ms | 4.70x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 7.66 ms | 514.7 us | 14.88x |
| sram | aa arc 270deg r20 w4 | aa | 1.51 ms | 2.30 ms | 0.66x |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.50 ms | 690.7 us | 2.17x |
| sram | aa filled circle r8 | aa | 217.9 us | 160.0 us | 1.36x |
| sram | aa filled circle r8 | aa+cache | 207.0 us | 160.2 us | 1.29x |
| sram | aa filled rrect 200x40 r12 | aa | 2.86 ms | 689.7 us | 4.14x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.85 ms | 350.2 us | 8.12x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.2 us | 5.67x |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.2 us | 1.73x |
| sram | 1bpp point x1000 |  | 447.6 us | 330.4 us | 1.35x |
| sram | copy 565 to 565 64x40 |  | 46.9 us | 36.4 us | 1.29x |
| sram | copy 888 to 565 64x40 |  | 1.83 ms | 433.4 us | 4.23x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 652.5 us | 608.2 us | 1.07x |
| sram | copy scroll 300x40 within |  | 144.5 us | 134.0 us | 1.08x |
| draw | point x1000 |  | 1.11 ms | 1.05 ms | 1.05x |
| draw | line horizontal 300 |  | 3115 ns | 2228 ns | 1.40x |
| draw | line vertical 220 |  | 24.9 us | 26.8 us | 0.93x |
| draw | line diagonal 290x190 |  | 268.3 us | 146.1 us | 1.84x |
| draw | line short 20x6 |  | 11.9 us | 7386 ns | 1.61x |
| draw | line mostly offscreen |  | 301.4 us | 165.8 us | 1.82x |
| draw | rectangle 200x150 |  | 42.9 us | 39.1 us | 1.10x |
| draw | filled rectangle 200x150 |  | 4.75 ms | 4.74 ms | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1485 ns | 1598 ns | 0.93x |
| draw | filled rectangle 320x240 |  | 10.88 ms | 10.83 ms | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 9.98 ms | 8.07 ms | 1.24x |
| draw | ellipse 200x150 |  | 386.1 us | 381.0 us | 1.01x |
| draw | filled ellipse 200x150 |  | 3.54 ms | 3.45 ms | 1.03x |
| draw | filled ellipse 16x16 |  | 34.7 us | 21.2 us | 1.64x |
| draw | filled ellipse 200x150 clipped |  | 292.6 us | 134.3 us | 2.18x |
| draw | filled ellipse 200x150 alpha |  | 7.66 ms | 6.05 ms | 1.27x |
| draw | rounded rectangle 200x150 r24x18 |  | 178.0 us | 111.1 us | 1.60x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.83 ms | 4.75 ms | 1.02x |
| draw | arc quarter 100x75 |  | 115.7 us | 126.5 us | 0.92x |
| draw | filled arc quarter 100x75 |  | 198.3 us | 131.6 us | 1.51x |
| draw | polygon star 10pt |  | 678.4 us | 468.0 us | 1.45x |
| draw | filled polygon star 10pt evenodd |  | 2.83 ms | 1.99 ms | 1.43x |
| draw | copy 565 to 565 64x40 |  | 49.6 us | 39.0 us | 1.27x |
| draw | copy 888 to 565 64x40 |  | 1.83 ms | 433.4 us | 4.23x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 661.6 us | 608.2 us | 1.09x |
| draw | copy scroll 300x200 within |  | 9.18 ms | 9.04 ms | 1.02x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.9 us |  |  |
| fmt | 1bpp filled ellipse 200x150 |  | 383.3 us |  |  |
| fmt | 1bpp line diagonal 290x190 |  | 295.5 us |  |  |
| fmt | rgb888 filled rectangle 200x150 |  | 15.66 ms |  |  |
| fmt | rgb888 filled ellipse 200x150 |  | 11.62 ms |  |  |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 332.6 us | 1.40x |
| pixel | bitmap fill 320x240 |  | 11.00 ms | 10.83 ms | 1.02x |
| pixel | bitmap clear 320x240 |  | 10.88 ms | 10.83 ms | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 341.2 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.10 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 172.0 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.76 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 711.0 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.00 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.50 ms |  |
| gfx3 | math isqrt x1024 |  |  | 868.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 201.4 us |  |
| aa | line w1 290x190 | aa | 17.62 ms | 1.88 ms | 9.36x |
| aa | line w1 290x190 | aa+cache | 17.62 ms | 1.45 ms | 12.16x |
| aa | line w1 290x190 | canvas | 3.40 ms |  |  |
| aa | line w5 290x190 | aa | 18.57 ms | 3.43 ms | 5.41x |
| aa | line w5 290x190 | aa+cache | 18.56 ms | 2.04 ms | 9.10x |
| aa | line w5 290x190 | canvas | 4.71 ms |  |  |
| aa | line w3 short 20x6 | aa | 164.2 us | 194.3 us | 0.85x |
| aa | line w3 short 20x6 | aa+cache | 153.3 us | 207.1 us | 0.74x |
| aa | line w3 short 20x6 | canvas | 475.1 us |  |  |
| aa | polyline 32pt w3 round | aa | 23.60 ms | 73.81 ms | 0.32x |
| aa | polyline 32pt w3 round | aa+cache | 23.61 ms | 17.36 ms | 1.36x |
| aa | polyline 32pt w3 round | canvas | 120.24 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 16.54 ms | 19.88 ms | 0.83x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 16.51 ms | 4.17 ms | 3.96x |
| aa | graph 101pt w4 bevel alpha | canvas | 14.20 ms |  |  |
| aa | graph tail 5pt clipped | aa | 301.9 us | 186.7 us | 1.62x |
| aa | graph tail 5pt clipped | aa+cache | 282.6 us | 190.5 us | 1.48x |
| aa | graph tail 5pt clipped | canvas | 618.4 us |  |  |
| aa | polygon star w2 miter | aa | 7.87 ms | 9.81 ms | 0.80x |
| aa | polygon star w2 miter | aa+cache | 7.84 ms | 3.22 ms | 2.44x |
| aa | polygon star w2 miter | canvas | 14.72 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 560.2 us | 185.8 us | 3.02x |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us | 179.8 us | 3.05x |
| aa | filled rrect 24x24 r6 | canvas | 423.3 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.72 ms | 6.80 ms | 1.87x |
| aa | filled rrect 200x150 r24 | aa+cache | 12.75 ms | 5.67 ms | 2.25x |
| aa | filled rrect 200x150 r24 | canvas | 13.04 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 26.54 ms | 6.13 ms | 4.33x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 26.57 ms | 1.82 ms | 14.57x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.88 ms |  |  |
| aa | filled circle r8 | aa | 218.4 us | 172.2 us | 1.27x |
| aa | filled circle r8 | aa+cache | 208.2 us | 161.7 us | 1.29x |
| aa | filled circle r8 | canvas | 346.6 us |  |  |
| aa | filled circle r100 | aa | 16.73 ms | 10.54 ms | 1.59x |
| aa | filled circle r100 | aa+cache | 16.78 ms | 6.86 ms | 2.45x |
| aa | filled circle r100 | canvas | 16.33 ms |  |  |
| aa | filled arc 270deg r60 | aa | 9.15 ms | 3.19 ms | 2.87x |
| aa | filled arc 270deg r60 | aa+cache | 9.19 ms | 1.19 ms | 7.71x |
| aa | filled arc 270deg r60 | canvas | 4.78 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 6.78 ms | 8.10 ms | 0.84x |
| aa | arc 270deg r60 w4 | aa+cache | 6.77 ms | 1.51 ms | 4.49x |
| aa | arc 270deg r60 w4 | canvas | 4.54 ms |  |  |
| aa | filled polygon star 10pt | canvas | 11.51 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.56 ms |  |  |
| aa | paint rrect 200x150 linear | canvas | 22.06 ms |  |  |
| aa | paint rrect 200x150 radial | canvas | 35.23 ms |  |  |
| aa | paint rrect 200x150 texture | canvas | 25.39 ms |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 35.23 ms |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 36.28 ms |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 23.85 ms |  |  |
| aa | paint circle r100 linear alpha | canvas | 30.66 ms |  |  |
| aa | paint rrect 24x24 linear | canvas | 976.7 us |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 10.48 ms |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 35.99 ms |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1205.35 ms | 92.54 ms | 13.03x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1650.03 ms | 285.13 ms | 5.79x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 39.54 ms | 26.58 ms | 1.49x |
| aa | filled path heart 2 cubics | canvas | 10.02 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 16.40 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 8.49 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 5.14 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 3.30 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 5.18 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 3.36 ms |  |
| aa | paint rrect 200x150 linear | aa |  | 35.22 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 22.15 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 44.99 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 35.89 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 25.43 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 25.75 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 58.69 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 48.19 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 41.85 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 32.50 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 104.39 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 104.67 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 27.59 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 27.90 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 36.65 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 22.90 ms |  |
| aa | paint circle r100 linear alpha | aa |  | 43.16 ms |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 27.33 ms |  |
| aa | paint rrect 24x24 linear | aa |  | 987.7 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 846.2 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 12.71 ms |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 6.85 ms |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 27.09 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 285.66 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 92.93 ms |  |
| aa | stroke circle r100 w3 | aa |  | 15.55 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 3.08 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 426.15 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 48.45 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 11.77 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 3.65 ms |  |
| aa | filled path heart 2 cubics | aa |  | 7.69 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 3.46 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 10.66 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 7.06 ms |  |
| aa | filled path cloud 7 quads | aa |  | 4.86 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 2.83 ms |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 4.95 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 10.33 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 3.54 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 6.95 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.78 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 3.71 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 6.64 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 6.62 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.08 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.62 ms | 17.62 ms | 3.40 ms | 1.88 ms | 1.45 ms | 9.36x | 12.16x | 2.35x |
| line w5 290x190 | 18.57 ms | 18.56 ms | 4.71 ms | 3.43 ms | 2.04 ms | 5.41x | 9.10x | 2.31x |
| line w3 short 20x6 | 164.2 us | 153.3 us | 475.1 us | 194.3 us | 207.1 us | 0.85x | 0.74x | 2.29x |
| polyline 32pt w3 round | 23.60 ms | 23.61 ms | 120.24 ms | 73.81 ms | 17.36 ms | 0.32x | 1.36x | 6.92x |
| graph 101pt w4 bevel alpha | 16.54 ms | 16.51 ms | 14.20 ms | 19.88 ms | 4.17 ms | 0.83x | 3.96x | 3.41x |
| graph tail 5pt clipped | 301.9 us | 282.6 us | 618.4 us | 186.7 us | 190.5 us | 1.62x | 1.48x | 3.25x |
| polygon star w2 miter | 7.87 ms | 7.84 ms | 14.72 ms | 9.81 ms | 3.22 ms | 0.80x | 2.44x | 4.58x |
| filled rrect 24x24 r6 | 560.2 us | 549.2 us | 423.3 us | 185.8 us | 179.8 us | 3.02x | 3.05x | 2.35x |
| filled rrect 200x150 r24 | 12.72 ms | 12.75 ms | 13.04 ms | 6.80 ms | 5.67 ms | 1.87x | 2.25x | 2.30x |
| rrect stroke 200x150 r24 w3 | 26.54 ms | 26.57 ms | 4.88 ms | 6.13 ms | 1.82 ms | 4.33x | 14.57x | 2.68x |
| filled circle r8 | 218.4 us | 208.2 us | 346.6 us | 172.2 us | 161.7 us | 1.27x | 1.29x | 2.14x |
| filled circle r100 | 16.73 ms | 16.78 ms | 16.33 ms | 10.54 ms | 6.86 ms | 1.59x | 2.45x | 2.38x |
| filled arc 270deg r60 | 9.15 ms | 9.19 ms | 4.78 ms | 3.19 ms | 1.19 ms | 2.87x | 7.71x | 4.00x |
| arc 270deg r60 w4 | 6.78 ms | 6.77 ms | 4.54 ms | 8.10 ms | 1.51 ms | 0.84x | 4.49x | 3.01x |
| filled polygon star 10pt |  |  | 11.51 ms | 5.14 ms | 3.30 ms |  |  | 3.49x |
| filled polygon star 10pt evenodd |  |  | 11.56 ms | 5.18 ms | 3.36 ms |  |  | 3.44x |
| paint rrect 200x150 linear |  |  | 22.06 ms | 35.22 ms | 22.15 ms |  |  | 1.00x |
| paint rrect 200x150 radial |  |  | 35.23 ms | 44.99 ms | 35.89 ms |  |  | 0.98x |
| paint rrect 200x150 texture |  |  | 25.39 ms | 25.43 ms | 25.75 ms |  |  | 0.99x |
| paint rrect 200x150 radial focal |  |  | 35.23 ms | 58.69 ms | 48.19 ms |  |  | 0.73x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 36.28 ms | 27.59 ms | 27.90 ms |  |  | 1.30x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 23.85 ms | 36.65 ms | 22.90 ms |  |  | 1.04x |
| paint circle r100 linear alpha |  |  | 30.66 ms | 43.16 ms | 27.33 ms |  |  | 1.12x |
| paint rrect 24x24 linear |  |  | 976.7 us | 987.7 us | 846.2 us |  |  | 1.15x |
| paint stroke rrect 200x150 w8 linear |  |  | 10.48 ms | 12.71 ms | 6.85 ms |  |  | 1.53x |
| paint stretch 32x32 to 200x150 nearest | 39.54 ms |  | 35.99 ms | 26.58 ms | 27.09 ms | 1.49x |  | 1.33x |
| paint stretch 32x32 to 200x150 bilinear | 1205.35 ms |  |  | 92.54 ms | 92.93 ms | 13.03x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1650.03 ms |  |  | 285.13 ms | 285.66 ms | 5.79x |  |  |
| filled path heart 2 cubics |  |  | 10.02 ms | 7.69 ms | 3.46 ms |  |  | 2.89x |
| filled path circle r100 2 arcs |  |  | 16.40 ms | 10.66 ms | 7.06 ms |  |  | 2.32x |
| filled path cloud 7 quads |  |  | 8.49 ms | 4.86 ms | 2.83 ms |  |  | 3.00x |
| paint rrect 200x150 conic |  |  |  | 41.85 ms | 32.50 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 104.39 ms | 104.67 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 15.55 ms | 3.08 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 426.15 ms | 48.45 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 11.77 ms | 3.65 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 4.95 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 10.33 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 3.54 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 6.95 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.78 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 3.71 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 6.64 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 6.62 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.08 ms |  |  |  |


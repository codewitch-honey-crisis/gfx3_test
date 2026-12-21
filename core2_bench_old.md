## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.1 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5738 ns | 5436 ns | 1.06x |
| sram | line diagonal 300x40 |  | 82.7 us | 59.9 us | 1.38x |
| sram | rectangle 200x40 |  | 17.1 us | 13.0 us | 1.32x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.97x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x |
| sram | ellipse 120x40 |  | 145.2 us | 84.8 us | 1.71x |
| sram | filled ellipse 120x40 |  | 111.7 us | 70.8 us | 1.58x |
| sram | filled ellipse 120x40 alpha |  | 776.6 us | 488.4 us | 1.59x |
| sram | rounded rectangle 200x40 r20x4 |  | 113.3 us | 27.8 us | 4.07x |
| sram | filled rounded rect 200x40 r20x4 |  | 111.8 us | 68.8 us | 1.62x |
| sram | arc quarter 60x20 |  | 67.5 us | 39.8 us | 1.70x |
| sram | filled arc quarter 60x20 |  | 59.5 us | 36.4 us | 1.63x |
| sram | polygon star 10pt small |  | 108.8 us | 58.6 us | 1.86x |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 189.1 us | 1.91x |
| sram | aa line w1 300x40 | aa | 4.12 ms | 1.22 ms | 3.36x |
| sram | aa line w1 300x40 | aa+cache | 4.11 ms | 614.3 us | 6.68x |
| sram | aa line w3 short 20x6 | aa | 165.5 us | 191.2 us | 0.87x |
| sram | aa line w3 short 20x6 | aa+cache | 154.4 us | 194.5 us | 0.79x |
| sram | aa polyline 32pt w3 round | aa | 6.77 ms | 28.01 ms | 0.24x |
| sram | aa polyline 32pt w3 round | aa+cache | 6.76 ms | 4.35 ms | 1.55x |
| sram | aa polygon star small w2 miter | aa | 1.64 ms | 2.04 ms | 0.81x |
| sram | aa polygon star small w2 miter | aa+cache | 1.62 ms | 760.7 us | 2.13x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 7.67 ms | 1.28 ms | 5.97x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 7.66 ms | 514.7 us | 14.88x |
| sram | aa arc 270deg r20 w4 | aa | 1.51 ms | 2.23 ms | 0.68x |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.50 ms | 658.2 us | 2.28x |
| sram | aa filled circle r8 | aa | 217.9 us | 153.8 us | 1.42x |
| sram | aa filled circle r8 | aa+cache | 207.0 us | 154.1 us | 1.34x |
| sram | aa filled rrect 200x40 r12 | aa | 2.86 ms | 647.9 us | 4.41x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.85 ms | 344.1 us | 8.27x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.2 us | 5.67x |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.2 us | 1.73x |
| sram | 1bpp point x1000 |  | 443.5 us | 330.4 us | 1.34x |
| sram | copy 565 to 565 64x40 |  | 46.9 us | 36.4 us | 1.29x |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 653.6 us | 608.2 us | 1.07x |
| sram | copy scroll 300x40 within |  | 144.4 us | 134.0 us | 1.08x |
| draw | point x1000 |  | 1.14 ms | 1.03 ms | 1.10x |
| draw | line horizontal 300 |  | 3107 ns | 2228 ns | 1.39x |
| draw | line vertical 220 |  | 24.7 us | 27.0 us | 0.92x |
| draw | line diagonal 290x190 |  | 268.8 us | 145.3 us | 1.85x |
| draw | line short 20x6 |  | 11.9 us | 7386 ns | 1.60x |
| draw | line mostly offscreen |  | 302.3 us | 166.7 us | 1.81x |
| draw | rectangle 200x150 |  | 42.5 us | 38.6 us | 1.10x |
| draw | filled rectangle 200x150 |  | 4.74 ms | 4.71 ms | 1.01x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1477 ns | 1598 ns | 0.92x |
| draw | filled rectangle 320x240 |  | 10.89 ms | 10.82 ms | 1.01x |
| draw | filled rectangle 200x150 alpha |  | 9.97 ms | 8.05 ms | 1.24x |
| draw | ellipse 200x150 |  | 378.6 us | 376.6 us | 1.01x |
| draw | filled ellipse 200x150 |  | 3.54 ms | 3.44 ms | 1.03x |
| draw | filled ellipse 16x16 |  | 34.5 us | 21.2 us | 1.63x |
| draw | filled ellipse 200x150 clipped |  | 292.1 us | 139.2 us | 2.10x |
| draw | filled ellipse 200x150 alpha |  | 7.67 ms | 6.04 ms | 1.27x |
| draw | rounded rectangle 200x150 r24x18 |  | 174.3 us | 109.7 us | 1.59x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.83 ms | 4.73 ms | 1.02x |
| draw | arc quarter 100x75 |  | 115.5 us | 132.6 us | 0.87x |
| draw | filled arc quarter 100x75 |  | 203.8 us | 138.5 us | 1.47x |
| draw | polygon star 10pt |  | 667.9 us | 459.0 us | 1.46x |
| draw | filled polygon star 10pt evenodd |  | 2.85 ms | 2.00 ms | 1.42x |
| draw | copy 565 to 565 64x40 |  | 49.9 us | 39.0 us | 1.28x |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.36x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 666.7 us | 608.2 us | 1.10x |
| draw | copy scroll 300x200 within |  | 9.21 ms | 9.04 ms | 1.02x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.9 us |  |  |
| fmt | 1bpp filled ellipse 200x150 |  | 383.3 us |  |  |
| fmt | 1bpp line diagonal 290x190 |  | 295.4 us |  |  |
| fmt | rgb888 filled rectangle 200x150 |  | 15.67 ms |  |  |
| fmt | rgb888 filled ellipse 200x150 |  | 11.62 ms |  |  |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 332.6 us | 1.40x |
| pixel | bitmap fill 320x240 |  | 11.01 ms | 10.82 ms | 1.02x |
| pixel | bitmap clear 320x240 |  | 10.89 ms | 10.83 ms | 1.01x |
| gfx3 | arc 270deg 200x150 |  |  | 337.4 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.08 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 172.0 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.76 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 696.6 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.00 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.49 ms |  |
| gfx3 | math isqrt x1024 |  |  | 868.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 201.4 us |  |
| aa | line w1 290x190 | aa | 17.63 ms | 1.85 ms | 9.52x |
| aa | line w1 290x190 | aa+cache | 17.61 ms | 1.44 ms | 12.19x |
| aa | line w1 290x190 | canvas | 3.45 ms |  |  |
| aa | line w5 290x190 | aa | 18.57 ms | 3.15 ms | 5.90x |
| aa | line w5 290x190 | aa+cache | 18.56 ms | 2.03 ms | 9.16x |
| aa | line w5 290x190 | canvas | 4.75 ms |  |  |
| aa | line w3 short 20x6 | aa | 165.5 us | 181.9 us | 0.91x |
| aa | line w3 short 20x6 | aa+cache | 154.4 us | 185.7 us | 0.83x |
| aa | line w3 short 20x6 | canvas | 458.9 us |  |  |
| aa | polyline 32pt w3 round | aa | 23.60 ms | 73.11 ms | 0.32x |
| aa | polyline 32pt w3 round | aa+cache | 23.60 ms | 17.38 ms | 1.36x |
| aa | polyline 32pt w3 round | canvas | 120.18 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 16.61 ms | 19.80 ms | 0.84x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 16.60 ms | 4.21 ms | 3.94x |
| aa | graph 101pt w4 bevel alpha | canvas | 14.27 ms |  |  |
| aa | graph tail 5pt clipped | aa | 300.5 us | 189.9 us | 1.58x |
| aa | graph tail 5pt clipped | aa+cache | 281.2 us | 199.8 us | 1.41x |
| aa | graph tail 5pt clipped | canvas | 634.9 us |  |  |
| aa | polygon star w2 miter | aa | 7.88 ms | 9.45 ms | 0.83x |
| aa | polygon star w2 miter | aa+cache | 7.84 ms | 3.25 ms | 2.41x |
| aa | polygon star w2 miter | canvas | 14.73 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 561.0 us | 173.6 us | 3.23x |
| aa | filled rrect 24x24 r6 | aa+cache | 551.1 us | 173.7 us | 3.17x |
| aa | filled rrect 24x24 r6 | canvas | 421.6 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.71 ms | 6.56 ms | 1.94x |
| aa | filled rrect 200x150 r24 | aa+cache | 12.75 ms | 5.65 ms | 2.26x |
| aa | filled rrect 200x150 r24 | canvas | 13.03 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 26.54 ms | 4.91 ms | 5.41x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 26.56 ms | 1.81 ms | 14.64x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.82 ms |  |  |
| aa | filled circle r8 | aa | 217.9 us | 160.0 us | 1.36x |
| aa | filled circle r8 | aa+cache | 207.0 us | 154.7 us | 1.34x |
| aa | filled circle r8 | canvas | 355.9 us |  |  |
| aa | filled circle r100 | aa | 16.74 ms | 10.67 ms | 1.57x |
| aa | filled circle r100 | aa+cache | 16.79 ms | 6.85 ms | 2.45x |
| aa | filled circle r100 | canvas | 16.34 ms |  |  |
| aa | filled arc 270deg r60 | aa | 9.12 ms | 3.34 ms | 2.73x |
| aa | filled arc 270deg r60 | aa+cache | 9.16 ms | 1.20 ms | 7.63x |
| aa | filled arc 270deg r60 | canvas | 4.76 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 6.78 ms | 7.83 ms | 0.87x |
| aa | arc 270deg r60 w4 | aa+cache | 6.77 ms | 1.51 ms | 4.49x |
| aa | arc 270deg r60 w4 | canvas | 4.50 ms |  |  |
| aa | filled polygon star 10pt | canvas | 11.55 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.59 ms |  |  |
| aa | paint rrect 200x150 linear | canvas | 22.02 ms |  |  |
| aa | paint rrect 200x150 radial | canvas | 35.24 ms |  |  |
| aa | paint rrect 200x150 texture | canvas | 25.39 ms |  |  |
| aa | filled path heart 2 cubics | canvas | 10.05 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 16.41 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 8.49 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 5.00 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 3.30 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 5.00 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 3.36 ms |  |
| aa | paint rrect 200x150 linear | aa |  | 34.96 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 22.12 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 44.33 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 35.88 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 25.20 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 24.92 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 142.75 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 132.86 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 41.63 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 32.18 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 104.05 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 103.85 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 27.33 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 27.11 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 36.41 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 22.88 ms |  |
| aa | paint circle r100 linear alpha | aa |  | 43.16 ms |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 27.30 ms |  |
| aa | paint rrect 24x24 linear | aa |  | 966.7 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 834.8 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 11.79 ms |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 6.86 ms |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa |  | 26.32 ms |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 26.65 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa |  | 284.89 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 286.10 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa |  | 92.18 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 92.46 ms |  |
| aa | stroke circle r100 w3 | aa |  | 12.05 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 3.10 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 423.59 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 48.52 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 11.49 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 3.67 ms |  |
| aa | filled path heart 2 cubics | aa |  | 7.48 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 3.44 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 10.33 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 7.08 ms |  |
| aa | filled path cloud 7 quads | aa |  | 4.38 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 2.82 ms |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 4.94 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 10.32 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 3.53 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 6.93 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.77 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 3.69 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 6.63 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 6.60 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.07 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.63 ms | 17.61 ms | 3.45 ms | 1.85 ms | 1.44 ms | 9.52x | 12.19x | 2.39x |
| line w5 290x190 | 18.57 ms | 18.56 ms | 4.75 ms | 3.15 ms | 2.03 ms | 5.90x | 9.16x | 2.34x |
| line w3 short 20x6 | 165.5 us | 154.4 us | 458.9 us | 181.9 us | 185.7 us | 0.91x | 0.83x | 2.47x |
| polyline 32pt w3 round | 23.60 ms | 23.60 ms | 120.18 ms | 73.11 ms | 17.38 ms | 0.32x | 1.36x | 6.92x |
| graph 101pt w4 bevel alpha | 16.61 ms | 16.60 ms | 14.27 ms | 19.80 ms | 4.21 ms | 0.84x | 3.94x | 3.39x |
| graph tail 5pt clipped | 300.5 us | 281.2 us | 634.9 us | 189.9 us | 199.8 us | 1.58x | 1.41x | 3.18x |
| polygon star w2 miter | 7.88 ms | 7.84 ms | 14.73 ms | 9.45 ms | 3.25 ms | 0.83x | 2.41x | 4.53x |
| filled rrect 24x24 r6 | 561.0 us | 551.1 us | 421.6 us | 173.6 us | 173.7 us | 3.23x | 3.17x | 2.43x |
| filled rrect 200x150 r24 | 12.71 ms | 12.75 ms | 13.03 ms | 6.56 ms | 5.65 ms | 1.94x | 2.26x | 2.31x |
| rrect stroke 200x150 r24 w3 | 26.54 ms | 26.56 ms | 4.82 ms | 4.91 ms | 1.81 ms | 5.41x | 14.64x | 2.66x |
| filled circle r8 | 217.9 us | 207.0 us | 355.9 us | 160.0 us | 154.7 us | 1.36x | 1.34x | 2.30x |
| filled circle r100 | 16.74 ms | 16.79 ms | 16.34 ms | 10.67 ms | 6.85 ms | 1.57x | 2.45x | 2.39x |
| filled arc 270deg r60 | 9.12 ms | 9.16 ms | 4.76 ms | 3.34 ms | 1.20 ms | 2.73x | 7.63x | 3.97x |
| arc 270deg r60 w4 | 6.78 ms | 6.77 ms | 4.50 ms | 7.83 ms | 1.51 ms | 0.87x | 4.49x | 2.98x |
| filled polygon star 10pt |  |  | 11.55 ms | 5.00 ms | 3.30 ms |  |  | 3.50x |
| filled polygon star 10pt evenodd |  |  | 11.59 ms | 5.00 ms | 3.36 ms |  |  | 3.45x |
| paint rrect 200x150 linear |  |  | 22.02 ms | 34.96 ms | 22.12 ms |  |  | 1.00x |
| paint rrect 200x150 radial |  |  | 35.24 ms | 44.33 ms | 35.88 ms |  |  | 0.98x |
| paint rrect 200x150 texture |  |  | 25.39 ms | 25.20 ms | 24.92 ms |  |  | 1.02x |
| filled path heart 2 cubics |  |  | 10.05 ms | 7.48 ms | 3.44 ms |  |  | 2.92x |
| filled path circle r100 2 arcs |  |  | 16.41 ms | 10.33 ms | 7.08 ms |  |  | 2.32x |
| filled path cloud 7 quads |  |  | 8.49 ms | 4.38 ms | 2.82 ms |  |  | 3.02x |
| paint rrect 200x150 radial focal |  |  |  | 142.75 ms | 132.86 ms |  |  |  |
| paint rrect 200x150 conic |  |  |  | 41.63 ms | 32.18 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 104.05 ms | 103.85 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg nearest |  |  |  | 27.33 ms | 27.11 ms |  |  |  |
| paint rrect 200x150 linear repeat 5 stops |  |  |  | 36.41 ms | 22.88 ms |  |  |  |
| paint circle r100 linear alpha |  |  |  | 43.16 ms | 27.30 ms |  |  |  |
| paint rrect 24x24 linear |  |  |  | 966.7 us | 834.8 us |  |  |  |
| paint stroke rrect 200x150 w8 linear |  |  |  | 11.79 ms | 6.86 ms |  |  |  |
| paint stretch 32x32 to 200x150 nearest |  |  |  | 26.32 ms | 26.65 ms |  |  |  |
| paint stretch 32x32 to 200x150 bicubic |  |  |  | 284.89 ms | 286.10 ms |  |  |  |
| paint stretch 32x32 to 200x150 bilinear |  |  |  | 92.18 ms | 92.46 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 12.05 ms | 3.10 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 423.59 ms | 48.52 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 11.49 ms | 3.67 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 4.94 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 10.32 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 3.53 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 6.93 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.77 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 3.69 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 6.63 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 6.60 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.07 ms |  |  |  |


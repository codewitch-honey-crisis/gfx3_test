## esp8266@160MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 249.3 us | 289.2 us | 0.86x |
| sram | point x1000 |  | 1.24 ms | 1.04 ms | 1.19x |
| sram | line vertical 40 |  | 8038 ns | 4757 ns | 1.69x |
| sram | line diagonal 300x40 |  | 159.2 us | 86.7 us | 1.84x |
| sram | rectangle 200x40 |  | 30.7 us | 17.6 us | 1.74x |
| sram | filled rectangle 200x40 |  | 134.1 us | 156.8 us | 0.86x |
| sram | filled rectangle 200x40 alpha |  | 1.98 ms | 985.0 us | 2.01x |
| sram | ellipse 120x40 |  | 187.2 us | 120.8 us | 1.55x |
| sram | filled ellipse 120x40 |  | 244.1 us | 152.1 us | 1.61x |
| sram | filled ellipse 120x40 alpha |  | 1.16 ms | 546.6 us | 2.13x |
| sram | rounded rectangle 200x40 r20x4 |  | 587.8 us | 42.5 us | 13.81x |
| sram | filled rounded rect 200x40 r20x4 |  | 540.8 us | 204.4 us | 2.65x |
| sram | arc quarter 60x20 |  | 384.5 us | 61.4 us | 6.26x |
| sram | filled arc quarter 60x20 |  | 329.8 us | 67.5 us | 4.89x |
| sram | polygon star 10pt small |  | 217.9 us | 85.4 us | 2.55x |
| sram | filled polygon star 10pt small evenodd |  | 816.5 us | 280.2 us | 2.91x |
| sram | aa line w1 300x40 | aa | 5.71 ms | 2.09 ms | 2.73x |
| sram | aa line w1 300x40 | aa+cache | 5.70 ms | 997.0 us | 5.72x |
| sram | aa line w3 short 20x6 | aa | 258.8 us | 331.3 us | 0.78x |
| sram | aa line w3 short 20x6 | aa+cache | 256.1 us | 335.8 us | 0.76x |
| sram | aa polyline 32pt w3 round | aa | 13.79 ms | 66.85 ms | 0.21x |
| sram | aa polyline 32pt w3 round | aa+cache | 13.79 ms | 21.69 ms | 0.64x |
| sram | aa polygon star small w2 miter | aa | 4.99 ms | 3.26 ms | 1.53x |
| sram | aa polygon star small w2 miter | aa+cache | 4.99 ms | 1.40 ms | 3.58x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 8.92 ms | 1.98 ms | 4.50x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 8.92 ms | 847.9 us | 10.52x |
| sram | aa arc 270deg r20 w4 | aa | 2.46 ms | 4.36 ms | 0.56x |
| sram | aa arc 270deg r20 w4 | aa+cache | 2.45 ms | 1.53 ms | 1.61x |
| sram | aa filled circle r8 | aa | 375.0 us | 269.8 us | 1.39x |
| sram | aa filled circle r8 | aa+cache | 372.3 us | 282.9 us | 1.32x |
| sram | aa filled rrect 200x40 r12 | aa | 3.75 ms | 832.6 us | 4.50x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 3.75 ms | 727.8 us | 5.15x |
| sram | ega 4bpp point x1000 |  | 6.92 ms | 6.51 ms | 1.06x |
| sram | ega 4bpp ellipse 120x40 |  | 1.78 ms | 264.1 us | 6.73x |
| sram | ega 4bpp filled ellipse 120x40 |  | 512.7 us | 194.3 us | 2.64x |
| sram | 1bpp point x1000 |  | 1.09 ms | 871.7 us | 1.25x |
| sram | copy 565 to 565 64x40 |  | 62.9 us | 40.5 us | 1.55x |
| sram | copy 888 to 565 64x40 |  | 5.68 ms | 420.5 us | 13.51x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 953.5 us | 908.6 us | 1.05x |
| sram | copy scroll 300x40 within |  | 158.4 us | 135.7 us | 1.17x |


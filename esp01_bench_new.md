## esp8266@160MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 249.3 us | 289.2 us | 0.86x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 1.23 ms | 1.04 ms | 1.19x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 8026 ns | 4769 ns | 1.68x | 0 B | 0 B | 112 B | 0 B |
| sram | line diagonal 300x40 |  | 164.3 us | 86.9 us | 1.89x | 0 B | 0 B | 160 B | 32 B |
| sram | rectangle 200x40 |  | 30.6 us | 17.6 us | 1.74x | 0 B | 0 B | 128 B | 16 B |
| sram | filled rectangle 200x40 |  | 134.0 us | 156.8 us | 0.86x | 0 B | 0 B | 0 B | 0 B |
| sram | filled rectangle 200x40 alpha |  | 1.98 ms | 985.5 us | 2.01x | 0 B | 0 B | 80 B | 0 B |
| sram | ellipse 120x40 |  | 187.2 us | 121.5 us | 1.54x | 0 B | 0 B | 48 B | 80 B |
| sram | filled ellipse 120x40 |  | 243.9 us | 152.1 us | 1.60x | 0 B | 0 B | 272 B | 80 B |
| sram | filled ellipse 120x40 alpha |  | 1.16 ms | 547.1 us | 2.12x | 0 B | 0 B | 288 B | 64 B |
| sram | rounded rectangle 200x40 r20x4 |  | 588.9 us | 42.7 us | 13.80x | 0 B | 0 B | 128 B | 80 B |
| sram | filled rounded rect 200x40 r20x4 |  | 540.3 us | 204.4 us | 2.64x | 0 B | 0 B | 336 B | 80 B |
| sram | arc quarter 60x20 |  | 386.5 us | 61.4 us | 6.29x | 0 B | 0 B | 96 B | 352 B |
| sram | filled arc quarter 60x20 |  | 329.0 us | 67.5 us | 4.87x | 0 B | 0 B | 288 B | 352 B |
| sram | polygon star 10pt small |  | 224.3 us | 85.7 us | 2.62x | 0 B | 0 B | 176 B | 48 B |
| sram | filled polygon star 10pt small evenodd |  | 823.7 us | 279.5 us | 2.95x | 0 B | 0 B | 64 B | 112 B |
| sram | aa line w1 300x40 | aa | 5.70 ms | 2.48 ms | 2.30x | 312 B | 0 B | 224 B | 1632 B |
| sram | aa line w1 300x40 | aa+cache | 5.70 ms | 1.01 ms | 5.62x | 312 B | 4096 B | 224 B | 784 B |
| sram | aa line w3 short 20x6 | aa | 258.6 us | 263.2 us | 0.98x | 32 B | 0 B | 224 B | 1376 B |
| sram | aa line w3 short 20x6 | aa+cache | 255.5 us | 263.1 us | 0.97x | 32 B | 512 B | 224 B | 832 B |
| sram | aa polyline 32pt w3 round | aa | 13.81 ms | 67.96 ms | 0.20x | 1328 B | 0 B | 160 B | 1664 B |
| sram | aa polyline 32pt w3 round | aa+cache | 13.81 ms | 22.13 ms | 0.62x | 1328 B | 4096 B | 368 B | 1152 B |
| sram | aa polygon star small w2 miter | aa | 4.99 ms | 4.90 ms | 1.02x | 3592 B | 0 B | 496 B | 1776 B |
| sram | aa polygon star small w2 miter | aa+cache | 4.98 ms | 1.32 ms | 3.79x | 3592 B | 4096 B | 496 B | 944 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 8.92 ms | 1.80 ms | 4.94x | 208 B | 0 B | 64 B | 1792 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 8.91 ms | 920.1 us | 9.69x | 208 B | 4096 B | 272 B | 976 B |
| sram | aa arc 270deg r20 w4 | aa | 2.41 ms | 5.18 ms | 0.46x | 48 B | 0 B | 128 B | 1776 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 2.40 ms | 1.41 ms | 1.70x | 48 B | 4096 B | 128 B | 944 B |
| sram | aa filled circle r8 | aa | 374.1 us | 392.1 us | 0.95x | 24 B | 0 B | 48 B | 1248 B |
| sram | aa filled circle r8 | aa+cache | 371.0 us | 392.1 us | 0.95x | 24 B | 512 B | 48 B | 704 B |
| sram | aa filled rrect 200x40 r12 | aa | 3.75 ms | 770.4 us | 4.86x | 208 B | 0 B | 64 B | 1408 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 3.74 ms | 707.2 us | 5.29x | 208 B | 4096 B | 272 B | 736 B |
| sram | ega 4bpp point x1000 |  | 7.10 ms | 6.80 ms | 1.04x | 0 B | 0 B | 0 B | 208 B |
| sram | ega 4bpp ellipse 120x40 |  | 1.78 ms | 263.3 us | 6.75x | 0 B | 0 B | 128 B | 144 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 512.7 us | 193.9 us | 2.64x | 0 B | 0 B | 320 B | 144 B |
| sram | 1bpp point x1000 |  | 1.32 ms | 1.01 ms | 1.30x | 0 B | 0 B | 0 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 62.9 us | 40.6 us | 1.55x | 0 B | 0 B | 192 B | 0 B |
| sram | copy 888 to 565 64x40 |  | 5.77 ms | 421.1 us | 13.70x | 0 B | 0 B | 432 B | 0 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 966.3 us | 908.6 us | 1.06x | 0 B | 0 B | 144 B | 52 B |
| sram | copy scroll 300x40 within |  | 158.4 us | 135.8 us | 1.17x | 0 B | 0 B | 192 B | 0 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 5.35 ms |  |  | 0 B |  | 1568 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 2.67 ms |  |  | 1024 B |  | 960 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 4.74 ms |  |  | 0 B |  | 2752 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 2.80 ms |  |  | 2280 B |  | 1600 B |


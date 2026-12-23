## esp8266@160MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 249.3 us | 79.5 us | 3.14x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 1.23 ms | 1.04 ms | 1.19x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 8026 ns | 4751 ns | 1.69x | 0 B | 0 B | 112 B | 0 B |
| sram | line diagonal 300x40 |  | 164.3 us | 79.9 us | 2.06x | 0 B | 0 B | 160 B | 48 B |
| sram | rectangle 200x40 |  | 30.6 us | 13.1 us | 2.34x | 0 B | 0 B | 128 B | 32 B |
| sram | filled rectangle 200x40 |  | 134.0 us | 63.3 us | 2.12x | 0 B | 0 B | 0 B | 48 B |
| sram | filled rectangle 200x40 alpha |  | 1.98 ms | 185.9 us | 10.67x | 0 B | 0 B | 80 B | 64 B |
| sram | ellipse 120x40 |  | 187.2 us | 111.6 us | 1.68x | 0 B | 0 B | 48 B | 80 B |
| sram | filled ellipse 120x40 |  | 243.9 us | 106.7 us | 2.29x | 0 B | 0 B | 272 B | 80 B |
| sram | filled ellipse 120x40 alpha |  | 1.16 ms | 191.7 us | 6.06x | 0 B | 0 B | 288 B | 112 B |
| sram | rounded rectangle 200x40 r20x4 |  | 588.9 us | 36.9 us | 15.94x | 0 B | 0 B | 128 B | 80 B |
| sram | filled rounded rect 200x40 r20x4 |  | 540.3 us | 102.5 us | 5.27x | 0 B | 0 B | 336 B | 144 B |
| sram | arc quarter 60x20 |  | 386.5 us | 58.1 us | 6.66x | 0 B | 0 B | 96 B | 352 B |
| sram | filled arc quarter 60x20 |  | 329.0 us | 59.2 us | 5.56x | 0 B | 0 B | 288 B | 352 B |
| sram | polygon star 10pt small |  | 224.3 us | 88.2 us | 2.54x | 0 B | 0 B | 176 B | 144 B |
| sram | filled polygon star 10pt small evenodd |  | 823.7 us | 270.8 us | 3.04x | 0 B | 0 B | 64 B | 128 B |
| sram | aa line w1 300x40 | aa | 5.70 ms | 552.2 us | 10.33x | 312 B | 0 B | 224 B | 1232 B |
| sram | aa line w1 300x40 | aa+cache | 5.70 ms | 552.2 us | 10.32x | 312 B | 0 B | 224 B | 1232 B |
| sram | aa line w3 short 20x6 | aa | 258.6 us | 97.2 us | 2.66x | 32 B | 0 B | 224 B | 1232 B |
| sram | aa line w3 short 20x6 | aa+cache | 255.5 us | 97.2 us | 2.63x | 32 B | 0 B | 224 B | 1232 B |
| sram | aa polyline 32pt w3 round | aa | 13.81 ms | 6.35 ms | 2.17x | 1328 B | 0 B | 160 B | 1184 B |
| sram | aa polyline 32pt w3 round | aa+cache | 13.81 ms | 6.35 ms | 2.17x | 1328 B | 0 B | 368 B | 1184 B |
| sram | aa polygon star small w2 miter | aa | 4.99 ms | 2.56 ms | 1.95x | 3592 B | 0 B | 496 B | 1952 B |
| sram | aa polygon star small w2 miter | aa+cache | 4.98 ms | 957.8 us | 5.20x | 3592 B | 1456 B | 496 B | 976 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 8.92 ms | 1.62 ms | 5.52x | 208 B | 0 B | 64 B | 2064 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 8.91 ms | 706.4 us | 12.62x | 208 B | 2264 B | 272 B | 1152 B |
| sram | aa arc 270deg r20 w4 | aa | 2.41 ms | 3.12 ms | 0.77x | 48 B | 0 B | 128 B | 1568 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 2.40 ms | 955.5 us | 2.52x | 48 B | 1496 B | 128 B | 992 B |
| sram | aa filled circle r8 | aa | 374.1 us | 204.3 us | 1.83x | 24 B | 0 B | 48 B | 1248 B |
| sram | aa filled circle r8 | aa+cache | 371.0 us | 204.2 us | 1.82x | 24 B | 512 B | 48 B | 704 B |
| sram | aa filled rrect 200x40 r12 | aa | 3.75 ms | 719.4 us | 5.21x | 208 B | 0 B | 64 B | 1680 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 3.74 ms | 506.1 us | 7.40x | 208 B | 1552 B | 272 B | 1024 B |
| sram | ega 4bpp point x1000 |  | 7.10 ms | 6.80 ms | 1.04x | 0 B | 0 B | 0 B | 0 B |
| sram | ega 4bpp ellipse 120x40 |  | 1.78 ms | 263.3 us | 6.75x | 0 B | 0 B | 128 B | 144 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 512.7 us | 193.9 us | 2.64x | 0 B | 0 B | 320 B | 144 B |
| sram | 1bpp point x1000 |  | 1.32 ms | 1.01 ms | 1.30x | 0 B | 0 B | 0 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 62.9 us | 40.6 us | 1.55x | 0 B | 0 B | 192 B | 0 B |
| sram | copy 888 to 565 64x40 |  | 5.77 ms | 421.1 us | 13.70x | 0 B | 0 B | 432 B | 0 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 966.3 us | 828.8 us | 1.17x | 0 B | 0 B | 144 B | 0 B |
| sram | copy scroll 300x40 within |  | 158.4 us | 135.8 us | 1.17x | 0 B | 0 B | 192 B | 0 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 5.24 ms |  |  | 0 B |  | 1552 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 2.56 ms |  |  | 1024 B |  | 992 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 4.52 ms |  |  | 0 B |  | 2816 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 2.63 ms |  |  | 3028 B |  | 1696 B |


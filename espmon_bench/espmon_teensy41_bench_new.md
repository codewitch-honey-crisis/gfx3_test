## teensy41@600MHz-ram2

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| screen | empty |  | 1.06 ms | 800.4 us | 1.32x | 24.2 KB | 11.6 KB | 1647 B | 1595 B |
| screen | full |  | 11.45 ms | 3.76 ms | 3.05x | 32.0 KB | 22.1 KB | 1647 B | 1671 B |
| screen | full lines |  | 10.32 ms | 2.91 ms | 3.55x | 4948 B | 10.7 KB | 575 B | 923 B |
| screen | scroll |  | 1.12 ms | 711.2 us | 1.57x | 14.6 KB | 8050 B | 1235 B | 1651 B |
| screen | scroll lines |  | 247.6 us | 154.8 us | 1.60x | 3388 B | 512 B | 559 B | 1027 B |
| graph | empty |  | 686.7 us | 585.8 us | 1.17x | 0 B | 0 B | 367 B | 443 B |
| graph | full |  | 20.21 ms | 5.31 ms | 3.80x | 4948 B | 11.8 KB | 519 B | 951 B |
| graph | full lines |  | 19.74 ms | 4.94 ms | 4.00x | 4948 B | 11.8 KB | 463 B | 923 B |
| graph | scroll |  | 1.19 ms | 785.7 us | 1.52x | 3388 B | 1024 B | 583 B | 1035 B |
| graph | scroll lines |  | 614.2 us | 302.1 us | 2.03x | 3404 B | 1024 B | 559 B | 1027 B |
| screen | empty | native |  | 792.9 us |  |  | 11.6 KB |  | 1595 B |
| screen | full | native |  | 3.68 ms |  |  | 22.1 KB |  | 1595 B |
| screen | full lines | native |  | 2.85 ms |  |  | 10.7 KB |  | 967 B |
| screen | scroll | native |  | 700.1 us |  |  | 8050 B |  | 1727 B |
| screen | scroll lines | native |  | 154.4 us |  |  | 512 B |  | 1027 B |
| graph | empty | native |  | 585.9 us |  |  | 0 B |  | 443 B |
| graph | full | native |  | 5.20 ms |  |  | 11.8 KB |  | 923 B |
| graph | full lines | native |  | 4.82 ms |  |  | 11.8 KB |  | 923 B |
| graph | scroll | native |  | 788.0 us |  |  | 1024 B |  | 1035 B |
| graph | scroll lines | native |  | 302.8 us |  |  | 1024 B |  | 1027 B |


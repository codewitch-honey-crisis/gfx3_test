## teensy41@600MHz-ram2

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| screen | empty |  | 1.06 ms | 799.8 us | 1.32x | 24.2 KB | 11.6 KB | 1647 B | 1595 B |
| screen | full |  | 11.45 ms | 3.74 ms | 3.06x | 32.0 KB | 22.1 KB | 1647 B | 1595 B |
| screen | full lines |  | 10.32 ms | 2.89 ms | 3.57x | 4948 B | 10.7 KB | 519 B | 923 B |
| screen | scroll |  | 1.12 ms | 712.7 us | 1.57x | 14.6 KB | 8050 B | 1271 B | 1651 B |
| screen | scroll lines |  | 247.6 us | 157.3 us | 1.57x | 3388 B | 512 B | 615 B | 1027 B |
| graph | empty |  | 686.6 us | 585.2 us | 1.17x | 0 B | 0 B | 367 B | 439 B |
| graph | full |  | 20.21 ms | 5.28 ms | 3.83x | 4948 B | 11.8 KB | 535 B | 923 B |
| graph | full lines |  | 19.74 ms | 4.90 ms | 4.03x | 4948 B | 11.8 KB | 519 B | 967 B |
| graph | scroll |  | 1.19 ms | 791.0 us | 1.51x | 3388 B | 1024 B | 639 B | 1035 B |
| graph | scroll lines |  | 614.2 us | 309.2 us | 1.99x | 3404 B | 1024 B | 559 B | 1027 B |
| screen | empty | native |  | 791.5 us |  |  | 11.6 KB |  | 1595 B |
| screen | full | native |  | 3.67 ms |  |  | 22.1 KB |  | 1595 B |
| screen | full lines | native |  | 2.84 ms |  |  | 10.7 KB |  | 923 B |
| screen | scroll | native |  | 699.4 us |  |  | 8050 B |  | 1651 B |
| screen | scroll lines | native |  | 155.3 us |  |  | 512 B |  | 1027 B |
| graph | empty | native |  | 585.1 us |  |  | 0 B |  | 427 B |
| graph | full | native |  | 5.17 ms |  |  | 11.8 KB |  | 923 B |
| graph | full lines | native |  | 4.80 ms |  |  | 11.8 KB |  | 951 B |
| graph | scroll | native |  | 785.6 us |  |  | 1024 B |  | 1035 B |
| graph | scroll lines | native |  | 302.8 us |  |  | 1024 B |  | 1027 B |


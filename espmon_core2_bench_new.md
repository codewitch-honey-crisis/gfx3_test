## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| screen | empty |  | 13.90 ms | 11.00 ms | 1.26x | 24.8 KB | 11.6 KB | 1951 B | 2035 B |
| screen | full |  | 72.86 ms | 26.19 ms | 2.78x | 32.6 KB | 22.1 KB | 1767 B | 2095 B |
| screen | full lines |  | 62.22 ms | 18.61 ms | 3.34x | 4980 B | 10.7 KB | 655 B | 1167 B |
| screen | scroll |  | 7.56 ms | 6.20 ms | 1.22x | 15.1 KB | 8050 B | 1647 B | 2035 B |
| screen | scroll lines |  | 1.28 ms | 747.7 us | 1.71x | 3572 B | 512 B | 643 B | 1103 B |
| graph | empty |  | 17.20 ms | 17.00 ms | 1.01x | 0 B | 0 B | 527 B | 447 B |
| graph | full |  | 131.53 ms | 43.99 ms | 2.99x | 4980 B | 11.8 KB | 655 B | 1167 B |
| graph | full lines |  | 124.28 ms | 36.92 ms | 3.37x | 4980 B | 11.8 KB | 576 B | 1327 B |
| graph | scroll |  | 10.66 ms | 8.76 ms | 1.22x | 3572 B | 1024 B | 719 B | 1295 B |
| graph | scroll lines |  | 3.24 ms | 1.57 ms | 2.06x | 3572 B | 1024 B | 643 B | 1103 B |
| screen | empty | native |  | 10.99 ms |  |  | 11.6 KB |  | 2035 B |
| screen | full | native |  | 26.00 ms |  |  | 22.1 KB |  | 2127 B |
| screen | full lines | native |  | 18.43 ms |  |  | 10.7 KB |  | 1327 B |
| screen | scroll | native |  | 6.30 ms |  |  | 8050 B |  | 2095 B |
| screen | scroll lines | native |  | 925.4 us |  |  | 512 B |  | 1024 B |
| graph | empty | native |  | 16.99 ms |  |  | 0 B |  | 447 B |
| graph | full | native |  | 43.84 ms |  |  | 11.8 KB |  | 1167 B |
| graph | full lines | native |  | 36.58 ms |  |  | 11.8 KB |  | 1215 B |
| graph | scroll | native |  | 9.10 ms |  |  | 1024 B |  | 1375 B |
| graph | scroll lines | native |  | 1.73 ms |  |  | 1024 B |  | 1103 B |


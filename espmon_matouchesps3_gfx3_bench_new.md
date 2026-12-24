## esp32s3@240MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| screen | empty |  | 5.45 ms | 2.68 ms | 2.03x | 24.7 KB | 11.6 KB | 1768 B | 2004 B |
| screen | full |  | 50.76 ms | 13.50 ms | 3.76x | 32.2 KB | 22.1 KB | 1704 B | 2143 B |
| screen | full lines |  | 44.55 ms | 9.88 ms | 4.51x | 4980 B | 10.7 KB | 655 B | 1087 B |
| screen | scroll |  | 3.60 ms | 2.97 ms | 1.21x | 14.7 KB | 8050 B | 1444 B | 2083 B |
| screen | scroll lines |  | 971.2 us | 594.7 us | 1.63x | 3444 B | 512 B | 643 B | 1103 B |
| graph | empty |  | 1.30 ms | 1.04 ms | 1.25x | 0 B | 0 B | 527 B | 367 B |
| graph | full |  | 85.88 ms | 17.72 ms | 4.85x | 4980 B | 11.8 KB | 655 B | 1295 B |
| graph | full lines |  | 84.81 ms | 16.69 ms | 5.08x | 4980 B | 11.8 KB | 655 B | 1215 B |
| graph | scroll |  | 3.46 ms | 2.19 ms | 1.58x | 3444 B | 1024 B | 643 B | 1103 B |
| graph | scroll lines |  | 2.41 ms | 1.07 ms | 2.25x | 3444 B | 1024 B | 655 B | 1167 B |
| screen | empty | native |  | 2.67 ms |  |  | 11.6 KB |  | 2083 B |
| screen | full | native |  | 13.11 ms |  |  | 22.1 KB |  | 2083 B |
| screen | full lines | native |  | 9.56 ms |  |  | 10.7 KB |  | 1295 B |
| screen | scroll | native |  | 2.88 ms |  |  | 8050 B |  | 2083 B |
| screen | scroll lines | native |  | 589.0 us |  |  | 512 B |  | 1103 B |
| graph | empty | native |  | 1.04 ms |  |  | 0 B |  | 447 B |
| graph | full | native |  | 17.19 ms |  |  | 11.8 KB |  | 1087 B |
| graph | full lines | native |  | 16.11 ms |  |  | 11.8 KB |  | 1295 B |
| graph | scroll | native |  | 2.20 ms |  |  | 1024 B |  | 1247 B |
| graph | scroll lines | native |  | 1.08 ms |  |  | 1024 B |  | 1103 B |


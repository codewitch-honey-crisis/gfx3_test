# Test images

Used by the tests and the benches. `test_images.hpp` holds every file here as an array. The png
and jpg files, and the svg ones, were made for this repository and are public domain. The tvg files are TinyVG's own examples
(https://github.com/TinyVG/examples), under the MIT license in `TINYVG_LICENSE.txt`.

| file | what it is |
| --- | --- |
| `photo.jpg` | the benches' picture (`bench/common/bench_photo.hpp`), 320x240, YCbCr 4:2:0, quality 85 |
| `photo.png` | the same picture, 24 bits |
| `sprite.png` | 64x64 with alpha: a ring and a soft-edged disk |
| `small_444.jpg` | the picture at 48x36, 4:4:4, with restart markers |
| `small_gray.jpg` | 48x36, gray |
| `small_progressive.jpg` | 48x36, progressive: one the decoder turns down |
| `small_palette.png` | 48x36, a 16-color palette, 4 bits |
| `small_interlaced.png` | 48x36, 24 bits, interlaced |
| `everything.tvg` | TinyVG's test picture, 400x768: every command with every kind of paint, 16-bit coordinates |
| `shield-8.tvg`, `shield-16.tvg`, `shield-32.tvg` | an icon, 24x24, at each size of coordinate |
| `dial.svg` | an icon of strokes, 24x24 |
| `harbor.svg` | a scene, 320x240: gradients, a style sheet, transforms, dashes, opacity |

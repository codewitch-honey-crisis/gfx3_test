# Test fonts

One file for each kind of font gfx3 reads. All of them are free to use and pass on.

| file | what | decoder | license |
| --- | --- | --- | --- |
| `fixed.fon` | Windows raster font, 6x13, 1 bit, 256 characters | `win_font_decoder` | public domain (says so in the file) |
| `fixed.fnt` | the same font on its own, out of the `.fon` | `win_font_decoder` | public domain |
| `NotoSansBold15.vlw` | Processing/TFT_eSPI smooth font, 16 pixels, 8 bits, 95 glyphs | `vlw_font_decoder` | OFL 1.1 |
| `Poppins-Regular.ttf` | TrueType outlines | `ttf_font_decoder` | OFL 1.1 |
| `Inter-Regular.otf` | PostScript (CFF) outlines, GPOS kerning | `ttf_font_decoder` | OFL 1.1 |
| `Poppins.ttc` | a collection: Poppins Regular (0) and Bold (1) | `ttf_font_decoder(stream, index)` | OFL 1.1 |

`fixed.fon` is from gfx_demo and `NotoSansBold15.vlw` from TFT_eSPI. `fixed.fnt` and `Poppins.ttc` were made from the
files beside them (and Poppins Bold). `OFL.txt` is the license and who holds the copyrights: keep it with the files.

`test_fonts.hpp` has `fixed.fon`, the `.vlw`, and Poppins and Inter cut down to ASCII, as arrays for the tests and benches.

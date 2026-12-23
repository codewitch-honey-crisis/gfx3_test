#!/usr/bin/env python3
"""Turns test_fonts/NotoSansBold15.vlw into LVGL fonts, 8 and 4 bits a pixel, so both
libraries draw the same glyphs. Writes src/noto_sans_bold_15_lv.c."""
import os
import struct

here = os.path.dirname(os.path.abspath(__file__))
data = open(os.path.join(here, "../../test_fonts/NotoSansBold15.vlw"), "rb").read()
count, _, _, _, ascent, descent = struct.unpack(">6i", data[:24])
at = 24 + count * 28
glyphs = {}
for i in range(count):
    cp, h, w, adv, top, left, _ = struct.unpack(">7i", data[24 + i * 28 : 52 + i * 28])
    glyphs[cp] = (w, h, adv, top, left, data[at : at + w * h])
    at += w * h
first, last = 0x20, 0x7E
glyphs.setdefault(0x20, (0, 0, (ascent + descent) * 2 // 7, 0, 0, b""))  # (gfx3's rule: the file has no space)


def pack(px, bpp):
    if bpp == 8:
        return px
    v = [(p * 15 + 127) // 255 for p in px]
    if len(v) & 1:
        v.append(0)
    return bytes(v[i] << 4 | v[i + 1] for i in range(0, len(v), 2))


out = ["/* Made by tools/make_lv_font.py from test_fonts/NotoSansBold15.vlw (Noto Sans Bold, OFL 1.1: see test_fonts/OFL.txt) */", '#include <lvgl.h>', ""]
for bpp in (8, 4):
    bits, dsc = b"", ["    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0},"]
    for cp in range(first, last + 1):
        w, h, adv, top, left, px = glyphs.get(cp, (0, 0, 0, 0, 0, b""))
        dsc.append(f"    {{.bitmap_index = {len(bits)}, .adv_w = {adv * 16}, .box_w = {w}, .box_h = {h}, .ofs_x = {left}, .ofs_y = {top - h}}},")
        bits += pack(px, bpp)
    n = f"noto{bpp}"
    out.append(f"static const uint8_t {n}_bitmap[] = {{")
    out += ["    " + ", ".join(f"0x{b:02x}" for b in bits[i : i + 24]) + "," for i in range(0, len(bits), 24)]
    out += ["};", f"static const lv_font_fmt_txt_glyph_dsc_t {n}_glyphs[] = {{"] + dsc + ["};"]
    out += [f"static const lv_font_fmt_txt_cmap_t {n}_cmaps[] = {{{{.range_start = {first}, .range_length = {last - first + 1}, .glyph_id_start = 1,",
            "    .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY}};",
            f"static const lv_font_fmt_txt_dsc_t {n}_dsc = {{.glyph_bitmap = {n}_bitmap, .glyph_dsc = {n}_glyphs, .cmaps = {n}_cmaps, .kern_dsc = NULL,",
            f"    .kern_scale = 0, .cmap_num = 1, .bpp = {bpp}, .kern_classes = 0, .bitmap_format = LV_FONT_FMT_TXT_PLAIN, .glyph_bitmap_len = sizeof({n}_bitmap)}};",
            f"const lv_font_t noto_sans_bold_15_lv{bpp} = {{.get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt, .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,",
            f"    .line_height = {ascent + descent}, .base_line = {descent}, .subpx = LV_FONT_SUBPX_NONE, .underline_position = -1, .underline_thickness = 1,",
            f"    .static_bitmap = 1, .dsc = &{n}_dsc}};", ""]
open(os.path.join(here, "../src/noto_sans_bold_15_lv.c"), "w").write("\n".join(out))
print(f"{count} glyphs, line height {ascent + descent}, baseline {descent}")

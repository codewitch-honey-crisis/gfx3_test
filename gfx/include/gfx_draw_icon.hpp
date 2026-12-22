#ifndef GFX_DRAW_ICON_HPP
#define GFX_DRAW_ICON_HPP
/// @file gfx_draw_icon.hpp
/// Icons: an alpha map (any draw source with an alpha channel, usually an
/// alpha_pixel<1>, <2>, <4> or <8> bitmap) drawn in a color or a paint. The
/// map's alpha is the coverage: where it is opaque the color is drawn, where
/// it is clear nothing is, and between them the color blends. Font glyphs are
/// icons.
///
/// - draw::fast_icon draws in one color, at whole pixels, in any of the eight
///   quarter-turn rotations (see rotation), through a clip rectangle. Packed
///   alpha rows (1, 2, 4 or 8 bits, in RAM) go straight to the blenders.
/// - draw::icon is the rasterized draw: any paint (a color, a gradient, a
///   texture), a transform, resampling, a draw cache, and a clip rectangle or
///   clip shape. The paint lies in the shape's coordinates, not the icon's:
///   moving the icon (location) moves it over the paint, so icons drawn one
///   after another share one gradient or texture, as glyphs of a string do.
#include "gfx_draw_paint.hpp"

namespace gfx {
namespace helpers {
// a RAM bitmap of one alpha channel at 1, 2, 4 or 8 bits: its rows are read
// as packed coverage, through cbuffer() and bit_offset()
template <typename T, typename = void>
struct icon_has_bits {
    static constexpr bool value = false;
};
template <typename T>
struct icon_has_bits<T, void_t<decltype(declval_helper<const T&>().cbuffer()), decltype(declval_helper<const T&>().bit_offset(point16()))>> {
    static constexpr bool value = true;
};
template <typename Source>
struct icon_packed {
    using P = typename Source::pixel_type;
    static constexpr unsigned bits = unsigned(P::bit_depth);
    static constexpr bool value = icon_has_bits<Source>::value && P::channels == 1 && P::has_alpha && !P::is_indexed &&
                                  (bits == 1 || bits == 2 || bits == 4 || bits == 8);
};

// where the icon pixel (u, v) of the turned icon comes from in a w by h
// source, and how far the source moves for each step right (u + 1)
struct icon_walk final {
    int32_t sx, sy, dx, dy;
};
GFX_FORCE_INLINE icon_walk icon_locate(rotation rot, int32_t w, int32_t h, int32_t u, int32_t v) {
    icon_walk r;
    switch (uint8_t(rot) & 3u) {
        case 0: r = {u, v, 1, 0}; break;
        case 1: r = {v, h - 1 - u, 0, -1}; break;
        case 2: r = {w - 1 - u, h - 1 - v, -1, 0}; break;
        default: r = {w - 1 - v, u, 0, 1}; break;
    }
    if (uint8_t(rot) & 4u) {
        r.sx = w - 1 - r.sx;
        r.dx = -r.dx;
    }
    return r;
}

// one source pixel's alpha, 0..255 (x, y inside the source)
template <typename Source>
GFX_FORCE_INLINE uint8_t icon_alpha8(const Source& src, const uint8_t* bits, int32_t x, int32_t y) {
    if constexpr (icon_packed<Source>::value) {
        using rd = coverage_reader<icon_packed<Source>::bits>;
        const index_t bp = src.bit_offset(point16(uint16_t(x), uint16_t(y)));
        return rd::expand(rd(bits + (bp >> 3), unsigned(bp & 7u)).get());
    } else {
        (void)bits;
        return paint_read(src, x, y).opacity8();
    }
}
template <typename Source>
GFX_FORCE_INLINE const uint8_t* icon_bits(const Source& src) {
    if constexpr (icon_packed<Source>::value) {
        return src.cbuffer().cdata;
    } else {
        (void)src;
        return nullptr;
    }
}

// Calls emit(x, y, n, cov) with 8-bit coverage (inverted already) for the
// destination rectangle (x1, y1)-(x2, y2), which lies inside the turned icon
// placed at loc. sr is the part of the source drawn. An 8-bit packed row
// read forward and not inverted is passed as it is, with no copy.
template <typename Source, typename Emit>
gfx_result icon_rows(const Source& src, const rect16& sr, spoint16 loc, rotation rot, bool invert, int x1, int y1, int x2, int y2, Emit emit) {
    const int32_t w = int32_t(sr.width()), h = int32_t(sr.height());
    const uint8_t* const bits = icon_bits(src);
    const uint8_t flip = invert ? 255u : 0u;
    uint8_t cov[GFX_COVERAGE_CHUNK];
    for (int y = y1; y <= y2; ++y) {
        icon_walk wk = icon_locate(rot, w, h, int32_t(x1) - loc.x, int32_t(y) - loc.y);
        wk.sx += sr.x1;
        wk.sy += sr.y1;
        if constexpr (icon_packed<Source>::value && icon_packed<Source>::bits == 8) {
            if (!invert && wk.dx == 1 && bits != nullptr) {
                const index_t bp = src.bit_offset(point16(uint16_t(wk.sx), uint16_t(wk.sy)));
                const gfx_result r = emit(x1, y, x2 - x1 + 1, bits + (bp >> 3));
                if (r != gfx_result::success) return r;
                continue;
            }
        }
        int x = x1;
        while (x <= x2) {
            const int n = x2 - x + 1 < GFX_COVERAGE_CHUNK ? x2 - x + 1 : GFX_COVERAGE_CHUNK;
            for (int i = 0; i < n; ++i, wk.sx += wk.dx, wk.sy += wk.dy) cov[i] = uint8_t(icon_alpha8(src, bits, wk.sx, wk.sy) ^ flip);
            const gfx_result r = emit(x, y, n, cov);
            if (r != gfx_result::success) return r;
            x += n;
        }
    }
    return gfx_result::success;
}

// the part of the turned icon (loc, size) inside c, or false for none
inline bool icon_visible(spoint16 loc, size16 turned, const srect16& c, int* x1, int* y1, int* x2, int* y2) {
    const int32_t lx = loc.x, ly = loc.y;
    int32_t a = lx > c.x1 ? lx : c.x1, b = ly > c.y1 ? ly : c.y1;
    int32_t e = lx + int32_t(turned.width) - 1, f = ly + int32_t(turned.height) - 1;
    if (e > c.x2) e = c.x2;
    if (f > c.y2) f = c.y2;
    if (a > e || b > f) return false;
    *x1 = int(a);
    *y1 = int(b);
    *x2 = int(e);
    *y2 = int(f);
    return true;
}

// draw::fast_icon's body, with a source rectangle (a glyph in an atlas)
template <typename Destination, typename Source, typename PixelType>
gfx_result fast_icon_impl(Destination& dst, spoint16 loc, const Source& src, const rect16& src_rect, PixelType color, rotation rot, bool invert,
                          const srect16* clip) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    static_assert(is_draw_source_v<Source>, "an icon's source must be a draw source (see gfx_target.hpp)");
    static_assert(Source::pixel_type::has_alpha, "an icon's source must have an alpha channel (an alpha map such as alpha_pixel<4>)");
    static_assert(is_pixel_v<PixelType>, "draw::fast_icon takes a single color; draw::icon takes paints");
    const rect16 sr = src_rect.normalize().crop(src.bounds());
    if (!sr.intersects(src.bounds())) return gfx_result::success;
    solid_writer<Destination, PixelType> wr(dst, color, clip);
    if (!wr.visible()) return gfx_result::success;
    int x1, y1, x2, y2;
    if (!icon_visible(loc, rotate_size(sr.dimensions(), rot), wr.clip(), &x1, &y1, &x2, &y2)) return gfx_result::success;
    const auto px = wr.color();
    const uint8_t alpha = wr.alpha();
    if constexpr (is_draw_source_v<Destination>) {
        if constexpr (icon_packed<Source>::value && has_cov_rect<Destination>::value) {
            // straight from the packed bits to the destination's memory, the whole
            // picture at once
            const uint8_t* const bits = icon_bits(src);
            if (bits != nullptr && !invert) {
                const int32_t w = int32_t(sr.width()), h = int32_t(sr.height());
                const icon_walk a = icon_locate(rot, w, h, int32_t(x1) - loc.x, int32_t(y1) - loc.y);
                if (a.dx == 1) {
                    const index_t p0 = src.bit_offset(point16(uint16_t(a.sx + sr.x1), uint16_t(a.sy + sr.y1)));
                    index_t p1 = p0;
                    if (y2 > y1) {
                        const icon_walk b = icon_locate(rot, w, h, int32_t(x1) - loc.x, int32_t(y1) + 1 - loc.y);
                        p1 = src.bit_offset(point16(uint16_t(b.sx + sr.x1), uint16_t(b.sy + sr.y1)));
                    }
                    if ((p0 & 7u) == (p1 & 7u) && blend_cov_rect<icon_packed<Source>::bits>(dst, x1, y1, x2 - x1 + 1, y2 - y1 + 1, px, bits + (p0 >> 3), unsigned(p0 & 7u),
                                                                                           ptrdiff_t(p1 >> 3) - ptrdiff_t(p0 >> 3), alpha))
                        return gfx_result::success;
                }
            }
        }
        if constexpr (icon_packed<Source>::value && icon_packed<Source>::bits < 8) {
            // rows read forward (none, mirror_rotate180) blend straight from the
            // packed bits: runs of clear and solid pixels never expand
            const icon_walk w0 = icon_locate(rot, int32_t(sr.width()), int32_t(sr.height()), 0, 0);
            const uint8_t* const bits = icon_bits(src);
            if (w0.dx == 1 && bits != nullptr) {
                for (int y = y1; y <= y2; ++y) {
                    icon_walk wk = icon_locate(rot, int32_t(sr.width()), int32_t(sr.height()), int32_t(x1) - loc.x, int32_t(y) - loc.y);
                    const index_t bp = src.bit_offset(point16(uint16_t(wk.sx + sr.x1), uint16_t(wk.sy + sr.y1)));
                    const gfx_result r =
                        blend_row_cov<icon_packed<Source>::bits>(dst, x1, y, x2 - x1 + 1, px, bits + (bp >> 3), unsigned(bp & 7u), invert, alpha);
                    if (r != gfx_result::success) return r;
                }
                return gfx_result::success;
            }
        }
        return icon_rows(src, sr, loc, rot, invert, x1, y1, x2, y2,
                         [&](int x, int y, int n, const uint8_t* cov) { return blend_row(dst, x, y, n, px, cov, alpha); });
    } else {
        // write-only: the pixels at least half covered, opaque
        (void)px;
        (void)alpha;
        return icon_rows(src, sr, loc, rot, invert, x1, y1, x2, y2, [&](int x, int y, int n, const uint8_t* cov) {
            int i = 0;
            while (i < n) {
                while (i < n && cov[i] < 128) ++i;
                const int s = i;
                while (i < n && cov[i] >= 128) ++i;
                if (i > s) {
                    const gfx_result r = wr.hline(x + s, x + i - 1, y);
                    if (r != gfx_result::success) return r;
                }
            }
            return gfx_result::success;
        });
    }
}

// ---------------------------------------------------------------------------
// draw::icon through the rasterizer: the icon's rectangle is the shape, and
// its alpha multiplies the coverage before the paint's own renderer sees it

// what draw::icon rasterizes with: the user's paint plus the icon. Not a
// paint itself (so only its own span renderer matches it).
template <typename Paint, typename Source, typename Transform>
struct icon_mask final {
    const Paint& paint;
    const Source& source;
    rect16 source_rect;
    coord_point location;
    const Transform& m;
    resample_mode interpolation;
    bool invert;
};

// Wraps the paint's own renderer (solid_span_renderer for a color,
// paint_span_renderer for a paint): samples the icon's alpha for each pixel,
// multiplies it into the coverage, and passes the run on. The paint and the
// icon both use the icon_mask's transform, so the rectangle may be drawn
// untransformed (a stretch's snapped bounds) without moving either.
template <typename Destination, typename Paint, typename Source, typename Transform>
class icon_mask_renderer final {
    using inner_t = span_renderer_t<Destination, Paint>;
    inner_t m_inner;
    const Source& m_src;
    const uint8_t* m_bits;
    paint_mapper m_map;
    int32_t m_x0, m_y0, m_w, m_h;  // the source rectangle
    int32_t m_dx, m_dy;            // a whole-pixel move: read directly
    uint8_t m_flip;
    bool m_shift, m_bilinear, m_valid;

    GFX_FORCE_INLINE uint8_t at(int32_t x, int32_t y) const {
        x = x < 0 ? 0 : (x >= m_w ? m_w - 1 : x);
        y = y < 0 ? 0 : (y >= m_h ? m_h - 1 : y);
        return icon_alpha8(m_src, m_bits, m_x0 + x, m_y0 + y);
    }
    // the icon's alpha (inverted already) for n pixels from (x, y)
    void mask(int x, int y, int n, uint8_t* out) const {
        if (m_shift) {
            const int32_t sy = int32_t(y) + m_dy;
            if (sy < 0 || sy >= m_h) {
                for (int i = 0; i < n; ++i) out[i] = m_flip;
                return;
            }
            for (int i = 0; i < n; ++i) {
                const int32_t sx = int32_t(x + i) + m_dx;
                out[i] = uint8_t((sx < 0 || sx >= m_w ? 0u : icon_alpha8(m_src, m_bits, m_x0 + sx, m_y0 + sy)) ^ m_flip);
            }
            return;
        }
        int32_t u, v;
        m_map.at(x, y, &u, &v);
        if (!m_bilinear) {
            for (int i = 0; i < n; ++i, u += m_map.a, v += m_map.b) out[i] = uint8_t(at(u >> 16, v >> 16) ^ m_flip);
            return;
        }
        for (int i = 0; i < n; ++i, u += m_map.a, v += m_map.b) {
            const int32_t uu = u - 32768, vv = v - 32768;
            const int32_t x0 = uu >> 16, y0 = vv >> 16;
            const uint32_t fx = (uint32_t(uu) >> 8) & 0xFFu, fy = (uint32_t(vv) >> 8) & 0xFFu;
            const uint32_t a00 = at(x0, y0), a10 = fx ? at(x0 + 1, y0) : 0u;
            const uint32_t a01 = fy ? at(x0, y0 + 1) : 0u, a11 = (fx && fy) ? at(x0 + 1, y0 + 1) : 0u;
            const uint32_t top = a00 * (256u - fx) + a10 * fx, bot = a01 * (256u - fx) + a11 * fx;
            out[i] = uint8_t(((top * (256u - fy) + bot * fy + 32768u) >> 16) ^ m_flip);
        }
    }

   public:
    template <typename Xf>
    icon_mask_renderer(Destination& dst, const icon_mask<Paint, Source, Transform>& im, const srect16* clip, const Xf&, draw_cache* cache)
        : m_inner(dst, im.paint, clip, im.m, cache),
          m_src(im.source),
          m_bits(icon_bits(im.source)),
          m_map(),
          m_x0(im.source_rect.x1),
          m_y0(im.source_rect.y1),
          m_w(int32_t(im.source_rect.width())),
          m_h(int32_t(im.source_rect.height())),
          m_dx(0),
          m_dy(0),
          m_flip(im.invert ? 255u : 0u),
          m_shift(false),
          m_bilinear(false),
          m_valid(false) {
        matrix inv;
        m_valid = m_w > 0 && m_h > 0 && paint_inverse(matrix::create_translate(im.location.x, im.location.y), im.m, &inv);
        if (!m_valid) return;
        m_map.set(inv);
        m_shift = m_map.is_translation() && (m_map.e & 0xFFFF) == 0 && (m_map.f & 0xFFFF) == 0;
        m_dx = m_map.e >> 16;
        m_dy = m_map.f >> 16;
        // an alpha map resamples nearest or bilinear: bicubic (and none,
        // for now) are bilinear here
        m_bilinear = im.interpolation != resample_mode::nearest && !m_shift;
    }
    bool visible() const { return m_valid && m_inner.visible(); }
    const srect16& clip() const { return m_inner.clip(); }
    // len pixels from x, each at its own coverage
    gfx_result cover(int x, int y, int len, const uint8_t* cov) {
        uint8_t a[GFX_COVERAGE_CHUNK];
        while (len > 0) {
            const int n = len < GFX_COVERAGE_CHUNK ? len : GFX_COVERAGE_CHUNK;
            mask(x, y, n, a);
            for (int i = 0; i < n; ++i) a[i] = uint8_t(div255(uint32_t(a[i]) * cov[i]));
            const gfx_result r = m_inner.cover(x, y, n, a);
            if (r != gfx_result::success) return r;
            x += n;
            len -= n;
            cov += n;
        }
        return gfx_result::success;
    }
    // len pixels from x, all at coverage c (1..255)
    gfx_result solid(int x, int y, int len, uint8_t c) {
        uint8_t a[GFX_COVERAGE_CHUNK];
        while (len > 0) {
            const int n = len < GFX_COVERAGE_CHUNK ? len : GFX_COVERAGE_CHUNK;
            mask(x, y, n, a);
            if (c != 255) {
                for (int i = 0; i < n; ++i) a[i] = uint8_t(div255(uint32_t(a[i]) * c));
            }
            const gfx_result r = m_inner.cover(x, y, n, a);
            if (r != gfx_result::success) return r;
            x += n;
            len -= n;
        }
        return gfx_result::success;
    }
};
template <typename Destination, typename Paint, typename Source, typename Transform>
struct span_renderer_select<Destination, icon_mask<Paint, Source, Transform>, void> {
    using type = icon_mask_renderer<Destination, Paint, Source, Transform>;
};

// The body of draw::icon, with a source rectangle: the internal form text
// uses to draw one glyph (a window of a glyph cache or atlas) at a time. The
// paint is in the shape's coordinates, under m, and doesn't move with
// location, so a gradient or texture spans a whole string drawn glyph by
// glyph, with no image of the string built first.
//
// matrix::identity with a clip rectangle and a whole-pixel location never
// rasterizes: a color is
// fast_icon (packed rows straight to the blenders), and a paint renders each
// row of the icon's alpha as coverage. Anything else draws the icon's
// rectangle through m (a scale and move whose corners land on whole pixels
// is drawn untransformed at those bounds, so its edges are exact), with the
// alpha sampled per pixel.
template <typename Destination, typename Location, typename Source, typename Paint, typename Transform, typename Clip>
gfx_result icon_draw(Destination& destination, const Location& location, const Source& source, const rect16& source_rect, const Paint& paint, const Transform& m,
                     resample_mode interpolation, bool invert, draw_cache* cache, const Clip& clip) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    static_assert(is_draw_source_v<Source>, "an icon's source must be a draw source (see gfx_target.hpp)");
    static_assert(Source::pixel_type::has_alpha, "an icon's source must have an alpha channel (an alpha map such as alpha_pixel<4>)");
    const rect16 sr = source_rect.normalize().crop(source.bounds());
    if (!sr.intersects(source.bounds())) return gfx_result::success;
    if constexpr (is_same<Transform, identity_matrix>::value && is_rect_clip_v<Clip> && is_whole_point_v<Location>) {
        (void)m;
        (void)interpolation;
        if constexpr (is_pixel_v<Paint>) {
            (void)cache;
            return fast_icon_impl(destination, (spoint16)location, source, sr, paint, rotation::none, invert, clip_rect(clip));
        } else {
            span_renderer_t<Destination, Paint> rn(destination, paint, clip_rect(clip), identity_matrix(), cache);
            if (!rn.visible()) return gfx_result::success;
            int x1, y1, x2, y2;
            if (!icon_visible((spoint16)location, sr.dimensions(), rn.clip(), &x1, &y1, &x2, &y2)) return gfx_result::success;
            return icon_rows(source, sr, (spoint16)location, rotation::none, invert, x1, y1, x2, y2,
                             [&](int x, int y, int n, const uint8_t* cov) { return rn.cover(x, y, n, cov); });
        }
    } else {
        coord_rect dr;
        if (!copy_landing(location, int32_t(sr.width()), int32_t(sr.height()), &dr)) return gfx_result::success;
        const icon_mask<Paint, Source, Transform> im{paint, source, sr, location, m, interpolation, invert};
        if constexpr (!is_same<Transform, identity_matrix>::value) {
            srect16 snapped;
            if (copy_snap_bounds(make_raster_xform(m), dr, &snapped)) {
                return raster_draw(destination, rounded_rectangle_edges(snapped, corner_radii()), im, fill_rule::non_zero, identity_matrix(), cache, clip);
            }
        }
        return raster_draw(destination, rounded_rectangle_edges(dr, corner_radii()), im, fill_rule::non_zero, m, cache, clip);
    }
}
template <typename T>
struct icon_cache_misplaced {
    static constexpr bool value = false;
};
}  // namespace helpers

namespace draw {
/// @brief Draws an icon in one color at whole pixels: an alpha map whose alpha
/// is the coverage (opaque draws the color, clear draws nothing, between them
/// blends), turned and mirrored by quarter turns. 2.x's draw::icon, as
/// fast_ routines are. Packed alpha bitmaps in RAM (alpha_pixel<1>, <2>, <4>
/// or <8>) are read a row at a time; runs of clear and solid pixels cost one
/// skip or one fill. A write-only destination gets the pixels at least half
/// covered, opaque.
/// @param destination the draw destination
/// @param location the top left of the turned icon
/// @param source the alpha map: any draw source with an alpha channel
/// @param color the color, in any pixel type (its own alpha multiplies the icon's)
/// @param rot how the icon is turned and mirrored (see rotation)
/// @param invert draw where the icon is clear instead (inside its rectangle)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Source, typename PixelType, typename Clip = no_clip>
helpers::enable_if_t<helpers::fast_clip_check<Clip, helpers::is_draw_clip_v<Clip>>::value, gfx_result> fast_icon(Destination& destination, spoint16 location,
                                                                                                             const Source& source, PixelType color,
                                                                                                             rotation rot = rotation::none, bool invert = false,
                                                                                                             const Clip& clip = Clip()) {
    return helpers::fast_icon_impl(destination, location, source, source.bounds(), color, rot, invert, helpers::clip_rect(clip));
}

/// @brief Draws an icon in any paint, anti-aliased: an alpha map whose alpha is
/// the coverage. The icon's rectangle sits at location and goes through m,
/// with its alpha resampled; the paint lies in the shape's coordinates under
/// m and doesn't move with location, so icons drawn one after another share
/// one gradient or texture. matrix::identity with a clip rectangle draws
/// pixel for pixel with no rasterizing (a color is draw::fast_icon).
/// @param destination the draw destination
/// @param location the icon's top left, before m, in any coordinate type (a
///   fraction places it between pixels, resampled)
/// @param source the alpha map: any draw source with an alpha channel
/// @param paint a color in any pixel type, or a paint
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param interpolation how the alpha is resampled under m: nearest, or bilinear
/// (bicubic is bilinear here; automatic is nearest for whole-pixel moves)
/// @param invert draw where the icon is clear instead (inside its rectangle)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @param scratch where the draw's scratch memory comes from (no_allocator(): the stack)
/// @return the result of the draw
template <typename Location = spoint16, typename Destination, typename Source, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_point_v<Location> && is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> icon(Destination& destination, const Location& location,
                                                                                                   const Source& source, const Paint& paint, const Transform& m,
                                                                                                   resample_mode interpolation = resample_mode::automatic,
                                                                                                   bool invert = false,
                                                                                                   const Clip& clip = Clip(), allocator& scratch = GFX_DRAW_ALLOCATOR) {
    return helpers::icon_draw(destination, location, source, source.bounds(), paint, m, interpolation, invert, helpers::draw_scratch(scratch), clip);
}
/// @brief icon() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param location the icon's top left, before m, in any coordinate type (a
///   fraction places it between pixels, resampled)
/// @param source the alpha map: any draw source with an alpha channel
/// @param paint a color in any pixel type, or a paint
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param interpolation how the alpha is resampled under m: nearest, or bilinear
/// (bicubic is bilinear here; automatic is nearest for whole-pixel moves)
/// @param invert draw where the icon is clear instead (inside its rectangle)
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Location = spoint16, typename Destination, typename Source, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_point_v<Location> && is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> icon(Destination& destination, const Location& location,
                                                                                                   const Source& source, const Paint& paint, const Transform& m,
                                                                                                   resample_mode interpolation,
                                                                                                   bool invert, draw_cache& cache,
                                                                                                   const Clip& clip = Clip()) {
    return helpers::icon_draw(destination, location, source, source.bounds(), paint, m, interpolation, invert, &cache, clip);
}
/// @brief Draws an icon in any paint, untransformed: draw::icon with matrix::identity.
/// @param destination the draw destination
/// @param location the icon's top left, in any coordinate type (a
///   fraction places it between pixels, resampled)
/// @param source the alpha map: any draw source with an alpha channel
/// @param paint a color in any pixel type, or a paint
/// @param invert draw where the icon is clear instead (inside its rectangle)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @param scratch where the draw's scratch memory comes from (no_allocator(): the stack)
/// @return the result of the draw
template <typename Location = spoint16, typename Destination, typename Source, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_point_v<Location> && helpers::is_draw_clip_v<Clip>, gfx_result> icon(Destination& destination, const Location& location, const Source& source, const Paint& paint,
                                                                     bool invert = false, const Clip& clip = Clip(), allocator& scratch = GFX_DRAW_ALLOCATOR) {
    return helpers::icon_draw(destination, location, source, source.bounds(), paint, identity_matrix(), resample_mode::automatic, invert, helpers::draw_scratch(scratch), clip);
}
/// @brief icon() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param location the icon's top left, in any coordinate type (a
///   fraction places it between pixels, resampled)
/// @param source the alpha map: any draw source with an alpha channel
/// @param paint a color in any pixel type, or a paint
/// @param invert draw where the icon is clear instead (inside its rectangle)
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Location = spoint16, typename Destination, typename Source, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_point_v<Location> && helpers::is_draw_clip_v<Clip>, gfx_result> icon(Destination& destination, const Location& location, const Source& source, const Paint& paint,
                                                                     bool invert, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::icon_draw(destination, location, source, source.bounds(), paint, identity_matrix(), resample_mode::automatic, invert, &cache, clip);
}
/// @cond
// Caches are taken by reference. A pointer to one would still convert to bool
// silently where invert goes, so catch it.
template <typename Destination, typename Source, typename Paint>
gfx_result icon(Destination&, spoint16, const Source&, const Paint&, draw_cache*) {
    static_assert(helpers::icon_cache_misplaced<Destination>::value,
                  "draw::icon(destination, location, source, paint, invert, cache, clip): the cache is a reference, and comes after invert");
    return gfx_result::invalid_argument;
}
template <typename Destination, typename Source, typename Paint, typename Transform>
helpers::enable_if_t<is_transform_v<Transform>, gfx_result> icon(Destination&, spoint16, const Source&, const Paint&, const Transform&, resample_mode, draw_cache*) {
    static_assert(helpers::icon_cache_misplaced<Destination>::value,
                  "draw::icon(destination, location, source, paint, m, interpolation, invert, cache, clip): the cache is a reference, and comes after invert");
    return gfx_result::invalid_argument;
}
/// @endcond
}  // namespace draw
}  // namespace gfx
#endif  // GFX_DRAW_ICON_HPP

#ifndef GFX_DRAW_COMMON_HPP
#define GFX_DRAW_COMMON_HPP
/// @file gfx_draw_common.hpp
/// Shared machinery for the draw routines: clipping, the row compositor that
/// blends a color over destination pixels, and the solid-color run writer.
/// Integer only.
#include "gfx_bitmap.hpp"
#include "gfx_palette.hpp"
#include "gfx_target.hpp"

namespace gfx {
/// @brief How the inside of a self-intersecting or multi-contour shape is decided.
enum struct fill_rule {
    /// @brief Inside where the winding number is non-zero.
    non_zero = 0,
    /// @brief Inside where the number of crossings is odd.
    even_odd
};

/// @brief The type of an absent clip, and the default of every draw's clip
/// argument. You never need to name it: leave the clip argument off.
struct no_clip final {};

namespace helpers {
// a clip a draw::fast_ routine takes: none, or a rectangle
template <typename T>
struct is_rect_clip {
    static constexpr bool value = is_same<T, no_clip>::value || is_same<T, srect16>::value;
};
template <typename T>
inline constexpr bool is_rect_clip_v = is_rect_clip<T>::value;
// a clip an anti-aliased draw takes: none, a rectangle, or a shape_clip
// (specialized in gfx_draw_raster.hpp)
template <typename T>
struct is_draw_clip {
    static constexpr bool value = is_rect_clip<T>::value;
};
template <typename T>
inline constexpr bool is_draw_clip_v = is_draw_clip<T>::value;
// the clip rectangle of a rect clip, or null
GFX_FORCE_INLINE const srect16* clip_rect(const no_clip&) { return nullptr; }
GFX_FORCE_INLINE const srect16* clip_rect(const srect16& clip) { return &clip; }
GFX_FORCE_INLINE const srect16* clip_rect(const srect16* clip) { return clip; }
// the area a draw may touch: the destination's bounds, cropped by clip if given.
// returns false when nothing is left.
template <typename Destination>
bool draw_clip(const Destination& dst, const srect16* clip, srect16* out) {
    const rect16 b = dst.bounds();
    if (b.x2 > 32767 || b.y2 > 32767) return false;  // coordinates are 16-bit signed in draw::
    srect16 c((int16_t)b.x1, (int16_t)b.y1, (int16_t)b.x2, (int16_t)b.y2);
    if (clip != nullptr) {
        const srect16 k = clip->normalize();
        if (!k.intersects(c)) return false;
        c = k.crop(c);
    }
    *out = c;
    return true;
}

// ---------------------------------------------------------------------------
// compositing: blending a color over pixels already in a destination

// t / 255 rounded, for t <= 65535 + 127 (a product of two 8-bit values)
GFX_FORCE_INLINE uint32_t div255(uint32_t t) {
    t += 128;
    return (t + (t >> 8)) >> 8;
}
// each byte of x times a / 255, rounded
GFX_FORCE_INLINE uint32_t byte_mul32(uint32_t x, uint32_t a) {
    uint32_t t = (x & 0xff00ffu) * a;
    t = (t + ((t >> 8) & 0xff00ffu) + 0x800080u) >> 8;
    t &= 0xff00ffu;
    x = ((x >> 8) & 0xff00ffu) * a;
    x = (x + ((x >> 8) & 0xff00ffu) + 0x800080u);
    x &= 0xff00ff00u;
    return x | t;
}
// Porter-Duff "over" for straight (not premultiplied) rgba8888 held as
// R<<24|G<<16|B<<8|A. fg has A = 255 and a is its effective alpha (1..254).
// An opaque destination is the plain lerp; a transparent one takes the color
// with alpha a; anything else is the full composite (32-bit divides only).
GFX_FORCE_INLINE uint32_t rgba32_over(uint32_t fg, uint32_t bg, uint32_t a) {
    const uint32_t ba = bg & 0xFFu;
    if (ba == 255u) return byte_mul32(bg, 255u - a) + byte_mul32(fg, a);
    if (ba == 0u) return (fg & 0xFFFFFF00u) | a;
    const uint32_t fw = a * 255u;         // fg weight, x255
    const uint32_t bw = ba * (255u - a);  // bg weight, x255
    const uint32_t tw = fw + bw;          // out alpha, x255 (> 0)
    const uint32_t half = tw >> 1;
    uint32_t out = (tw + 127u) / 255u;
    for (int sh = 8; sh <= 24; sh += 8) {
        const uint32_t fc = (fg >> sh) & 0xFFu, bc = (bg >> sh) & 0xFFu;
        out |= ((fc * fw + bc * bw + half) / tw) << uint32_t(sh);
    }
    return out;
}

// one pixel's blend in each fast layout, on logical values. fg is opaque; a
// is its alpha, 1..254. Shared by blend_row (one color) and draw::copy (a
// color per pixel).
GFX_FORCE_INLINE uint32_t blend_rgb565_px(uint32_t fg, uint32_t bg, uint32_t a) {
    uint32_t a5 = (a + 4) >> 3;  // 32 levels: one multiply per pixel
    if (a5 > 31) a5 = 31;
    const uint32_t fg_s = (fg & 0xF81Fu) | ((fg & 0x07E0u) << 16);
    const uint32_t bg_s = (bg & 0xF81Fu) | ((bg & 0x07E0u) << 16);
    const uint32_t bl = (bg_s + (((fg_s - bg_s) * a5) >> 5)) & 0x07E0F81Fu;
    return (bl & 0xFFFFu) | (bl >> 16);
}
GFX_FORCE_INLINE uint32_t blend_rgb888_px(uint32_t fg, uint32_t bg, uint32_t a) { return byte_mul32(bg, 255u - a) + byte_mul32(fg, a); }
GFX_FORCE_INLINE uint32_t blend_rgba8888_px(uint32_t fg, uint32_t bg, uint32_t a) { return rgba32_over(fg | 0xFFu, bg, a); }
GFX_FORCE_INLINE uint32_t blend_gray8_px(uint32_t fg, uint32_t bg, uint32_t a) { return div255(fg * a + bg * (255u - a)); }

// pixel layouts the compositor has fast paths for (logical layout, either
// byte order in memory)
struct blend_rgb565 {};
struct blend_rgb888 {};
struct blend_rgba8888 {};
struct blend_gray8 {};
struct blend_indexed {};
struct blend_generic {};

// the channel Name exists with this bit depth and shift
template <typename P, typename Name>
constexpr bool channel_at(size_t depth, size_t shift) {
    if constexpr (P::template channel_index_by_name<Name>::value < 0) {
        (void)depth;
        (void)shift;
        return false;
    } else {
        using c = typename P::template channel_by_name<Name>;
        return c::bit_depth == depth && c::shift == shift;
    }
}
template <typename Destination>
struct blend_tag {
   private:
    using P = typename Destination::pixel_type;
    using n = channel_name;
    // the in-place paths need row memory
    static constexpr bool mem = P::byte_aligned && has_span_v<Destination> && !P::is_indexed;
    static constexpr bool is565 = mem && P::bit_depth == 16 && P::channels == 3 && channel_at<P, n::R>(5, 11) && channel_at<P, n::G>(6, 5) && channel_at<P, n::B>(5, 0);
    static constexpr bool is888 = mem && P::bit_depth == 24 && P::channels == 3 && channel_at<P, n::R>(8, 16) && channel_at<P, n::G>(8, 8) && channel_at<P, n::B>(8, 0);
    static constexpr bool is8888 = mem && P::bit_depth == 32 && P::channels == 4 && channel_at<P, n::R>(8, 24) && channel_at<P, n::G>(8, 16) && channel_at<P, n::B>(8, 8) && channel_at<P, n::A>(8, 0);
    // TODO: fast path for monochrome and gray4 (common with e-paper and may be used as font glyphs to save memory)
    static constexpr bool ismono = mem && P::bit_depth == 1 && P::channels == 1 && channel_at<P, n::L>(1, 0);
    static constexpr bool isgray8 = mem && P::bit_depth == 8 && P::channels == 1 && channel_at<P, n::L>(8, 0);
    static constexpr bool isgray4 = mem && P::bit_depth == 4 && P::channels == 1 && channel_at<P, n::L>(4, 0);

   public:
    using type = conditional_t<is565, blend_rgb565,
                 conditional_t<is888, blend_rgb888,
                 conditional_t<is8888, blend_rgba8888,
                 conditional_t<isgray8, blend_gray8,
                 conditional_t<P::is_indexed, blend_indexed, blend_generic>>>>>;
};

// calls op(pixel memory, i) for i in [0, width) along row y from x, through
// span() (which may end early, at a bitmap's or surface's edge)
template <typename Destination, typename Op>
GFX_FORCE_INLINE gfx_result for_each_pixel_mem(Destination& dst, int x, int y, int width, Op op) {
    constexpr size_t ps = Destination::pixel_type::packed_size;
    int i = 0;
    while (i < width) {
        const gfx_span s = dst.span(point16(uint16_t(x + i), uint16_t(y)));
        int n = int(s.length / ps);
        if (s.data == nullptr || n == 0) return gfx_result::invalid_argument;  // outside the destination
        if (n > width - i) n = width - i;
        uint8_t* d = s.data;
        for (int k = 0; k < n; ++k, ++i, d += ps) op(d, i);
    }
    return gfx_result::success;
}
// the alpha of pixel i: alpha, times cov[i] / 255 when there is coverage
GFX_FORCE_INLINE uint32_t blend_alpha(const uint8_t* cov, int i, uint32_t alpha) {
    return cov == nullptr ? alpha : div255(uint32_t(cov[i]) * alpha);
}

// Replaces each memory sample s of pixels [x, x + width) of row y with op(s)
// (int_type in, int_type out). 2- and 4-byte pixels check their alignment
// once per span, not once per pixel, and then step a word pointer: the run
// paths are tight loops even when gcc doesn't inline them (-O2 on Xtensa).
template <typename Destination, typename Op>
GFX_FORCE_INLINE gfx_result for_each_sample(Destination& dst, int x, int y, int width, Op op) {
    using P = typename Destination::pixel_type;
    using I = typename P::int_type;
    using store = pixel_store<P>;
    constexpr size_t ps = P::packed_size;
    int i = 0;
    while (i < width) {
        const gfx_span s = dst.span(point16(uint16_t(x + i), uint16_t(y)));
        int n = int(s.length / ps);
        if (s.data == nullptr || n == 0) return gfx_result::invalid_argument;  // outside the destination
        if (n > width - i) n = width - i;
        i += n;
        uint8_t* d = s.data;
        if constexpr (ps == 2 && sizeof(I) == 2) {
            if ((uintptr_t(d) & 1) == 0) {
                alias_u16* w = (alias_u16*)d;
                for (alias_u16* const e = w + n; w != e; ++w) *w = uint16_t(op(I(*w)));
                continue;
            }
        } else if constexpr (ps == 4 && sizeof(I) == 4) {
            if ((uintptr_t(d) & 3) == 0) {
                alias_u32* w = (alias_u32*)d;
                for (alias_u32* const e = w + n; w != e; ++w) *w = uint32_t(op(I(*w)));
                continue;
            }
        }
        for (uint8_t* const e = d + size_t(n) * ps; d != e; d += ps) {
            store::store(d, P::from_value(op(store::load(d).value)));
        }
    }
    return gfx_result::success;
}
// One color at one alpha over a run, in place. blend(logical bg) returns the
// logical result. The cache keys on the stored sample, so a run over one
// background blends once and never byte-swaps on a hit. It starts out holding
// the blend over px itself, so the loop has no "empty" state to test.
template <typename Destination, typename Blend>
GFX_FORCE_INLINE gfx_result blend_run_mem(Destination& dst, int x, int y, int width, typename Destination::pixel_type px, Blend blend) {
    using P = typename Destination::pixel_type;
    using I = typename P::int_type;
    I cache_bg = px.value;
    I cache_out = P::from_logical(I(blend(uint32_t(px.logical_value())))).value;
    return for_each_sample(dst, x, y, width, [&](I s) {
        if (s != cache_bg) {
            cache_bg = s;
            cache_out = P::from_logical(I(blend(uint32_t(P::from_value(s).logical_value())))).value;
        }
        return cache_out;
    });
}
// Opaque px over a run (an alpha of 255 reaching a run path)
template <typename Destination>
GFX_FORCE_INLINE gfx_result store_run_mem(Destination& dst, int x, int y, int width, typename Destination::pixel_type px) {
    using I = typename Destination::pixel_type::int_type;
    const I v = px.value;
    return for_each_sample(dst, x, y, width, [v](I) { return v; });
}

// one alpha (1..254, or 255 for opaque) over the whole run: the fast_*
// translucent fills and the rasterizer's interior runs
template <typename Destination>
gfx_result blend_run_impl(blend_rgb565, Destination& dst, int x, int y, int width, typename Destination::pixel_type px, uint8_t alpha) {
    if (alpha >= 255) return store_run_mem(dst, x, y, width, px);
    if (((uint32_t(alpha) + 4) >> 3) == 0) return gfx_result::success;  // under one 5-bit step
    const uint32_t fl = uint32_t(px.logical_value()), a = alpha;
    return blend_run_mem(dst, x, y, width, px, [fl, a](uint32_t bg) { return blend_rgb565_px(fl, bg, a); });
}
template <typename Destination>
gfx_result blend_run_impl(blend_rgb888, Destination& dst, int x, int y, int width, typename Destination::pixel_type px, uint8_t alpha) {
    if (alpha >= 255) return store_run_mem(dst, x, y, width, px);
    const uint32_t fg = uint32_t(px.logical_value()), a = alpha;
    return blend_run_mem(dst, x, y, width, px, [fg, a](uint32_t bg) { return blend_rgb888_px(fg, bg, a); });
}
template <typename Destination>
gfx_result blend_run_impl(blend_rgba8888, Destination& dst, int x, int y, int width, typename Destination::pixel_type px, uint8_t alpha) {
    using P = typename Destination::pixel_type;
    const uint32_t fg = uint32_t(px.logical_value()) | 0xFFu, a = alpha;
    const P opaque = P::from_logical(typename P::int_type(fg));
    if (alpha >= 255) return store_run_mem(dst, x, y, width, opaque);
    return blend_run_mem(dst, x, y, width, opaque, [fg, a](uint32_t bg) { return blend_rgba8888_px(fg, bg, a); });
}
template <typename Destination>
gfx_result blend_run_impl(blend_gray8, Destination& dst, int x, int y, int width, typename Destination::pixel_type px, uint8_t alpha) {
    if (alpha >= 255) return store_run_mem(dst, x, y, width, px);
    const uint32_t fg = uint32_t(px.logical_value()), a = alpha;
    return blend_run_mem(dst, x, y, width, px, [fg, a](uint32_t bg) { return blend_gray8_px(fg, bg, a); });
}
// indexed and generic: per pixel through point() either way, so the coverage
// path with no coverage is as good
template <typename Destination, typename Tag>
gfx_result blend_run_impl(Tag tag, Destination& dst, int x, int y, int width, typename Destination::pixel_type px, uint8_t alpha) {
    return blend_row_impl(tag, dst, x, y, width, px, nullptr, alpha);
}

// with a coverage array (or none, through the template above): the
// anti-aliased edges
// 565 with coverage: Opaque when alpha is 255, so a pixel's alpha is its
// coverage (div255(c * 255) is c). Aligned spans step a word pointer.
template <bool Opaque, typename Destination>
GFX_FORCE_INLINE gfx_result blend_row_565(Destination& dst, int x, int y, int width, typename Destination::pixel_type px, const uint8_t* cov, uint8_t alpha) {
    using P = typename Destination::pixel_type;
    using I = typename P::int_type;
    using store = pixel_store<P>;
    const uint32_t fl = uint32_t(px.logical_value());
    const I pv = px.value;
    // run cache: (stored background, 5-bit alpha) -> stored result
    I cache_bg = 0;
    uint32_t cache_a5 = 0xFFFFFFFFu;
    I cache_out = pv;
    // the stored result for stored background s at alpha a (1..254); false
    // when a rounds to no change
    auto blend = [&](I s, uint32_t a, I* out) -> bool {
        uint32_t a5 = (a + 4) >> 3;  // the cache keys on the quantized alpha
        if (a5 > 31) a5 = 31;
        if (a5 == 0) return false;
        if (s != cache_bg || a5 != cache_a5) {
            cache_out = P::from_logical(I(blend_rgb565_px(fl, uint32_t(P::from_value(s).logical_value()), a))).value;
            cache_bg = s;
            cache_a5 = a5;
        }
        *out = cache_out;
        return true;
    };
    int i = 0;
    while (i < width) {
        const gfx_span sp = dst.span(point16(uint16_t(x + i), uint16_t(y)));
        int n = int(sp.length / 2u);
        if (sp.data == nullptr || n == 0) return gfx_result::invalid_argument;  // outside the destination
        if (n > width - i) n = width - i;
        const uint8_t* c = cov + i;
        i += n;
        if ((uintptr_t(sp.data) & 1) == 0) {
            alias_u16* w = (alias_u16*)sp.data;
            for (const uint8_t* const e = c + n; c != e; ++c, ++w) {
                const uint32_t a = Opaque ? uint32_t(*c) : div255(uint32_t(*c) * alpha);
                if (a == 0) continue;
                if (a >= 255) {
                    *w = uint16_t(pv);
                    continue;
                }
                I o;
                if (blend(I(*w), a, &o)) *w = uint16_t(o);
            }
        } else {
            uint8_t* d = sp.data;
            for (const uint8_t* const e = c + n; c != e; ++c, d += 2) {
                const uint32_t a = Opaque ? uint32_t(*c) : div255(uint32_t(*c) * alpha);
                if (a == 0) continue;
                if (a >= 255) {
                    store::store(d, px);
                    continue;
                }
                I o;
                if (blend(store::load(d).value, a, &o)) store::store(d, P::from_value(o));
            }
        }
    }
    return gfx_result::success;
}
template <typename Destination>
gfx_result blend_row_impl(blend_rgb565, Destination& dst, int x, int y, int width, typename Destination::pixel_type px, const uint8_t* cov, uint8_t alpha) {
    using P = typename Destination::pixel_type;
    using store = pixel_store<P>;
    if (cov != nullptr && P::packed_size == 2 && sizeof(typename P::int_type) == 2) {
        if (alpha == 255) return blend_row_565<true>(dst, x, y, width, px, cov, alpha);
        return blend_row_565<false>(dst, x, y, width, px, cov, alpha);
    }
    const uint32_t fl = uint32_t(px.logical_value());
    // run cache: (background, 5-bit alpha) -> result
    uint32_t cache_bg = 0, cache_a5 = 0xFFFFFFFFu;
    P cache_out = px;
    return for_each_pixel_mem(dst, x, y, width, [&](uint8_t* d, int i) {
        const uint32_t a = blend_alpha(cov, i, alpha);
        if (a == 0) return;
        if (a >= 255) {
            store::store(d, px);
            return;
        }
        uint32_t a5 = (a + 4) >> 3;  // the cache keys on the quantized alpha
        if (a5 > 31) a5 = 31;
        if (a5 == 0) return;
        const uint32_t bg = uint32_t(store::load(d).logical_value());
        if (bg != cache_bg || a5 != cache_a5) {
            cache_out = P::from_logical(typename P::int_type(blend_rgb565_px(fl, bg, a)));
            cache_bg = bg;
            cache_a5 = a5;
        }
        store::store(d, cache_out);
    });
}
template <typename Destination>
gfx_result blend_row_impl(blend_rgb888, Destination& dst, int x, int y, int width, typename Destination::pixel_type px, const uint8_t* cov, uint8_t alpha) {
    using P = typename Destination::pixel_type;
    using store = pixel_store<P>;
    const uint32_t fg = uint32_t(px.logical_value());
    uint32_t cache_bg = 0, cache_a = 0x100u;
    P cache_out = px;
    return for_each_pixel_mem(dst, x, y, width, [&](uint8_t* d, int i) {
        const uint32_t a = blend_alpha(cov, i, alpha);
        if (a == 0) return;
        if (a >= 255) {
            store::store(d, px);
            return;
        }
        const uint32_t bg = uint32_t(store::load(d).logical_value());
        if (bg != cache_bg || a != cache_a) {
            cache_out = P::from_logical(typename P::int_type(blend_rgb888_px(fg, bg, a)));
            cache_bg = bg;
            cache_a = a;
        }
        store::store(d, cache_out);
    });
}
template <typename Destination>
gfx_result blend_row_impl(blend_rgba8888, Destination& dst, int x, int y, int width, typename Destination::pixel_type px, const uint8_t* cov, uint8_t alpha) {
    using P = typename Destination::pixel_type;
    using store = pixel_store<P>;
    const uint32_t fg = uint32_t(px.logical_value()) | 0xFFu;
    uint32_t cache_bg = 0, cache_a = 0x100u;
    P cache_out = px;
    return for_each_pixel_mem(dst, x, y, width, [&](uint8_t* d, int i) {
        const uint32_t a = blend_alpha(cov, i, alpha);
        if (a == 0) return;
        if (a >= 255) {
            store::store(d, P::from_logical(typename P::int_type(fg)));
            return;
        }
        const uint32_t bg = uint32_t(store::load(d).logical_value());
        if (bg != cache_bg || a != cache_a) {
            cache_out = P::from_logical(typename P::int_type(blend_rgba8888_px(fg, bg, a)));
            cache_bg = bg;
            cache_a = a;
        }
        store::store(d, cache_out);
    });
}
template <typename Destination>
gfx_result blend_row_impl(blend_gray8, Destination& dst, int x, int y, int width, typename Destination::pixel_type px, const uint8_t* cov, uint8_t alpha) {
    const uint32_t fg = uint32_t(px.logical_value());
    return for_each_pixel_mem(dst, x, y, width, [&](uint8_t* d, int i) {
        const uint32_t a = blend_alpha(cov, i, alpha);
        if (a == 0) return;
        *d = uint8_t(a >= 255 ? fg : blend_gray8_px(fg, uint32_t(*d), a));
    });
}
// indexed: blend in rgba and map back to the nearest palette entry. The cache
// matters most here: a hit skips two palette lookups and a nearest search.
template <typename Destination>
gfx_result blend_row_impl(blend_indexed, Destination& dst, int x, int y, int width, typename Destination::pixel_type px, const uint8_t* cov, uint8_t alpha) {
    using P = typename Destination::pixel_type;
    rgba_pixel<32> fgc;
    gfx_result r = convert_palette_to(dst, px, &fgc);
    if (r != gfx_result::success) return r;
    P cache_bg = px, cache_out = px;
    uint32_t cache_a = 0x100u;
    for (int i = 0; i < width; ++i) {
        const uint32_t a = blend_alpha(cov, i, alpha);
        if (a == 0) continue;
        const point16 p(uint16_t(x + i), uint16_t(y));
        if (a >= 255) {
            r = dst.point(p, px);
        } else {
            P bg;
            r = dst.point(p, &bg);
            if (r != gfx_result::success) return r;
            if (bg != cache_bg || a != cache_a) {
                rgba_pixel<32> bgc;
                r = convert_palette_to(dst, bg, &bgc);
                if (r != gfx_result::success) return r;
                r = convert_palette_from(dst, fgc.blend8(bgc, uint8_t(a)), &cache_out);
                if (r != gfx_result::success) return r;
                cache_bg = bg;
                cache_a = a;
            }
            r = dst.point(p, cache_out);
        }
        if (r != gfx_result::success) return r;
    }
    return gfx_result::success;
}
// anything else: through point(). A destination with its own alpha composites
// "over"; one without blends channel by channel (blend8).
template <typename Destination>
gfx_result blend_row_impl(blend_generic, Destination& dst, int x, int y, int width, typename Destination::pixel_type px, const uint8_t* cov, uint8_t alpha) {
    using P = typename Destination::pixel_type;
    P cache_bg = px, cache_out = px;
    uint32_t cache_a = 0x100u;
    for (int i = 0; i < width; ++i) {
        const uint32_t a = blend_alpha(cov, i, alpha);
        if (a == 0) continue;
        const point16 p(uint16_t(x + i), uint16_t(y));
        gfx_result r;
        if (a >= 255) {
            r = dst.point(p, px);
        } else {
            P bg;
            r = dst.point(p, &bg);
            if (r != gfx_result::success) return r;
            if (bg != cache_bg || a != cache_a) {
                if constexpr (P::has_alpha) {
                    cache_out = convert(px.opacity8(uint8_t(a)), bg);
                } else {
                    cache_out = px.blend8(bg, uint8_t(a));
                }
                cache_bg = bg;
                cache_a = a;
            }
            r = dst.point(p, cache_out);
        }
        if (r != gfx_result::success) return r;
    }
    return gfx_result::success;
}

// Blends px (an opaque color in the destination's pixel type) over pixels
// [x, x + width) of row y, which must lie inside the destination. Each pixel's
// alpha is alpha, times cov[i] / 255 when cov isn't null (coverage, for the
// anti-aliased draws). The destination must be readable.
//
// Fast paths blend in place through span() memory: rgb565, rgb888, rgba8888
// (composited "over") and 8-bit gray, in either byte order. Indexed
// destinations blend in rgba and map back to the palette. Anything else goes
// through point(). Each path caches its last result, so a run over a uniform
// background blends once.
// blend_row_cov (below) takes 1-, 2-, 4- and 8-bit coverage, packed, and can
// invert it: icons and font glyphs.
template <typename Destination>
gfx_result blend_row(Destination& dst, int x, int y, int width, typename Destination::pixel_type px, const uint8_t* cov, uint8_t alpha) {
    static_assert(is_draw_source_v<Destination>, "blending reads the destination: it must be a draw source too");
    if (width <= 0 || alpha == 0) return gfx_result::success;
    // decided once per row, so neither loop tests for coverage per pixel
    if (cov == nullptr) return blend_run_impl(typename blend_tag<Destination>::type{}, dst, x, y, width, px, alpha);
    return blend_row_impl(typename blend_tag<Destination>::type{}, dst, x, y, width, px, cov, alpha);
}

// reads packed coverage values of Bits bits (1, 2, 4 or 8), most significant
// bits first within each byte, as sub-byte bitmaps store pixels
template <unsigned Bits>
struct coverage_reader final {
    static_assert(Bits == 1 || Bits == 2 || Bits == 4 || Bits == 8, "coverage is 1, 2, 4 or 8 bits");
    static constexpr uint32_t max = (1u << Bits) - 1u;
    const uint8_t* p;
    uint8_t shift;  // the current value's shift within *p
    GFX_FORCE_INLINE coverage_reader(const uint8_t* data, unsigned bit_offset) : p(data + (bit_offset >> 3)), shift(uint8_t(8u - Bits - (bit_offset & 7u))) {}
    GFX_FORCE_INLINE uint32_t get() const {
        if constexpr (Bits == 8) {
            return *p;
        } else {
            return (uint32_t(*p) >> shift) & max;
        }
    }
    GFX_FORCE_INLINE void next() {
        if constexpr (Bits == 8) {
            ++p;
        } else {
            if (shift == 0) {
                shift = uint8_t(8u - Bits);
                ++p;
            } else {
                shift = uint8_t(shift - Bits);
            }
        }
    }
    // n values (xor flip) as 8-bit coverage into out, or-ing them into any
    // and and-ing them into all; a whole byte at a time once aligned
    GFX_FORCE_INLINE void decode(int n, uint32_t flip, uint8_t* out, uint32_t* any, uint32_t* all) {
        uint32_t a = *any, l = *all;
        int k = 0;
        if constexpr (Bits < 8) {
            constexpr int per = int(8u / Bits);
            while (k < n && shift != uint8_t(8u - Bits)) {
                const uint32_t v = get() ^ flip;
                next();
                a |= v;
                l &= v;
                out[k++] = expand(v);
            }
            const uint32_t fb = flip ? 0xFFu : 0u;
            for (; n - k >= per; k += per) {
                const uint32_t b = uint32_t(*p++) ^ fb;
                for (int j = 0; j < per; ++j) {
                    const uint32_t v = (b >> (8u - Bits * unsigned(j + 1))) & max;
                    a |= v;
                    l &= v;
                    out[k + j] = expand(v);
                }
            }
        }
        if (k < n) {
            // the first few of a byte (or, at 8 bits, all of them)
            if constexpr (Bits == 8) {
                for (; k < n; ++k) {
                    const uint32_t v = uint32_t(*p++) ^ flip;
                    a |= v;
                    l &= v;
                    out[k] = uint8_t(v);
                }
            } else {
                const uint32_t b = uint32_t(*p) ^ (flip ? 0xFFu : 0u);
                for (; k < n; ++k) {
                    const uint32_t v = (b >> shift) & max;
                    shift = uint8_t(shift - Bits);
                    a |= v;
                    l &= v;
                    out[k] = expand(v);
                }
            }
        }
        *any = a;
        *all = l;
    }
    // a value (0..max) as 8-bit coverage
    static GFX_FORCE_INLINE uint8_t expand(uint32_t v) {
        if constexpr (Bits == 1) return uint8_t(v ? 255u : 0u);
        else if constexpr (Bits == 2) return uint8_t(v * 85u);
        else if constexpr (Bits == 4) return uint8_t(v * 17u);
        else return uint8_t(v);
    }
};

/// @brief Pixels of partial coverage blend_row_cov expands per step, on the stack.
#ifndef GFX_COVERAGE_CHUNK
#define GFX_COVERAGE_CHUNK 32
#endif

// Blends px over pixels [x, x + width) of row y (inside the destination) by
// packed coverage: Bits bits per pixel (1, 2, 4 or 8), most significant bits
// first, starting bit_offset bits into cov (a multiple of Bits, as a bitmap's
// pixels are; 0..7 is enough: whole bytes move cov). Each pixel's alpha is
// alpha times its coverage; invert uses max minus the coverage. This is how
// icons and font glyphs reach blend_row's fast paths without a row expanded
// to 8 bits first:
// - uninverted 8-bit coverage is blend_row itself;
// - otherwise the row is decoded GFX_COVERAGE_CHUNK pixels at a time: an
//   all-clear chunk is skipped, an all-solid one is one blend_run_impl (a
//   store when alpha is 255), and any other goes to the per-pixel blender in
//   one call. (Splitting rows into runs instead cost a span lookup per run,
//   and glyph rows are mostly short runs: about 3x slower.)
// - a narrow row of 1-bit coverage in a solid color (a bitmap font's glyphs)
//   stores its set pixels straight into the row's memory.
// The destination must be readable.
template <unsigned Bits, typename Destination>
gfx_result blend_row_cov(Destination& dst, int x, int y, int width, typename Destination::pixel_type px, const uint8_t* cov, unsigned bit_offset, bool invert,
                         uint8_t alpha) {
    static_assert(is_draw_source_v<Destination>, "blending reads the destination: it must be a draw source too");
    using reader = coverage_reader<Bits>;
    using tag = typename blend_tag<Destination>::type;
    if (width <= 0 || alpha == 0) return gfx_result::success;
    if constexpr (Bits == 8) {
        if (!invert) return blend_row(dst, x, y, width, px, cov + (bit_offset >> 3), alpha);
    }
    using P = typename Destination::pixel_type;
    if constexpr (Bits == 1 && P::byte_aligned && has_span_v<Destination>) {
        if (alpha == 255 && width <= GFX_COVERAGE_CHUNK) {
            const gfx_span s = dst.span(point16(uint16_t(x), uint16_t(y)));
            if (s.data != nullptr && s.length >= size_t(width) * P::packed_size) {
                const uint8_t* p = cov + (bit_offset >> 3);
                const uint32_t fb = invert ? 0xFFu : 0u;
                uint8_t* d = s.data;
                // each byte's pixels, the next one in bit 7
                uint32_t b = ((uint32_t(*p) ^ fb) << (bit_offset & 7u)) & 0xFFu;
                int have = 8 - int(bit_offset & 7u);
                for (;;) {
                    if (width < have) b &= 0xFF00u >> width;
                    for (uint8_t* q = d; b != 0; q += P::packed_size, b = (b << 1) & 0xFFu) {
                        if (b & 0x80u) pixel_store<P>::store(q, px);
                    }
                    width -= have;
                    if (width <= 0) return gfx_result::success;
                    d += size_t(have) * P::packed_size;
                    have = 8;
                    b = uint32_t(*++p) ^ fb;
                }
            }
        }
    }
    const uint32_t flip = invert ? reader::max : 0u;  // v ^ max is max - v
    reader rd(cov, bit_offset);
    uint8_t chunk[GFX_COVERAGE_CHUNK];
    int i = 0;
    while (i < width) {
        const int n = width - i < GFX_COVERAGE_CHUNK ? width - i : GFX_COVERAGE_CHUNK;
        uint32_t any = 0, all = reader::max;
        rd.decode(n, flip, chunk, &any, &all);
        if (any != 0) {
            const gfx_result r =
                all == reader::max ? blend_run_impl(tag{}, dst, x + i, y, n, px, alpha) : blend_row_impl(tag{}, dst, x + i, y, n, px, chunk, alpha);
            if (r != gfx_result::success) return r;
        }
        i += n;
    }
    return gfx_result::success;
}

// Writes one solid color to a destination, clipped. The color is converted to
// the destination's pixel type (through its palette if indexed) once. A color
// with partial alpha is blended over what is already there (blend_row) when
// the destination can be read; otherwise it is drawn opaque. Fully transparent
// colors draw nothing.
//
// Single rows, single columns and single pixels of an opaque color go straight
// into row memory when the destination has span() and byte-aligned pixels, so
// the many short runs of an outline cost little. Larger rectangles go through
// the destination's fill().
template <typename Destination, typename PixelType>
class solid_writer final {
    static_assert(is_pixel_v<PixelType>, "fast_* draws take a single color (a pixel type). Gradients and textures are for the rasterized draws.");
    using dpx = typename Destination::pixel_type;
    static constexpr bool can_blend = PixelType::has_alpha && is_draw_source_v<Destination>;
    static constexpr bool direct = dpx::byte_aligned && has_span_v<Destination>;

    Destination& m_dst;
    srect16 m_clip;
    dpx m_px;
    uint8_t m_alpha;
    bool m_visible;
    bool m_blend;
    // the last row's memory, from the clip's left edge: outlines write two
    // runs per row, and the second reuses it
    int m_row_y;
    uint8_t* m_row;
    size_t m_row_len;

    // one row of an opaque color, straight into memory; false if the span
    // couldn't hold it (the caller falls back to fill)
    bool direct_row(int x1, int x2, int y) {
        if constexpr (direct) {
            if (y != m_row_y) {
                const gfx_span s = m_dst.span(point16(uint16_t(m_clip.x1), uint16_t(y)));
                m_row = s.data;
                m_row_len = s.length;
                m_row_y = y;
            }
            const size_t n = size_t(x2 - x1 + 1);
            const size_t off = size_t(x1 - m_clip.x1) * dpx::packed_size;
            if (m_row == nullptr || off + n * dpx::packed_size > m_row_len) return false;
            if (n == 1) {
                pixel_store<dpx>::store(m_row + off, m_px);
            } else {
                fill_packed(m_row + off, n, m_px);
            }
            return true;
        } else {
            (void)x1;
            (void)x2;
            (void)y;
            return false;
        }
    }
    gfx_result run(int x1, int y1, int x2, int y2) {
        // already normalized and clipped
        if (m_blend) {
            if constexpr (can_blend) {
                for (int y = y1; y <= y2; ++y) {
                    const gfx_result r = blend_row(m_dst, x1, y, x2 - x1 + 1, m_px, nullptr, m_alpha);
                    if (r != gfx_result::success) return r;
                }
            }
            return gfx_result::success;
        }
        if constexpr (direct) {
            if (y1 == y2) {
                if (direct_row(x1, x2, y1)) return gfx_result::success;
            } else if (x1 == x2) {
                // a column: find the row stride from two spans, then step a pointer
                const gfx_span s0 = m_dst.span(point16(uint16_t(x1), uint16_t(y1)));
                const gfx_span s1 = m_dst.span(point16(uint16_t(x1), uint16_t(y1 + 1)));
                if (s0.data != nullptr && s1.data != nullptr && s0.length >= dpx::packed_size && s1.data > s0.data) {
                    const size_t stride = size_t(s1.data - s0.data);
                    uint8_t* p = s0.data;
                    for (int y = y1; y <= y2; ++y, p += stride) pixel_store<dpx>::store(p, m_px);
                    return gfx_result::success;
                }
            }
        }
        return helpers::fill_rect(m_dst, rect16(uint16_t(x1), uint16_t(y1), uint16_t(x2), uint16_t(y2)), m_px);
    }

   public:
    solid_writer(Destination& dst, PixelType color, const srect16* clip)
        : m_dst(dst), m_clip(), m_px(), m_alpha(color.opacity8()), m_visible(false), m_blend(false), m_row_y(-1), m_row(nullptr), m_row_len(0) {
        if (!draw_clip(dst, clip, &m_clip)) return;
        if (m_alpha == 0) return;
        if constexpr (can_blend) m_blend = m_alpha < 255;
        if (convert_palette_from(dst, color.opacity8(255), &m_px) != gfx_result::success) return;
        m_visible = true;
    }
    // false if nothing can be drawn (fully clipped, transparent, or no palette)
    bool visible() const { return m_visible; }
    const srect16& clip() const { return m_clip; }
    // the color in the destination's pixel type, made opaque
    const dpx& color() const { return m_px; }
    // the color's alpha, 0..255
    uint8_t alpha() const { return m_alpha; }
    // a horizontal run, endpoints in either order, inclusive
    gfx_result hline(int xa, int xb, int y) {
        if (!m_visible || y < m_clip.y1 || y > m_clip.y2) return gfx_result::success;
        int lo = xa < xb ? xa : xb, hi = xa < xb ? xb : xa;
        if (lo < m_clip.x1) lo = m_clip.x1;
        if (hi > m_clip.x2) hi = m_clip.x2;
        if (lo > hi) return gfx_result::success;
        return run(lo, y, hi, y);
    }
    // a vertical run, endpoints in either order, inclusive
    gfx_result vline(int x, int ya, int yb) {
        if (!m_visible || x < m_clip.x1 || x > m_clip.x2) return gfx_result::success;
        int lo = ya < yb ? ya : yb, hi = ya < yb ? yb : ya;
        if (lo < m_clip.y1) lo = m_clip.y1;
        if (hi > m_clip.y2) hi = m_clip.y2;
        if (lo > hi) return gfx_result::success;
        return run(x, lo, x, hi);
    }
    // a filled rectangle, corners in either order, inclusive
    gfx_result rect(int xa, int ya, int xb, int yb) {
        if (!m_visible) return gfx_result::success;
        int x1 = xa < xb ? xa : xb, x2 = xa < xb ? xb : xa;
        int y1 = ya < yb ? ya : yb, y2 = ya < yb ? yb : ya;
        if (x1 < m_clip.x1) x1 = m_clip.x1;
        if (x2 > m_clip.x2) x2 = m_clip.x2;
        if (y1 < m_clip.y1) y1 = m_clip.y1;
        if (y2 > m_clip.y2) y2 = m_clip.y2;
        if (x1 > x2 || y1 > y2) return gfx_result::success;
        return run(x1, y1, x2, y2);
    }
    // a single pixel
    GFX_FORCE_INLINE gfx_result pixel(int x, int y) {
        if (!m_visible || x < m_clip.x1 || x > m_clip.x2 || y < m_clip.y1 || y > m_clip.y2) return gfx_result::success;
        if constexpr (direct) {
            if (!m_blend) {
                // straight to the pixel's own memory: no row cache to set up
                const gfx_span s = m_dst.span(point16(uint16_t(x), uint16_t(y)));
                if (s.data != nullptr && s.length >= dpx::packed_size) {
                    pixel_store<dpx>::store(s.data, m_px);
                    return gfx_result::success;
                }
            }
        }
        return run(x, y, x, y);
    }
};
}  // namespace helpers
}  // namespace gfx
#endif

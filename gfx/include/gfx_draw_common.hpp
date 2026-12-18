#ifndef GFX_DRAW_COMMON_HPP
#define GFX_DRAW_COMMON_HPP
/// @file gfx_draw_common.hpp
/// Shared machinery for the draw routines: clipping and writing a solid color
/// to any draw destination. Integer only.
#include "gfx_palette.hpp"
#include "gfx_target.hpp"

namespace gfx {
namespace helpers {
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

// Writes one solid color to a destination, clipped. The color is converted to
// the destination's pixel type (through its palette if indexed) once. A color
// with partial alpha is blended over what is already there when the
// destination can be read; otherwise it is drawn opaque. Fully transparent
// colors draw nothing.
template <typename Destination, typename PixelType>
class solid_writer final {
    static_assert(is_pixel_v<PixelType>, "fast_* draws take a single color (a pixel type). Gradients and textures are for the rasterized draws.");
    using dpx = typename Destination::pixel_type;
    static constexpr bool can_blend = PixelType::has_alpha && is_draw_source_v<Destination>;

    Destination& m_dst;
    srect16 m_clip;
    PixelType m_color;
    dpx m_px;
    bool m_visible;
    bool m_blend;
    // blend cache: runs over a uniform background convert once
    bool m_have_last;
    dpx m_last_bg;
    dpx m_last_out;

    gfx_result blend_pixel(int x, int y) {
        if constexpr (!can_blend) {
            (void)x;
            (void)y;
            return gfx_result::not_supported;  // never reached: m_blend stays false
        } else {
            const point16 p{uint16_t(x), uint16_t(y)};
            dpx bg;
            gfx_result r = m_dst.point(p, &bg);
            if (r != gfx_result::success) return r;
            if (!m_have_last || bg != m_last_bg) {
                r = convert_palette_from(m_dst, m_color, &m_last_out, &bg);
                if (r != gfx_result::success) return r;
                m_last_bg = bg;
                m_have_last = true;
            }
            return m_dst.point(p, m_last_out);
        }
    }
    gfx_result run(int x1, int y1, int x2, int y2) {
        // already normalized and clipped
        if (!m_blend) {
            return helpers::fill_rect(m_dst, rect16(uint16_t(x1), uint16_t(y1), uint16_t(x2), uint16_t(y2)), m_px);
        }
        for (int y = y1; y <= y2; ++y) {
            for (int x = x1; x <= x2; ++x) {
                const gfx_result r = blend_pixel(x, y);
                if (r != gfx_result::success) return r;
            }
        }
        return gfx_result::success;
    }

   public:
    solid_writer(Destination& dst, PixelType color, const srect16* clip)
        : m_dst(dst), m_clip(), m_color(color), m_px(), m_visible(false), m_blend(false), m_have_last(false), m_last_bg(), m_last_out() {
        if (!draw_clip(dst, clip, &m_clip)) return;
        const uint8_t alpha = color.opacity8();
        if (alpha == 0) return;
        if constexpr (can_blend) m_blend = alpha < 255;
        if (convert_palette_from(dst, color.opacity8(255), &m_px) != gfx_result::success) return;
        m_visible = true;
    }
    // false if nothing can be drawn (fully clipped, transparent, or no palette)
    bool visible() const { return m_visible; }
    const srect16& clip() const { return m_clip; }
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
    gfx_result pixel(int x, int y) {
        if (!m_visible || x < m_clip.x1 || x > m_clip.x2 || y < m_clip.y1 || y > m_clip.y2) return gfx_result::success;
        if (m_blend) return blend_pixel(x, y);
        return m_dst.point(point16(uint16_t(x), uint16_t(y)), m_px);
    }
};
}  // namespace helpers
}  // namespace gfx
#endif

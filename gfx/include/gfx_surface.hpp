#ifndef GFX_SURFACE_HPP
#define GFX_SURFACE_HPP
/// @file gfx_surface.hpp
/// Surfaces: a rectangle of another draw target, used as a draw target itself.
///
/// A surface holds a reference to a target and a rectangle in that target's
/// coordinates. Drawing at (0,0) on the surface lands at the rectangle's top
/// left on the target; anything outside the rectangle is clipped. The
/// rectangle may hang off the target's edges (a control scrolled partly off
/// screen): the parts that land outside the target are clipped too.
///
/// A surface is readable when its target is a draw source and writable when
/// its target is a draw destination; a surface of a const target is read-only.
/// It passes fill(), clear(), copy_to() and span()/cspan() through to the
/// target when the target has them, so drawing through a surface keeps the
/// target's fast paths. It works at every bit depth, since it only translates
/// coordinates.
///
/// A surface must not outlive its target. Surfaces nest.
#include "gfx_target.hpp"

namespace gfx {
/// A rectangle of another draw target, usable as a draw target itself.
/// @tparam Target the wrapped target type; const for a read-only surface
template <typename Target>
class surface final {
   public:
    /// This type.
    using type = surface;
    /// The wrapped target type.
    using target_type = Target;
    /// The pixel type, from the target.
    using pixel_type = typename Target::pixel_type;
    /// The palette type, from the target.
    using palette_type = typename Target::palette_type;

   private:
    Target* m_target;
    srect16 m_rect;
    using mutable_target = helpers::remove_const_t<Target>;

    // maps a surface location to the target, or false if it lands outside either
    bool to_target(point16 location, point16* out) const {
        if (location.x >= dimensions().width || location.y >= dimensions().height) return false;
        const int32_t x = int32_t(m_rect.x1) + location.x;
        const int32_t y = int32_t(m_rect.y1) + location.y;
        if (x < 0 || y < 0 || x > 65535 || y > 65535) return false;
        const rect16 tb = m_target->bounds();
        if (uint32_t(x) > tb.x2 || uint32_t(y) > tb.y2) return false;
        *out = point16(uint16_t(x), uint16_t(y));
        return true;
    }
    // maps a surface rectangle to the target, cropped to both; false if nothing is left.
    // out_skip receives how far the area's top left was cropped, in surface pixels.
    bool to_target(const rect16& area, rect16* out, point16* out_skip = nullptr) const {
        if (!area.intersects(bounds())) return false;
        const rect16 a = area.crop(bounds()).normalize();
        const rect16 tb = m_target->bounds();
        int32_t x1 = int32_t(m_rect.x1) + a.x1, y1 = int32_t(m_rect.y1) + a.y1;
        int32_t x2 = int32_t(m_rect.x1) + a.x2, y2 = int32_t(m_rect.y1) + a.y2;
        const int32_t ox = x1, oy = y1;
        if (x1 < 0) x1 = 0;
        if (y1 < 0) y1 = 0;
        if (x2 > int32_t(tb.x2)) x2 = tb.x2;
        if (y2 > int32_t(tb.y2)) y2 = tb.y2;
        if (x1 > x2 || y1 > y2) return false;
        *out = rect16(uint16_t(x1), uint16_t(y1), uint16_t(x2), uint16_t(y2));
        if (out_skip) *out_skip = point16(uint16_t(a.x1 + (x1 - ox)), uint16_t(a.y1 + (y1 - oy)));
        return true;
    }

   public:
    /// Constructs a surface over part of target.
    /// @param target the target to draw on; it must outlive the surface
    /// @param rect the area of the target, in the target's coordinates. It may
    ///   extend past the target's edges; it is normalized.
    surface(Target& target, const srect16& rect) : m_target(&target), m_rect(rect.normalize()) {}
    /// Constructs a surface over the whole of target.
    explicit surface(Target& target) : m_target(&target), m_rect((srect16)target.bounds()) {}

    /// The wrapped target.
    Target& target() const { return *m_target; }
    /// The surface's area in the target's coordinates.
    const srect16& rect() const { return m_rect; }
    /// Moves the surface's area to a new location on the target, keeping its size.
    void location(spoint16 value) { m_rect = srect16(value, m_rect.dimensions()); }
    /// The width and height in pixels.
    size16 dimensions() const { return size16(uint16_t(m_rect.width()), uint16_t(m_rect.height())); }
    /// The rectangle (0,0) to (width-1,height-1).
    rect16 bounds() const { return dimensions().bounds(); }
    /// The target's palette, or null.
    const palette_type* palette() const { return m_target->palette(); }

    /// Reads a pixel. Locations outside the surface or the target give a default pixel.
    gfx_result point(point16 location, pixel_type* out_pixel) const {
        if (out_pixel == nullptr) return gfx_result::invalid_argument;
        point16 tp;
        if (!to_target(location, &tp)) {
            *out_pixel = pixel_type();
            return gfx_result::success;
        }
        return m_target->point(tp, out_pixel);
    }
    /// Reads a pixel. Locations outside the surface or the target give a default pixel.
    pixel_type point(point16 location) const {
        pixel_type result;
        (void)point(location, &result);
        return result;
    }
    /// Writes a pixel. Locations outside the surface or the target are ignored.
    /// Only for writable targets.
    template <typename T = Target, typename = helpers::enable_if_t<!helpers::is_const_v<T>>>
    gfx_result point(point16 location, pixel_type pixel) {
        point16 tp;
        if (!to_target(location, &tp)) return gfx_result::success;
        return m_target->point(tp, pixel);
    }
    /// Fills a rectangle of the surface with a pixel, clipped to the surface and
    /// the target. Uses the target's fill() when it has one. Only for writable targets.
    template <typename T = Target, typename = helpers::enable_if_t<!helpers::is_const_v<T>>>
    gfx_result fill(const rect16& area, pixel_type pixel) {
        rect16 tr;
        if (!to_target(area, &tr)) return gfx_result::success;
        return helpers::fill_rect(*m_target, tr, pixel);
    }
    /// Fills the whole surface with a pixel. Only for writable targets.
    template <typename T = Target, typename = helpers::enable_if_t<!helpers::is_const_v<T>>>
    gfx_result fill(pixel_type pixel) {
        return fill(bounds(), pixel);
    }
    /// Clears a rectangle of the surface, clipped to the surface and the target.
    /// Uses the target's clear() when it has one, otherwise fills with a
    /// default pixel. Only for writable targets.
    template <typename T = Target, typename = helpers::enable_if_t<!helpers::is_const_v<T>>>
    gfx_result clear(const rect16& area) {
        rect16 tr;
        if (!to_target(area, &tr)) return gfx_result::success;
        if constexpr (has_clear_v<Target>) {
            return m_target->clear(tr);
        } else {
            return helpers::fill_rect(*m_target, tr, pixel_type());
        }
    }
    /// Clears the whole surface. Only for writable targets.
    template <typename T = Target, typename = helpers::enable_if_t<!helpers::is_const_v<T>>>
    gfx_result clear() {
        return clear(bounds());
    }

    /// Copies a rectangle of the surface to a draw destination, clipped to the
    /// surface, the target and the destination. Uses the target's copy_to()
    /// when it has one.
    template <typename Destination>
    gfx_result copy_to(const rect16& src_rect, Destination& dst, point16 location) const {
        static_assert(is_draw_destination_v<Destination>, "dst must be a draw destination (see gfx_target.hpp)");
        rect16 tr;
        point16 skip;
        if (!to_target(src_rect, &tr, &skip)) return gfx_result::success;
        const rect16 a = src_rect.normalize();
        const int32_t lx = int32_t(location.x) + (skip.x - a.x1), ly = int32_t(location.y) + (skip.y - a.y1);
        if (lx > 65535 || ly > 65535) return gfx_result::success;
        const point16 loc{uint16_t(lx), uint16_t(ly)};
        if constexpr (has_copy_to_v<mutable_target, Destination>) {
            return m_target->copy_to(tr, dst, loc);
        } else {
            const rect16 dst_full(loc, tr.dimensions());
            if (!dst_full.intersects(dst.bounds())) return gfx_result::success;
            const rect16 dr = dst_full.crop(dst.bounds());
            const rect16 sr(point16(uint16_t(tr.x1 + (dr.x1 - dst_full.x1)), uint16_t(tr.y1 + (dr.y1 - dst_full.y1))), dr.dimensions());
            return helpers::copy_pixels(*m_target, sr, dst, dr);
        }
    }

    /// The target's read-only row memory from location to the edge of the
    /// surface (or the target, whichever is nearer). Empty outside either, or
    /// when the target has none. Only when the target has cspan().
    template <typename T = mutable_target, typename = helpers::enable_if_t<has_cspan_v<T>>>
    gfx_cspan cspan(point16 location) const {
        point16 tp;
        if (!to_target(location, &tp)) return gfx_cspan{nullptr, 0};
        gfx_cspan s = m_target->cspan(tp);
        const size_t limit = size_t(m_rect.x2 - int32_t(tp.x) + 1) * pixel_type::packed_size;
        if (s.length > limit) s.length = limit;
        return s;
    }
    /// The target's writable row memory from location to the edge of the
    /// surface (or the target, whichever is nearer). Empty outside either, or
    /// when the target has none. Only for writable targets that have span().
    template <typename T = Target, typename = helpers::enable_if_t<!helpers::is_const_v<T> && has_span_v<T>>>
    gfx_span span(point16 location) const {
        point16 tp;
        if (!to_target(location, &tp)) return gfx_span{nullptr, 0};
        gfx_span s = m_target->span(tp);
        const size_t limit = size_t(m_rect.x2 - int32_t(tp.x) + 1) * pixel_type::packed_size;
        if (s.length > limit) s.length = limit;
        return s;
    }
};

/// Deduces the target type: `surface s(bmp, srect16(10, 10, 49, 29));`
template <typename Target>
surface(Target&, const srect16&) -> surface<Target>;
/// Deduces the target type: `surface s(bmp);`
template <typename Target>
surface(Target&) -> surface<Target>;
}  // namespace gfx
#endif

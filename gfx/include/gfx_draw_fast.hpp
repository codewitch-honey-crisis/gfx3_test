#ifndef GFX_DRAW_FAST_HPP
#define GFX_DRAW_FAST_HPP
/// @file gfx_draw_fast.hpp
/// draw::fast_* : aliased (hard-edged), integer-only drawing.
///
/// Every routine takes a draw destination, integer geometry, a color of any
/// pixel type and an optional clip rectangle, and returns a gfx_result.
///  * The color converts to the destination's pixel type once per call
///    (through the destination's palette when it is indexed).
///  * A color with partial alpha blends over the destination when the
///    destination can be read, and draws opaque otherwise. Every pixel of a
///    shape is written exactly once, so corners and shared edges don't
///    double-blend.
///  * Geometry is in signed 16-bit coordinates and may lie partly or wholly
///    outside the destination; it is clipped.
///  * Nothing allocates.
///
/// Rectangles are inclusive (x2,y2 is the last pixel). Lines are given as a
/// rectangle from (x1,y1) to (x2,y2), or as two points.
#include "gfx_draw_common.hpp"

namespace gfx {
/// How the inside of a self-intersecting or multi-contour shape is decided.
enum struct fill_rule {
    /// Inside where the winding number is non-zero.
    non_zero = 0,
    /// Inside where the number of crossings is odd.
    even_odd
};

namespace helpers {
// floor(sqrt(v))
inline uint32_t isqrt64(uint64_t v) {
    uint64_t res = 0, bit = uint64_t(1) << 62;
    while (bit > v) bit >>= 2;
    while (bit != 0) {
        if (v >= res + bit) {
            v -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return uint32_t(res);
}
// A box of W x H pixels whose corners are quarters of a cw x ch ellipse
// (cw <= W, ch <= H). cw = W and ch = H is an ellipse; smaller corners make a
// rounded rectangle. A pixel is inside when its center is inside the
// ellipse inscribed in its corner box.
struct round_shape {
    int W, H, cw, ch;
    // left inset of row y (0 <= y < H); the row spans [inset, W-1-inset]
    int inset(int y) const {
        int ry;
        const int half = ch / 2;
        if (y < half) {
            ry = y;
        } else if (y >= H - half) {
            ry = y - (H - ch);
        } else {
            return 0;
        }
        // the middle row(s) span the full width, so the shape always touches its box
        if (ry == ch / 2 || ((ch & 1) == 0 && ry == ch / 2 - 1)) return 0;
        // corner row ry: pixel x is inside when (2x+1-cw)^2/cw^2 + t^2/ch^2 <= 1,
        // t = 2ry+1-ch. With 8 fraction bits: d^2 * 65536 <= cw^2 * 65536 - s^2
        const int t = 2 * ry + 1 - ch;
        const uint64_t at = uint64_t(t < 0 ? -t : t);
        const uint64_t s = (at * uint64_t(cw) * 256u) / uint64_t(ch);
        const uint64_t lim = uint64_t(cw) * uint64_t(cw) * 65536u;
        int d = lim > s * s ? int(isqrt64(lim - s * s) / 256u) : 0;
        if (d > cw - 1) d = cw - 1;
        if ((d & 1) != ((cw - 1) & 1)) --d;
        if (d < 0) d = (cw - 1) & 1;  // keep at least the middle pixel(s)
        return (cw - 1 - d) / 2;
    }
};
// draws a round_shape at r: filled, or its one-pixel outline (the pixels
// inside with a 4-neighbor outside). Every pixel is written once.
template <typename Writer>
gfx_result draw_round_shape(Writer& w, const srect16& r, int cw, int ch, bool filled) {
    const round_shape sh{r.x2 - r.x1 + 1, r.y2 - r.y1 + 1, cw, ch};
    const srect16& c = w.clip();
    int y0 = c.y1 - r.y1, y1 = c.y2 - r.y1;
    if (y0 < 0) y0 = 0;
    if (y1 > sh.H - 1) y1 = sh.H - 1;
    gfx_result res = gfx_result::success;
    if (filled) {
        for (int y = y0; y <= y1 && res == gfx_result::success; ++y) {
            const int in = sh.inset(y);
            res = w.hline(r.x1 + in, r.x2 - in, r.y1 + y);
        }
        return res;
    }
    // rolling insets of the rows above and below
    int prev = y0 > 0 ? sh.inset(y0 - 1) : sh.W;
    int cur = sh.inset(y0);
    for (int y = y0; y <= y1 && res == gfx_result::success; ++y) {
        const int next = y + 1 < sh.H ? sh.inset(y + 1) : sh.W;
        int edge = prev > next ? prev : next;  // the outer neighbor's inset
        int last = edge - 1;                   // left segment: [cur, last]
        if (last < cur) last = cur;
        const int py = r.y1 + y;
        if (cur + last >= sh.W - 1 - 1 || last >= sh.W - 1 - last) {
            // segments meet: one run
            res = w.hline(r.x1 + cur, r.x2 - cur, py);
        } else {
            res = w.hline(r.x1 + cur, r.x1 + last, py);
            if (res == gfx_result::success) res = w.hline(r.x2 - last, r.x2 - cur, py);
        }
        prev = cur;
        cur = next;
    }
    return res;
}

// clipped Bresenham that writes whole horizontal or vertical runs at a time
template <typename Writer>
gfx_result fast_line_impl(Writer& w, int x0, int y0, int x1, int y1) {
    const srect16& c = w.clip();
    if (x0 == x1) return w.vline(x0, y0, y1);
    if (y0 == y1) return w.hline(x0, x1, y0);
    const int dx = x1 > x0 ? x1 - x0 : x0 - x1;
    const int dy = y1 > y0 ? y1 - y0 : y0 - y1;
    const int sx = x0 < x1 ? 1 : -1;
    const int sy = y0 < y1 ? 1 : -1;
    // ceil(a / b) for b > 0
    auto ceil_div = [](int64_t num, int64_t den) -> int64_t { return num >= 0 ? (num + den - 1) / den : -((-num) / den); };
    gfx_result r = gfx_result::success;
    if (dx >= dy) {
        const int64_t e0 = dx / 2;
        // skip straight to the first column inside the clip
        int ilo, ihi;
        if (sx > 0) {
            ilo = c.x1 - x0;
            ihi = c.x2 - x0;
        } else {
            ilo = x0 - c.x2;
            ihi = x0 - c.x1;
        }
        if (ilo < 0) ilo = 0;
        if (ihi > dx) ihi = dx;
        if (ilo > ihi) return gfx_result::success;
        const int64_t k = ceil_div(int64_t(dy) * ilo - e0, dx);
        int64_t e = e0 - int64_t(dy) * ilo + int64_t(dx) * k;
        int cur_y = y0 + sy * int(k);
        int run_x0 = x0 + sx * ilo;
        for (int i = ilo; i <= ihi; ++i) {
            if ((sy > 0 && cur_y > c.y2) || (sy < 0 && cur_y < c.y1)) break;
            e -= dy;
            bool step = false;
            if (e < 0) {
                e += dx;
                step = true;
            }
            if (step && i < ihi) {
                r = w.hline(run_x0, x0 + sx * i, cur_y);
                if (r != gfx_result::success) return r;
                cur_y += sy;
                run_x0 = x0 + sx * (i + 1);
            } else if (i == ihi) {
                r = w.hline(run_x0, x0 + sx * i, cur_y);
                if (r != gfx_result::success) return r;
            }
        }
    } else {
        const int64_t e0 = dy / 2;
        int ilo, ihi;
        if (sy > 0) {
            ilo = c.y1 - y0;
            ihi = c.y2 - y0;
        } else {
            ilo = y0 - c.y2;
            ihi = y0 - c.y1;
        }
        if (ilo < 0) ilo = 0;
        if (ihi > dy) ihi = dy;
        if (ilo > ihi) return gfx_result::success;
        const int64_t k = ceil_div(int64_t(dx) * ilo - e0, dy);
        int64_t e = e0 - int64_t(dx) * ilo + int64_t(dy) * k;
        int cur_x = x0 + sx * int(k);
        int run_y0 = y0 + sy * ilo;
        for (int i = ilo; i <= ihi; ++i) {
            if ((sx > 0 && cur_x > c.x2) || (sx < 0 && cur_x < c.x1)) break;
            e -= dx;
            bool step = false;
            if (e < 0) {
                e += dy;
                step = true;
            }
            if (step && i < ihi) {
                r = w.vline(cur_x, run_y0, y0 + sy * i);
                if (r != gfx_result::success) return r;
                cur_x += sx;
                run_y0 = y0 + sy * (i + 1);
            } else if (i == ihi) {
                r = w.vline(cur_x, run_y0, y0 + sy * i);
                if (r != gfx_result::success) return r;
            }
        }
    }
    return r;
}

// x (in 24.8) where edge a-b crosses the horizontal line at ys16 (16.16)
inline int32_t poly_edge_x(const spoint16& a, const spoint16& b, int32_t ys16) {
    const int64_t ay16 = int64_t(a.y) * 65536;
    const int64_t dyv = int64_t(b.y) - a.y;
    const int64_t dxv = int64_t(b.x) - a.x;
    return int32_t(int64_t(a.x) * 256 + ((ys16 - ay16) * dxv * 256) / (dyv * 65536));
}
// the next crossing strictly after (last_x, last_edge) in (x, edge) order.
// O(n) per crossing and zero storage.
inline bool poly_next_crossing(const spoint16* pts, size_t n, int32_t ys16, int32_t last_x, int last_edge,
                               int32_t* out_x, int* out_edge, int* out_dir) {
    bool found = false;
    for (size_t i = 0; i < n; ++i) {
        const spoint16& a = pts[i];
        const spoint16& b = pts[(i + 1 == n) ? 0 : i + 1];
        const bool a_above = int32_t(a.y) * 65536 < ys16;
        if (a_above == (int32_t(b.y) * 65536 < ys16)) continue;
        const int32_t x = poly_edge_x(a, b, ys16);
        if (x < last_x || (x == last_x && int(i) <= last_edge)) continue;
        if (!found || x < *out_x || (x == *out_x && int(i) < *out_edge)) {
            found = true;
            *out_x = x;
            *out_edge = int(i);
            *out_dir = a_above ? 1 : -1;
        }
    }
    return found;
}
}  // namespace helpers

/// Drawing routines. See gfx_draw_fast.hpp for the fast_* family.
namespace draw {

/// Draws one pixel.
/// @param destination the draw destination
/// @param location the pixel
/// @param color the color, in any pixel type
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result fast_point(Destination& destination, spoint16 location, PixelType color, const srect16* clip = nullptr) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    helpers::solid_writer<Destination, PixelType> w(destination, color, clip);
    return w.pixel(location.x, location.y);
}

/// Draws a one-pixel line from (x1,y1) to (x2,y2), both ends included.
/// @param destination the draw destination
/// @param line the endpoints, as a rectangle's two corners
/// @param color the color, in any pixel type
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result fast_line(Destination& destination, const srect16& line, PixelType color, const srect16* clip = nullptr) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    helpers::solid_writer<Destination, PixelType> w(destination, color, clip);
    if (!w.visible()) return gfx_result::success;
    return helpers::fast_line_impl(w, line.x1, line.y1, line.x2, line.y2);
}
/// Draws a one-pixel line between two points, both included.
template <typename Destination, typename PixelType>
gfx_result fast_line(Destination& destination, spoint16 from, spoint16 to, PixelType color, const srect16* clip = nullptr) {
    return fast_line(destination, srect16(from, to), color, clip);
}

/// Draws the outline of a rectangle, one pixel wide.
/// @param destination the draw destination
/// @param rect the rectangle (inclusive; corners in any order)
/// @param color the color, in any pixel type
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result fast_rectangle(Destination& destination, const srect16& rect, PixelType color, const srect16* clip = nullptr) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    helpers::solid_writer<Destination, PixelType> w(destination, color, clip);
    if (!w.visible()) return gfx_result::success;
    const srect16 r = rect.normalize();
    gfx_result res = w.hline(r.x1, r.x2, r.y1);
    if (res != gfx_result::success || r.y1 == r.y2) return res;
    res = w.hline(r.x1, r.x2, r.y2);
    if (res != gfx_result::success || r.y2 - r.y1 < 2) return res;
    res = w.vline(r.x1, r.y1 + 1, r.y2 - 1);
    if (res != gfx_result::success || r.x1 == r.x2) return res;
    return w.vline(r.x2, r.y1 + 1, r.y2 - 1);
}

/// Fills a rectangle.
/// @param destination the draw destination
/// @param rect the rectangle (inclusive; corners in any order)
/// @param color the color, in any pixel type
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result fast_filled_rectangle(Destination& destination, const srect16& rect, PixelType color, const srect16* clip = nullptr) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    helpers::solid_writer<Destination, PixelType> w(destination, color, clip);
    return w.rect(rect.x1, rect.y1, rect.x2, rect.y2);
}

/// Draws the outline of the ellipse that fits a rectangle, one pixel wide.
/// @param destination the draw destination
/// @param bounds the rectangle the ellipse fits (inclusive; corners in any order)
/// @param color the color, in any pixel type
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result fast_ellipse(Destination& destination, const srect16& bounds, PixelType color, const srect16* clip = nullptr) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    helpers::solid_writer<Destination, PixelType> w(destination, color, clip);
    if (!w.visible()) return gfx_result::success;
    const srect16 r = bounds.normalize();
    if (r.x1 == r.x2 || r.y1 == r.y2) return w.rect(r.x1, r.y1, r.x2, r.y2);
    return helpers::draw_round_shape(w, r, r.x2 - r.x1 + 1, r.y2 - r.y1 + 1, false);
}

/// Fills the ellipse that fits a rectangle.
/// @param destination the draw destination
/// @param bounds the rectangle the ellipse fits (inclusive; corners in any order)
/// @param color the color, in any pixel type
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result fast_filled_ellipse(Destination& destination, const srect16& bounds, PixelType color, const srect16* clip = nullptr) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    helpers::solid_writer<Destination, PixelType> w(destination, color, clip);
    if (!w.visible()) return gfx_result::success;
    const srect16 r = bounds.normalize();
    if (r.x1 == r.x2 || r.y1 == r.y2) return w.rect(r.x1, r.y1, r.x2, r.y2);
    return helpers::draw_round_shape(w, r, r.x2 - r.x1 + 1, r.y2 - r.y1 + 1, true);
}

/// Draws the outline of a rectangle with rounded corners, one pixel wide.
/// @param destination the draw destination
/// @param rect the rectangle (inclusive; corners in any order)
/// @param radii the corner radii, horizontal and vertical; clamped to half the
///   rectangle's size (radii at least that large draw an ellipse)
/// @param color the color, in any pixel type
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result fast_rounded_rectangle(Destination& destination, const srect16& rect, ssize16 radii, PixelType color, const srect16* clip = nullptr) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    helpers::solid_writer<Destination, PixelType> w(destination, color, clip);
    if (!w.visible()) return gfx_result::success;
    const srect16 r = rect.normalize();
    const int wd = r.x2 - r.x1 + 1, ht = r.y2 - r.y1 + 1;
    int a = radii.width > 0 ? radii.width * 2 : 0, b = radii.height > 0 ? radii.height * 2 : 0;
    if (a > wd) a = wd;
    if (b > ht) b = ht;
    if (a < 2 || b < 2) return fast_rectangle(destination, r, color, clip);
    return helpers::draw_round_shape(w, r, a, b, false);
}
/// Draws the outline of a rectangle with rounded corners of one radius.
template <typename Destination, typename PixelType>
gfx_result fast_rounded_rectangle(Destination& destination, const srect16& rect, int16_t radius, PixelType color, const srect16* clip = nullptr) {
    return fast_rounded_rectangle(destination, rect, ssize16(radius, radius), color, clip);
}

/// Fills a rectangle with rounded corners.
/// @param destination the draw destination
/// @param rect the rectangle (inclusive; corners in any order)
/// @param radii the corner radii, horizontal and vertical; clamped to half the
///   rectangle's size (radii at least that large fill an ellipse)
/// @param color the color, in any pixel type
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result fast_filled_rounded_rectangle(Destination& destination, const srect16& rect, ssize16 radii, PixelType color, const srect16* clip = nullptr) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    helpers::solid_writer<Destination, PixelType> w(destination, color, clip);
    if (!w.visible()) return gfx_result::success;
    const srect16 r = rect.normalize();
    const int wd = r.x2 - r.x1 + 1, ht = r.y2 - r.y1 + 1;
    int a = radii.width > 0 ? radii.width * 2 : 0, b = radii.height > 0 ? radii.height * 2 : 0;
    if (a > wd) a = wd;
    if (b > ht) b = ht;
    if (a < 2 || b < 2) return w.rect(r.x1, r.y1, r.x2, r.y2);
    return helpers::draw_round_shape(w, r, a, b, true);
}
/// Fills a rectangle with rounded corners of one radius.
template <typename Destination, typename PixelType>
gfx_result fast_filled_rounded_rectangle(Destination& destination, const srect16& rect, int16_t radius, PixelType color, const srect16* clip = nullptr) {
    return fast_filled_rounded_rectangle(destination, rect, ssize16(radius, radius), color, clip);
}

/// Draws connected one-pixel lines through a path's points, without closing it.
/// @param destination the draw destination
/// @param path the points
/// @param color the color, in any pixel type
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result fast_polyline(Destination& destination, const_spath16 path, PixelType color, const srect16* clip = nullptr) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    helpers::solid_writer<Destination, PixelType> w(destination, color, clip);
    if (!w.visible() || path.empty()) return gfx_result::success;
    if (path.size() == 1) return w.pixel(path[0].x, path[0].y);
    for (size_t i = 0; i + 1 < path.size(); ++i) {
        const gfx_result r = helpers::fast_line_impl(w, path[i].x, path[i].y, path[i + 1].x, path[i + 1].y);
        if (r != gfx_result::success) return r;
    }
    return gfx_result::success;
}

/// Draws the closed outline through a path's points, one pixel wide.
/// @param destination the draw destination
/// @param path the points; the last connects back to the first
/// @param color the color, in any pixel type
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result fast_polygon(Destination& destination, const_spath16 path, PixelType color, const srect16* clip = nullptr) {
    const gfx_result r = fast_polyline(destination, path, color, clip);
    if (r != gfx_result::success || path.size() < 3) return r;
    helpers::solid_writer<Destination, PixelType> w(destination, color, clip);
    const spoint16 last = path[path.size() - 1], first = path[0];
    return helpers::fast_line_impl(w, last.x, last.y, first.x, first.y);
}

/// Fills the polygon through a path's points. Pixels whose centers are inside
/// the shape are filled. No memory is allocated: the cost is O(points^2) per
/// row, which suits the vertex counts raster fills see.
/// @param destination the draw destination
/// @param path the points; the last connects back to the first
/// @param color the color, in any pixel type
/// @param rule how overlapping and self-intersecting areas are decided
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result fast_filled_polygon(Destination& destination, const_spath16 path, PixelType color, fill_rule rule = fill_rule::non_zero, const srect16* clip = nullptr) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    const size_t n = path.size();
    if (n < 3) return gfx_result::success;
    helpers::solid_writer<Destination, PixelType> w(destination, color, clip);
    if (!w.visible()) return gfx_result::success;
    srect16 pr = path.bounds();
    if (!pr.intersects(w.clip())) return gfx_result::success;
    pr = pr.crop(w.clip());
    const spoint16* pts = path.begin();
    for (int py = pr.y1; py <= pr.y2; ++py) {
        const int32_t ys16 = py * 65536 + 32768;  // pixel center
        int32_t last_x = INT32_MIN;
        int last_edge = -1;
        int winding = 0, parity = 0;
        int32_t xs = 0;
        for (;;) {
            int32_t x;
            int edge, dir;
            if (!helpers::poly_next_crossing(pts, n, ys16, last_x, last_edge, &x, &edge, &dir)) break;
            last_x = x;
            last_edge = edge;
            bool was_in, now_in;
            if (rule == fill_rule::even_odd) {
                was_in = parity != 0;
                parity ^= 1;
                now_in = parity != 0;
            } else {
                was_in = winding != 0;
                winding += dir;
                now_in = winding != 0;
            }
            if (!was_in && now_in) {
                xs = x;
            } else if (was_in && !now_in) {
                // pixels whose centers (x + 0.5) fall in [xs, x)
                const int px0 = int((xs - 128 + 255) >> 8);
                const int px1 = int((x - 128 - 1) >> 8);
                if (px0 <= px1) {
                    const gfx_result r = w.hline(px0, px1, py);
                    if (r != gfx_result::success) return r;
                }
            }
        }
    }
    return gfx_result::success;
}
}  // namespace draw
}  // namespace gfx
#endif

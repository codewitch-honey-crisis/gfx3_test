#ifndef GFX_DRAW_SHAPES_HPP
#define GFX_DRAW_SHAPES_HPP
/// @file gfx_draw_shapes.hpp
/// Anti-aliased shapes on the cell rasterizer (gfx_draw_raster.hpp), and the
/// edge sources that generate them.
///
/// Geometry matches the fast_* family: a shape is given by an inclusive pixel
/// rectangle, and the curve runs through the rectangle's outer pixel corners
/// (x1 to x2 + 1), so an anti-aliased shape lands on the pixels its fast_*
/// twin fills, with smooth edges.
///
/// The edge sources generate their edges as the rasterizer asks for them, so
/// no point array is stored and a big shape costs no more memory than a small
/// one. Curves are cut into chords at most about 1/8 pixel from the true
/// curve: (pi/2) * sqrt(r) chords per quarter of radius r, from 2 to 256. All
/// math is 32-bit integer; angles step through gfx::math's whole-degree sine
/// table with linear interpolation.
#include "gfx_draw_fast.hpp"
#include "gfx_draw_raster.hpp"

namespace gfx {
namespace helpers {
// one quarter turn in Q16 degrees
constexpr int32_t raster_q90 = int32_t(90) << 16;

// sine of an angle in Q16 degrees within [0, 90], Q15 (32767 = 1.0), from
// the first quadrant of gfx::math's whole-degree table with linear
// interpolation (within about 1/25000 of sin)
inline int32_t sin_q16deg_q1(int32_t a) {
    const int i = int(a >> 16);
    const int32_t f = a & 0xFFFF;
    const int32_t s0 = GFX_TABLE_AT(math::helpers::sin_table, i);
    if (f == 0) return s0;
    const int32_t s1 = GFX_TABLE_AT(math::helpers::sin_table, i + 1);  // i < 90 when f != 0
    return s0 + (((s1 - s0) * f + 0x8000) >> 16);       // s1 >= s0: no sign issues
}
// a (>= 0, under 2^23) times q / 32767 (|q| <= 32767, the trig scale), in
// 32-bit. q is rescaled so 32767 is exactly 32768 (the axis points land on
// the box), and a is split at bit 15 so neither product passes 2^31.
GFX_FORCE_INLINE int32_t raster_mul_q15(int32_t a, int32_t q) {
    const bool neg = q < 0;
    const uint32_t uq = (uint32_t(neg ? -q : q) * 32769u + 16384u) >> 15;
    const uint32_t ua = uint32_t(a);
    const uint32_t r = (ua >> 15) * uq + (((ua & 0x7FFFu) * uq + 0x4000u) >> 15);
    return neg ? -int32_t(r) : int32_t(r);
}
// the chords per quarter for a radius of r pixels: (pi/2) * sqrt(r), at
// least 2 and at most 256 (pi^2/4 = 2.4674)
inline int raster_quarter_steps(int32_t r) {
    if (r < 1) r = 1;
    // a 32-bit square root (r * 2468 / 1000 < 2^17): no 64-bit library calls
    uint32_t v = uint32_t(r) * 2468u / 1000u, root = 0;
    for (uint32_t bit = uint32_t(1) << 16; bit != 0; bit >>= 2) {
        if (v >= root + bit) {
            v -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
    }
    int n = int(root) + 1;
    if (n < 2) n = 2;
    if (n > 256) n = 256;
    return n;
}
// r (pixels) stretched by s (16.16), in 32-bit, at least r
inline int32_t raster_scaled_radius(int32_t r, uint32_t s) {
    if (s <= 65536u) return r;
    const uint32_t ur = uint32_t(r);
    const uint32_t v = ur * (s >> 16) + ((ur * (s & 0xFFFFu)) >> 16);
    return v > 0x7FFFu ? int32_t(0x7FFF) : int32_t(v);
}
// the point at angle a (Q16 degrees, any value in [0, 720)) of an ellipse
// with center (cx, cy) and radii (rx, ry), all in 24.8. 0 is east, angles
// grow clockwise on screen (toward +y).
inline void raster_ellipse_point(int32_t cx, int32_t cy, int32_t rx, int32_t ry, int32_t a, int32_t* x, int32_t* y) {
    while (a >= 4 * raster_q90) a -= 4 * raster_q90;
    const int q = int(a / raster_q90);
    const int32_t l = a - q * raster_q90;
    const int32_t s = sin_q16deg_q1(l), c = sin_q16deg_q1(raster_q90 - l);
    int32_t ux, uy;  // the unit vector, Q15
    switch (q) {
        case 0: ux = c; uy = s; break;
        case 1: ux = -s; uy = c; break;
        case 2: ux = -c; uy = -s; break;
        default: ux = s; uy = -c; break;
    }
    *x = cx + raster_mul_q15(rx, ux);
    *y = cy + raster_mul_q15(ry, uy);
}
// where an arc from start to end runs: a0 in [0, 360) degrees and a1 = a0 +
// the sweep, both Q16. Sweeps of 0 or less are empty, 360 or more are full.
struct arc_sweep final {
    static constexpr int32_t turn = int32_t(360) * 65536;
    int32_t a0, a1;
    bool full, empty;
    arc_sweep(angle start, angle end) : a0(start.raw % turn), a1(0), full(false), empty(end.raw <= start.raw) {
        // unsigned: the difference of two angles can pass 2^31
        const uint32_t sweep = uint32_t(end.raw) - uint32_t(start.raw);
        full = !empty && sweep >= uint32_t(turn);
        if (a0 < 0) a0 += turn;
        a1 = a0 + ((full || empty) ? 0 : int32_t(sweep));
    }
    // the part of box the arc can touch: that of the whole degrees around it
    srect16 bounds(const srect16& box) const {
        if (full || empty) return box;
        const int s = int(a0 >> 16);
        const int32_t sweep = ((a1 + 65535) >> 16) - s;
        return sweep >= 360 ? box : sector_bounds(box, s, sweep);
    }
};
// the angle of vertex k of the chord grid with n chords per quarter, Q16
// degrees (k may run past one turn, up to 8n)
GFX_FORCE_INLINE int32_t raster_grid_angle(int k, int n) {
    return int32_t(k / n) * raster_q90 + int32_t((uint32_t(k % n) * uint32_t(raster_q90)) / uint32_t(n));
}
// the unit vector of first-quadrant grid vertex j (0..n), Q15. Every grid
// vertex in every quadrant is a mirror of one of these, so all the shapes
// share their vertices exactly.
GFX_FORCE_INLINE void raster_grid_unit(int j, int n, int32_t* c, int32_t* s) {
    const int32_t l = int32_t((uint32_t(j) * uint32_t(raster_q90)) / uint32_t(n));
    *s = sin_q16deg_q1(l);
    *c = sin_q16deg_q1(raster_q90 - l);
}
// grid vertex j (0..n) of quadrant q (any; taken mod 4) of an ellipse, 24.8
inline void raster_grid_point(int32_t cx, int32_t cy, int32_t rx, int32_t ry, int q, int j, int n, int32_t* x, int32_t* y) {
    int32_t c, s;
    const bool odd = (q & 1) != 0;
    raster_grid_unit(odd ? n - j : j, n, &c, &s);
    const int32_t dx = raster_mul_q15(rx, c), dy = raster_mul_q15(ry, s);
    switch (q & 3) {
        case 0: *x = cx + dx; *y = cy + dy; break;
        case 1: *x = cx - dx; *y = cy + dy; break;
        case 2: *x = cx - dx; *y = cy - dy; break;
        default: *x = cx + dx; *y = cy - dy; break;
    }
}
// Emits the 4 chords of grid step j (vertex j to j + 1) in every quadrant of
// an ellipse (or of four corners, one center each: br, bl, tl, tr), oriented
// clockwise. Mirrored quadrants run the chord backward. false if the sink stopped.
template <typename Sink>
bool raster_quad_chords(Sink& sink, const int32_t* cx, const int32_t* cy, int32_t dx0, int32_t dy0, int32_t dx1, int32_t dy1) {
    return sink.line(cx[0] + dx0, cy[0] + dy0, cx[0] + dx1, cy[0] + dy1) &&  // 0..90
           sink.line(cx[1] - dx1, cy[1] + dy1, cx[1] - dx0, cy[1] + dy0) &&  // 90..180
           sink.line(cx[2] - dx0, cy[2] - dy0, cx[2] - dx1, cy[2] - dy1) &&  // 180..270
           sink.line(cx[3] + dx1, cy[3] - dy1, cx[3] + dx0, cy[3] - dy0);    // 270..360
}
// Emits the chords of first-quadrant grid steps 0..n around four centers
// (one per quadrant, as raster_quad_chords). false if the sink stopped.
template <typename Sink>
bool raster_emit_grid(Sink& sink, const int32_t* cx, const int32_t* cy, int32_t rx, int32_t ry, int n) {
    int32_t c, s;
    raster_grid_unit(0, n, &c, &s);
    int32_t dx0 = raster_mul_q15(rx, c), dy0 = raster_mul_q15(ry, s);
    for (int j = 1; j <= n; ++j) {
        raster_grid_unit(j, n, &c, &s);
        const int32_t dx1 = raster_mul_q15(rx, c), dy1 = raster_mul_q15(ry, s);
        if (!raster_quad_chords(sink, cx, cy, dx0, dy0, dx1, dy1)) return false;
        dx0 = dx1;
        dy0 = dy1;
    }
    return true;
}
// Emits an ellipse with center (cx, cy) and radii (rx, ry), all 24.8 (radii
// at most 2^23), with n chords per quarter. Shared by ellipse_edges and
// gfx::geometry. false if the sink stopped.
template <typename Sink>
bool raster_emit_ellipse(Sink& sink, int32_t cx, int32_t cy, int32_t rx, int32_t ry, int n) {
    const int32_t xs[4] = {cx, cx, cx, cx}, ys[4] = {cy, cy, cy, cy};
    return raster_emit_grid(sink, xs, ys, rx, ry, n);
}
// Emits a rounded rectangle with outer corners (x1, y1) and (x2, y2), x1 <=
// x2, y1 <= y2, and corner radii (rx, ry) already clamped to half the size
// (both 0 for square corners), all 24.8, with n chords per corner. Shared by
// rounded_rectangle_edges and gfx::geometry. false if the sink stopped.
template <typename Sink>
bool raster_emit_rounded_rectangle(Sink& sink, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t rx, int32_t ry, int n) {
    // the sides (horizontal ones carry no cover, but keep the contour whole)
    if (!sink.line(x1 + rx, y1, x2 - rx, y1) || !sink.line(x2, y1 + ry, x2, y2 - ry) || !sink.line(x2 - rx, y2, x1 + rx, y2) ||
        !sink.line(x1, y2 - ry, x1, y1 + ry)) {
        return false;
    }
    if (rx == 0) return true;
    // corner centers: bottom right, bottom left, top left, top right
    const int32_t cx[4] = {x2 - rx, x1 + rx, x1 + rx, x2 - rx};
    const int32_t cy[4] = {y2 - ry, y2 - ry, y1 + ry, y1 + ry};
    return raster_emit_grid(sink, cx, cy, rx, ry, n);
}
}  // namespace helpers

// TODO: text_edges i think? 

/// @brief The edges of a filled ellipse inscribed in a pixel rectangle, for
/// draw::rasterize(). The curve runs through the rectangle's outer pixel
/// corners. Edges are generated on each walk; nothing is stored.
class ellipse_edges final {
    int32_t m_cx, m_cy, m_rx, m_ry;  // 24.8
    srect16 m_box;
    int m_n;  // chords per quarter

   public:
    /// @param bounds the rectangle (inclusive; corners in any order)
    explicit ellipse_edges(const srect16& bounds) : m_box(bounds.normalize()) {
        m_cx = (int32_t(m_box.x1) + m_box.x2 + 1) * (helpers::raster_one / 2);
        m_cy = (int32_t(m_box.y1) + m_box.y2 + 1) * (helpers::raster_one / 2);
        m_rx = (int32_t(m_box.x2) - m_box.x1 + 1) * (helpers::raster_one / 2);
        m_ry = (int32_t(m_box.y2) - m_box.y1 + 1) * (helpers::raster_one / 2);
        const int32_t r = (m_rx > m_ry ? m_rx : m_ry) >> helpers::raster_shift;
        m_n = helpers::raster_quarter_steps(r);
    }
    /// @brief The pixels the ellipse can touch.
    /// @param out receives the result
    /// @return false when the ellipse is empty
    bool bounds(srect16* out) const {
        *out = m_box;
        return true;
    }
    /// @brief Adds chords for a transform that stretches the shape by up to scale
    /// (16.16), so the chords stay within about 1/8 pixel after it.
    /// @param scale how far the transform stretches the shape, 16.16 (65536: not at all)
    void scale_steps(uint32_t scale) {
        const int32_t r = (m_rx > m_ry ? m_rx : m_ry) >> helpers::raster_shift;
        m_n = helpers::raster_quarter_steps(helpers::raster_scaled_radius(r, scale));
    }
    /// @brief An upper bound on the cells the edges touch (saves the rasterizer a
    /// walk): the Manhattan perimeter plus two per chord.
    /// @return an upper bound on the cells the edges touch (saves the rasterizer a walk): the Manhattan perimeter plus two per chord
    uint32_t cells_estimate() const { return ((uint32_t(m_rx) + uint32_t(m_ry)) * 4u >> helpers::raster_shift) + 8u * uint32_t(m_n) + 4u; }
    /// @brief Calls sink.line(x0, y0, x1, y1) (24.8) for each chord, clockwise. Each
    /// first-quadrant chord is emitted with its three mirror images, so the
    /// edges come in quadrant order, not around the contour.
    /// @param sink receives the edges
    template <typename Sink>
    void edges(Sink& sink) const {
        helpers::raster_emit_ellipse(sink, m_cx, m_cy, m_rx, m_ry, m_n);
    }
};

/// @brief The edges of a filled pie wedge of an ellipse, for draw::rasterize(): the
/// center, the arc from start_angle clockwise to end_angle, and back. Angles
/// follow fast_arc(): whole degrees, 0 east, clockwise on screen, parametric
/// on an ellipse. A sweep of 360 or more is the whole ellipse; 0 or less is
/// nothing. The arc's inner vertices are the ellipse's own (ellipse_edges),
/// so wedges that split 360 degrees share their straight edges exactly.
class arc_edges final {
    int32_t m_cx, m_cy, m_rx, m_ry;  // 24.8
    int32_t m_a0, m_a1;               // Q16 degrees, 0 <= a0 < 360, a0 < a1
    srect16 m_box;                    // the ellipse's rectangle
    srect16 m_bounds;                 // the wedge's pixels
    int m_n;
    bool m_full, m_empty;

   public:
    /// @param bounds the ellipse's rectangle (inclusive; corners in any order)
    /// @param start_angle where the arc starts, in degrees
    /// @param end_angle where it ends, in degrees (clockwise from the start)
    arc_edges(const srect16& bounds, angle start_angle, angle end_angle) : m_box(bounds.normalize()) {
        m_cx = (int32_t(m_box.x1) + m_box.x2 + 1) * (helpers::raster_one / 2);
        m_cy = (int32_t(m_box.y1) + m_box.y2 + 1) * (helpers::raster_one / 2);
        m_rx = (int32_t(m_box.x2) - m_box.x1 + 1) * (helpers::raster_one / 2);
        m_ry = (int32_t(m_box.y2) - m_box.y1 + 1) * (helpers::raster_one / 2);
        const int32_t r = (m_rx > m_ry ? m_rx : m_ry) >> helpers::raster_shift;
        m_n = helpers::raster_quarter_steps(r);
        const helpers::arc_sweep sw(start_angle, end_angle);
        m_empty = sw.empty;
        m_full = sw.full;
        m_a0 = sw.a0;
        m_a1 = sw.a1;
        m_bounds = sw.bounds(m_box);
    }
    /// @brief The pixels the wedge can touch; false when the sweep is empty.
    /// @param out receives the result
    /// @return false when the sweep is empty
    bool bounds(srect16* out) const {
        *out = m_bounds;
        return !m_empty;
    }
    /// @brief Adds chords for a transform that stretches the shape by up to scale
    /// (16.16), so the chords stay within about 1/8 pixel after it.
    /// @param scale how far the transform stretches the shape, 16.16 (65536: not at all)
    void scale_steps(uint32_t scale) {
        const int32_t r = (m_rx > m_ry ? m_rx : m_ry) >> helpers::raster_shift;
        m_n = helpers::raster_quarter_steps(helpers::raster_scaled_radius(r, scale));
    }
    /// @brief An upper bound on the cells the edges touch: the ellipse's, plus the
    /// two radii.
    /// @return an upper bound on the cells the edges touch: the ellipse's, plus the two radii
    uint32_t cells_estimate() const {
        const uint32_t rr = (uint32_t(m_rx) + uint32_t(m_ry)) >> helpers::raster_shift;
        return rr * 6u + 8u * uint32_t(m_n) + 12u;
    }
    /// @brief Calls sink.line(x0, y0, x1, y1) (24.8) for each edge, clockwise.
    /// @param sink receives the edges
    template <typename Sink>
    void edges(Sink& sink) const {
        if (m_empty) return;
        if (m_full) {
            ellipse_edges(m_box).edges(sink);
            return;
        }
        int32_t px, py;
        helpers::raster_ellipse_point(m_cx, m_cy, m_rx, m_ry, m_a0, &px, &py);
        if (!sink.line(m_cx, m_cy, px, py)) return;
        // the grid's vertices strictly inside (a0, a1), then the end point
        int k = int(m_a0 / helpers::raster_q90) * m_n;
        while (helpers::raster_grid_angle(k, m_n) <= m_a0) ++k;
        for (;; ++k) {
            const int32_t a = helpers::raster_grid_angle(k, m_n);
            int32_t x, y;
            if (a >= m_a1) {
                helpers::raster_ellipse_point(m_cx, m_cy, m_rx, m_ry, m_a1, &x, &y);
                if (!sink.line(px, py, x, y)) return;
                px = x;
                py = y;
                break;
            }
            helpers::raster_grid_point(m_cx, m_cy, m_rx, m_ry, k / m_n, k % m_n, m_n, &x, &y);
            if (!sink.line(px, py, x, y)) return;
            px = x;
            py = y;
        }
        sink.line(px, py, m_cx, m_cy);
    }
};

/// @brief The edges of a filled rounded rectangle, for draw::rasterize(). The
/// corners are quarter ellipses with the given radii, clamped to half the
/// rectangle's size; radii at least that large make an ellipse, and a radius
/// of 0 a plain rectangle.
class rounded_rectangle_edges final {
    int32_t m_x1, m_y1, m_x2, m_y2;  // the outer corners, 24.8
    int32_t m_rx, m_ry;              // 24.8
    srect16 m_box;
    int m_n;

   public:
    /// @param bounds the rectangle (inclusive; corners in any order)
    /// @param radii the corner radii in pixels, horizontal and vertical
    rounded_rectangle_edges(const srect16& bounds, ssize16 radii) : m_box(bounds.normalize()) {
        m_x1 = int32_t(m_box.x1) * helpers::raster_one;
        m_y1 = int32_t(m_box.y1) * helpers::raster_one;
        m_x2 = (int32_t(m_box.x2) + 1) * helpers::raster_one;
        m_y2 = (int32_t(m_box.y2) + 1) * helpers::raster_one;
        const int32_t hw = (m_x2 - m_x1) / 2, hh = (m_y2 - m_y1) / 2;
        m_rx = radii.width > 0 ? int32_t(radii.width) * helpers::raster_one : 0;
        m_ry = radii.height > 0 ? int32_t(radii.height) * helpers::raster_one : 0;
        if (m_rx > hw) m_rx = hw;
        if (m_ry > hh) m_ry = hh;
        if (m_rx == 0 || m_ry == 0) m_rx = m_ry = 0;
        const int32_t r = (m_rx > m_ry ? m_rx : m_ry) >> helpers::raster_shift;
        m_n = helpers::raster_quarter_steps(r);
    }
    /// @brief The pixels the shape can touch.
    /// @param out receives the result
    /// @return false when the shape is empty
    bool bounds(srect16* out) const {
        *out = m_box;
        return true;
    }
    /// @brief Adds chords for a transform that stretches the shape by up to scale
    /// (16.16), so the corners' chords stay within about 1/8 pixel after it.
    /// @param scale how far the transform stretches the shape, 16.16 (65536: not at all)
    void scale_steps(uint32_t scale) {
        const int32_t r = (m_rx > m_ry ? m_rx : m_ry) >> helpers::raster_shift;
        m_n = helpers::raster_quarter_steps(helpers::raster_scaled_radius(r, scale));
    }
    /// @brief An upper bound on the cells the edges touch: the Manhattan perimeter
    /// plus two per edge.
    /// @return an upper bound on the cells the edges touch: the Manhattan perimeter plus two per edge
    uint32_t cells_estimate() const {
        return ((uint32_t(m_x2 - m_x1) + uint32_t(m_y2 - m_y1)) * 2u >> helpers::raster_shift) + 8u * uint32_t(m_n) + 12u;
    }
    /// @brief Calls sink.line(x0, y0, x1, y1) (24.8) for each edge, clockwise: the
    /// four sides, then the corners a chord at a time (each first-quadrant
    /// chord mirrored into all four).
    /// @param sink receives the edges
    template <typename Sink>
    void edges(Sink& sink) const {
        helpers::raster_emit_rounded_rectangle(sink, m_x1, m_y1, m_x2, m_y2, m_rx, m_ry, m_n);
    }
};

namespace draw {
/// @brief Fills an ellipse, anti-aliased. The curve runs through the rectangle's
/// outer pixel corners, so it covers the pixels fast_filled_ellipse() fills,
/// with smooth edges.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_ellipse(Destination& destination, const srect16& bounds, Paint paint, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, ellipse_edges(bounds), paint, fill_rule::non_zero, identity_matrix(), nullptr, clip);
}
/// @brief filled_ellipse() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_ellipse(Destination& destination, const srect16& bounds, Paint paint, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, ellipse_edges(bounds), paint, fill_rule::non_zero, identity_matrix(), &cache, clip);
}
/// @brief filled_ellipse() through a transform.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_ellipse(Destination& destination, const srect16& bounds,
                                                                                                            Paint paint, const Transform& m,
                                                                                                            const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, ellipse_edges(bounds), paint, fill_rule::non_zero, m, nullptr, clip);
}
/// @brief filled_ellipse() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_ellipse(Destination& destination, const srect16& bounds,
                                                                                                            Paint paint, const Transform& m,
                                                                                                            draw_cache& cache,
                                                                                                            const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, ellipse_edges(bounds), paint, fill_rule::non_zero, m, &cache, clip);
}
/// @brief filled_ellipse() with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_ellipse(Destination& destination, const rect16& bounds, Paint paint, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, ellipse_edges((srect16)bounds), paint, fill_rule::non_zero, identity_matrix(), nullptr, clip);
}
/// @brief filled_ellipse() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_ellipse(Destination& destination, const rect16& bounds, Paint paint, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, ellipse_edges((srect16)bounds), paint, fill_rule::non_zero, identity_matrix(), &cache, clip);
}
/// @brief filled_ellipse() through a transform, with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_ellipse(Destination& destination, const rect16& bounds,
                                                                                                            Paint paint, const Transform& m,
                                                                                                            const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, ellipse_edges((srect16)bounds), paint, fill_rule::non_zero, m, nullptr, clip);
}
/// @brief filled_ellipse() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_ellipse(Destination& destination, const rect16& bounds,
                                                                                                            Paint paint, const Transform& m,
                                                                                                            draw_cache& cache,
                                                                                                            const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, ellipse_edges((srect16)bounds), paint, fill_rule::non_zero, m, &cache, clip);
}
/// @brief Fills a pie wedge of an ellipse, anti-aliased. Angles are whole degrees,
/// 0 is east, and the wedge sweeps clockwise from start_angle to end_angle,
/// as in fast_filled_arc(). A sweep of 360 or more fills the ellipse.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_arc(Destination& destination, const srect16& bounds, Paint paint, angle start_angle,
                                                                           angle end_angle, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, arc_edges(bounds, start_angle, end_angle), paint, fill_rule::non_zero, identity_matrix(), nullptr, clip);
}
/// @brief filled_arc() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_arc(Destination& destination, const srect16& bounds, Paint paint, angle start_angle,
                                                                           angle end_angle, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, arc_edges(bounds, start_angle, end_angle), paint, fill_rule::non_zero, identity_matrix(), &cache, clip);
}
/// @brief filled_arc() through a transform.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_arc(Destination& destination, const srect16& bounds,
                                                                                                        Paint paint, angle start_angle, angle end_angle,
                                                                                                        const Transform& m,
                                                                                                        const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, arc_edges(bounds, start_angle, end_angle), paint, fill_rule::non_zero, m, nullptr, clip);
}
/// @brief filled_arc() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_arc(Destination& destination, const srect16& bounds,
                                                                                                        Paint paint, angle start_angle, angle end_angle,
                                                                                                        const Transform& m, draw_cache& cache,
                                                                                                        const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, arc_edges(bounds, start_angle, end_angle), paint, fill_rule::non_zero, m, &cache, clip);
}
/// @brief filled_arc() with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_arc(Destination& destination, const rect16& bounds, Paint paint, angle start_angle,
                                                                           angle end_angle, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, arc_edges((srect16)bounds, start_angle, end_angle), paint, fill_rule::non_zero, identity_matrix(), nullptr, clip);
}
/// @brief filled_arc() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_arc(Destination& destination, const rect16& bounds, Paint paint, angle start_angle,
                                                                           angle end_angle, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, arc_edges((srect16)bounds, start_angle, end_angle), paint, fill_rule::non_zero, identity_matrix(), &cache, clip);
}
/// @brief filled_arc() through a transform, with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_arc(Destination& destination, const rect16& bounds,
                                                                                                        Paint paint, angle start_angle, angle end_angle,
                                                                                                        const Transform& m,
                                                                                                        const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, arc_edges((srect16)bounds, start_angle, end_angle), paint, fill_rule::non_zero, m, nullptr, clip);
}
/// @brief filled_arc() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_arc(Destination& destination, const rect16& bounds,
                                                                                                        Paint paint, angle start_angle, angle end_angle,
                                                                                                        const Transform& m, draw_cache& cache,
                                                                                                        const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, arc_edges((srect16)bounds, start_angle, end_angle), paint, fill_rule::non_zero, m, &cache, clip);
}
/// @brief Fills a rectangle with rounded corners, anti-aliased.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radii the corner radii, horizontal and vertical; clamped to half the
///   rectangle's size (radii at least that large fill an ellipse)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint,
                                                                                         ssize16 radii,
                                                                                         const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges(bounds, radii), paint, fill_rule::non_zero, identity_matrix(), nullptr, clip);
}
/// @brief filled_rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radii the corner radii, horizontal and vertical; clamped to half the
///   rectangle's size (radii at least that large fill an ellipse)
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint,
                                                                                         ssize16 radii, draw_cache& cache,
                                                                                         const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges(bounds, radii), paint, fill_rule::non_zero, identity_matrix(), &cache, clip);
}
/// @brief filled_rounded_rectangle() through a transform.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radii the corner radii, horizontal and vertical; clamped to half the
///   rectangle's size (radii at least that large fill an ellipse)
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(
    Destination& destination, const srect16& bounds, Paint paint, ssize16 radii, const Transform& m, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges(bounds, radii), paint, fill_rule::non_zero, m, nullptr, clip);
}
/// @brief filled_rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radii the corner radii, horizontal and vertical; clamped to half the
///   rectangle's size (radii at least that large fill an ellipse)
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(
    Destination& destination, const srect16& bounds, Paint paint, ssize16 radii, const Transform& m, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges(bounds, radii), paint, fill_rule::non_zero, m, &cache, clip);
}
/// @brief filled_rounded_rectangle() with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radii the corner radii, horizontal and vertical; clamped to half the
///   rectangle's size (radii at least that large fill an ellipse)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(Destination& destination, const rect16& bounds, Paint paint,
                                                                                         ssize16 radii,
                                                                                         const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges((srect16)bounds, radii), paint, fill_rule::non_zero, identity_matrix(), nullptr, clip);
}
/// @brief filled_rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radii the corner radii, horizontal and vertical; clamped to half the
///   rectangle's size (radii at least that large fill an ellipse)
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(Destination& destination, const rect16& bounds, Paint paint,
                                                                                         ssize16 radii, draw_cache& cache,
                                                                                         const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges((srect16)bounds, radii), paint, fill_rule::non_zero, identity_matrix(), &cache, clip);
}
/// @brief filled_rounded_rectangle() through a transform, with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radii the corner radii, horizontal and vertical; clamped to half the
///   rectangle's size (radii at least that large fill an ellipse)
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(
    Destination& destination, const rect16& bounds, Paint paint, ssize16 radii, const Transform& m, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges((srect16)bounds, radii), paint, fill_rule::non_zero, m, nullptr, clip);
}
/// @brief filled_rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radii the corner radii, horizontal and vertical; clamped to half the
///   rectangle's size (radii at least that large fill an ellipse)
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(
    Destination& destination, const rect16& bounds, Paint paint, ssize16 radii, const Transform& m, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges((srect16)bounds, radii), paint, fill_rule::non_zero, m, &cache, clip);
}
/// @brief Fills a rectangle with rounded corners of one radius, anti-aliased.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radius the corner radius; clamped to half the rectangle's size
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint,
                                                                                         int16_t radius,
                                                                                         const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges(bounds, ssize16(radius, radius)), paint, fill_rule::non_zero, identity_matrix(), nullptr, clip);
}
/// @brief filled_rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radius the corner radius; clamped to half the rectangle's size
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint,
                                                                                         int16_t radius, draw_cache& cache,
                                                                                         const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges(bounds, ssize16(radius, radius)), paint, fill_rule::non_zero, identity_matrix(), &cache, clip);
}
/// @brief filled_rounded_rectangle() through a transform.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radius the corner radius; clamped to half the rectangle's size
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(
    Destination& destination, const srect16& bounds, Paint paint, int16_t radius, const Transform& m, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges(bounds, ssize16(radius, radius)), paint, fill_rule::non_zero, m, nullptr, clip);
}
/// @brief filled_rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radius the corner radius; clamped to half the rectangle's size
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(
    Destination& destination, const srect16& bounds, Paint paint, int16_t radius, const Transform& m, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges(bounds, ssize16(radius, radius)), paint, fill_rule::non_zero, m, &cache, clip);
}
/// @brief filled_rounded_rectangle() with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radius the corner radius; clamped to half the rectangle's size
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(Destination& destination, const rect16& bounds, Paint paint,
                                                                                         int16_t radius,
                                                                                         const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges((srect16)bounds, ssize16(radius, radius)), paint, fill_rule::non_zero, identity_matrix(), nullptr, clip);
}
/// @brief filled_rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radius the corner radius; clamped to half the rectangle's size
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(Destination& destination, const rect16& bounds, Paint paint,
                                                                                         int16_t radius, draw_cache& cache,
                                                                                         const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges((srect16)bounds, ssize16(radius, radius)), paint, fill_rule::non_zero, identity_matrix(), &cache, clip);
}
/// @brief filled_rounded_rectangle() through a transform, with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radius the corner radius; clamped to half the rectangle's size
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(
    Destination& destination, const rect16& bounds, Paint paint, int16_t radius, const Transform& m, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges((srect16)bounds, ssize16(radius, radius)), paint, fill_rule::non_zero, m, nullptr, clip);
}
/// @brief filled_rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the shape's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radius the corner radius; clamped to half the rectangle's size
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> filled_rounded_rectangle(
    Destination& destination, const rect16& bounds, Paint paint, int16_t radius, const Transform& m, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, rounded_rectangle_edges((srect16)bounds, ssize16(radius, radius)), paint, fill_rule::non_zero, m, &cache, clip);
}
}  // namespace draw
}  // namespace gfx
#endif

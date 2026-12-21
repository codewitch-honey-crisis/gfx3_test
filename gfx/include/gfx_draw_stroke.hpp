#ifndef GFX_DRAW_STROKE_HPP
#define GFX_DRAW_STROKE_HPP
/// @file gfx_draw_stroke.hpp
/// Anti-aliased strokes: lines, polylines, polygons, rectangles, ellipses,
/// arcs, rounded rectangles and geometries, with caps, joins, miter limits
/// and dashes, on the cell rasterizer (gfx_draw_raster.hpp).
///
/// A stroke is the union of pieces: a rectangle along each segment, a wedge
/// on the outside of each join (miter, round or bevel) and a cap at each open
/// end, all wound the same way and filled under non-zero, as SVG paints
/// strokes. Edges that neighboring pieces share cancel exactly, so they are
/// never emitted: what reaches the rasterizer is each segment's two sides,
/// two edges through the vertex on the inside of each join, the outside of
/// each join, and the caps. Nothing is stored and nothing is allocated; the
/// stroke is generated as the rasterizer walks it, once per band.
///
/// Where pieces overlap (the inside of a sharp turn, a path crossing itself)
/// they fill as one, except that anti-aliased edges inside an overlap can
/// come out slightly too strong. That is within "close to SVG".
///
/// Round parts (round caps and joins, and the joints inside curves) use the
/// same chord grid as the filled circles: (pi/2) * sqrt(r) chords per
/// quarter. A turn smaller than about 1/16 pixel of error is a single bevel
/// edge whatever the join, so curves cost one edge per side per chord.
///
/// Coordinates: the integer draws put a stroke's center line through pixel
/// centers, so a 1 pixel stroke from (x1, y) to (x2, y) lands on that row,
/// and a box shape's 1 pixel stroke covers the pixels its fast_* outline
/// draws. A geometry is stroked as given (pixel corners, as SVG).
///
/// Ellipses and arcs (and undashed ellipses, circles and rounded rectangles
/// in a geometry) are stroked as rings: the outer curve at radius r + w/2 and
/// the inner at r - w/2, wound opposite ways. That is exact for circles and
/// rounded rectangles; on a strongly eccentric ellipse the width varies a
/// little. Dashed, they are walked along their center line instead.
///
/// All math is 32-bit integer.
#include "gfx_geometry.hpp"

namespace gfx {
/// @brief How a stroke's open ends are drawn.
enum struct line_cap {
    /// @brief Square, ending at the end point.
    butt = 0,
    /// @brief Square, extending half the width past the end point.
    square,
    /// @brief A half circle around the end point.
    round
};
/// @brief How a stroke's corners are drawn.
enum struct line_join {
    /// @brief A sharp corner, cut to a bevel past the miter limit.
    miter = 0,
    /// @brief A circular corner.
    round,
    /// @brief A corner cut flat.
    bevel
};

/// @brief How to stroke a shape: width, caps, joins, miter limit and an optional
/// dash pattern. Lengths are in the shape's units (pixels without a matrix).
/// The dash pattern is a view over the caller's array (int16_t pixels,
/// gfx::fixed24_8, or float), never copied: it must outlive the draw.
struct stroke_style {
    /// @brief The width (0 or less draws nothing).
    fixed24_8 width;
    /// @brief The open ends.
    line_cap cap;
    /// @brief The corners.
    line_join join;
    /// @brief The longest miter, as a multiple of the width (at least 1; SVG's
    /// default is 4). Past it a miter join is drawn beveled.
    fixed24_8 miter_limit;
    /// @brief The dash pattern's array (null: solid). Set it with dashed().
    const void* dash;
    /// @brief How many lengths it has. An odd count is repeated, as SVG does; a
    /// pattern summing to 0, or with a negative length, draws solid.
    uint16_t dash_count;
    /// @brief What the array holds: 0 int16_t, 1 fixed24_8, 2 float.
    uint8_t dash_kind;
    /// @brief How far into the pattern each subpath starts.
    fixed24_8 dash_offset;

    /// @brief A solid stroke 1 pixel wide, butt caps, miter joins, miter limit 4.
    constexpr stroke_style()
        : width(1), cap(line_cap::butt), join(line_join::miter), miter_limit(4), dash(nullptr), dash_count(0), dash_kind(0), dash_offset() {}
    /// @brief A solid stroke.
    /// @param width the width in pixels
    /// @param cap the open ends
    /// @param join the corners
    /// @param miter_limit the longest miter, as a multiple of the width
    constexpr explicit stroke_style(int width, line_cap cap = line_cap::butt, line_join join = line_join::miter, int miter_limit = 4)
        : width(width), cap(cap), join(join), miter_limit(miter_limit), dash(nullptr), dash_count(0), dash_kind(0), dash_offset() {}
    /// @brief A solid stroke with a fixed-point width and miter limit.
    /// @param width the width in pixels
    /// @param cap the ends
    /// @param join the corners
    /// @param miter_limit the longest miter, as a multiple of the width
    constexpr explicit stroke_style(fixed24_8 width, line_cap cap = line_cap::butt, line_join join = line_join::miter,
                                    fixed24_8 miter_limit = fixed24_8(4))
        : width(width), cap(cap), join(join), miter_limit(miter_limit), dash(nullptr), dash_count(0), dash_kind(0), dash_offset() {}
#ifndef GFX_NO_FLOATING_POINT
    /// @brief A solid stroke with a float width and miter limit (SVG's stroke-width
    /// and stroke-miterlimit).
    /// @param width the width in pixels
    /// @param cap the ends
    /// @param join the corners
    /// @param miter_limit the longest miter, as a multiple of the width
    explicit stroke_style(float width, line_cap cap = line_cap::butt, line_join join = line_join::miter, float miter_limit = 4.f)
        : width(width), cap(cap), join(join), miter_limit(miter_limit), dash(nullptr), dash_count(0), dash_kind(0), dash_offset() {}
    /// @brief A solid stroke with a double width and miter limit (as float).
    /// @param width the width in pixels
    /// @param cap the ends
    /// @param join the corners
    /// @param miter_limit the longest miter, as a multiple of the width
    explicit stroke_style(double width, line_cap cap = line_cap::butt, line_join join = line_join::miter, double miter_limit = 4.0)
        : stroke_style(float(width), cap, join, float(miter_limit)) {}
#endif
    /// @brief A copy dashed with lengths in whole pixels.
    /// @param lengths on, off, on, ... (the array is not copied)
    /// @param count how many
    /// @param offset how far into the pattern each subpath starts
    /// @return a copy dashed with lengths in whole pixels
    constexpr stroke_style dashed(const int16_t* lengths, size_t count, fixed24_8 offset = fixed24_8()) const {
        stroke_style r = *this;
        r.dash_in_place(lengths, count, 0, offset);
        return r;
    }
    /// @brief A copy dashed with fixed-point lengths.
    /// @param lengths the dash and gap lengths
    /// @param count the number of elements
    /// @param offset where in the pattern the stroke starts
    /// @return a copy dashed with fixed-point lengths
    constexpr stroke_style dashed(const fixed24_8* lengths, size_t count, fixed24_8 offset = fixed24_8()) const {
        stroke_style r = *this;
        r.dash_in_place(lengths, count, 1, offset);
        return r;
    }
    /// @brief A copy dashed with the lengths of an array.
    /// @param offset where in the pattern the stroke starts
    /// @param lengths the dash and gap lengths
    /// @return a copy dashed with the lengths of an array
    template <typename T, size_t N>
    constexpr stroke_style dashed(const T (&lengths)[N], fixed24_8 offset = fixed24_8()) const {
        return dashed(&lengths[0], N, offset);
    }
    /// @brief Dashes this style with lengths in whole pixels.
    /// @param lengths the dash and gap lengths
    /// @param count the number of elements
    /// @param offset where in the pattern the stroke starts
    /// @return *this
    constexpr stroke_style& dashed_in_place(const int16_t* lengths, size_t count, fixed24_8 offset = fixed24_8()) {
        return dash_in_place(lengths, count, 0, offset);
    }
    /// @brief Dashes this style with fixed-point lengths.
    /// @param lengths the dash and gap lengths
    /// @param count the number of elements
    /// @param offset where in the pattern the stroke starts
    /// @return *this
    constexpr stroke_style& dashed_in_place(const fixed24_8* lengths, size_t count, fixed24_8 offset = fixed24_8()) {
        return dash_in_place(lengths, count, 1, offset);
    }
#ifndef GFX_NO_FLOATING_POINT
    /// @brief A copy dashed with float lengths (SVG's stroke-dasharray and
    /// stroke-dashoffset).
    /// @param lengths the dash and gap lengths
    /// @param count the number of elements
    /// @param offset where in the pattern the stroke starts
    /// @return a copy dashed with float lengths (SVG's stroke-dasharray and stroke-dashoffset)
    stroke_style dashed(const float* lengths, size_t count, float offset = 0.f) const {
        stroke_style r = *this;
        r.dash_in_place(lengths, count, 2, fixed24_8(offset));
        return r;
    }
    /// @brief Dashes this style with float lengths.
    /// @param lengths the dash and gap lengths
    /// @param count the number of elements
    /// @param offset where in the pattern the stroke starts
    /// @return *this
    stroke_style& dashed_in_place(const float* lengths, size_t count, float offset = 0.f) { return dash_in_place(lengths, count, 2, fixed24_8(offset)); }
#endif
    /// @brief A copy with no dashes.
    /// @return a copy with no dashes
    constexpr stroke_style solid() const {
        stroke_style r = *this;
        r.dash = nullptr;
        r.dash_count = 0;
        return r;
    }

   private:
    constexpr stroke_style& dash_in_place(const void* lengths, size_t count, uint8_t kind, fixed24_8 offset) {
        dash = lengths;
        dash_count = uint16_t(count > 0xFFFFu ? 0xFFFFu : count);
        dash_kind = kind;
        dash_offset = offset;
        return *this;
    }
};

namespace helpers {
// ---- math ----

// a * u / 16384, rounded symmetrically, in 32-bit (|a| < 2^31, |u| <= 2^15)
GFX_FORCE_INLINE int32_t stroke_mul14(int32_t a, int32_t u) {
    const bool neg = (a < 0) != (u < 0);
    const uint32_t ua = a < 0 ? 0u - uint32_t(a) : uint32_t(a), uu = u < 0 ? 0u - uint32_t(u) : uint32_t(u);
    const uint32_t r = (ua >> 14) * uu + (((ua & 0x3FFFu) * uu + 0x2000u) >> 14);
    return neg ? -int32_t(r) : int32_t(r);
}
// The unit vector of (dx, dy) in Q14 (16384 = 1), and its length in the same
// units as dx, dy (24.8). false for a zero vector. 32-bit: the vector is
// scaled to 15 bits for the square root.
inline bool stroke_unit(int32_t dx, int32_t dy, int32_t* ux, int32_t* uy, uint32_t* len) {
    uint32_t ax = dx < 0 ? 0u - uint32_t(dx) : uint32_t(dx), ay = dy < 0 ? 0u - uint32_t(dy) : uint32_t(dy);
    uint32_t m = ax > ay ? ax : ay;
    if (m == 0) return false;
    int sh = 0;
    while (m >= 0x8000u) {
        m >>= 1;
        ++sh;
    }
    while (m < 0x4000u) {
        m <<= 1;
        --sh;
    }
    if (sh > 0) {
        ax >>= sh;
        ay >>= sh;
    } else if (sh < 0) {
        ax <<= -sh;
        ay <<= -sh;
    }
    const uint32_t l = geometry_isqrt(ax * ax + ay * ay);  // 2^14 <= l < 2^15.5
    const uint32_t inv = (uint32_t(1) << 29) / l;          // <= 2^15
    const int32_t x = int32_t((ax * inv + 0x4000u) >> 15), y = int32_t((ay * inv + 0x4000u) >> 15);
    *ux = dx < 0 ? -x : x;
    *uy = dy < 0 ? -y : y;
    if (len != nullptr) *len = sh >= 0 ? (l << sh) : ((l + (uint32_t(1) << (-sh - 1))) >> -sh);
    return true;
}
// The chord-grid vertex index (0..4n) of the first vertex at or past the
// direction (x, y) (|x|, |y| < 2^15, not both 0), clockwise from east: with
// strict, the first vertex strictly past it. A binary search of the grid by
// cross products, log2(n) steps.
inline int stroke_grid_index(int32_t x, int32_t y, int n, bool strict) {
    int q;
    int32_t lx, ly;  // the direction turned into the first quadrant: lx > 0, ly >= 0
    if (x > 0 && y >= 0) {
        q = 0;
        lx = x;
        ly = y;
    } else if (x <= 0 && y > 0) {
        q = 1;
        lx = y;
        ly = -x;
    } else if (x < 0 && y <= 0) {
        q = 2;
        lx = -x;
        ly = -y;
    } else {
        q = 3;
        lx = -y;
        ly = x;
    }
    // smallest j in [0, n] with vertex j at (or strictly) past the direction
    int lo = 0, hi = n;
    while (lo < hi) {
        const int mid = (lo + hi) >> 1;
        int32_t c, s;
        raster_grid_unit(mid, n, &c, &s);
        const int32_t cr = lx * s - ly * c;  // > 0: vertex mid is past the direction
        if (strict ? cr > 0 : cr >= 0) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return q * n + lo;
}

// the parameters of a stroke, in 24.8
struct stroke_params final {
    int32_t h;          // half the width (0: nothing)
    line_cap cap;
    line_join join;
    int32_t miter;      // the miter limit, 24.8, 256..65535
    const void* dash;   // the pattern (null or dash_total 0: solid)
    uint16_t dash_count;
    uint8_t dash_kind;
    int32_t dash_offset;
    uint32_t dash_total;  // one period of the pattern (odd counts doubled)

    stroke_params(int16_t width, line_cap c, line_join j, int16_t miter_limit)
        : h(0), cap(c), join(j), miter(256), dash(nullptr), dash_count(0), dash_kind(0), dash_offset(0), dash_total(0) {
        set(int32_t(width) * raster_one, int32_t(miter_limit) * raster_one);
    }
    explicit stroke_params(const stroke_style& s)
        : h(0), cap(s.cap), join(s.join), miter(256), dash(nullptr), dash_count(0), dash_kind(0), dash_offset(0), dash_total(0) {
        set(s.width.raw, s.miter_limit.raw);
        if (s.dash == nullptr || s.dash_count == 0) return;
        dash = s.dash;
        dash_count = s.dash_count;
        dash_kind = s.dash_kind;
        uint32_t t = 0;
        for (uint16_t i = 0; i < dash_count; ++i) {
            const int32_t v = raw_at(i);
            if (v < 0) return;  // SVG: a negative length makes the pattern invalid
            t += uint32_t(v);
            if (t > 0x3FFFFFFFu) t = 0x3FFFFFFFu;
        }
        if ((dash_count & 1u) != 0) t = t > 0x1FFFFFFFu ? 0x3FFFFFFFu : 2u * t;
        dash_total = t;
        if (t == 0) return;
        // the offset within one period
        int32_t o = s.dash_offset.raw;
        if (o < 0) {
            const uint32_t m = (0u - uint32_t(o)) % t;
            dash_offset = m == 0 ? 0 : int32_t(t - m);
        } else {
            dash_offset = int32_t(uint32_t(o) % t);
        }
    }
    bool dashed() const { return dash_total != 0; }
    // pattern entry i (any i; odd counts repeat), 24.8, at least 0
    uint32_t dash_at(uint32_t i) const {
        const int32_t v = raw_at(uint16_t(i % dash_count));
        return v < 0 ? 0u : uint32_t(v);
    }
    uint32_t dash_period_count() const { return (dash_count & 1u) != 0 ? 2u * dash_count : dash_count; }
    // how far past the center line a stroke reaches, 24.8, plus a pixel
    int32_t extent() const {
        int32_t e = h;
        if (join == line_join::miter) {
            const int32_t m = (h >> 8) * miter + (((h & 255) * miter + 255) >> 8);
            if (m > e) e = m;
        }
        if (cap == line_cap::square) {
            const int32_t s = (h >> 7) * 181 + (((h & 127) * 181 + 127) >> 7);  // h * sqrt(2)
            if (s > e) e = s;
        }
        if (e > (int32_t(1) << 24)) e = int32_t(1) << 24;
        return e + raster_one;
    }

   private:
    void set(int32_t width_raw, int32_t miter_raw) {
        if (width_raw <= 0) return;
        if (width_raw > (int32_t(1) << 24)) width_raw = int32_t(1) << 24;
        h = (width_raw + 1) >> 1;
        miter = miter_raw < raster_one ? raster_one : (miter_raw > 0xFFFF ? 0xFFFF : miter_raw);
    }
    int32_t raw_at(uint16_t i) const {
        switch (dash_kind) {
            case 0: return int32_t(((const int16_t*)dash)[i]) * raster_one;
            case 1: return ((const fixed24_8*)dash)[i].raw;
#ifndef GFX_NO_FLOATING_POINT
            case 2: {
                const float f = ((const float*)dash)[i] * float(raster_one);
                if (!(f == f)) return 0;
                if (f >= 8388607.f) return 8388607;
                if (f <= -8388607.f) return -8388607;
                return int32_t(f < 0 ? f - .5f : f + .5f);
            }
#endif
            default: return 0;
        }
    }
};

// Emits points along an ellipse arc from angle a0 to a1 (Q16 degrees, 0 <=
// a0 < 360, a0 < a1 <= a0 + 360): (x0, y0), the chord grid's vertices strictly
// between, then (x1, y1). emit(x, y) returns false to stop.
template <typename Emit>
bool stroke_arc_points(int32_t cx, int32_t cy, int32_t rx, int32_t ry, int32_t a0, int32_t a1, int n, int32_t x0, int32_t y0, int32_t x1, int32_t y1,
                       Emit& emit) {
    if (!emit(x0, y0)) return false;
    int k = int(a0 / raster_q90) * n + int((uint32_t(a0 % raster_q90) * uint32_t(n)) / uint32_t(raster_q90));
    while (raster_grid_angle(k, n) <= a0) ++k;
    for (; raster_grid_angle(k, n) < a1; ++k) {
        int32_t x, y;
        raster_grid_point(cx, cy, rx, ry, k / n, k % n, n, &x, &y);
        if (!emit(x, y)) return false;
    }
    return emit(x1, y1);
}

// the chords per quarter for a radius (24.8) stretched by scale (16.16)
inline int stroke_steps(int32_t r, uint32_t scale) {
    int32_t px = (r + raster_one - 1) >> raster_shift;
    if (px < 1) px = 1;
    return raster_quarter_steps(raster_scaled_radius(px, scale));
}

// ---- contour walks of the shapes (center lines), for dashes and corners ----

// a full ellipse, from east, clockwise, smooth everywhere
template <typename Pen>
bool stroke_walk_ellipse(Pen& p, int32_t cx, int32_t cy, int32_t rx, int32_t ry, int n) {
    int32_t x, y;
    raster_grid_point(cx, cy, rx, ry, 0, 0, n, &x, &y);
    if (!p.begin(x, y)) return false;
    for (int k = 1; k < 4 * n; ++k) {
        raster_grid_point(cx, cy, rx, ry, k / n, k % n, n, &x, &y);
        if (!p.to(x, y, true)) return false;
    }
    return p.end(true, true);
}
// an arc from a0 to a1 (Q16 degrees, a0 < a1 < a0 + 360), open
template <typename Pen>
bool stroke_walk_arc(Pen& p, int32_t cx, int32_t cy, int32_t rx, int32_t ry, int32_t a0, int32_t a1, int n) {
    int32_t x0, y0, x1, y1;
    raster_ellipse_point(cx, cy, rx, ry, a0, &x0, &y0);
    raster_ellipse_point(cx, cy, rx, ry, a1, &x1, &y1);
    bool first = true;
    auto emit = [&](int32_t x, int32_t y) -> bool {
        if (first) {
            first = false;
            return p.begin(x, y);
        }
        return p.to(x, y, true);
    };
    if (!stroke_arc_points(cx, cy, rx, ry, a0, a1, n, x0, y0, x1, y1, emit)) return false;
    return p.end(false);
}
// a rounded rectangle (or a rectangle when a radius is 0), closed, starting
// where SVG's rect does: the top side, left end
template <typename Pen>
bool stroke_walk_rrect(Pen& p, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t rx, int32_t ry, int n) {
    if (rx <= 0 || ry <= 0) {
        return p.begin(x1, y1) && p.to(x2, y1, false) && p.to(x2, y2, false) && p.to(x1, y2, false) && p.end(true);
    }
    if (!p.begin(x1 + rx, y1) || !p.to(x2 - rx, y1, false)) return false;
    // corners: top right (270..360), bottom right, bottom left, top left
    const int32_t ccx[4] = {x2 - rx, x2 - rx, x1 + rx, x1 + rx};
    const int32_t ccy[4] = {y1 + ry, y2 - ry, y2 - ry, y1 + ry};
    const int quad[4] = {3, 0, 1, 2};
    // the side after each corner ends at
    const int32_t sx[3] = {x2, x1 + rx, x1}, sy[3] = {y2 - ry, y2, y1 + ry};
    for (int c = 0; c < 4; ++c) {
        for (int j = 1; j <= n; ++j) {
            int32_t x, y;
            raster_grid_point(ccx[c], ccy[c], rx, ry, quad[c], j, n, &x, &y);
            if (!p.to(x, y, true)) return false;
        }
        if (c < 3 && !p.to(sx[c], sy[c], true)) return false;
    }
    return p.end(true, true);
}

// Any edge sink, type-erased: the emitter is one function whatever the sink
// (the rasterizer's cells, its counting pass, a transform), which keeps it
// to one copy in flash. One indirect call per edge.
using stroke_sink = raster_sink_ref;
template <typename Sink>
stroke_sink make_stroke_sink(Sink& sink) {
    return make_raster_sink(sink);
}
// a sink that reverses every edge (turns a contour's winding around)
struct stroke_reversed final {
    const stroke_sink& sink;
    bool line(int32_t x0, int32_t y0, int32_t x1, int32_t y1) const { return sink.line(x1, y1, x0, y0); }
};

// ---- the outline emitter ----

// Turns contours into a stroke's edges (see the file comment). Every piece is
// wound one way (the opposite of the fill generators'): a segment from A to B
// with n its left normal (rotated +90 degrees, clockwise on screen) is the
// rectangle A+hn, B+hn, B-hn, A-hn. Round parts run from the larger angle to
// the smaller. Pieces wholly outside the rows [top, bottom] (24.8, already
// widened by the stroke's extent) are skipped.
class stroke_emitter final {
    stroke_sink m_sink;
    const stroke_params& m_p;
    int32_t m_top, m_bottom;
    uint32_t m_scale;
    int m_nq;         // chords per quarter of a round part
    int32_t m_dot_min;  // Q14: turns at least this straight are beveled
    bool m_ok;
    // the open contour
    int32_t m_fx, m_fy, m_fux, m_fuy;  // first point and direction
    int32_t m_px, m_py, m_pux, m_puy;  // current point and last direction
    bool m_fvalid, m_pvalid, m_seg, m_any, m_defer;
    int32_t m_hux, m_huy;  // a direction for a zero-length contour's caps
    // a contour's start cap held back (dashes on closed contours)
    int32_t m_dx, m_dy, m_dux, m_duy;
    bool m_dpending, m_dvalid, m_ddot;

    static GFX_FORCE_INLINE int32_t lim(int32_t v) { return v > geometry_limit ? geometry_limit : (v < -geometry_limit ? -geometry_limit : v); }
    GFX_FORCE_INLINE void edge(int32_t x0, int32_t y0, int32_t x1, int32_t y1) {
        if (m_ok) m_ok = m_sink.line(lim(x0), lim(y0), lim(x1), lim(y1));
    }
    GFX_FORCE_INLINE bool out(int32_t y) const { return y < m_top || y > m_bottom; }
    // a round part around (cx, cy), radius h, from point f (direction uf)
    // down in angle to point t (direction ut): uf, ut are Q14 unit vectors
    void fan(int32_t cx, int32_t cy, int32_t fx, int32_t fy, int32_t ufx, int32_t ufy, int32_t tx, int32_t ty, int32_t utx, int32_t uty) {
        const int n = m_nq, n4 = 4 * n;
        // the vertices strictly between, generated upward from t to f
        int ks = stroke_grid_index(utx, uty, n, true), ke = stroke_grid_index(ufx, ufy, n, false);
        if (ks >= n4) ks -= n4;
        if (ke < ks) ke += n4;
        int32_t lx = tx, ly = ty;
        for (int k = ks; k < ke && m_ok; ++k) {
            int32_t x, y;
            raster_grid_point(cx, cy, m_p.h, m_p.h, k / n, k % n, n, &x, &y);
            edge(x, y, lx, ly);
            lx = x;
            ly = y;
        }
        edge(fx, fy, lx, ly);
    }
    void segment(int32_t ax, int32_t ay, int32_t bx, int32_t by, int32_t ux, int32_t uy) {
        const int32_t ox = stroke_mul14(m_p.h, -uy), oy = stroke_mul14(m_p.h, ux);
        // the left side first: the rasterizer's rows insert fastest left to right
        if (ox <= 0) {
            edge(ax + ox, ay + oy, bx + ox, by + oy);
            edge(bx - ox, by - oy, ax - ox, ay - oy);
        } else {
            edge(bx - ox, by - oy, ax - ox, ay - oy);
            edge(ax + ox, ay + oy, bx + ox, by + oy);
        }
    }
    // the outside of a join at P, from P + f to P + t (offsets h * nf, h * nt;
    // nf, nt the outer unit normals), down in angle
    void outer(int32_t px, int32_t py, int32_t fx, int32_t fy, int32_t nfx, int32_t nfy, int32_t tx, int32_t ty, int32_t ntx, int32_t nty, int32_t dot,
               bool smooth) {
        const line_join j = smooth ? line_join::round : m_p.join;
        if (dot >= m_dot_min || j == line_join::bevel) {
            edge(px + fx, py + fy, px + tx, py + ty);
            return;
        }
        if (j == line_join::round) {
            fan(px, py, px + fx, py + fy, nfx, nfy, px + tx, py + ty, ntx, nty);
            return;
        }
        // miter: cos(a/2) = sqrt((1 + cos a) / 2), Q14
        const uint32_t c = geometry_isqrt(uint32_t(16384 + dot) * 8192u);
        if (c == 0 || c * uint32_t(m_p.miter) < (uint32_t(1) << 22)) {
            edge(px + fx, py + fy, px + tx, py + ty);
            return;
        }
        // the bisector (Q14 unit), and the miter's length h / cos(a/2)
        const int32_t bx = (nfx + ntx) * 8192 / int32_t(c), by = (nfy + nty) * 8192 / int32_t(c);
        const uint32_t uh = uint32_t(m_p.h);
        uint32_t ml = (uh / c) * 16384u + ((uh % c) * 16384u) / c;
        if (ml > uint32_t(geometry_limit)) ml = uint32_t(geometry_limit);
        const int32_t mx = px + stroke_mul14(int32_t(ml), bx), my = py + stroke_mul14(int32_t(ml), by);
        edge(px + fx, py + fy, mx, my);
        edge(mx, my, px + tx, py + ty);
    }
    // the join at P from direction u0 to u1
    void joint(int32_t px, int32_t py, int32_t u0x, int32_t u0y, int32_t u1x, int32_t u1y, bool smooth) {
        if (out(py)) return;
        const int32_t h = m_p.h;
        const int32_t o0x = stroke_mul14(h, -u0y), o0y = stroke_mul14(h, u0x), o1x = stroke_mul14(h, -u1y), o1y = stroke_mul14(h, u1x);
        const int32_t dot = (u0x * u1x + u0y * u1y) / 16384;
        const int32_t cross = u0x * u1y - u0y * u1x;
        if (cross > 0 || (cross == 0 && dot < 0)) {
            // turning clockwise: the inside is the left (+n) side, the outside the right
            edge(px + o0x, py + o0y, px, py);
            edge(px, py, px + o1x, py + o1y);
            outer(px, py, -o1x, -o1y, u1y, -u1x, -o0x, -o0y, u0y, -u0x, dot, smooth);
        } else {
            edge(px - o1x, py - o1y, px, py);
            edge(px, py, px - o0x, py - o0y);
            outer(px, py, o0x, o0y, -u0y, u0x, o1x, o1y, -u1y, u1x, dot, smooth);
        }
    }
    // the cap behind A (going in direction u), from A - hn round to A + hn
    void start_cap(int32_t ax, int32_t ay, int32_t ux, int32_t uy) {
        if (out(ay)) return;
        const int32_t ox = stroke_mul14(m_p.h, -uy), oy = stroke_mul14(m_p.h, ux);
        switch (m_p.cap) {
            case line_cap::butt: edge(ax - ox, ay - oy, ax + ox, ay + oy); break;
            case line_cap::square: {
                const int32_t ex = stroke_mul14(m_p.h, ux), ey = stroke_mul14(m_p.h, uy);
                edge(ax - ox, ay - oy, ax - ox - ex, ay - oy - ey);
                edge(ax - ox - ex, ay - oy - ey, ax + ox - ex, ay + oy - ey);
                edge(ax + ox - ex, ay + oy - ey, ax + ox, ay + oy);
                break;
            }
            default: fan(ax, ay, ax - ox, ay - oy, uy, -ux, ax + ox, ay + oy, -uy, ux); break;
        }
    }
    // the cap past B (going in direction u), from B + hn round to B - hn
    void end_cap(int32_t bx, int32_t by, int32_t ux, int32_t uy) {
        if (out(by)) return;
        const int32_t ox = stroke_mul14(m_p.h, -uy), oy = stroke_mul14(m_p.h, ux);
        switch (m_p.cap) {
            case line_cap::butt: edge(bx + ox, by + oy, bx - ox, by - oy); break;
            case line_cap::square: {
                const int32_t ex = stroke_mul14(m_p.h, ux), ey = stroke_mul14(m_p.h, uy);
                edge(bx + ox, by + oy, bx + ox + ex, by + oy + ey);
                edge(bx + ox + ex, by + oy + ey, bx - ox + ex, by - oy + ey);
                edge(bx - ox + ex, by - oy + ey, bx - ox, by - oy);
                break;
            }
            default: fan(bx, by, bx + ox, by + oy, -uy, ux, bx - ox, by - oy, uy, -ux); break;
        }
    }
    void dot(int32_t x, int32_t y, int32_t ux, int32_t uy) {
        start_cap(x, y, ux, uy);
        end_cap(x, y, ux, uy);
    }
    void reset() {
        m_seg = m_any = m_defer = m_fvalid = m_pvalid = false;
        m_hux = 16384;
        m_huy = 0;
    }
    // a cap for a ring segment's end, between the outer and inner curves'
    // points: from (fx, fy) to (tx, ty) around the center line's point
    // (cx, cy), bulging toward u (a Q14 unit vector)
    void ring_cap(int32_t cx, int32_t cy, int32_t fx, int32_t fy, int32_t tx, int32_t ty, int32_t ux, int32_t uy) {
        switch (m_p.cap) {
            case line_cap::butt: edge(fx, fy, tx, ty); break;
            case line_cap::square: {
                const int32_t ex = stroke_mul14(m_p.h, ux), ey = stroke_mul14(m_p.h, uy);
                edge(fx, fy, fx + ex, fy + ey);
                edge(fx + ex, fy + ey, tx + ex, ty + ey);
                edge(tx + ex, ty + ey, tx, ty);
                break;
            }
            default: {
                int32_t afx, afy, atx, aty;
                if (!stroke_unit(fx - cx, fy - cy, &afx, &afy, nullptr)) {
                    afx = uy;
                    afy = -ux;
                }
                if (!stroke_unit(tx - cx, ty - cy, &atx, &aty, nullptr)) {
                    atx = -uy;
                    aty = ux;
                }
                fan(cx, cy, fx, fy, afx, afy, tx, ty, atx, aty);
                break;
            }
        }
    }

   public:
    stroke_emitter(const stroke_sink& sink, const stroke_params& p, int32_t top, int32_t bottom, uint32_t scale)
        : m_sink(sink), m_p(p), m_top(top), m_bottom(bottom), m_scale(scale), m_ok(true), m_dpending(false), m_dvalid(false), m_ddot(false) {
        m_nq = stroke_steps(p.h, scale);
        // turns whose bevel strays under 1/16 pixel from a round or miter join
        // are beveled: cos(a/2) >= 1 - t/h, so cos a >= 2 c^2 - 1
        constexpr int32_t t = 16;
        if (p.h <= t) {
            m_dot_min = -16384;
        } else {
            const int32_t c = 16384 - int32_t((uint32_t(t) * 16384u) / uint32_t(p.h));
            m_dot_min = int32_t((2u * uint32_t(c) * uint32_t(c)) >> 14) - 16384;
        }
        m_fx = m_fy = m_px = m_py = m_fux = m_fuy = m_pux = m_puy = 0;
        m_dx = m_dy = m_dux = m_duy = 0;
        reset();
    }
    bool ok() const { return m_ok; }
    uint32_t scale() const { return m_scale; }

    /// @brief Starts a contour at (x, y). defer holds back its start cap (see
    /// cap_deferred() and join_deferred()).
    /// @param x the x coordinate
    /// @param y the y coordinate
    /// @param defer true to hold back the start cap (see cap_deferred())
    /// @return false to stop the walk
    bool begin(int32_t x, int32_t y, bool defer = false) {
        reset();
        m_fx = m_px = x;
        m_fy = m_py = y;
        m_defer = defer;
        return m_ok;
    }
    /// @brief The direction a zero-length contour's caps take (Q14 unit).
    /// @param ux the direction's x
    /// @param uy the direction's y
    void hint(int32_t ux, int32_t uy) {
        m_hux = ux;
        m_huy = uy;
    }
    /// @brief A segment to (x, y); smooth: the joint at its start is inside a curve.
    /// @param x the x coordinate
    /// @param y the y coordinate
    /// @param smooth true when the joint is smooth (no corner)
    /// @return false to stop the walk
    bool to(int32_t x, int32_t y, bool smooth) {
        m_any = true;
        if (x == m_px && y == m_py) return m_ok;
        int32_t ux = 0, uy = 0;
        bool valid;
        if ((m_py < m_top && y < m_top) || (m_py > m_bottom && y > m_bottom)) {
            valid = false;  // wholly outside the band, and so are its joins
        } else {
            valid = stroke_unit(x - m_px, y - m_py, &ux, &uy, nullptr);
        }
        // the join, then the segment: the rows insert fastest left to right
        if (m_seg) {
            if (valid && m_pvalid) joint(m_px, m_py, m_pux, m_puy, ux, uy, smooth);
        }
        if (valid) segment(m_px, m_py, x, y, ux, uy);
        if (!m_seg) {
            m_seg = true;
            m_fux = ux;
            m_fuy = uy;
            m_fvalid = valid;
        }
        m_px = x;
        m_py = y;
        m_pux = ux;
        m_puy = uy;
        m_pvalid = valid;
        return m_ok;
    }
    /// @brief Ends the contour: closed joins its ends (smooth_close: smoothly),
    /// open caps them.
    /// @param closed true to join the contour's ends
    /// @param smooth_close true when the closing joint is inside a curve
    /// @return false to stop the walk
    bool end(bool closed, bool smooth_close = false) {
        if (closed && m_seg) {
            if (m_px != m_fx || m_py != m_fy) to(m_fx, m_fy, false);
            if (m_pvalid && m_fvalid) joint(m_fx, m_fy, m_pux, m_puy, m_fux, m_fuy, smooth_close);
        } else if (m_seg) {
            if (m_defer) {
                m_dpending = true;
                m_ddot = false;
                m_dx = m_fx;
                m_dy = m_fy;
                m_dux = m_fux;
                m_duy = m_fuy;
                m_dvalid = m_fvalid;
            } else if (m_fvalid) {
                start_cap(m_fx, m_fy, m_fux, m_fuy);
            }
            if (m_pvalid) end_cap(m_px, m_py, m_pux, m_puy);
        } else if (m_any) {
            // zero length: SVG draws the caps (a dot or a square)
            if (m_defer) {
                m_dpending = true;
                m_ddot = true;
                m_dx = m_px;
                m_dy = m_py;
                m_dux = m_hux;
                m_duy = m_huy;
            } else {
                dot(m_px, m_py, m_hux, m_huy);
            }
        }
        reset();
        return m_ok;
    }
    /// @brief Emits the held-back start cap, if any.
    /// @return false to stop the walk
    bool cap_deferred() {
        if (!m_dpending) return m_ok;
        m_dpending = false;
        if (m_ddot) {
            dot(m_dx, m_dy, m_dux, m_duy);
        } else if (m_dvalid) {
            start_cap(m_dx, m_dy, m_dux, m_duy);
        }
        return m_ok;
    }
    /// @brief Ends the open contour, which ends where the held-back one started, by
    /// joining the two there instead of capping either.
    /// @param smooth true when the joint is smooth (no corner)
    /// @return false to stop the walk
    bool join_deferred(bool smooth) {
        if (!m_dpending || m_ddot || !m_seg) {
            end(false);
            return cap_deferred();
        }
        m_dpending = false;
        // this contour's own start is capped; its end joins the held-back start
        if (m_fvalid && !m_defer) start_cap(m_fx, m_fy, m_fux, m_fuy);
        if (m_pvalid && m_dvalid) joint(m_px, m_py, m_pux, m_puy, m_dux, m_duy, smooth);
        reset();
        return m_ok;
    }

    /// @brief An ellipse's center line (24.8): a ring of two ellipses.
    /// @param cx the center's x coordinate
    /// @param cy the center's y coordinate
    /// @param rx the horizontal radius
    /// @param ry the vertical radius
    /// @return false to stop the walk
    bool ellipse(int32_t cx, int32_t cy, int32_t rx, int32_t ry) {
        if (cy + ry < m_top || cy - ry > m_bottom) return m_ok;
        const int32_t h = m_p.h;
        const int32_t ox = rx + h, oy = ry + h, ix = rx - h, iy = ry - h;
        const int n = stroke_steps(ox > oy ? ox : oy, m_scale);
        const stroke_reversed rev{m_sink};
        if (m_ok) m_ok = raster_emit_ellipse(rev, cx, cy, ox, oy, n);
        if (m_ok && ix > 0 && iy > 0) m_ok = raster_emit_ellipse(m_sink, cx, cy, ix, iy, n);
        return m_ok;
    }
    /// @brief An elliptical arc's center line from a0 to a1 (Q16 degrees, 0 <= a0 <
    /// 360, a0 < a1 < a0 + 360): a ring segment with caps.
    /// @param cx the center's x coordinate
    /// @param cy the center's y coordinate
    /// @param rx the horizontal radius
    /// @param ry the vertical radius
    /// @param a0 the start angle, Q16 degrees
    /// @param a1 the end angle, Q16 degrees
    /// @return false to stop the walk
    bool arc(int32_t cx, int32_t cy, int32_t rx, int32_t ry, int32_t a0, int32_t a1) {
        if (cy + ry < m_top || cy - ry > m_bottom) return m_ok;
        const int32_t h = m_p.h;
        const int32_t ox = rx + h, oy = ry + h;
        const int32_t ix = rx > h ? rx - h : 0, iy = ry > h ? ry - h : 0;
        const int n = stroke_steps(ox > oy ? ox : oy, m_scale);
        int32_t i0x, i0y, i1x, i1y, o0x, o0y, o1x, o1y, c0x, c0y, c1x, c1y;
        raster_ellipse_point(cx, cy, ix, iy, a0, &i0x, &i0y);
        raster_ellipse_point(cx, cy, ix, iy, a1, &i1x, &i1y);
        raster_ellipse_point(cx, cy, ox, oy, a0, &o0x, &o0y);
        raster_ellipse_point(cx, cy, ox, oy, a1, &o1x, &o1y);
        raster_ellipse_point(cx, cy, rx, ry, a0, &c0x, &c0y);
        raster_ellipse_point(cx, cy, rx, ry, a1, &c1x, &c1y);
        // the inner curve forward (the left side), the outer backward
        int32_t lx = 0, ly = 0;
        bool first = true;
        auto fwd = [&](int32_t x, int32_t y) -> bool {
            if (!first) edge(lx, ly, x, y);
            first = false;
            lx = x;
            ly = y;
            return m_ok;
        };
        stroke_arc_points(cx, cy, ix, iy, a0, a1, n, i0x, i0y, i1x, i1y, fwd);
        first = true;
        auto back = [&](int32_t x, int32_t y) -> bool {
            if (!first) edge(x, y, lx, ly);
            first = false;
            lx = x;
            ly = y;
            return m_ok;
        };
        stroke_arc_points(cx, cy, ox, oy, a0, a1, n, o0x, o0y, o1x, o1y, back);
        // the tangents at the ends (clockwise): (-rx sin a, ry cos a)
        int32_t t0x, t0y, t1x, t1y, cs, sn;
        geometry_sincos(a0, &cs, &sn);
        if (!stroke_unit(-stroke_mul14(rx, sn / 2), stroke_mul14(ry, cs / 2), &t0x, &t0y, nullptr)) {
            t0x = -sn / 2;
            t0y = cs / 2;
        }
        geometry_sincos(a1, &cs, &sn);
        if (!stroke_unit(-stroke_mul14(rx, sn / 2), stroke_mul14(ry, cs / 2), &t1x, &t1y, nullptr)) {
            t1x = -sn / 2;
            t1y = cs / 2;
        }
        ring_cap(c0x, c0y, o0x, o0y, i0x, i0y, -t0x, -t0y);
        ring_cap(c1x, c1y, i1x, i1y, o1x, o1y, t1x, t1y);
        return m_ok;
    }
    /// @brief A rounded rectangle's center line (24.8): a ring of two rounded
    /// rectangles, or with a radius of 0, a rectangle with joins.
    /// @param x1 the first x coordinate
    /// @param y1 the first y coordinate
    /// @param x2 the second x coordinate
    /// @param y2 the second y coordinate
    /// @param rx the horizontal radius
    /// @param ry the vertical radius
    /// @return false to stop the walk
    bool rrect(int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t rx, int32_t ry) {
        if (rx <= 0 || ry <= 0) return stroke_walk_rrect(*this, x1, y1, x2, y2, 0, 0, 1);
        if (y2 < m_top || y1 > m_bottom) return m_ok;
        const int32_t h = m_p.h;
        const int32_t orx = rx + h, ory = ry + h;
        const int n = stroke_steps(orx > ory ? orx : ory, m_scale);
        const stroke_reversed rev{m_sink};
        if (m_ok) m_ok = raster_emit_rounded_rectangle(rev, x1 - h, y1 - h, x2 + h, y2 + h, orx, ory, n);
        const int32_t ix1 = x1 + h, iy1 = y1 + h, ix2 = x2 - h, iy2 = y2 - h;
        if (m_ok && ix2 > ix1 && iy2 > iy1) {
            int32_t irx = rx - h, iry = ry - h;
            if (irx > (ix2 - ix1) / 2) irx = (ix2 - ix1) / 2;
            if (iry > (iy2 - iy1) / 2) iry = (iy2 - iy1) / 2;
            if (irx <= 0 || iry <= 0) irx = iry = 0;
            m_ok = raster_emit_rounded_rectangle(m_sink, ix1, iy1, ix2, iy2, irx, iry, n);
        }
        return m_ok;
    }
};

// ---- dashes ----

// A pen between a contour walk and the emitter that cuts contours into
// dashes. Each subpath starts the pattern over at the offset. On a closed
// contour, a dash running over the start joins the first one there.
class stroke_dasher final {
    stroke_emitter& m_out;
    const stroke_params& m_p;
    uint32_t m_count;  // pattern entries per period
    uint32_t m_i0, m_rem0;
    bool m_on0;
    uint32_t m_i, m_rem;
    bool m_on, m_first_open;
    int32_t m_sx, m_sy, m_px, m_py;

    void next() {
        m_i = m_i + 1 == m_count ? 0 : m_i + 1;
        m_rem = m_p.dash_at(m_i);
        m_on = !m_on;
    }

   public:
    stroke_dasher(stroke_emitter& out, const stroke_params& p) : m_out(out), m_p(p), m_count(p.dash_period_count()) {
        // skip the entries before the offset; a zero-length entry right at it
        // is kept (a dot at the start)
        uint32_t pos = uint32_t(p.dash_offset), i = 0;
        while (pos > p.dash_at(i) || (pos == p.dash_at(i) && pos != 0)) {
            pos -= p.dash_at(i);
            i = i + 1 == m_count ? 0 : i + 1;
        }
        m_i0 = i;
        m_rem0 = p.dash_at(i) - pos;
        m_on0 = (i & 1u) == 0;
        m_i = m_i0;
        m_rem = m_rem0;
        m_on = m_on0;
        m_first_open = false;
        m_sx = m_sy = m_px = m_py = 0;
    }
    bool begin(int32_t x, int32_t y) {
        m_i = m_i0;
        m_rem = m_rem0;
        m_on = m_on0;
        m_sx = m_px = x;
        m_sy = m_py = y;
        m_first_open = m_on;
        if (m_on) return m_out.begin(x, y, true);
        return m_out.ok();
    }
    bool to(int32_t x, int32_t y, bool smooth) {
        int32_t ux, uy;
        uint32_t len;
        if (!stroke_unit(x - m_px, y - m_py, &ux, &uy, &len)) return m_out.ok();
        uint32_t done = 0;
        bool first = true;
        for (;;) {
            const uint32_t left = len - done;
            if (m_rem > left) {
                m_rem -= left;
                if (m_on) m_out.to(x, y, first ? smooth : false);
                break;
            }
            done += m_rem;
            int32_t qx = x, qy = y;
            if (done != len) {
                qx = m_px + stroke_mul14(int32_t(done), ux);
                qy = m_py + stroke_mul14(int32_t(done), uy);
            }
            if (m_on) {
                m_out.hint(ux, uy);
                m_out.to(qx, qy, first ? smooth : false);
                m_out.end(false);
                m_first_open = false;
            } else {
                m_out.begin(qx, qy, false);
                m_out.hint(ux, uy);
            }
            first = false;
            next();
            if (!m_out.ok()) return false;
            if (done == len && m_rem != 0) break;
        }
        m_px = x;
        m_py = y;
        return m_out.ok();
    }
    bool end(bool closed, bool smooth_close = false) {
        if (closed && (m_px != m_sx || m_py != m_sy)) to(m_sx, m_sy, false);
        if (closed && m_on) {
            if (m_first_open) {
                m_out.end(true, smooth_close);
            } else {
                m_out.join_deferred(smooth_close);
            }
        } else {
            if (m_on) m_out.end(false);
            m_out.cap_deferred();
        }
        m_first_open = false;
        return m_out.ok();
    }
    bool ellipse(int32_t cx, int32_t cy, int32_t rx, int32_t ry) {
        return stroke_walk_ellipse(*this, cx, cy, rx, ry, stroke_steps(rx > ry ? rx : ry, m_out.scale()));
    }
    bool arc(int32_t cx, int32_t cy, int32_t rx, int32_t ry, int32_t a0, int32_t a1) {
        return stroke_walk_arc(*this, cx, cy, rx, ry, a0, a1, stroke_steps(rx > ry ? rx : ry, m_out.scale()));
    }
    bool rrect(int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t rx, int32_t ry) {
        return stroke_walk_rrect(*this, x1, y1, x2, y2, rx, ry, stroke_steps(rx > ry ? rx : ry, m_out.scale()));
    }
};

// A pen (the emitter, or the dasher in front of it), type-erased: each
// contour source's walk (a geometry's, with its curve flatteners) is then one
// copy in flash, dashed or not. One indirect call per point.
struct stroke_pen_ref final {
    void* ctx;
    bool (*f_begin)(void*, int32_t, int32_t);
    bool (*f_to)(void*, int32_t, int32_t, bool);
    bool (*f_end)(void*, bool, bool);
    bool (*f_ellipse)(void*, int32_t, int32_t, int32_t, int32_t);
    bool (*f_arc)(void*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    bool (*f_rrect)(void*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    bool begin(int32_t x, int32_t y) const { return f_begin(ctx, x, y); }
    bool to(int32_t x, int32_t y, bool smooth) const { return f_to(ctx, x, y, smooth); }
    bool end(bool closed, bool smooth_close = false) const { return f_end(ctx, closed, smooth_close); }
    bool ellipse(int32_t cx, int32_t cy, int32_t rx, int32_t ry) const { return f_ellipse(ctx, cx, cy, rx, ry); }
    bool arc(int32_t cx, int32_t cy, int32_t rx, int32_t ry, int32_t a0, int32_t a1) const { return f_arc(ctx, cx, cy, rx, ry, a0, a1); }
    bool rrect(int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t rx, int32_t ry) const { return f_rrect(ctx, x1, y1, x2, y2, rx, ry); }
};
template <typename Pen>
stroke_pen_ref make_stroke_pen(Pen& p) {
    return stroke_pen_ref{&p,
                          [](void* c, int32_t x, int32_t y) -> bool { return ((Pen*)c)->begin(x, y); },
                          [](void* c, int32_t x, int32_t y, bool s) -> bool { return ((Pen*)c)->to(x, y, s); },
                          [](void* c, bool closed, bool s) -> bool { return ((Pen*)c)->end(closed, s); },
                          [](void* c, int32_t cx, int32_t cy, int32_t rx, int32_t ry) -> bool { return ((Pen*)c)->ellipse(cx, cy, rx, ry); },
                          [](void* c, int32_t cx, int32_t cy, int32_t rx, int32_t ry, int32_t a0, int32_t a1) -> bool { return ((Pen*)c)->arc(cx, cy, rx, ry, a0, a1); },
                          [](void* c, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t rx, int32_t ry) -> bool {
                              return ((Pen*)c)->rrect(x1, y1, x2, y2, rx, ry);
                          }};
}

// ---- cell estimates (upper bounds, in place of the rasterizer's counting walk) ----

// the cells a segment's two sides can touch, plus one join or cap at its end
// (a round part's Manhattan length is under 4 h, its pivot edges 2 h, and
// each edge adds 2), from its Manhattan length in 24.8
GFX_FORCE_INLINE uint32_t stroke_cells_segment(uint32_t manhattan, uint32_t piece) { return 2u * ((manhattan >> raster_shift) + 2u) + piece; }
// the cells one join or cap can touch: Manhattan length 8 times the extent,
// and 2 per edge of at most 4 quarters of round chords plus 4
inline uint32_t stroke_cells_piece(const stroke_params& p, int nq) { return 8u * (uint32_t(p.extent()) >> raster_shift) + 8u + 2u * (4u * uint32_t(nq) + 4u); }
// a ring's cells: two ellipses (or rounded rectangles) of radii r +- h
inline uint32_t stroke_cells_ring(int32_t w, int32_t hgt, int32_t rx, int32_t ry, const stroke_params& p, uint32_t scale) {
    const int32_t h = p.h;
    const int32_t m = (rx > ry ? rx : ry) + h;
    const uint32_t n = uint32_t(stroke_steps(m, scale));
    // the outer and inner perimeters, Manhattan, plus 2 per chord
    return ((uint32_t(w) + uint32_t(hgt) + 4u * uint32_t(h)) * 4u >> raster_shift) + 16u * n + 32u + 2u * stroke_cells_piece(p, int(n));
}

// ---- contour sources (center lines) ----
// A contour source has
//   bool raw_bounds(int32_t* x1, int32_t* y1, int32_t* x2, int32_t* y2) const;
//     the extent of the center line, 24.8; false if there is nothing
//   template <typename Pen> void contours(const Pen& pen, int32_t top, int32_t bottom) const;
//     pen.begin/to/end for each contour, or pen.ellipse/arc/rrect; curves
//     wholly outside [top, bottom] may be passed as chords
// and optionally void scale_steps(uint32_t).

// the points of a path (spoint16, RAM or PROGMEM) at pixel centers, open or closed
template <typename Path, bool Closed>
class stroke_path_source final {
    Path m_path;

   public:
    explicit stroke_path_source(const Path& path) : m_path(path) {}
    bool raw_bounds(int32_t* x1, int32_t* y1, int32_t* x2, int32_t* y2) const {
        if (m_path.size() < 2) return false;
        const srect16 b = m_path.bounds();
        *x1 = int32_t(b.x1) * raster_one + raster_one / 2;
        *y1 = int32_t(b.y1) * raster_one + raster_one / 2;
        *x2 = int32_t(b.x2) * raster_one + raster_one / 2;
        *y2 = int32_t(b.y2) * raster_one + raster_one / 2;
        return true;
    }
    // an upper bound on the stroke's cells (see stroke_edges::cells_estimate())
    uint32_t cells_estimate(const stroke_params& p, uint32_t scale) const {
        const size_t n = m_path.size();
        if (n < 2) return 0;
        const uint32_t piece = stroke_cells_piece(p, stroke_steps(p.h, scale));
        uint32_t est = piece;  // the start cap
        spoint16 a = m_path[0];
        for (size_t i = 1; i <= n; ++i) {
            if (i == n && !Closed) break;
            const spoint16 b = m_path[i == n ? 0 : i];
            const uint32_t md = uint32_t(b.x > a.x ? b.x - a.x : a.x - b.x) + uint32_t(b.y > a.y ? b.y - a.y : a.y - b.y);
            const uint32_t v = stroke_cells_segment(md * uint32_t(raster_one), piece);
            est = est > 0xFFFFFFFFu - v ? 0xFFFFFFFFu : est + v;
            a = b;
        }
        return est;
    }
    template <typename Pen>
    void contours(const Pen& pen, int32_t top, int32_t bottom) const {
        (void)top;
        (void)bottom;
        const size_t n = m_path.size();
        if (n < 2) return;
        spoint16 p = m_path[0];
        if (!pen.begin(int32_t(p.x) * raster_one + raster_one / 2, int32_t(p.y) * raster_one + raster_one / 2)) return;
        for (size_t i = 1; i < n; ++i) {
            p = m_path[i];
            if (!pen.to(int32_t(p.x) * raster_one + raster_one / 2, int32_t(p.y) * raster_one + raster_one / 2, false)) return;
        }
        (void)pen.end(Closed);
    }
};
// a line from (x1, y1) to (x2, y2), pixel centers
class stroke_line_source final {
    int32_t m_x1, m_y1, m_x2, m_y2;

   public:
    explicit stroke_line_source(const srect16& l)
        : m_x1(int32_t(l.x1) * raster_one + raster_one / 2),
          m_y1(int32_t(l.y1) * raster_one + raster_one / 2),
          m_x2(int32_t(l.x2) * raster_one + raster_one / 2),
          m_y2(int32_t(l.y2) * raster_one + raster_one / 2) {}
    bool raw_bounds(int32_t* x1, int32_t* y1, int32_t* x2, int32_t* y2) const {
        *x1 = m_x1 < m_x2 ? m_x1 : m_x2;
        *x2 = m_x1 < m_x2 ? m_x2 : m_x1;
        *y1 = m_y1 < m_y2 ? m_y1 : m_y2;
        *y2 = m_y1 < m_y2 ? m_y2 : m_y1;
        return true;
    }
    uint32_t cells_estimate(const stroke_params& p, uint32_t scale) const {
        const uint32_t piece = stroke_cells_piece(p, stroke_steps(p.h, scale));
        const uint32_t md = uint32_t(m_x2 > m_x1 ? m_x2 - m_x1 : m_x1 - m_x2) + uint32_t(m_y2 > m_y1 ? m_y2 - m_y1 : m_y1 - m_y2);
        return stroke_cells_segment(md, piece) + piece;
    }
    template <typename Pen>
    void contours(const Pen& pen, int32_t, int32_t) const {
        if (pen.begin(m_x1, m_y1) && pen.to(m_x2, m_y2, false)) (void)pen.end(false);
    }
};
// a box shape's center line: the box's pixel centers
struct stroke_box final {
    int32_t x1, y1, x2, y2;  // 24.8
    explicit stroke_box(const srect16& r) {
        const srect16 b = r.normalize();
        x1 = int32_t(b.x1) * raster_one + raster_one / 2;
        y1 = int32_t(b.y1) * raster_one + raster_one / 2;
        x2 = int32_t(b.x2) * raster_one + raster_one / 2;
        y2 = int32_t(b.y2) * raster_one + raster_one / 2;
    }
    bool raw_bounds(int32_t* ox1, int32_t* oy1, int32_t* ox2, int32_t* oy2) const {
        *ox1 = x1;
        *oy1 = y1;
        *ox2 = x2;
        *oy2 = y2;
        return true;
    }
};
// a rounded rectangle (radii 0: a rectangle) through a box's pixel centers;
// the center line's radii are the fill's less half a pixel
class stroke_rrect_source final {
    stroke_box m_b;
    int32_t m_rx, m_ry;

   public:
    stroke_rrect_source(const srect16& r, ssize16 radii) : m_b(r) {
        m_rx = radii.width > 0 ? int32_t(radii.width) * raster_one - raster_one / 2 : 0;
        m_ry = radii.height > 0 ? int32_t(radii.height) * raster_one - raster_one / 2 : 0;
        const int32_t hw = (m_b.x2 - m_b.x1) / 2, hh = (m_b.y2 - m_b.y1) / 2;
        if (m_rx > hw) m_rx = hw;
        if (m_ry > hh) m_ry = hh;
        if (m_rx <= 0 || m_ry <= 0) m_rx = m_ry = 0;
    }
    bool raw_bounds(int32_t* x1, int32_t* y1, int32_t* x2, int32_t* y2) const { return m_b.raw_bounds(x1, y1, x2, y2); }
    uint32_t cells_estimate(const stroke_params& p, uint32_t scale) const {
        return stroke_cells_ring(m_b.x2 - m_b.x1, m_b.y2 - m_b.y1, m_rx, m_ry, p, scale) + 4u * stroke_cells_piece(p, stroke_steps(p.h, scale));
    }
    template <typename Pen>
    void contours(const Pen& pen, int32_t, int32_t) const {
        (void)pen.rrect(m_b.x1, m_b.y1, m_b.x2, m_b.y2, m_rx, m_ry);
    }
};
// an ellipse through a box's pixel centers
class stroke_ellipse_source final {
    stroke_box m_b;

   public:
    explicit stroke_ellipse_source(const srect16& r) : m_b(r) {}
    bool raw_bounds(int32_t* x1, int32_t* y1, int32_t* x2, int32_t* y2) const { return m_b.raw_bounds(x1, y1, x2, y2); }
    uint32_t cells_estimate(const stroke_params& p, uint32_t scale) const {
        return stroke_cells_ring(m_b.x2 - m_b.x1, m_b.y2 - m_b.y1, (m_b.x2 - m_b.x1) / 2, (m_b.y2 - m_b.y1) / 2, p, scale);
    }
    template <typename Pen>
    void contours(const Pen& pen, int32_t, int32_t) const {
        (void)pen.ellipse((m_b.x1 + m_b.x2) / 2, (m_b.y1 + m_b.y2) / 2, (m_b.x2 - m_b.x1) / 2, (m_b.y2 - m_b.y1) / 2);
    }
};
// an arc of the ellipse through a box's pixel centers (fast_arc's angles)
class stroke_arc_source final {
    stroke_box m_b;
    srect16 m_sector;
    int32_t m_a0, m_a1;
    bool m_full, m_empty;

   public:
    stroke_arc_source(const srect16& r, angle start_angle, angle end_angle) : m_b(r) {
        const arc_sweep sw(start_angle, end_angle);
        m_empty = sw.empty;
        m_full = sw.full;
        m_a0 = sw.a0;
        m_a1 = sw.a1;
        m_sector = sw.bounds(r.normalize());
    }
    bool raw_bounds(int32_t* x1, int32_t* y1, int32_t* x2, int32_t* y2) const {
        if (m_empty) return false;
        *x1 = int32_t(m_sector.x1) * raster_one;
        *y1 = int32_t(m_sector.y1) * raster_one;
        *x2 = (int32_t(m_sector.x2) + 1) * raster_one;
        *y2 = (int32_t(m_sector.y2) + 1) * raster_one;
        return true;
    }
    uint32_t cells_estimate(const stroke_params& p, uint32_t scale) const {
        if (m_empty) return 0;
        return stroke_cells_ring(m_b.x2 - m_b.x1, m_b.y2 - m_b.y1, (m_b.x2 - m_b.x1) / 2, (m_b.y2 - m_b.y1) / 2, p, scale) + 2u * stroke_cells_piece(p, stroke_steps(p.h, scale));
    }
    template <typename Pen>
    void contours(const Pen& pen, int32_t, int32_t) const {
        if (m_empty) return;
        const int32_t cx = (m_b.x1 + m_b.x2) / 2, cy = (m_b.y1 + m_b.y2) / 2, rx = (m_b.x2 - m_b.x1) / 2, ry = (m_b.y2 - m_b.y1) / 2;
        if (m_full) {
            (void)pen.ellipse(cx, cy, rx, ry);
        } else {
            (void)pen.arc(cx, cy, rx, ry, m_a0, m_a1);
        }
    }
};

template <typename T, typename = void>
struct has_contour_estimate {
    static constexpr bool value = false;
};
template <typename T>
struct has_contour_estimate<T, void_t<decltype(uint32_t(declval_helper<const T&>().cells_estimate(declval_helper<const stroke_params&>(), uint32_t(0))))>> {
    static constexpr bool value = true;
};
template <typename T, typename = void>
struct has_contour_scale_steps {
    static constexpr bool value = false;
};
template <typename T>
struct has_contour_scale_steps<T, void_t<decltype(declval_helper<T&>().scale_steps(uint32_t(0)))>> {
    static constexpr bool value = true;
};
}  // namespace helpers

/// @brief A stroke as an edge source (see the file comment): the stroke of a
/// contour source with stroke parameters, for draw::rasterize(),
/// draw::clip_to() and draw::transform(). Draws make these themselves; a
/// contour source is a helpers:: type (or a geometry's view).
template <typename Contours>
class stroke_edges final {
    Contours m_c;
    helpers::stroke_params m_p;
    uint32_t m_scale;
    int32_t m_ext;

   public:
    /// @brief The stroke of contours with params.
    /// @param contours the center lines
    /// @param params the stroke's parameters
    stroke_edges(const Contours& contours, const helpers::stroke_params& params) : m_c(contours), m_p(params), m_scale(65536), m_ext(params.extent()) {}
    /// @brief The pixels the stroke can touch; false when it draws nothing.
    /// @param out receives the result
    /// @return false when the stroke draws nothing
    bool bounds(srect16* out) const {
        int32_t x1, y1, x2, y2;
        if (m_p.h <= 0 || !m_c.raw_bounds(&x1, &y1, &x2, &y2)) return false;
        auto px = [](int32_t v) -> int16_t {
            v >>= helpers::raster_shift;
            return int16_t(v < -32768 ? -32768 : (v > 32767 ? 32767 : v));
        };
        *out = srect16(px(x1 - m_ext), px(y1 - m_ext), px(x2 + m_ext), px(y2 + m_ext));
        return true;
    }
    /// @brief An upper bound on the cells the stroke touches, without walking it
    /// (point paths, lines and the box shapes; a dashed stroke is walked).
    /// @return the result
    template <typename C = Contours, typename = helpers::enable_if_t<helpers::has_contour_estimate<C>::value>>
    uint32_t cells_estimate() const {
        if (m_p.h <= 0) return 0;
        if (m_p.dashed()) {
            helpers::raster_estimate_sink est;
            edges(est);
            return est.cells;
        }
        return m_c.cells_estimate(m_p, m_scale);
    }
    /// @brief Cuts curves and round parts finer for a transform that stretches the
    /// stroke by up to scale (16.16).
    /// @param scale how far the transform stretches the shape, 16.16 (65536: not at all)
    void scale_steps(uint32_t scale) {
        m_scale = scale > 65536u ? scale : 65536u;
        if constexpr (helpers::has_contour_scale_steps<Contours>::value) m_c.scale_steps(scale);
    }
    /// @brief Calls sink.line() for each of the stroke's edges.
    /// @param sink receives the edges
    template <typename Sink>
    void edges(Sink& sink) const {
        if (m_p.h <= 0) return;
        if (m_p.dashed()) {
            // every band walks the whole center line, so the dashes land the
            // same; only the emitter skips what is outside the band
            int32_t top = -0x7FFFFFFF, bottom = 0x7FFFFFFF;
            if constexpr (helpers::has_band_v<Sink>) {
                sink.band(&top, &bottom);
                // widened by the extent, saturating (an unbanded sink reports +-2^31)
                top = top < -0x7FFFFFFF + m_ext ? -0x7FFFFFFF : top - m_ext;
                bottom = bottom > 0x7FFFFFFF - m_ext ? 0x7FFFFFFF : bottom + m_ext;
            }
            const helpers::stroke_sink ss = helpers::make_stroke_sink(sink);
            helpers::stroke_emitter em(ss, m_p, top, bottom, m_scale);
            helpers::stroke_dasher d(em, m_p);
            const helpers::stroke_pen_ref pen = helpers::make_stroke_pen(d);
            m_c.contours(pen, -0x7FFFFFFF, 0x7FFFFFFF);
        } else {
            int32_t top = -0x7FFFFFFF, bottom = 0x7FFFFFFF;
            if constexpr (helpers::has_band_v<Sink>) {
                sink.band(&top, &bottom);
                // widened by the extent, saturating (an unbanded sink reports +-2^31)
                top = top < -0x7FFFFFFF + m_ext ? -0x7FFFFFFF : top - m_ext;
                bottom = bottom > 0x7FFFFFFF - m_ext ? 0x7FFFFFFF : bottom + m_ext;
            }
            const helpers::stroke_sink ss = helpers::make_stroke_sink(sink);
            helpers::stroke_emitter em(ss, m_p, top, bottom, m_scale);
            const helpers::stroke_pen_ref pen = helpers::make_stroke_pen(em);
            m_c.contours(pen, top, bottom);
        }
    }
};

namespace helpers {
// strokes draw under non-zero, through the same entry point as every
// anti-aliased draw
template <typename Destination, typename Source, typename Paint, typename Clip>
GFX_FORCE_INLINE gfx_result stroke_draw(Destination& destination, const Source& source, Paint paint, draw_cache* cache, const Clip& clip) {
    return raster_draw(destination, source, paint, fill_rule::non_zero, identity_matrix(), cache, clip);
}
template <typename Destination, typename Source, typename Paint, typename Transform, typename Clip>
GFX_FORCE_INLINE gfx_result stroke_draw_xf(Destination& destination, const Source& source, Paint paint, const Transform& m, draw_cache* cache, const Clip& clip) {
    return raster_draw(destination, source, paint, fill_rule::non_zero, m, cache, clip);
}
// The draws below are written once over a source maker: Make(params) returns
// the stroke_edges to draw.
template <typename Contours>
GFX_FORCE_INLINE stroke_edges<Contours> make_stroke(const Contours& c, const stroke_params& p) {
    return stroke_edges<Contours>(c, p);
}
}  // namespace helpers

// The stroke draws. Each comes in four forms:
//   (..., width, [cap,] [join, miter_limit,] [cache,] [clip])
//   (..., const stroke_style& style, [cache,] [clip])
//   and each of those with a transform (matrix::identity, a matrix or a
//   matrixr) before the cache: the stroke is built in the shape's units and
//   then transformed, as SVG does (a scale widens it; an uneven scale gives an
//   elliptical pen).
// clip is optional: leave it off, or pass a clipping rectangle (srect16) or a
// clip shape from draw::clip_to(). The integer shapes put the center line through pixel
// centers (see the file comment).
#define GFX_STROKE_CLIP_RESULT(Clip) helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result>
#define GFX_STROKE_XF_RESULT(Transform, Clip) helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result>

namespace draw {
// ---- line ----

/// @brief Strokes a line, anti-aliased, from (line.x1, line.y1) to (line.x2,
/// line.y2) through those pixels' centers.
/// @param destination the draw destination
/// @param line the end points, as a rectangle (x1, y1) to (x2, y2)
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param cap the ends
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
line(Destination& destination, const srect16& line, Paint paint, int16_t width = 1, line_cap cap = line_cap::butt,
     const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_line_source(line), helpers::stroke_params(width, cap, line_join::miter, 4)), paint,
                                nullptr, clip);
}
/// @brief line() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param line the end points, as a rectangle (x1, y1) to (x2, y2)
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param cap the ends
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
line(Destination& destination, const srect16& line, Paint paint, int16_t width, line_cap cap, draw_cache& cache,
     const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_line_source(line), helpers::stroke_params(width, cap, line_join::miter, 4)), paint,
                                &cache, clip);
}
/// @brief line() with a stroke style (fractional widths, dashes).
/// @param destination the draw destination
/// @param line the line
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
line(Destination& destination, const srect16& line, Paint paint, const stroke_style& style, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_line_source(line), helpers::stroke_params(style)), paint, nullptr, clip);
}
/// @brief line() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param line the line
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
line(Destination& destination, const srect16& line, Paint paint, const stroke_style& style, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_line_source(line), helpers::stroke_params(style)), paint, &cache, clip);
}
/// @brief line() through a transform.
/// @param destination the draw destination
/// @param line the line
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
line(Destination& destination, const srect16& line, Paint paint, int16_t width, line_cap cap, const Transform& m,
     const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_line_source(line), helpers::stroke_params(width, cap, line_join::miter, 4)),
                                   paint, m, nullptr, clip);
}
/// @brief line() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param line the line
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
line(Destination& destination, const srect16& line, Paint paint, int16_t width, line_cap cap, const Transform& m, draw_cache& cache,
     const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_line_source(line), helpers::stroke_params(width, cap, line_join::miter, 4)),
                                   paint, m, &cache, clip);
}
/// @brief line() with a stroke style, through a transform.
/// @param destination the draw destination
/// @param line the line
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
line(Destination& destination, const srect16& line, Paint paint, const stroke_style& style, const Transform& m,
     const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_line_source(line), helpers::stroke_params(style)), paint, m, nullptr, clip);
}
/// @brief line() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param line the line
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
line(Destination& destination, const srect16& line, Paint paint, const stroke_style& style, const Transform& m, draw_cache& cache,
     const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_line_source(line), helpers::stroke_params(style)), paint, m, &cache, clip);
}
/// @brief line() with unsigned end points.
/// @param destination the draw destination
/// @param line the line
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
line(Destination& destination, const rect16& line, Paint paint, int16_t width = 1, line_cap cap = line_cap::butt,
     const Clip& clip = Clip()) {
    return draw::line(destination, (srect16)line, paint, width, cap, clip);
}
/// @brief line() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param line the line
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
line(Destination& destination, const rect16& line, Paint paint, int16_t width, line_cap cap, draw_cache& cache,
     const Clip& clip = Clip()) {
    return draw::line(destination, (srect16)line, paint, width, cap, cache, clip);
}
/// @brief line() with unsigned end points and a stroke style.
/// @param destination the draw destination
/// @param line the line
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
line(Destination& destination, const rect16& line, Paint paint, const stroke_style& style, const Clip& clip = Clip()) {
    return draw::line(destination, (srect16)line, paint, style, clip);
}
/// @brief line() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param line the line
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
line(Destination& destination, const rect16& line, Paint paint, const stroke_style& style, draw_cache& cache, const Clip& clip = Clip()) {
    return draw::line(destination, (srect16)line, paint, style, cache, clip);
}

// ---- polyline and polygon ----

/// @brief Strokes an open path through a path's points (pixel centers), anti-aliased.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param cap the ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polyline(Destination& destination, const_spath16 path, Paint paint, int16_t width = 1, line_cap cap = line_cap::butt, line_join join = line_join::miter,
         int16_t miter_limit = 4, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination,
                                helpers::make_stroke(helpers::stroke_path_source<const_spath16, false>(path), helpers::stroke_params(width, cap, join, miter_limit)),
                                paint, nullptr, clip);
}
/// @brief polyline() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param cap the ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polyline(Destination& destination, const_spath16 path, Paint paint, int16_t width, line_cap cap, line_join join,
         int16_t miter_limit, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination,
                                helpers::make_stroke(helpers::stroke_path_source<const_spath16, false>(path), helpers::stroke_params(width, cap, join, miter_limit)),
                                paint, &cache, clip);
}
/// @brief polyline() with a stroke style.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polyline(Destination& destination, const_spath16 path, Paint paint, const stroke_style& style, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, false>(path), helpers::stroke_params(style)), paint,
                                nullptr, clip);
}
/// @brief polyline() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polyline(Destination& destination, const_spath16 path, Paint paint, const stroke_style& style, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, false>(path), helpers::stroke_params(style)), paint,
                                &cache, clip);
}
/// @brief polyline() through a transform.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polyline(Destination& destination, const_spath16 path, Paint paint, int16_t width, line_cap cap, line_join join, int16_t miter_limit, const Transform& m, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, false>(path), helpers::stroke_params(width, cap, join, miter_limit)), paint, m,
        nullptr, clip);
}
/// @brief polyline() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polyline(Destination& destination, const_spath16 path, Paint paint, int16_t width, line_cap cap, line_join join, int16_t miter_limit, const Transform& m,
         draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, false>(path), helpers::stroke_params(width, cap, join, miter_limit)), paint, m,
        &cache, clip);
}
/// @brief polyline() with a stroke style, through a transform.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polyline(Destination& destination, const_spath16 path, Paint paint, const stroke_style& style, const Transform& m,
         const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, false>(path), helpers::stroke_params(style)), paint,
                                   m, nullptr, clip);
}
/// @brief polyline() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polyline(Destination& destination, const_spath16 path, Paint paint, const stroke_style& style, const Transform& m, draw_cache& cache,
         const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, false>(path), helpers::stroke_params(style)), paint,
                                   m, &cache, clip);
}
/// @brief Strokes the closed polygon through a path's points (pixel centers),
/// anti-aliased.
/// @param destination the draw destination
/// @param path the points; the last connects back to the first
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polygon(Destination& destination, const_spath16 path, Paint paint, int16_t width = 1, line_join join = line_join::miter, int16_t miter_limit = 4, const Clip& clip = Clip()) {
    return helpers::stroke_draw(
        destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, true>(path), helpers::stroke_params(width, line_cap::butt, join, miter_limit)),
        paint, nullptr, clip);
}
/// @brief polygon() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points; the last connects back to the first
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polygon(Destination& destination, const_spath16 path, Paint paint, int16_t width, line_join join, int16_t miter_limit,
        draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(
        destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, true>(path), helpers::stroke_params(width, line_cap::butt, join, miter_limit)),
        paint, &cache, clip);
}
/// @brief polygon() with a stroke style.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polygon(Destination& destination, const_spath16 path, Paint paint, const stroke_style& style, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, true>(path), helpers::stroke_params(style)), paint,
                                nullptr, clip);
}
/// @brief polygon() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polygon(Destination& destination, const_spath16 path, Paint paint, const stroke_style& style, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, true>(path), helpers::stroke_params(style)), paint,
                                &cache, clip);
}
/// @brief polygon() through a transform.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polygon(Destination& destination, const_spath16 path, Paint paint, int16_t width, line_join join, int16_t miter_limit, const Transform& m, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, true>(path), helpers::stroke_params(width, line_cap::butt, join, miter_limit)),
        paint, m, nullptr, clip);
}
/// @brief polygon() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polygon(Destination& destination, const_spath16 path, Paint paint, int16_t width, line_join join, int16_t miter_limit, const Transform& m,
        draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, true>(path), helpers::stroke_params(width, line_cap::butt, join, miter_limit)),
        paint, m, &cache, clip);
}
/// @brief polygon() with a stroke style, through a transform.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polygon(Destination& destination, const_spath16 path, Paint paint, const stroke_style& style, const Transform& m,
        const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, true>(path), helpers::stroke_params(style)), paint,
                                   m, nullptr, clip);
}
/// @brief polygon() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polygon(Destination& destination, const_spath16 path, Paint paint, const stroke_style& style, const Transform& m, draw_cache& cache,
        const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_path_source<const_spath16, true>(path), helpers::stroke_params(style)), paint,
                                   m, &cache, clip);
}
#ifdef GFX_HAS_PROGMEM
/// @brief polyline() for a path over a PROGMEM array.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polyline(Destination& destination, progmem_spath16 path, Paint paint, int16_t width = 1, line_cap cap = line_cap::butt, line_join join = line_join::miter,
         int16_t miter_limit = 4, const Clip& clip = Clip()) {
    return helpers::stroke_draw(
        destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, false>(path), helpers::stroke_params(width, cap, join, miter_limit)), paint,
        nullptr, clip);
}
/// @brief polyline() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polyline(Destination& destination, progmem_spath16 path, Paint paint, int16_t width, line_cap cap, line_join join,
         int16_t miter_limit, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(
        destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, false>(path), helpers::stroke_params(width, cap, join, miter_limit)), paint,
        &cache, clip);
}
/// @brief polyline() with a stroke style, for a path over a PROGMEM array.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polyline(Destination& destination, progmem_spath16 path, Paint paint, const stroke_style& style, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, false>(path), helpers::stroke_params(style)), paint,
                                nullptr, clip);
}
/// @brief polyline() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polyline(Destination& destination, progmem_spath16 path, Paint paint, const stroke_style& style, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, false>(path), helpers::stroke_params(style)), paint,
                                &cache, clip);
}
/// @brief polyline() through a transform, for a path over a PROGMEM array.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polyline(Destination& destination, progmem_spath16 path, Paint paint, int16_t width, line_cap cap, line_join join, int16_t miter_limit, const Transform& m, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, false>(path), helpers::stroke_params(width, cap, join, miter_limit)), paint,
        m, nullptr, clip);
}
/// @brief polyline() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polyline(Destination& destination, progmem_spath16 path, Paint paint, int16_t width, line_cap cap, line_join join, int16_t miter_limit, const Transform& m,
         draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, false>(path), helpers::stroke_params(width, cap, join, miter_limit)), paint,
        m, &cache, clip);
}
/// @brief polyline() with a stroke style, through a transform, for a path over a PROGMEM array.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polyline(Destination& destination, progmem_spath16 path, Paint paint, const stroke_style& style, const Transform& m,
         const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, false>(path), helpers::stroke_params(style)),
                                   paint, m, nullptr, clip);
}
/// @brief polyline() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polyline(Destination& destination, progmem_spath16 path, Paint paint, const stroke_style& style, const Transform& m, draw_cache& cache,
         const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, false>(path), helpers::stroke_params(style)),
                                   paint, m, &cache, clip);
}
/// @brief polygon() for a path over a PROGMEM array.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polygon(Destination& destination, progmem_spath16 path, Paint paint, int16_t width = 1, line_join join = line_join::miter, int16_t miter_limit = 4, const Clip& clip = Clip()) {
    return helpers::stroke_draw(
        destination,
        helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, true>(path), helpers::stroke_params(width, line_cap::butt, join, miter_limit)), paint,
        nullptr, clip);
}
/// @brief polygon() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polygon(Destination& destination, progmem_spath16 path, Paint paint, int16_t width, line_join join, int16_t miter_limit,
        draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(
        destination,
        helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, true>(path), helpers::stroke_params(width, line_cap::butt, join, miter_limit)), paint,
        &cache, clip);
}
/// @brief polygon() with a stroke style, for a path over a PROGMEM array.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polygon(Destination& destination, progmem_spath16 path, Paint paint, const stroke_style& style, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, true>(path), helpers::stroke_params(style)), paint,
                                nullptr, clip);
}
/// @brief polygon() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
polygon(Destination& destination, progmem_spath16 path, Paint paint, const stroke_style& style, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, true>(path), helpers::stroke_params(style)), paint,
                                &cache, clip);
}
/// @brief polygon() through a transform, for a path over a PROGMEM array.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polygon(Destination& destination, progmem_spath16 path, Paint paint, int16_t width, line_join join, int16_t miter_limit, const Transform& m, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination,
        helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, true>(path), helpers::stroke_params(width, line_cap::butt, join, miter_limit)), paint, m,
        nullptr, clip);
}
/// @brief polygon() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polygon(Destination& destination, progmem_spath16 path, Paint paint, int16_t width, line_join join, int16_t miter_limit, const Transform& m,
        draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination,
        helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, true>(path), helpers::stroke_params(width, line_cap::butt, join, miter_limit)), paint, m,
        &cache, clip);
}
/// @brief polygon() with a stroke style, through a transform, for a path over a PROGMEM array.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polygon(Destination& destination, progmem_spath16 path, Paint paint, const stroke_style& style, const Transform& m,
        const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, true>(path), helpers::stroke_params(style)),
                                   paint, m, nullptr, clip);
}
/// @brief polygon() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param path the points
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
polygon(Destination& destination, progmem_spath16 path, Paint paint, const stroke_style& style, const Transform& m, draw_cache& cache,
        const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_path_source<progmem_spath16, true>(path), helpers::stroke_params(style)),
                                   paint, m, &cache, clip);
}
#endif

// ---- box shapes ----

/// @brief Strokes a rectangle through its edge pixels' centers, anti-aliased: a 1
/// pixel stroke covers the pixels fast_rectangle() draws.
/// @param destination the draw destination
/// @param bounds the rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t width = 1, line_join join = line_join::miter, int16_t miter_limit = 4, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination,
                                helpers::make_stroke(helpers::stroke_rrect_source(bounds, ssize16(0, 0)), helpers::stroke_params(width, line_cap::butt, join, miter_limit)),
                                paint, nullptr, clip);
}
/// @brief rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t width, line_join join, int16_t miter_limit,
          draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination,
                                helpers::make_stroke(helpers::stroke_rrect_source(bounds, ssize16(0, 0)), helpers::stroke_params(width, line_cap::butt, join, miter_limit)),
                                paint, &cache, clip);
}
/// @brief rectangle() with a stroke style.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rectangle(Destination& destination, const srect16& bounds, Paint paint, const stroke_style& style, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_rrect_source(bounds, ssize16(0, 0)), helpers::stroke_params(style)), paint, nullptr,
                                clip);
}
/// @brief rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rectangle(Destination& destination, const srect16& bounds, Paint paint, const stroke_style& style, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_rrect_source(bounds, ssize16(0, 0)), helpers::stroke_params(style)), paint, &cache,
                                clip);
}
/// @brief rectangle() through a transform.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t width, line_join join, int16_t miter_limit, const Transform& m, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination, helpers::make_stroke(helpers::stroke_rrect_source(bounds, ssize16(0, 0)), helpers::stroke_params(width, line_cap::butt, join, miter_limit)),
        paint, m, nullptr, clip);
}
/// @brief rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t width, line_join join, int16_t miter_limit, const Transform& m,
          draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination, helpers::make_stroke(helpers::stroke_rrect_source(bounds, ssize16(0, 0)), helpers::stroke_params(width, line_cap::butt, join, miter_limit)),
        paint, m, &cache, clip);
}
/// @brief rectangle() with a stroke style, through a transform.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rectangle(Destination& destination, const srect16& bounds, Paint paint, const stroke_style& style, const Transform& m,
          const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_rrect_source(bounds, ssize16(0, 0)), helpers::stroke_params(style)), paint, m,
                                   nullptr, clip);
}
/// @brief rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rectangle(Destination& destination, const srect16& bounds, Paint paint, const stroke_style& style, const Transform& m, draw_cache& cache,
          const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_rrect_source(bounds, ssize16(0, 0)), helpers::stroke_params(style)), paint, m,
                                   &cache, clip);
}
/// @brief rectangle() with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rectangle(Destination& destination, const rect16& bounds, Paint paint, int16_t width = 1, line_join join = line_join::miter, int16_t miter_limit = 4, const Clip& clip = Clip()) {
    return draw::rectangle(destination, (srect16)bounds, paint, width, join, miter_limit, clip);
}
/// @brief rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rectangle(Destination& destination, const rect16& bounds, Paint paint, int16_t width, line_join join, int16_t miter_limit,
          draw_cache& cache, const Clip& clip = Clip()) {
    return draw::rectangle(destination, (srect16)bounds, paint, width, join, miter_limit, cache, clip);
}
/// @brief rectangle() with an unsigned rectangle and a stroke style.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rectangle(Destination& destination, const rect16& bounds, Paint paint, const stroke_style& style, const Clip& clip = Clip()) {
    return draw::rectangle(destination, (srect16)bounds, paint, style, clip);
}
/// @brief rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rectangle(Destination& destination, const rect16& bounds, Paint paint, const stroke_style& style, draw_cache& cache, const Clip& clip = Clip()) {
    return draw::rectangle(destination, (srect16)bounds, paint, style, cache, clip);
}

/// @brief Strokes an ellipse through its box's edge pixels' centers, anti-aliased:
/// a 1 pixel stroke covers the pixels fast_ellipse() draws. Undashed, it is a
/// ring of two ellipses (exact on a circle).
/// @param destination the draw destination
/// @param bounds the ellipse's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
ellipse(Destination& destination, const srect16& bounds, Paint paint, int16_t width = 1, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination,
                                helpers::make_stroke(helpers::stroke_ellipse_source(bounds), helpers::stroke_params(width, line_cap::butt, line_join::round, 4)),
                                paint, nullptr, clip);
}
/// @brief ellipse() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the ellipse's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
ellipse(Destination& destination, const srect16& bounds, Paint paint, int16_t width, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination,
                                helpers::make_stroke(helpers::stroke_ellipse_source(bounds), helpers::stroke_params(width, line_cap::butt, line_join::round, 4)),
                                paint, &cache, clip);
}
/// @brief ellipse() with a stroke style (dashes start at the east point and run clockwise).
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
ellipse(Destination& destination, const srect16& bounds, Paint paint, const stroke_style& style, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_ellipse_source(bounds), helpers::stroke_params(style)), paint, nullptr, clip);
}
/// @brief ellipse() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
ellipse(Destination& destination, const srect16& bounds, Paint paint, const stroke_style& style, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_ellipse_source(bounds), helpers::stroke_params(style)), paint, &cache, clip);
}
/// @brief ellipse() through a transform.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
ellipse(Destination& destination, const srect16& bounds, Paint paint, int16_t width, const Transform& m, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination,
                                   helpers::make_stroke(helpers::stroke_ellipse_source(bounds), helpers::stroke_params(width, line_cap::butt, line_join::round, 4)),
                                   paint, m, nullptr, clip);
}
/// @brief ellipse() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
ellipse(Destination& destination, const srect16& bounds, Paint paint, int16_t width, const Transform& m, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination,
                                   helpers::make_stroke(helpers::stroke_ellipse_source(bounds), helpers::stroke_params(width, line_cap::butt, line_join::round, 4)),
                                   paint, m, &cache, clip);
}
/// @brief ellipse() with a stroke style, through a transform.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
ellipse(Destination& destination, const srect16& bounds, Paint paint, const stroke_style& style, const Transform& m,
        const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_ellipse_source(bounds), helpers::stroke_params(style)), paint, m, nullptr, clip);
}
/// @brief ellipse() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
ellipse(Destination& destination, const srect16& bounds, Paint paint, const stroke_style& style, const Transform& m, draw_cache& cache,
        const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_ellipse_source(bounds), helpers::stroke_params(style)), paint, m, &cache, clip);
}
/// @brief ellipse() with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
ellipse(Destination& destination, const rect16& bounds, Paint paint, int16_t width = 1, const Clip& clip = Clip()) {
    return draw::ellipse(destination, (srect16)bounds, paint, width, clip);
}
/// @brief ellipse() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
ellipse(Destination& destination, const rect16& bounds, Paint paint, int16_t width, draw_cache& cache, const Clip& clip = Clip()) {
    return draw::ellipse(destination, (srect16)bounds, paint, width, cache, clip);
}
/// @brief ellipse() with an unsigned rectangle and a stroke style.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
ellipse(Destination& destination, const rect16& bounds, Paint paint, const stroke_style& style, const Clip& clip = Clip()) {
    return draw::ellipse(destination, (srect16)bounds, paint, style, clip);
}
/// @brief ellipse() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
ellipse(Destination& destination, const rect16& bounds, Paint paint, const stroke_style& style, draw_cache& cache, const Clip& clip = Clip()) {
    return draw::ellipse(destination, (srect16)bounds, paint, style, cache, clip);
}

/// @brief Strokes an arc of an ellipse (a ring segment), anti-aliased. Angles
/// follow fast_arc(): whole degrees, 0 east, clockwise on screen, parametric
/// on an ellipse; a sweep of 360 or more strokes the whole ellipse.
/// @param destination the draw destination
/// @param bounds the ellipse's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param width the width in pixels
/// @param cap the ends
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
arc(Destination& destination, const srect16& bounds, Paint paint, angle start_angle, angle end_angle, int16_t width = 1, line_cap cap = line_cap::butt, const Clip& clip = Clip()) {
    return helpers::stroke_draw(
        destination, helpers::make_stroke(helpers::stroke_arc_source(bounds, start_angle, end_angle), helpers::stroke_params(width, cap, line_join::round, 4)), paint,
        nullptr, clip);
}
/// @brief arc() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the ellipse's rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param width the width in pixels
/// @param cap the ends
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
arc(Destination& destination, const srect16& bounds, Paint paint, angle start_angle, angle end_angle, int16_t width, line_cap cap,
    draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(
        destination, helpers::make_stroke(helpers::stroke_arc_source(bounds, start_angle, end_angle), helpers::stroke_params(width, cap, line_join::round, 4)), paint,
        &cache, clip);
}
/// @brief arc() with a stroke style.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
arc(Destination& destination, const srect16& bounds, Paint paint, angle start_angle, angle end_angle, const stroke_style& style, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_arc_source(bounds, start_angle, end_angle), helpers::stroke_params(style)), paint,
                                nullptr, clip);
}
/// @brief arc() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
arc(Destination& destination, const srect16& bounds, Paint paint, angle start_angle, angle end_angle, const stroke_style& style,
    draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_arc_source(bounds, start_angle, end_angle), helpers::stroke_params(style)), paint,
                                &cache, clip);
}
/// @brief arc() through a transform.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param width the width
/// @param cap the ends
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
arc(Destination& destination, const srect16& bounds, Paint paint, angle start_angle, angle end_angle, int16_t width, line_cap cap, const Transform& m, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination, helpers::make_stroke(helpers::stroke_arc_source(bounds, start_angle, end_angle), helpers::stroke_params(width, cap, line_join::round, 4)), paint,
        m, nullptr, clip);
}
/// @brief arc() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param width the width
/// @param cap the ends
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
arc(Destination& destination, const srect16& bounds, Paint paint, angle start_angle, angle end_angle, int16_t width, line_cap cap, const Transform& m,
    draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(
        destination, helpers::make_stroke(helpers::stroke_arc_source(bounds, start_angle, end_angle), helpers::stroke_params(width, cap, line_join::round, 4)), paint,
        m, &cache, clip);
}
/// @brief arc() with a stroke style, through a transform.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
arc(Destination& destination, const srect16& bounds, Paint paint, angle start_angle, angle end_angle, const stroke_style& style, const Transform& m, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_arc_source(bounds, start_angle, end_angle), helpers::stroke_params(style)),
                                   paint, m, nullptr, clip);
}
/// @brief arc() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
arc(Destination& destination, const srect16& bounds, Paint paint, angle start_angle, angle end_angle, const stroke_style& style, const Transform& m,
    draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_arc_source(bounds, start_angle, end_angle), helpers::stroke_params(style)),
                                   paint, m, &cache, clip);
}
/// @brief arc() with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param width the width
/// @param cap the ends
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
arc(Destination& destination, const rect16& bounds, Paint paint, angle start_angle, angle end_angle, int16_t width = 1, line_cap cap = line_cap::butt, const Clip& clip = Clip()) {
    return draw::arc(destination, (srect16)bounds, paint, start_angle, end_angle, width, cap, clip);
}
/// @brief arc() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param width the width
/// @param cap the ends
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
arc(Destination& destination, const rect16& bounds, Paint paint, angle start_angle, angle end_angle, int16_t width, line_cap cap,
    draw_cache& cache, const Clip& clip = Clip()) {
    return draw::arc(destination, (srect16)bounds, paint, start_angle, end_angle, width, cap, cache, clip);
}
/// @brief arc() with an unsigned rectangle and a stroke style.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
arc(Destination& destination, const rect16& bounds, Paint paint, angle start_angle, angle end_angle, const stroke_style& style, const Clip& clip = Clip()) {
    return draw::arc(destination, (srect16)bounds, paint, start_angle, end_angle, style, clip);
}
/// @brief arc() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param start_angle the start, in degrees (an integer, a math::fixed or a float; see angle)
/// @param end_angle the end, in degrees
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
arc(Destination& destination, const rect16& bounds, Paint paint, angle start_angle, angle end_angle, const stroke_style& style,
    draw_cache& cache, const Clip& clip = Clip()) {
    return draw::arc(destination, (srect16)bounds, paint, start_angle, end_angle, style, cache, clip);
}

/// @brief Strokes a rectangle with rounded corners through its edge pixels'
/// centers, anti-aliased. Undashed, it is a ring of two rounded rectangles
/// (exact for circular corners); radii of 0 stroke a plain rectangle with
/// miter joins.
/// @param destination the draw destination
/// @param bounds the rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radii the corner radii of the fill (the center line's are half a
///   pixel less), horizontal and vertical; clamped to half the size
/// @param width the width in pixels
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, ssize16 radii, int16_t width = 1,
                  const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination,
                                helpers::make_stroke(helpers::stroke_rrect_source(bounds, radii), helpers::stroke_params(width, line_cap::butt, line_join::miter, 4)),
                                paint, nullptr, clip);
}
/// @brief rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the rectangle (inclusive; corners in any order)
/// @param paint a color in any pixel type, or a paint
/// @param radii the corner radii of the fill (the center line's are half a
///   pixel less), horizontal and vertical; clamped to half the size
/// @param width the width in pixels
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, ssize16 radii, int16_t width, draw_cache& cache,
                  const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination,
                                helpers::make_stroke(helpers::stroke_rrect_source(bounds, radii), helpers::stroke_params(width, line_cap::butt, line_join::miter, 4)),
                                paint, &cache, clip);
}
/// @brief rounded_rectangle() with one radius.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radius the radius
/// @param width the width
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t radius, int16_t width = 1,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, bounds, paint, ssize16(radius, radius), width, clip);
}
/// @brief rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radius the radius
/// @param width the width
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t radius, int16_t width, draw_cache& cache,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, bounds, paint, ssize16(radius, radius), width, cache, clip);
}
/// @brief rounded_rectangle() with a stroke style (dashes start at the top side's
/// left end, as SVG's rect).
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radii the radii
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, ssize16 radii, const stroke_style& style,
                  const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_rrect_source(bounds, radii), helpers::stroke_params(style)), paint, nullptr, clip);
}
/// @brief rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radii the radii
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, ssize16 radii, const stroke_style& style, draw_cache& cache,
                  const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(helpers::stroke_rrect_source(bounds, radii), helpers::stroke_params(style)), paint, &cache, clip);
}
/// @brief rounded_rectangle() with one radius and a stroke style.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radius the radius
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t radius, const stroke_style& style,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, bounds, paint, ssize16(radius, radius), style, clip);
}
/// @brief rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radius the radius
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t radius, const stroke_style& style, draw_cache& cache,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, bounds, paint, ssize16(radius, radius), style, cache, clip);
}
/// @brief rounded_rectangle() through a transform.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radii the radii
/// @param width the width
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, ssize16 radii, int16_t width, const Transform& m,
                  const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination,
                                   helpers::make_stroke(helpers::stroke_rrect_source(bounds, radii), helpers::stroke_params(width, line_cap::butt, line_join::miter, 4)),
                                   paint, m, nullptr, clip);
}
/// @brief rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radii the radii
/// @param width the width
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, ssize16 radii, int16_t width, const Transform& m, draw_cache& cache,
                  const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination,
                                   helpers::make_stroke(helpers::stroke_rrect_source(bounds, radii), helpers::stroke_params(width, line_cap::butt, line_join::miter, 4)),
                                   paint, m, &cache, clip);
}
/// @brief rounded_rectangle() with a stroke style, through a transform.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radii the radii
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, ssize16 radii, const stroke_style& style, const Transform& m, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_rrect_source(bounds, radii), helpers::stroke_params(style)), paint, m, nullptr,
                                   clip);
}
/// @brief rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radii the radii
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, ssize16 radii, const stroke_style& style, const Transform& m,
                  draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(helpers::stroke_rrect_source(bounds, radii), helpers::stroke_params(style)), paint, m, &cache,
                                   clip);
}
/// @brief rounded_rectangle() with one radius, through a transform.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radius the radius
/// @param width the width
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t radius, int16_t width, const Transform& m,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, bounds, paint, ssize16(radius, radius), width, m, clip);
}
/// @brief rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radius the radius
/// @param width the width
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t radius, int16_t width, const Transform& m, draw_cache& cache,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, bounds, paint, ssize16(radius, radius), width, m, cache, clip);
}
/// @brief rounded_rectangle() with one radius and a stroke style, through a transform.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radius the radius
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t radius, const stroke_style& style, const Transform& m, const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, bounds, paint, ssize16(radius, radius), style, m, clip);
}
/// @brief rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radius the radius
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
rounded_rectangle(Destination& destination, const srect16& bounds, Paint paint, int16_t radius, const stroke_style& style, const Transform& m,
                  draw_cache& cache, const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, bounds, paint, ssize16(radius, radius), style, m, cache, clip);
}
/// @brief rounded_rectangle() with an unsigned rectangle.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radii the radii
/// @param width the width
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const rect16& bounds, Paint paint, ssize16 radii, int16_t width = 1,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, (srect16)bounds, paint, radii, width, clip);
}
/// @brief rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radii the radii
/// @param width the width
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const rect16& bounds, Paint paint, ssize16 radii, int16_t width, draw_cache& cache,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, (srect16)bounds, paint, radii, width, cache, clip);
}
/// @brief rounded_rectangle() with an unsigned rectangle and one radius.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radius the radius
/// @param width the width
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const rect16& bounds, Paint paint, int16_t radius, int16_t width = 1,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, (srect16)bounds, paint, ssize16(radius, radius), width, clip);
}
/// @brief rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radius the radius
/// @param width the width
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const rect16& bounds, Paint paint, int16_t radius, int16_t width, draw_cache& cache,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, (srect16)bounds, paint, ssize16(radius, radius), width, cache, clip);
}
/// @brief rounded_rectangle() with an unsigned rectangle and a stroke style.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radii the radii
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const rect16& bounds, Paint paint, ssize16 radii, const stroke_style& style,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, (srect16)bounds, paint, radii, style, clip);
}
/// @brief rounded_rectangle() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param bounds the bounding rectangle
/// @param paint a color in any pixel type, or a paint
/// @param radii the radii
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
rounded_rectangle(Destination& destination, const rect16& bounds, Paint paint, ssize16 radii, const stroke_style& style, draw_cache& cache,
                  const Clip& clip = Clip()) {
    return draw::rounded_rectangle(destination, (srect16)bounds, paint, radii, style, cache, clip);
}

// ---- geometry ----

/// @brief Strokes a geometry, anti-aliased, as SVG strokes a path: open subpaths get
/// caps, closed ones joins, and its circles, ellipses and rounded rectangles
/// are stroked as rings (walked along their center line when dashed).
/// Coordinates are used as given (no half-pixel shift).
/// @param destination the draw destination
/// @param shape the geometry
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param cap the open ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, int16_t width = 1, line_cap cap = line_cap::butt,
     line_join join = line_join::miter, int16_t miter_limit = 4, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(shape.view(), helpers::stroke_params(width, cap, join, miter_limit)), paint, nullptr, clip);
}
/// @brief path() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param shape the geometry
/// @param paint a color in any pixel type, or a paint
/// @param width the width in pixels
/// @param cap the open ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, int16_t width, line_cap cap,
     line_join join, int16_t miter_limit, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(shape.view(), helpers::stroke_params(width, cap, join, miter_limit)), paint, &cache, clip);
}
/// @brief path() with a stroke style (fractional widths, dashes: SVG's stroke-* properties).
/// @param destination the draw destination
/// @param shape the geometry; it must outlive the result
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, const stroke_style& style, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(shape.view(), helpers::stroke_params(style)), paint, nullptr, clip);
}
/// @brief path() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param shape the geometry; it must outlive the result
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, const stroke_style& style, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw(destination, helpers::make_stroke(shape.view(), helpers::stroke_params(style)), paint, &cache, clip);
}
/// @brief path() through a transform (curves and round parts are cut finer for how
/// far it stretches them).
/// @param destination the draw destination
/// @param shape the shape
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, int16_t width, line_cap cap, line_join join, int16_t miter_limit,
     const Transform& m, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(shape.view(), helpers::stroke_params(width, cap, join, miter_limit)), paint, m, nullptr, clip);
}
/// @brief path() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param shape the shape
/// @param paint a color in any pixel type, or a paint
/// @param width the width
/// @param cap the ends
/// @param join the corners
/// @param miter_limit the longest miter, as a multiple of the width
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, int16_t width, line_cap cap, line_join join, int16_t miter_limit,
     const Transform& m, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(shape.view(), helpers::stroke_params(width, cap, join, miter_limit)), paint, m, &cache, clip);
}
/// @brief path() with a stroke style, through a transform.
/// @param destination the draw destination
/// @param shape the shape
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, const stroke_style& style, const Transform& m,
     const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(shape.view(), helpers::stroke_params(style)), paint, m, nullptr, clip);
}
/// @brief path() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param shape the shape
/// @param paint a color in any pixel type, or a paint
/// @param style the width, caps, joins and dashes
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, const stroke_style& style, const Transform& m, draw_cache& cache,
     const Clip& clip = Clip()) {
    return helpers::stroke_draw_xf(destination, helpers::make_stroke(shape.view(), helpers::stroke_params(style)), paint, m, &cache, clip);
}
/// @brief Fills a geometry, anti-aliased (the same as rasterize() of it). Open
/// subpaths are closed, as SVG fills them.
/// @param destination the draw destination
/// @param shape the geometry
/// @param paint a color in any pixel type, or a paint
/// @param rule how overlapping and self-intersecting areas are decided
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
filled_path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, fill_rule rule = fill_rule::non_zero,
            const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, shape.view(), paint, rule, identity_matrix(), nullptr, clip);
}
/// @brief filled_path() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param shape the geometry
/// @param paint a color in any pixel type, or a paint
/// @param rule how overlapping and self-intersecting areas are decided
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Clip = no_clip>
GFX_STROKE_CLIP_RESULT(Clip)
filled_path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, fill_rule rule, draw_cache& cache,
            const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, shape.view(), paint, rule, identity_matrix(), &cache, clip);
}
/// @brief filled_path() through a transform.
/// @param destination the draw destination
/// @param shape the shape
/// @param paint a color in any pixel type, or a paint
/// @param rule how overlapping and self-intersecting areas are decided
/// @param m the transform
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
filled_path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, fill_rule rule, const Transform& m,
            const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, shape.view(), paint, rule, m, nullptr, clip);
}
/// @brief filled_path() with a draw cache: scratch memory so big shapes and gradients draw faster.
/// @param destination the draw destination
/// @param shape the shape
/// @param paint a color in any pixel type, or a paint
/// @param rule how overlapping and self-intersecting areas are decided
/// @param m the transform
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename Coord, typename Paint, typename Transform, typename Clip = no_clip>
GFX_STROKE_XF_RESULT(Transform, Clip)
filled_path(Destination& destination, const basic_geometry<Coord>& shape, Paint paint, fill_rule rule, const Transform& m, draw_cache& cache,
            const Clip& clip = Clip()) {
    return helpers::raster_draw(destination, shape.view(), paint, rule, m, &cache, clip);
}

/// @brief The stroke of a geometry as an edge source, for clip_to(), transform() or
/// rasterize() (fill it with fill_rule::non_zero). The geometry must outlive
/// it, and so must a dash array.
/// @param shape the geometry; it must outlive the result
/// @param style the width, caps, joins and dashes
/// @return the stroke of a geometry as an edge source, for clip_to(), transform() or rasterize() (fill it with fill_rule::non_zero)
template <typename Coord>
stroke_edges<basic_geometry_view<Coord>> stroke(const basic_geometry<Coord>& shape, const stroke_style& style) {
    return stroke_edges<basic_geometry_view<Coord>>(shape.view(), helpers::stroke_params(style));
}
}  // namespace draw
#undef GFX_STROKE_CLIP_RESULT
#undef GFX_STROKE_XF_RESULT
}  // namespace gfx
#endif

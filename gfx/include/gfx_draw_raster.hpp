#ifndef GFX_DRAW_RASTER_HPP
#define GFX_DRAW_RASTER_HPP
/// @file gfx_draw_raster.hpp
/// The anti-aliased scanline rasterizer that every anti-aliased draw sits on.
///
/// Edges come from an *edge source* in 24.8 fixed point (256 units per
/// pixel; integer coordinates are pixel corners). The rasterizer turns them
/// into per-pixel coverage with area/cover cells, applies the fill rule, and
/// hands the result to a span renderer as runs: fully covered runs as one
/// alpha, edge pixels as a coverage array.
///
/// An edge source is any type with:
///   bool bounds(srect16* out) const;      // pixels any edge may touch (inclusive); false if empty
///   template <typename Sink>
///   void edges(Sink& sink) const;         // sink.line(x0, y0, x1, y1) for every edge, 24.8;
///                                         // stop early when line() returns false
///   uint32_t cells_estimate() const;      // optional: an upper bound on the cells the edges
///                                         // touch (sum of |dx| and |dy| in pixels, plus 2 per
///                                         // edge); without it the edges are walked once to count
/// Contours must be closed (the last point joined back to the first), and
/// edges(sink) must produce the same edges every time it is called: the
/// rasterizer walks them once per band.
///
/// A sink may also have void band(int32_t* top, int32_t* bottom) const (24.8;
/// helpers::has_band_v tells): the rows it is collecting. Edges wholly above
/// top or below bottom add nothing, so a source may skip work for them (a
/// curve there needn't be cut into lines), as long as what it does emit for
/// the rows inside is the same every time.
///
/// Memory: cells live in a draw_cache, or in a GFX_DRAW_CACHE_STACK_SIZE stack
/// buffer when there is none. When they don't fit, the shape is drawn in
/// horizontal bands, and a single row that still doesn't fit is split into
/// tiles. Each edge's crossing with each row and column boundary is an exact
/// function of the edge alone, so banded, tiled and one-pass renders write
/// identical pixels.
///
/// All math is 32-bit integer per cell and per row. Coordinates must lie in
/// [-32768, 32768) pixels.
#include "gfx_draw_cache.hpp"
#include "gfx_draw_common.hpp"
#include "gfx_math.hpp"
#include "gfx_matrix.hpp"

namespace gfx {
namespace helpers {
// subpixel units per pixel (24.8)
constexpr int raster_shift = 8;
constexpr int32_t raster_one = 256;
constexpr uint16_t raster_none = 0xFFFFu;

// one pixel's accumulated edge contributions
struct raster_cell {
    // sum of dy (signed, in subpixels) of the edge pieces in this pixel
    int32_t cover;
    // sum of (fx_in + fx_out) * dy: twice the area to the left of the pieces
    int32_t area;
    // the pixel column
    int16_t x;
    // the next cell in the row (sorted by x), or raster_none
    uint16_t next;
};

// Splits one row's piece of an edge (xa, fya) to (xb, fyb) (fy within the
// row, 0..256) into cells, calling acc.add(x, ey, cover, area) for each, within
// the columns m_x1..m_x2 (m_left, m_right their outer edges, 24.8): pieces left
// of them add cover to m_x1, pieces right of them are dropped. Shared by the
// banded cells and the dense rows, so both produce the same values.
// Not inlined by default: its 32-bit math is several KB on an 8-bit part and
// it has three callers per sink type. Define GFX_RASTER_INLINE_SPLIT where flash
// is plentiful for about 5-10% on thin shapes.
#ifdef GFX_RASTER_INLINE_SPLIT
#define GFX_RASTER_SPLIT_INLINE GFX_FORCE_INLINE
#else
#define GFX_RASTER_SPLIT_INLINE
#endif
template <typename Acc>
GFX_RASTER_SPLIT_INLINE void raster_split_row(Acc& acc, int32_t m_left, int32_t m_right, int32_t m_x1, int32_t m_x2, int32_t ey, int32_t xa, int32_t fya, int32_t xb,
                                   int32_t fyb, int32_t dir) {
    if (xa >= m_right && xb >= m_right) return;
    const int32_t dy = fyb - fya;
    if (xa <= m_left && xb <= m_left) {
        acc.add(m_x1, ey, dy * dir, 0);
        return;
    }
    if (xa == xb) {
        // vertical, inside the tile
        const int32_t ex = xa >> raster_shift;
        const int32_t fx = xa - ex * raster_one;
        acc.add(ex, ey, dy * dir, 2 * fx * dy * dir);
        return;
    }
    if (xa < xb) {
        const uint32_t adx = uint32_t(xb - xa);
        int32_t c = xa >> raster_shift;
        int32_t last = (xb - 1) >> raster_shift;
        if (c == last) {
            // one cell (can't cross the tile's edges: those are cell boundaries)
            const int32_t base = c * raster_one;
            acc.add(c, ey, dy * dir, (xa - base + xb - base) * dy * dir);
            return;
        }
        // y where the edge crosses boundary b: fya + floor((b - xa) * dy / adx)
        int32_t fx = xa - c * raster_one;  // where the piece enters its cell
        int32_t fy = fya;
        int32_t b = (c + 1) * raster_one;  // the next boundary
        uint32_t num = uint32_t(b - xa) * uint32_t(dy);
        if (xa < m_left) {
            // jump to the tile's left edge: the part before it is cover only
            b = m_left;
            num = uint32_t(b - xa) * uint32_t(dy);
            const int32_t y = fya + int32_t(num / adx);
            acc.add(m_x1, ey, (y - fya) * dir, 0);
            c = m_x1;
            fx = 0;
            fy = y;
            b += raster_one;
            num = uint32_t(b - xa) * uint32_t(dy);
        }
        uint32_t q = num / adx, rem = num % adx;
        const uint32_t step = uint32_t(raster_one) * uint32_t(dy);
        const uint32_t sq = step / adx, sr = step % adx;
        const bool clipped = last > m_x2;
        if (clipped) last = m_x2;
        // every cell but the last ends at boundary b
        while (c < last) {
            const int32_t y = fya + int32_t(q);
            acc.add(c, ey, (y - fy) * dir, (fx + raster_one) * (y - fy) * dir);
            fy = y;
            fx = 0;
            ++c;
            q += sq;
            rem += sr;
            if (rem >= adx) {
                rem -= adx;
                ++q;
            }
        }
        if (clipped) {
            // the last kept cell ends at the tile's right edge
            const int32_t y = fya + int32_t(q);
            acc.add(c, ey, (y - fy) * dir, (fx + raster_one) * (y - fy) * dir);
        } else {
            acc.add(c, ey, (fyb - fy) * dir, (fx + xb - c * raster_one) * (fyb - fy) * dir);
        }
        return;
    }
    // moving left: cells from floor((xa - 1) / 256) down to floor(xb / 256)
    const uint32_t adx = uint32_t(xa - xb);
    int32_t c = (xa - 1) >> raster_shift;
    int32_t last = xb >> raster_shift;
    if (c == last) {
        const int32_t base = c * raster_one;
        acc.add(c, ey, dy * dir, (xa - base + xb - base) * dy * dir);
        return;
    }
    int32_t fx = xa - c * raster_one;  // where the piece enters its cell (from the right)
    int32_t fy = fya;
    int32_t b = c * raster_one;  // the next boundary, on the cell's left
    if (xa > m_right) {
        // jump to the tile's right edge; the part beyond it is dropped
        b = m_right;
        const uint32_t n = uint32_t(xa - b) * uint32_t(dy);
        fy = fya + int32_t(n / adx);
        c = m_x2;
        fx = raster_one;
        b = c * raster_one;
    }
    const uint32_t num = uint32_t(xa - b) * uint32_t(dy);
    uint32_t q = num / adx, rem = num % adx;
    const uint32_t step = uint32_t(raster_one) * uint32_t(dy);
    const uint32_t sq = step / adx, sr = step % adx;
    const bool clipped = last < m_x1;
    if (clipped) last = m_x1;
    while (c > last) {
        const int32_t y = fya + int32_t(q);
        acc.add(c, ey, (y - fy) * dir, fx * (y - fy) * dir);
        fy = y;
        fx = raster_one;
        --c;
        q += sq;
        rem += sr;
        if (rem >= adx) {
            rem -= adx;
            ++q;
        }
    }
    if (clipped) {
        // cell m_x1 down to the tile's left edge, then the rest is cover only
        const int32_t y = fya + int32_t(q);
        acc.add(c, ey, (y - fy) * dir, fx * (y - fy) * dir);
        acc.add(m_x1, ey, (fyb - y) * dir, 0);
    } else {
        acc.add(c, ey, (fyb - fy) * dir, (fx + xb - c * raster_one) * (fyb - fy) * dir);
    }
}


// q, rem: adx * d = q * dy + rem, exactly, for an edge's crossing d
// subpixels below its start (d <= dy). 32-bit unless the coordinates are far
// outside the int16 range (a wild transform).
inline void raster_jump(uint32_t adx, uint32_t d, uint32_t dy, uint32_t* q, uint32_t* rem) {
    if (d <= 0xFFFFu && adx <= 0xFFFFu) {
        const uint32_t n = adx * d;
        *q = n / dy;
        *rem = n % dy;
    } else if (adx < (uint32_t(1) << 27) && dy <= (uint32_t(1) << 27)) {
        // long division of adx * d by dy, 4 bits of d at a time, all 32-bit:
        // rem < dy <= 2^27 and adx < 2^27, so rem * 16 + adx * 15 < 2^32;
        // q <= adx since d <= dy (no 64-bit math on the Xtensa or Cortex-M0
        // path; int16 coordinates are < 2^24)
        uint32_t qq = 0, r = 0;
        for (int sh = 28; sh >= 0; sh -= 4) {
            r = r * 16u + adx * ((d >> sh) & 15u);
            const uint32_t t = r / dy;
            qq = qq * 16u + t;
            r -= t * dy;
        }
        *q = qq;
        *rem = r;
    } else {
        const uint64_t n = uint64_t(adx) * d;
        *q = uint32_t(n / dy);
        *rem = uint32_t(n % dy);
    }
}

// Splits an edge (24.8) into the cells of the band of rows m_y0 ..
// m_y0 + m_h - 1 and columns m_x1..m_x2 (m_left, m_right their outer edges),
// calling acc.add(x, row, cover, area): the band entry and row stepping the
// banded cells and the dense bands share. false once acc.ok() is false.
template <typename Acc>
bool raster_split_line(Acc& acc, int32_t m_y0, int32_t m_h, int32_t m_left, int32_t m_right, int32_t m_x1, int32_t m_x2, int32_t x0, int32_t y0, int32_t x1,
                   int32_t y1) {
if (!acc.ok()) return false;
if (y0 == y1) return true;
    int32_t dir = 1;
    if (y0 > y1) {
        int32_t t = x0;
        x0 = x1;
        x1 = t;
        t = y0;
        y0 = y1;
        y1 = t;
        dir = -1;
    }
    const int32_t top = int32_t(m_y0) * raster_one, bottom = (int32_t(m_y0) + m_h) * raster_one;
    if (y1 <= top || y0 >= bottom) return true;
    if (x0 >= m_right && x1 >= m_right) return true;
    int32_t first = y0 >> raster_shift, final_row = (y1 - 1) >> raster_shift;
    const int32_t band_last = int32_t(m_y0) + m_h - 1;
    if (final_row > band_last) final_row = band_last;
    if (x0 <= m_left && x1 <= m_left) {
        // wholly left of the tile: cover for its first column, row by row
        if (first < m_y0) first = m_y0;
        for (int32_t r = first; r <= final_row; ++r) {
            const int32_t rt = r * raster_one;
            const int32_t a = y0 > rt ? y0 : rt;
            const int32_t b = y1 < rt + raster_one ? y1 : rt + raster_one;
            acc.add(m_x1, r, (b - a) * dir, 0);
        }
        return acc.ok();
    }
    const int32_t dy = y1 - y0;
    if (first == ((y1 - 1) >> raster_shift)) {
        // one row
        raster_split_row(acc, m_left, m_right, m_x1, m_x2, first, x0, y0 - first * raster_one, x1, y1 - first * raster_one, dir);
        return acc.ok();
    }
    // x where the edge crosses row boundary Y: x0 + sx * floor(adx * (Y - y0) / dy)
    const int32_t dx = x1 - x0;
    const uint32_t adx = uint32_t(dx < 0 ? -dx : dx);
    const int32_t sx = dx < 0 ? -1 : 1;
    // one row step (256 subpixels) of x: adx * 256 < 2^32
    const uint32_t step = adx * uint32_t(raster_one);
    const uint32_t sq = step / uint32_t(dy), sr = step % uint32_t(dy);
    int32_t ya = y0, xa = x0;
    // q, rem: adx * (Y - y0) = q * dy + rem, for Y the boundary below row r
    uint32_t q, rem;
    if (first < m_y0) {
        // starts above the band: jump to the band's top (64-bit only for a
        // jump of more than 256 rows on a long edge)
        first = m_y0;
        raster_jump(adx, uint32_t(top - y0), uint32_t(dy), &q, &rem);
        ya = top;
        xa = x0 + sx * int32_t(q);
        q += sq;
        rem += sr;
        if (rem >= uint32_t(dy)) {
            rem -= uint32_t(dy);
            ++q;
        }
    } else {
        // the first boundary is 1..256 subpixels below y0
        const uint32_t n = adx * uint32_t((first + 1) * raster_one - y0);
        q = n / uint32_t(dy);
        rem = n % uint32_t(dy);
    }
    int32_t r = first;
    for (;;) {
        const int32_t rt = r * raster_one;
        if (r == ((y1 - 1) >> raster_shift)) {
            raster_split_row(acc, m_left, m_right, m_x1, m_x2, r, xa, ya - rt, x1, y1 - rt, dir);
            break;
        }
        const int32_t xb = x0 + sx * int32_t(q);
        raster_split_row(acc, m_left, m_right, m_x1, m_x2, r, xa, ya - rt, xb, raster_one, dir);
        if (r == final_row || !acc.ok()) break;
        xa = xb;
        ya = rt + raster_one;
        ++r;
        q += sq;
        rem += sr;
        if (rem >= uint32_t(dy)) {
            rem -= uint32_t(dy);
            ++q;
        }
    }
    return acc.ok();
}

// The cells of one band (rows y0..y0+h-1) and tile (columns x1..x2): a sorted
// singly linked list per row, in a caller-supplied block of memory. Edges
// outside the tile on the right are dropped; edges on the left only add their
// cover to the tile's first column, which is all those pixels need from them.
class raster_cells final {
    raster_cell* m_cells;
    uint16_t* m_heads;
    uint16_t* m_hints;  // per row: the cell last added to or inserted (raster_none: none)
    uint16_t m_cap;
    uint16_t m_count;
    int16_t m_x1, m_x2;  // tile columns, inclusive
    int16_t m_y0;        // first band row
    int16_t m_h;         // band rows
    int32_t m_left;      // m_x1 in subpixels
    int32_t m_right;     // (m_x2 + 1) in subpixels
    // the cell being accumulated, written to the list when another is started
    int32_t m_cur_cover, m_cur_area;
    int16_t m_cur_x, m_cur_y;
    bool m_cur;
    bool m_overflow;

    void flush() {
        m_cur = false;
        if (m_cur_cover == 0 && m_cur_area == 0) return;
        const int row = m_cur_y - m_y0;
        // walk from the row's last touched cell when it lies left of this one:
        // edges that move steadily across a row (a stroke's segments, one
        // after another) then insert in constant time, not a walk of the row
        uint16_t* link = &m_heads[row];
        const uint16_t hint = m_hints[row];
        if (hint != raster_none && m_cells[hint].x <= m_cur_x) {
            if (m_cells[hint].x == m_cur_x) {
                m_cells[hint].cover += m_cur_cover;
                m_cells[hint].area += m_cur_area;
                return;
            }
            link = &m_cells[hint].next;
        }
        while (*link != raster_none && m_cells[*link].x < m_cur_x) link = &m_cells[*link].next;
        if (*link != raster_none && m_cells[*link].x == m_cur_x) {
            raster_cell& c = m_cells[*link];
            c.cover += m_cur_cover;
            c.area += m_cur_area;
            m_hints[row] = *link;
            return;
        }
        if (m_count == m_cap) {
            m_overflow = true;
            return;
        }
        raster_cell& c = m_cells[m_count];
        c.cover = m_cur_cover;
        c.area = m_cur_area;
        c.x = m_cur_x;
        c.next = *link;
        m_hints[row] = m_count;
        *link = m_count++;
    }
   public:
    // a cell's contribution (raster_split_row() calls it)
    GFX_FORCE_INLINE void add(int32_t x, int32_t y, int32_t cover, int32_t area) {
        if (m_cur && x == m_cur_x && y == m_cur_y) {
            m_cur_cover += cover;
            m_cur_area += area;
            return;
        }
        if (m_cur) flush();
        m_cur = true;
        m_cur_x = int16_t(x);
        m_cur_y = int16_t(y);
        m_cur_cover = cover;
        m_cur_area = area;
    }

   private:

    // one row's piece of an edge: from (xa, fya) to (xb, fyb), fy in
    // subpixels from the row's top, 0 <= fya < fyb <= 256. dir is +1 for an
    // edge going down, -1 going up.
    void row(int32_t ey, int32_t xa, int32_t fya, int32_t xb, int32_t fyb, int32_t dir);
   public:
    // bytes the heads and hints of h rows take (kept a multiple of 4 so the cells align)
    static size_t heads_size(int h) { return (size_t(h) * 2u * sizeof(uint16_t) + 3u) & ~size_t(3); }
    // bytes needed for h rows and n cells
    static uint32_t bytes_for(int32_t h, uint32_t n) { return uint32_t(heads_size(int(h))) + n * uint32_t(sizeof(raster_cell)); }

    // Starts a band in mem. false if mem can't hold the heads and one cell.
    bool begin(void* mem, size_t bytes, int x1, int y0, int x2, int h) {
        const size_t hs = heads_size(h);
        if (bytes < hs + sizeof(raster_cell)) return false;
        m_heads = (uint16_t*)mem;
        m_hints = m_heads + h;
        m_cells = (raster_cell*)((uint8_t*)mem + hs);
        size_t cap = (bytes - hs) / sizeof(raster_cell);
        if (cap > 0xFFFEu) cap = 0xFFFEu;
        m_cap = uint16_t(cap);
        m_count = 0;
        m_x1 = int16_t(x1);
        m_x2 = int16_t(x2);
        m_y0 = int16_t(y0);
        m_h = int16_t(h);
        m_left = int32_t(x1) * raster_one;
        m_right = (int32_t(x2) + 1) * raster_one;
        m_cur = false;
        m_overflow = false;
        for (int i = 0; i < 2 * h; ++i) m_heads[i] = raster_none;  // and the hints
        return true;
    }
    // Ends the band. false if the cells overflowed.
    bool end() {
        if (m_cur && !m_overflow) flush();
        return !m_overflow;
    }
    uint16_t count() const { return m_count; }
    uint16_t capacity() const { return m_cap; }
    // The band's rows, 24.8: edges wholly above top or below bottom add
    // nothing to it (see has_band in the file comment)
    void band(int32_t* top, int32_t* bottom) const {
        *top = int32_t(m_y0) * raster_one;
        *bottom = (int32_t(m_y0) + m_h) * raster_one;
    }
    uint16_t head(int row) const { return m_heads[row]; }
    // Adds one row's piece of an edge (see row()), for a driver that steps
    // edges itself. false once the cells have overflowed.
    bool piece(int32_t ey, int32_t xa, int32_t fya, int32_t xb, int32_t fyb, int32_t dir) {
        if (m_overflow) return false;
        row(ey, xa, fya, xb, fyb, dir);
        return !m_overflow;
    }
    const raster_cell& cell(uint16_t i) const { return m_cells[i]; }

    // Adds an edge, in 24.8, in either direction. Returns false once the
    // cells have overflowed (the band will be redone smaller).
    // (defined after raster_dense_band: both share one copy of the splitting)
    bool line(int32_t x0, int32_t y0, int32_t x1, int32_t y1);
    bool ok() const { return !m_overflow; }
};

// coverage (256 = one full pixel) to alpha under a fill rule
GFX_FORCE_INLINE uint8_t raster_alpha(int32_t v, bool even_odd) {
    uint32_t a = uint32_t(v < 0 ? -v : v);
    if (even_odd) {
        a &= 511u;
        if (a > 256u) a = 512u - a;
    }
    return a >= 255u ? uint8_t(255) : uint8_t(a);
}

// sums an upper bound on the cells a shape touches: each edge enters at most
// one cell per row and column boundary it crosses, plus its first
struct raster_estimate_sink final {
    uint32_t cells = 0;
    bool line(int32_t x0, int32_t y0, int32_t x1, int32_t y1) {
        const int32_t dx = x1 - x0, dy = y1 - y0;
        if (dy == 0) return true;
        const uint32_t n = (uint32_t(dx < 0 ? -dx : dx) >> raster_shift) + (uint32_t(dy < 0 ? -dy : dy) >> raster_shift) + 2u;
        cells = (cells > 0xFFFFFFFFu - n) ? 0xFFFFFFFFu : cells + n;
        return true;
    }
};

// true for an edge source with uint32_t cells_estimate() const: an upper
// bound on the cells its edges touch, in place of the estimate walk
template <typename T, typename = void>
struct has_cells_estimate {
    static constexpr bool value = false;
};
template <typename T>
struct has_cells_estimate<T, void_t<decltype(uint32_t(declval_helper<const T&>().cells_estimate()))>> {
    static constexpr bool value = true;
};
template <typename T>
inline constexpr bool has_cells_estimate_v = has_cells_estimate<T>::value;
// true for a sink with void band(int32_t* top, int32_t* bottom) const
template <typename T, typename = void>
struct has_band {
    static constexpr bool value = false;
};
template <typename T>
struct has_band<T, void_t<decltype(declval_helper<const T&>().band((int32_t*)nullptr, (int32_t*)nullptr))>> {
    static constexpr bool value = true;
};
template <typename T>
inline constexpr bool has_band_v = has_band<T>::value;

// ---- type erasure ----
// The rasterizer's core (the cells, the dense rows, the sweeps) is compiled
// once, not once per shape type and destination: shapes walk their edges into
// a raster_sink_ref, and the core writes through a raster_renderer_ref. That's
// an indirect call per edge and per run, which costs little next to the work
// each does, and keeps flash in check on small parts.

// any edge sink (with its band, if it has one: sources skip what's outside)
struct raster_sink_ref final {
    void* ctx;
    bool (*fn)(void* ctx, int32_t x0, int32_t y0, int32_t x1, int32_t y1);
    int32_t top, bottom;
    bool line(int32_t x0, int32_t y0, int32_t x1, int32_t y1) const { return fn(ctx, x0, y0, x1, y1); }
    void band(int32_t* t, int32_t* b) const {
        *t = top;
        *b = bottom;
    }
};
template <typename Sink>
raster_sink_ref make_raster_sink(Sink& sink) {
    raster_sink_ref r{&sink, [](void* c, int32_t x0, int32_t y0, int32_t x1, int32_t y1) -> bool { return ((Sink*)c)->line(x0, y0, x1, y1); }, -0x7FFFFFFF,
                      0x7FFFFFFF};
    if constexpr (has_band_v<Sink>) sink.band(&r.top, &r.bottom);
    return r;
}
// a sink that is already a raster_sink_ref passes through
inline raster_sink_ref make_raster_sink(raster_sink_ref& sink) { return sink; }
// any edge source: its walk, and an upper bound on its cells
struct raster_source_ref final {
    const void* src;
    void (*walk)(const void* src, raster_sink_ref& sink);
    uint32_t (*estimate)(const void* src);
    void edges(raster_sink_ref& sink) const { walk(src, sink); }
};
template <typename Source>
raster_source_ref make_raster_source(const Source& source) {
    return raster_source_ref{&source, [](const void* c, raster_sink_ref& s) { ((const Source*)c)->edges(s); },
                             [](const void* c) -> uint32_t {
                                 if constexpr (has_cells_estimate_v<Source>) {
                                     return ((const Source*)c)->cells_estimate();  // a generator that knows its size: no walk
                                 } else {
                                     raster_estimate_sink est;
                                     raster_sink_ref r = make_raster_sink(est);
                                     ((const Source*)c)->edges(r);
                                     return est.cells;
                                 }
                             }};
}
// any span renderer
struct raster_renderer_ref final {
    void* ctx;
    gfx_result (*f_cover)(void* ctx, int x, int y, int len, const uint8_t* cov);
    gfx_result (*f_solid)(void* ctx, int x, int y, int len, uint8_t a);
    gfx_result cover(int x, int y, int len, const uint8_t* cov) const { return f_cover(ctx, x, y, len, cov); }
    gfx_result solid(int x, int y, int len, uint8_t a) const { return f_solid(ctx, x, y, len, a); }
};
template <typename Renderer>
raster_renderer_ref make_raster_renderer(Renderer& r) {
    return raster_renderer_ref{&r, [](void* c, int x, int y, int len, const uint8_t* cov) { return ((Renderer*)c)->cover(x, y, len, cov); },
                               [](void* c, int x, int y, int len, uint8_t a) { return ((Renderer*)c)->solid(x, y, len, a); }};
}
inline raster_renderer_ref make_raster_renderer(raster_renderer_ref& r) { return r; }

// Emits one band's rows to a renderer: runs of whole pixels at one alpha
// (renderer.solid) and edge pixels with their own alpha (renderer.cover).
inline gfx_result raster_sweep_core(const raster_cells& cells, int x1, int x2, int y0, int h, bool even_odd, const raster_renderer_ref& renderer) {
    constexpr int k_run = 64;
    uint8_t buf[k_run];
    for (int row = 0; row < h; ++row) {
        uint16_t i = cells.head(row);
        if (i == raster_none) continue;
        const int y = y0 + row;
        int run_x = 0, run_n = 0;
        gfx_result r = gfx_result::success;
        auto flush = [&]() -> gfx_result {
            if (run_n == 0) return gfx_result::success;
            const int n = run_n;
            run_n = 0;
            return renderer.cover(run_x, y, n, buf);
        };
        auto push = [&](int x, uint8_t a) -> gfx_result {
            if (run_n != 0 && (x != run_x + run_n || run_n == k_run)) {
                const gfx_result rr = flush();
                if (rr != gfx_result::success) return rr;
            }
            if (run_n == 0) {
                if (a == 0) return gfx_result::success;
                run_x = x;
            }
            buf[run_n++] = a;
            return gfx_result::success;
        };
        // the whole pixels from gx to gx2 at alpha a
        auto gap = [&](int gx, int gx2, uint8_t a) -> gfx_result {
            if (gx > gx2 || a == 0) return gfx_result::success;
            const int len = gx2 - gx + 1;
            if (len <= 4) {
                for (int k = gx; k <= gx2; ++k) {
                    const gfx_result rr = push(k, a);
                    if (rr != gfx_result::success) return rr;
                }
                return gfx_result::success;
            }
            const gfx_result rr = flush();
            if (rr != gfx_result::success) return rr;
            return renderer.solid(gx, y, len, a);
        };
        int32_t c = 0;  // running cover
        int prev = x1 - 1;
        while (i != raster_none) {
            const raster_cell& cl = cells.cell(i);
            if (c != 0) {
                r = gap(prev + 1, cl.x - 1, raster_alpha(c, even_odd));
                if (r != gfx_result::success) return r;
            }
            const int32_t v = (c + cl.cover) * (2 * raster_one) - cl.area;
            r = push(cl.x, raster_alpha(v / (2 * raster_one), even_odd));
            if (r != gfx_result::success) return r;
            c += cl.cover;
            prev = cl.x;
            i = cl.next;
        }
        if (c != 0) {
            // the shape continues past the tile's right edge
            r = gap(prev + 1, x2, raster_alpha(c, even_odd));
            if (r != gfx_result::success) return r;
        }
        r = flush();
        if (r != gfx_result::success) return r;
    }
    return gfx_result::success;
}

// Rasterizes an edge source within area (pixels, inclusive) into a renderer,
// in mem (bytes), banding and tiling as needed.
inline gfx_result raster_run_core(const raster_source_ref& source, const srect16& area, fill_rule rule, void* mem, size_t bytes, uint32_t est_cells,
                                  const raster_renderer_ref& renderer) {
    const bool even_odd = rule == fill_rule::even_odd;
    const int total_h = area.y2 - area.y1 + 1;
    const int full_w = area.x2 - area.x1 + 1;
    raster_cells cells;
    // the first band's height: what the estimate says fits, at least one row
    int h = total_h;
    {
        const uint32_t need = raster_cells::bytes_for(total_h, est_cells);
        if (need > bytes) {
            // the estimate is an upper bound (real shapes share cells along
            // their edges), so plan on about half of it; an overflow halves the band
            const uint32_t per_row = (est_cells / 2u) / uint32_t(total_h) + 1u;
            const uint32_t row_bytes = 2u * uint32_t(sizeof(uint16_t)) + per_row * uint32_t(sizeof(raster_cell));
            uint32_t fit = uint32_t(bytes) / row_bytes;
            if (fit < 1) fit = 1;
            if (fit < uint32_t(h)) h = int(fit);
        }
    }
    int y = area.y1;
    while (y <= area.y2) {
        if (h > area.y2 - y + 1) h = area.y2 - y + 1;
        // the whole width at once (a band grown too tall for even its row
        // heads, after empty bands, is halved like one that overflowed)
        if (!cells.begin(mem, bytes, area.x1, y, area.x2, h)) {
            if (h > 1) {
                h /= 2;
                continue;
            }
            return gfx_result::out_of_memory;
        }
        {
            raster_sink_ref cs = make_raster_sink(cells);
            source.edges(cs);
        }
        if (cells.end()) {
            const gfx_result r = raster_sweep_core(cells, area.x1, area.x2, y, h, even_odd, renderer);
            if (r != gfx_result::success) return r;
            y += h;
            // grow the band when it used little of the cells
            if (cells.count() < cells.capacity() / 4u && h < 0x4000) h *= 2;
            continue;
        }
        if (h > 1) {
            h /= 2;
            continue;
        }
        // one row that doesn't fit: tiles, halving the width until each fits
        int x = area.x1, w = full_w / 2;
        if (w < 1) w = 1;
        while (x <= area.x2) {
            int tx2 = x + w - 1;
            if (tx2 > area.x2) tx2 = area.x2;
            if (!cells.begin(mem, bytes, x, y, tx2, 1)) return gfx_result::out_of_memory;
            {
            raster_sink_ref cs = make_raster_sink(cells);
            source.edges(cs);
        }
            if (!cells.end()) {
                if (w == 1) return gfx_result::out_of_memory;  // can't happen: one pixel is one cell
                w /= 2;
                continue;
            }
            const gfx_result r = raster_sweep_core(cells, x, tx2, y, 1, even_odd, renderer);
            if (r != gfx_result::success) return r;
            x = tx2 + 1;
        }
        ++y;
        h = 1;
    }
    return gfx_result::success;
}


// ---- the edge-list path ----
// When the shape's edges fit in the memory, they are gathered once and the
// rows are swept with an active edge list: each edge steps its row crossings
// exactly as raster_cells::line() does (the same quotient and remainder from
// its start, or the same jump into the area), and its pieces go through the
// same row() into a one-row cell list. So the pixels are identical to the
// banded path's, with no counting walk, no re-walk per band, and only one
// row's cells at a time.

// an edge as given (direction kept), 24.8
struct raster_edge final {
    int32_t x0, y0, x1, y1;
};
// gathers the edges that reach the area: rows [top, bottom), and not wholly
// right of it (edges left of it still add cover)
class raster_edge_sink final {
    raster_edge* m_e;
    uint32_t m_n, m_cap;
    int32_t m_top, m_bottom, m_right;
    bool m_overflow;

   public:
    raster_edge_sink(raster_edge* e, uint32_t cap, int32_t top, int32_t bottom, int32_t right)
        : m_e(e), m_n(0), m_cap(cap), m_top(top), m_bottom(bottom), m_right(right), m_overflow(false) {}
    bool line(int32_t x0, int32_t y0, int32_t x1, int32_t y1) {
        if (y0 == y1) return true;
        const int32_t lo = y0 < y1 ? y0 : y1, hi = y0 < y1 ? y1 : y0;
        if (hi <= m_top || lo >= m_bottom) return true;
        if (x0 >= m_right && x1 >= m_right) return true;
        if (m_n == m_cap) {
            m_overflow = true;
            return false;
        }
        m_e[m_n++] = raster_edge{x0, y0, x1, y1};
        return true;
    }
    void band(int32_t* top, int32_t* bottom) const {
        *top = m_top;
        *bottom = m_bottom;
    }
    uint32_t count() const { return m_n; }
    bool overflow() const { return m_overflow; }
};
// an edge being swept (24 bytes): where its piece in the current row starts,
// and the exact stepping of its crossings; the rest (its ends, so its dy) is
// in its raster_edge
struct raster_active final {
    int32_t xa;
    uint32_t q, rem, sq, sr;
    uint16_t idx;
    int8_t dir;
    uint8_t unused;
};
GFX_FORCE_INLINE int32_t raster_edge_first_row(const raster_edge& e) { return (e.y0 < e.y1 ? e.y0 : e.y1) >> raster_shift; }

// One row's coverage, dense: acc[i] holds, for column x1 + i, its cells'
// cover * 512 - area, and area spilled from the column to its left, so the
// running sum of acc is exactly the banded sweep's (c + cover) * 512 - area at
// a cell and c * 512 between cells. A bitmask marks the columns touched.
struct raster_dense_row final {
    int32_t* acc;
    uint32_t* mask;
    int32_t x1;
    int32_t w;
    int32_t minw, maxw;  // the mask words to scan
};
GFX_FORCE_INLINE int raster_ctz(uint32_t v) {
#if defined(__GNUC__) || defined(__clang__)
    // unsigned int is 16 bits on AVR: the long form there
    if constexpr (sizeof(unsigned int) >= sizeof(uint32_t)) {
        return __builtin_ctz(v);
    } else {
        return __builtin_ctzl(v);
    }
#else
    int n = 0;
    while ((v & 1u) == 0) {
        v >>= 1;
        ++n;
    }
    return n;
#endif
}
// Sweeps a dense row into the renderer (the banded sweep's runs and alphas)
// and clears it.
inline gfx_result raster_sweep_dense(raster_dense_row& d, int x2, int y, bool even_odd, const raster_renderer_ref& renderer) {
    constexpr int k_run = 64;
    uint8_t buf[k_run];
    int run_x = 0, run_n = 0;
    auto flush = [&]() -> gfx_result {
        if (run_n == 0) return gfx_result::success;
        const int n = run_n;
        run_n = 0;
        return renderer.cover(run_x, y, n, buf);
    };
    auto push = [&](int x, uint8_t a) -> gfx_result {
        if (run_n != 0 && (x != run_x + run_n || run_n == k_run)) {
            const gfx_result rr = flush();
            if (rr != gfx_result::success) return rr;
        }
        if (run_n == 0) {
            if (a == 0) return gfx_result::success;
            run_x = x;
        }
        buf[run_n++] = a;
        return gfx_result::success;
    };
    auto gap = [&](int gx, int gx2, uint8_t a) -> gfx_result {
        if (gx > gx2 || a == 0) return gfx_result::success;
        const int len = gx2 - gx + 1;
        if (len <= 4) {
            for (int k = gx; k <= gx2; ++k) {
                const gfx_result rr = push(k, a);
                if (rr != gfx_result::success) return rr;
            }
            return gfx_result::success;
        }
        const gfx_result rr = flush();
        if (rr != gfx_result::success) return rr;
        return renderer.solid(gx, y, len, a);
    };
    int32_t sum = 0;
    int prev = -1;
    gfx_result r = gfx_result::success;
    for (int32_t wd = d.minw; wd <= d.maxw; ++wd) {
        uint32_t bits = d.mask[wd];
        d.mask[wd] = 0;
        while (bits != 0) {
            const int b = raster_ctz(bits);
            bits &= bits - 1u;
            const int i = int(wd) * 32 + b;
            if (sum != 0 && i > prev + 1) {
                r = gap(d.x1 + prev + 1, d.x1 + i - 1, raster_alpha(sum / (2 * raster_one), even_odd));
                if (r != gfx_result::success) return r;
            }
            sum += d.acc[i];
            d.acc[i] = 0;
            r = push(d.x1 + i, raster_alpha(sum / (2 * raster_one), even_odd));
            if (r != gfx_result::success) return r;
            prev = i;
        }
    }
    d.minw = 0x7FFFFFFF;
    d.maxw = -1;
    if (sum != 0) {
        // the shape continues past the area's right edge
        r = gap(d.x1 + prev + 1, x2, raster_alpha(sum / (2 * raster_one), even_odd));
        if (r != gfx_result::success) return r;
    }
    return flush();
}

// A band of dense rows (see raster_dense_row): h rows of w columns, each its
// own acc row and mask row. An edge sink for source.edges(), through the same
// band entry and row stepping as the cells.
struct raster_dense_band final {
    int32_t* acc;
    uint32_t* mask;
    int32_t x1, x2, w, words, y0, h;
    int32_t left, right;
    bool ok() const { return true; }
    GFX_FORCE_INLINE void add(int32_t x, int32_t ey, int32_t cover, int32_t area) {
        const int32_t row = ey - y0;
        int32_t* const a = acc + row * w;
        uint32_t* const m = mask + row * words;
        const int32_t i = x - x1;
        a[i] += cover * (2 * raster_one) - area;
        m[i >> 5] |= uint32_t(1) << (i & 31);
        if (i + 1 < w) {
            a[i + 1] += area;
            m[(i + 1) >> 5] |= uint32_t(1) << ((i + 1) & 31);
        }
    }
    bool line(int32_t ax0, int32_t ay0, int32_t ax1, int32_t ay1);
    void band(int32_t* top, int32_t* bottom) const {
        *top = y0 * raster_one;
        *bottom = (y0 + h) * raster_one;
    }
};

// The splitting's one accumulator type: cells or dense rows, chosen per call
// by one predictable branch, so raster_split_line() and raster_split_row()
// are compiled once, not once per kind (they're the largest code here on an
// 8-bit part).
struct raster_any_acc final {
    raster_cells* cells;
    raster_dense_band* dense;
    bool ok() const { return dense != nullptr || cells->ok(); }
    GFX_FORCE_INLINE void add(int32_t x, int32_t ey, int32_t cover, int32_t area) {
        if (dense != nullptr) {
            dense->add(x, ey, cover, area);
        } else {
            cells->add(x, ey, cover, area);
        }
    }
};
// GFX_RASTER_MERGED_ACC: the cell bands split lines through raster_any_acc,
// the same copy of raster_split_line as the dense bands, instead of a copy
// of their own. Saves about 5 KB of flash; costs up to about 25% on big
// fills drawn in cell bands (no cache, or a small one). On by default on AVR.
#if !defined(GFX_RASTER_MERGED_ACC) && defined(__AVR__) && !defined(GFX_RASTER_NO_MERGED_ACC)
#define GFX_RASTER_MERGED_ACC
#endif
inline bool raster_cells::line(int32_t x0, int32_t y0, int32_t x1, int32_t y1) {
#ifdef GFX_RASTER_MERGED_ACC
    raster_any_acc a{this, nullptr};
    return raster_split_line(a, m_y0, m_h, m_left, m_right, m_x1, m_x2, x0, y0, x1, y1);
#else
    return raster_split_line(*this, m_y0, m_h, m_left, m_right, m_x1, m_x2, x0, y0, x1, y1);
#endif
}
inline bool raster_dense_band::line(int32_t ax0, int32_t ay0, int32_t ax1, int32_t ay1) {
    raster_any_acc a{nullptr, this};
    return raster_split_line(a, y0, h, left, right, x1, x2, ax0, ay0, ax1, ay1);
}
inline void raster_cells::row(int32_t ey, int32_t xa, int32_t fya, int32_t xb, int32_t fyb, int32_t dir) {
    raster_any_acc a{this, nullptr};
    raster_split_row(a, m_left, m_right, m_x1, m_x2, ey, xa, fya, xb, fyb, dir);
}
// the rows of dense band that fit in bytes for an area w columns wide (0: none)
inline int32_t raster_dense_rows(int32_t w, size_t bytes) {
    const size_t row = size_t(w) * sizeof(int32_t) + ((size_t(w) + 31u) / 32u) * sizeof(uint32_t);
    return int32_t(bytes / row);
}
// Rasterizes the area in bands of dense rows, re-walking the source for each
// band (as the cells do) but with no cell lists: memory raster_dense_rows().
inline gfx_result raster_run_dense_bands_core(const raster_source_ref& source, const srect16& area, fill_rule rule, void* mem, size_t bytes,
                                              const raster_renderer_ref& renderer) {
    const bool even_odd = rule == fill_rule::even_odd;
    raster_dense_band d;
    d.w = int32_t(area.x2) - int32_t(area.x1) + 1;
    d.words = (d.w + 31) / 32;
    d.x1 = area.x1;
    d.x2 = area.x2;
    d.left = int32_t(area.x1) * raster_one;
    d.right = (int32_t(area.x2) + 1) * raster_one;
    int32_t hmax = raster_dense_rows(d.w, bytes);
    if (hmax < 1) return gfx_result::out_of_memory;
    const int32_t total_h = int32_t(area.y2) - int32_t(area.y1) + 1;
    if (hmax > total_h) hmax = total_h;
    d.acc = (int32_t*)mem;
    d.mask = (uint32_t*)((uint8_t*)mem + size_t(hmax) * size_t(d.w) * sizeof(int32_t));
    memset(mem, 0, size_t(hmax) * (size_t(d.w) * sizeof(int32_t) + size_t(d.words) * sizeof(uint32_t)));
    for (int32_t y = area.y1; y <= area.y2; y += hmax) {
        d.y0 = y;
        d.h = hmax;
        if (d.h > area.y2 - y + 1) d.h = area.y2 - y + 1;
        {
            raster_sink_ref ds = make_raster_sink(d);
            source.edges(ds);
        }
        for (int32_t row = 0; row < d.h; ++row) {
            raster_dense_row dr;
            dr.acc = d.acc + row * d.w;
            dr.mask = d.mask + row * d.words;
            dr.x1 = d.x1;
            dr.w = d.w;
            dr.minw = 0;
            dr.maxw = d.words - 1;
            const gfx_result r = raster_sweep_dense(dr, area.x2, y + row, even_odd, renderer);
            if (r != gfx_result::success) return r;
        }
    }
    return gfx_result::success;
}

enum struct raster_edges_result { done, no_fit };

// Sweeps the area through an edge list and dense rows in mem; no_fit (nothing
// drawn) when they don't fit, so the caller can band instead. Each edge steps
// its row crossings exactly as raster_cells::line() does (the same quotient
// and remainder from its start, or the same jump into the area), and its
// pieces split into cells through the same raster_split_row(), so the pixels
// are the banded path's. No counting walk, no re-walk per band, no cell
// lists: memory is 4 bytes a column, 16 an edge and 28 an edge active in a row.
inline gfx_result raster_run_edges_core(const raster_source_ref& source, const srect16& area, fill_rule rule, void* mem, size_t bytes,
                                        const raster_renderer_ref& renderer, raster_edges_result* res) {
    *res = raster_edges_result::no_fit;
    const bool even_odd = rule == fill_rule::even_odd;
    const int32_t w = int32_t(area.x2) - int32_t(area.x1) + 1;
    const size_t words = (size_t(w) + 31u) / 32u;
    const size_t fixed = size_t(w) * sizeof(int32_t) + words * sizeof(uint32_t);
    if (bytes < fixed + 4u * (sizeof(raster_edge) + sizeof(raster_active))) return gfx_result::success;
    const int32_t top = int32_t(area.y1) * raster_one, bottom = (int32_t(area.y2) + 1) * raster_one;
    const int32_t left = int32_t(area.x1) * raster_one, right = (int32_t(area.x2) + 1) * raster_one;
    uint8_t* const base = (uint8_t*)mem;
    raster_edge* const edges = (raster_edge*)(base + fixed);
    // gather: the edges take what's left after the row and a few active edges
    // (how many are active at once is counted after the sort)
    const uint32_t ecap = uint32_t((bytes - fixed - 4u * sizeof(raster_active)) / sizeof(raster_edge));
    if (ecap > 0xFFFFu) {
        // indexes are 16-bit
    }
    raster_edge_sink sink(edges, ecap > 0xFFFFu ? 0xFFFFu : ecap, top, bottom, right);
    {
        raster_sink_ref es = make_raster_sink(sink);
        source.edges(es);
    }
    if (sink.overflow()) return gfx_result::success;
    const uint32_t n = sink.count();
    *res = raster_edges_result::done;
    if (n == 0) return gfx_result::success;
    // sort by first row (shell sort: in place, no recursion)
    {
        uint32_t gap = 1;
        while (gap < n / 3u) gap = gap * 3u + 1u;
        for (; gap > 0; gap /= 3u) {
            for (uint32_t i = gap; i < n; ++i) {
                const raster_edge t = edges[i];
                const int32_t k = raster_edge_first_row(t);
                uint32_t j = i;
                while (j >= gap && raster_edge_first_row(edges[j - gap]) > k) {
                    edges[j] = edges[j - gap];
                    j -= gap;
                }
                edges[j] = t;
            }
        }
    }
    raster_active* const act = (raster_active*)(base + fixed + size_t(n) * sizeof(raster_edge));
    size_t acap = (bytes - fixed - size_t(n) * sizeof(raster_edge)) / sizeof(raster_active);
    if (acap > n) acap = n;
    // one row of dense band (sharing its splitting with the dense bands)
    raster_dense_band d;
    d.acc = (int32_t*)base;
    d.mask = (uint32_t*)(base + size_t(w) * sizeof(int32_t));
    d.x1 = area.x1;
    d.x2 = area.x2;
    d.w = w;
    d.words = int32_t(words);
    d.h = 1;
    d.left = left;
    d.right = right;
    memset(base, 0, fixed);
    raster_any_acc da{nullptr, &d};
    uint32_t next = 0;
    size_t na = 0;
    for (int32_t r = area.y1; r <= area.y2; ++r) {
        if (na == 0) {
            if (next == n) break;
            // skip empty rows
            const int32_t f = raster_edge_first_row(edges[next]);
            if (f > r) r = f;
            if (r > area.y2) break;
        }
        const int32_t rt = r * raster_one;
        d.y0 = r;
        // start the edges that reach this row
        while (next < n && raster_edge_first_row(edges[next]) <= r) {
            if (na == acap) {
                // more edges at once than fit: band the rest, in dense rows
                // if one fits (exact, so the rows already drawn match)
                const srect16 rest(area.x1, int16_t(r), area.x2, area.y2);
                if (raster_dense_rows(w, bytes) >= 1) return raster_run_dense_bands_core(source, rest, rule, mem, bytes, renderer);
                return raster_run_core(source, rest, rule, mem, bytes, source.estimate(source.src), renderer);
            }
            const raster_edge& e = edges[next];
            raster_active& a = act[na++];
            a.idx = uint16_t(next++);
            const bool down = e.y0 < e.y1;
            const int32_t x0 = down ? e.x0 : e.x1, y0 = down ? e.y0 : e.y1, x1 = down ? e.x1 : e.x0, y1 = down ? e.y1 : e.y0;
            a.dir = int8_t(down ? 1 : -1);
            a.xa = x0;
            const int32_t first = y0 >> raster_shift;
            if (first == ((y1 - 1) >> raster_shift)) continue;  // one row: no stepping
            const int32_t dx = x1 - x0;
            const uint32_t adx = uint32_t(dx < 0 ? -dx : dx);
            const uint32_t ady = uint32_t(y1 - y0);
            const uint32_t step = adx * uint32_t(raster_one);
            a.sq = step / ady;
            a.sr = step % ady;
            if (first < area.y1) {
                raster_jump(adx, uint32_t(top - y0), ady, &a.q, &a.rem);
                a.xa = x0 + (dx < 0 ? -int32_t(a.q) : int32_t(a.q));
                a.q += a.sq;
                a.rem += a.sr;
                if (a.rem >= ady) {
                    a.rem -= ady;
                    ++a.q;
                }
            } else {
                const uint32_t nn = adx * uint32_t((first + 1) * raster_one - y0);
                a.q = nn / ady;
                a.rem = nn % ady;
            }
        }
        // this row's pieces, into the dense row; drop the edges that end here
        for (size_t k = 0; k < na;) {
            raster_active& a = act[k];
            const raster_edge& e = edges[a.idx];
            const bool down = a.dir > 0;
            const int32_t x0 = down ? e.x0 : e.x1, y0 = down ? e.y0 : e.y1, x1 = down ? e.x1 : e.x0, y1 = down ? e.y1 : e.y0;
            const int32_t fya = y0 > rt ? y0 - rt : 0;
            const int32_t last = (y1 - 1) >> raster_shift;
            if (r == last) {
                raster_split_row(da, left, right, area.x1, area.x2, r, a.xa, fya, x1, y1 - rt, a.dir);
                act[k] = act[--na];  // order doesn't matter to a dense row
                continue;
            }
            const int32_t xb = x0 + (x1 < x0 ? -int32_t(a.q) : int32_t(a.q));
            raster_split_row(da, left, right, area.x1, area.x2, r, a.xa, fya, xb, raster_one, a.dir);
            a.xa = xb;
            a.q += a.sq;
            a.rem += a.sr;
            const uint32_t ady = uint32_t(y1 - y0);
            if (a.rem >= ady) {
                a.rem -= ady;
                ++a.q;
            }
            ++k;
        }
        {
            raster_dense_row dr;
            dr.acc = d.acc;
            dr.mask = d.mask;
            dr.x1 = d.x1;
            dr.w = d.w;
            dr.minw = 0;
            dr.maxw = d.words - 1;
            const gfx_result rr = raster_sweep_dense(dr, area.x2, r, even_odd, renderer);
            if (rr != gfx_result::success) return rr;
        }
    }
    return gfx_result::success;
}

// The typed entry points: they erase the source and renderer and call the core.
template <typename Renderer>
gfx_result raster_sweep(const raster_cells& cells, int x1, int x2, int y0, int h, bool even_odd, Renderer& renderer) {
    return raster_sweep_core(cells, x1, x2, y0, h, even_odd, make_raster_renderer(renderer));
}
template <typename Source, typename Renderer>
gfx_result raster_run(const Source& source, const srect16& area, fill_rule rule, void* mem, size_t bytes, uint32_t est_cells, Renderer& renderer) {
    return raster_run_core(make_raster_source(source), area, rule, mem, bytes, est_cells, make_raster_renderer(renderer));
}
template <typename Source, typename Renderer>
gfx_result raster_run_dense_bands(const Source& source, const srect16& area, fill_rule rule, void* mem, size_t bytes, Renderer& renderer) {
    return raster_run_dense_bands_core(make_raster_source(source), area, rule, mem, bytes, make_raster_renderer(renderer));
}
template <typename Source, typename Renderer>
gfx_result raster_run_edges(const Source& source, const srect16& area, fill_rule rule, void* mem, size_t bytes, Renderer& renderer, raster_edges_result* res) {
    return raster_run_edges_core(make_raster_source(source), area, rule, mem, bytes, make_raster_renderer(renderer), res);
}

// Rasterizes an edge source clipped to clip (pixels, inclusive), with the
// cells in cache, or on the stack when cache is null or too small.
// the area (already clipped) through the paths that fit the memory
inline gfx_result raster_rasterize_core(const raster_source_ref& source, const srect16& area, fill_rule rule, draw_cache* cache, const raster_renderer_ref& renderer) {
    alignas(max_align) uint8_t stack[GFX_DRAW_CACHE_STACK_SIZE];
    void* mem = stack;
    size_t bytes = sizeof(stack);
    if (cache != nullptr) {
        // a cache that can grow starts at least as big as the stack buffer
        (void)cache->reserve(GFX_DRAW_CACHE_STACK_SIZE);
        if (cache->size() > bytes) {
            mem = cache->data();
            bytes = cache->size();
        }
    }
    // a shape small enough for one band of dense rows: one walk, nothing
    // gathered or sorted
    {
        const int32_t total = int32_t(area.y2) - int32_t(area.y1) + 1;
        if (raster_dense_rows(int32_t(area.x2) - int32_t(area.x1) + 1, bytes) >= total) return raster_run_dense_bands_core(source, area, rule, mem, bytes, renderer);
    }
    // the edge list and dense rows next, in what's there: no counting walk
    raster_edges_result er;
    gfx_result r = raster_run_edges_core(source, area, rule, mem, bytes, renderer, &er);
    if (er == raster_edges_result::done) return r;
    raster_estimate_sink est;
    est.cells = source.estimate(source.src);
    if (est.cells == 0) return gfx_result::success;
    const int total_h = area.y2 - area.y1 + 1;
    if (cache != nullptr) {
        // one band can't hold more than 65534 cells, so ask for no more than that
        const uint32_t want = raster_cells::bytes_for(total_h, est.cells > 0xFFFEu ? 0xFFFEu : est.cells);
        size_t w = size_t(want);
        if constexpr (sizeof(size_t) < sizeof(uint32_t)) {
            if (want > 0xFFFFu) w = size_t(0xFFFFu);  // 16-bit size_t (AVR)
        }
        const size_t had = cache->size();
        (void)cache->reserve(w);
        if (cache->size() > bytes) {
            mem = cache->data();
            bytes = cache->size();
            if (bytes > had) {
                // more memory now: the edge list may fit
                r = raster_run_edges_core(source, area, rule, mem, bytes, renderer, &er);
                if (er == raster_edges_result::done) return r;
            }
        }
    }
    // bands of dense rows when they're as tall as the cells' (the cells'
    // plan: about half the estimate's cells per row): the same walks, cheaper
    // rows
    const int32_t dense_h = raster_dense_rows(int32_t(area.x2) - int32_t(area.x1) + 1, bytes);
    if (dense_h >= 1) {
        const uint32_t per_row = (est.cells / 2u) / uint32_t(total_h) + 1u;
        const uint32_t cells_h = uint32_t(bytes) / (2u * uint32_t(sizeof(uint16_t)) + per_row * uint32_t(sizeof(raster_cell)));
        if (uint32_t(dense_h) >= cells_h || dense_h >= total_h) return raster_run_dense_bands_core(source, area, rule, mem, bytes, renderer);
    }
    return raster_run_core(source, area, rule, mem, bytes, est.cells, renderer);
}
template <typename Source, typename Renderer>
gfx_result rasterize(const Source& source, fill_rule rule, const srect16& clip, draw_cache* cache, Renderer& renderer) {
    srect16 area;
    if (!source.bounds(&area)) return gfx_result::success;
    area = area.normalize();
    if (!area.intersects(clip)) return gfx_result::success;
    area = area.crop(clip);
    return raster_rasterize_core(make_raster_source(source), area, rule, cache, make_raster_renderer(renderer));
}

// ---- shape clips ----

// Walks one band's clip cells along a row, left to right: the clip's
// coverage as uniform runs between cells and single partial pixels at them.
// Queries must not go back within a row (the sweep emits left to right).
class raster_clip_cursor final {
    const raster_cells* m_cells = nullptr;
    int m_x2 = 0, m_y0 = 0;
    bool m_eo = false;
    int m_row = -1;
    uint16_t m_i = raster_none;
    int32_t m_c = 0;   // running cover left of the next cell
    int m_next = 0;    // the next cell's x (x2 + 1 when there are none)

    void set_next() { m_next = m_i == raster_none ? m_x2 + 1 : m_cells->cell(m_i).x; }

   public:
    void band(const raster_cells& cells, int x2, int y0, bool even_odd) {
        m_cells = &cells;
        m_x2 = x2;
        m_y0 = y0;
        m_eo = even_odd;
        m_row = -1;
    }
    // The clip's alpha at pixel x of row y, and the last pixel (*end) it holds
    // for: a run between cells, or x alone at a cell.
    uint8_t at(int x, int y, int* end) {
        const int row = y - m_y0;
        if (row != m_row) {
            m_row = row;
            m_i = m_cells->head(row);
            m_c = 0;
            set_next();
        }
        for (;;) {
            if (x < m_next) {
                *end = m_next - 1;
                return m_c == 0 ? uint8_t(0) : raster_alpha(m_c, m_eo);
            }
            const raster_cell& cl = m_cells->cell(m_i);
            if (x == cl.x) {
                *end = x;
                const int32_t v = (m_c + cl.cover) * (2 * raster_one) - cl.area;
                return raster_alpha(v / (2 * raster_one), m_eo);
            }
            m_c += cl.cover;
            m_i = cl.next;
            set_next();
        }
    }
};

// Passes a renderer the drawn shape's coverage times the clip shape's.
template <typename Renderer>
class raster_clip_renderer final {
    static constexpr int k_run = 64;
    Renderer& m_inner;
    raster_clip_cursor m_cur;
    uint8_t m_buf[k_run];
    int m_bx = 0, m_by = 0, m_bn = 0;  // pending partial pixels

    gfx_result flush() {
        if (m_bn == 0) return gfx_result::success;
        const int n = m_bn;
        m_bn = 0;
        return m_inner.cover(m_bx, m_by, n, m_buf);
    }
    gfx_result push(int x, int y, uint8_t a) {
        if (m_bn != 0 && (x != m_bx + m_bn || y != m_by || m_bn == k_run)) {
            const gfx_result r = flush();
            if (r != gfx_result::success) return r;
        }
        if (m_bn == 0) {
            if (a == 0) return gfx_result::success;
            m_bx = x;
            m_by = y;
        }
        m_buf[m_bn++] = a;
        return gfx_result::success;
    }
    static uint8_t mul(uint8_t a, uint8_t b) { return b == 255 ? a : (a == 255 ? b : uint8_t(div255(uint32_t(a) * b))); }

   public:
    explicit raster_clip_renderer(Renderer& inner) : m_inner(inner) {}
    raster_clip_cursor& cursor() { return m_cur; }
    // call at the end of each band: the band's cells are about to be reused
    gfx_result finish() { return flush(); }
    gfx_result cover(int x, int y, int len, const uint8_t* cov) {
        int i = 0;
        while (i < len) {
            int end;
            const uint8_t ca = m_cur.at(x + i, y, &end);
            int last = end - x;
            if (last >= len) last = len - 1;
            if (ca == 0) {
                i = last + 1;
                continue;
            }
            for (; i <= last; ++i) {
                const gfx_result r = push(x + i, y, mul(cov[i], ca));
                if (r != gfx_result::success) return r;
            }
        }
        return gfx_result::success;
    }
    gfx_result solid(int x, int y, int len, uint8_t a) {
        int s = x;
        const int e = x + len - 1;
        while (s <= e) {
            int end;
            const uint8_t ca = m_cur.at(s, y, &end);
            if (end > e) end = e;
            const uint8_t v = mul(a, ca);
            if (v != 0) {
                if (end == s) {
                    // one pixel at a clip edge: batched with its neighbors
                    const gfx_result r = push(s, y, v);
                    if (r != gfx_result::success) return r;
                } else {
                    gfx_result r = flush();
                    if (r != gfx_result::success) return r;
                    r = m_inner.solid(s, y, end - s + 1, v);
                    if (r != gfx_result::success) return r;
                }
            }
            s = end + 1;
        }
        return gfx_result::success;
    }
};

// Splits bytes between the drawn shape's cells and the clip's in proportion
// to their estimates, each part at least one row and cell, 4-aligned.
// Returns the drawn shape's part. 32-bit math.
inline size_t raster_clip_split(size_t bytes, uint32_t est_d, uint32_t est_c) {
    while (est_d > 0xFFFFu || est_c > 0xFFFFu || est_d + est_c > 0xFFFFu) {
        est_d = (est_d >> 1) + 1;
        est_c = (est_c >> 1) + 1;
    }
    const uint32_t tot = est_d + est_c;
    const uint32_t b32 = uint32_t(bytes);  // compared as 32-bit: with a 16-bit size_t (AVR) the test is always true
    size_t d = b32 < 0x10000u ? size_t(b32 * est_d / tot) : (bytes / tot) * est_d;
    d &= ~size_t(3);
    const size_t lo = (raster_cells::bytes_for(1, 1) + 3u) & ~size_t(3);
    if (d < lo) d = lo;
    if (d > bytes - lo) d = (bytes - lo) & ~size_t(3);
    return d;
}

// raster_run with a clip shape: both shapes' cells per band and tile, in two
// parts of mem; the sweep's runs pass through raster_clip_renderer.
inline gfx_result raster_run_clipped_core(const raster_source_ref& source, fill_rule rule, uint32_t est_d, const raster_source_ref& clip_shape,
                                          fill_rule clip_rule, uint32_t est_c, const srect16& area, void* mem, size_t bytes,
                                          const raster_renderer_ref& renderer_in) {
    raster_renderer_ref renderer = renderer_in;
    const bool even_odd = rule == fill_rule::even_odd, clip_eo = clip_rule == fill_rule::even_odd;
    const size_t dbytes = raster_clip_split(bytes, est_d, est_c);
    void* const cmem = (uint8_t*)mem + dbytes;
    const size_t cbytes = bytes - dbytes;
    const int total_h = area.y2 - area.y1 + 1;
    const int full_w = area.x2 - area.x1 + 1;
    raster_cells cells, clip;
    raster_clip_renderer<raster_renderer_ref> rn(renderer);
    // the first band's height, planned as in raster_run, on the tighter part
    int h = total_h;
    {
        const uint32_t pd = (est_d / 2u) / uint32_t(total_h) + 1u, pc = (est_c / 2u) / uint32_t(total_h) + 1u;
        const uint32_t fd = uint32_t(dbytes) / (2u * uint32_t(sizeof(uint16_t)) + pd * uint32_t(sizeof(raster_cell)));
        const uint32_t fc = uint32_t(cbytes) / (2u * uint32_t(sizeof(uint16_t)) + pc * uint32_t(sizeof(raster_cell)));
        uint32_t fit = fd < fc ? fd : fc;
        if (raster_cells::bytes_for(total_h, est_d) <= dbytes && raster_cells::bytes_for(total_h, est_c) <= cbytes) fit = uint32_t(total_h);
        if (fit < 1) fit = 1;
        if (fit < uint32_t(h)) h = int(fit);
    }
    // one band (or tile): both shapes' cells, then the sweep through the clip
    auto pass = [&](int x1, int x2, int y, int hh, bool* fits) -> gfx_result {
        *fits = false;
        if (!cells.begin(mem, dbytes, x1, y, x2, hh) || !clip.begin(cmem, cbytes, x1, y, x2, hh)) return gfx_result::out_of_memory;
        {
            raster_sink_ref cs = make_raster_sink(cells);
            source.edges(cs);
        }
        if (!cells.end()) return gfx_result::success;
        {
            raster_sink_ref ks = make_raster_sink(clip);
            clip_shape.edges(ks);
        }
        if (!clip.end()) return gfx_result::success;
        *fits = true;
        rn.cursor().band(clip, x2, y, clip_eo);
        const gfx_result r = raster_sweep(cells, x1, x2, y, hh, even_odd, rn);
        if (r != gfx_result::success) return r;
        return rn.finish();
    };
    int y = area.y1;
    while (y <= area.y2) {
        if (h > area.y2 - y + 1) h = area.y2 - y + 1;
        bool fits;
        gfx_result r = pass(area.x1, area.x2, y, h, &fits);
        if (r != gfx_result::success && !(r == gfx_result::out_of_memory && h > 1)) return r;  // too tall for its heads: halved below
        if (fits) {
            y += h;
            if (cells.count() < cells.capacity() / 4u && clip.count() < clip.capacity() / 4u && h < 0x4000) h *= 2;
            continue;
        }
        if (h > 1) {
            h /= 2;
            continue;
        }
        int x = area.x1, w = full_w / 2;
        if (w < 1) w = 1;
        while (x <= area.x2) {
            int tx2 = x + w - 1;
            if (tx2 > area.x2) tx2 = area.x2;
            r = pass(x, tx2, y, 1, &fits);
            if (r != gfx_result::success) return r;
            if (!fits) {
                if (w == 1) return gfx_result::out_of_memory;  // can't happen: one pixel is one cell each
                w /= 2;
                continue;
            }
            x = tx2 + 1;
        }
        ++y;
        h = 1;
    }
    return gfx_result::success;
}

template <typename Source, typename Clip, typename Renderer>
gfx_result raster_run_clipped(const Source& source, fill_rule rule, uint32_t est_d, const Clip& clip_shape, fill_rule clip_rule, uint32_t est_c,
                              const srect16& area, void* mem, size_t bytes, Renderer& renderer) {
    return raster_run_clipped_core(make_raster_source(source), rule, est_d, make_raster_source(clip_shape), clip_rule, est_c, area, mem, bytes,
                                   make_raster_renderer(renderer));
}
template <typename Source>
uint32_t raster_estimate(const Source& source) {
    if constexpr (has_cells_estimate_v<Source>) {
        return source.cells_estimate();
    } else {
        raster_estimate_sink est;
        source.edges(est);
        return est.cells;
    }
}

// rasterize() with a clip shape: the area is also cropped to the clip
// shape's bounds, and the cache is asked for both shapes' cells
template <typename Source, typename Clip, typename Renderer>
gfx_result rasterize_clipped(const Source& source, fill_rule rule, const Clip& clip_shape, fill_rule clip_rule, const srect16& clip, draw_cache* cache,
                             Renderer& renderer) {
    srect16 area, cb;
    if (!source.bounds(&area) || !clip_shape.bounds(&cb)) return gfx_result::success;
    area = area.normalize();
    cb = cb.normalize();
    if (!area.intersects(clip) || !area.intersects(cb)) return gfx_result::success;
    area = area.crop(clip);
    if (!area.intersects(cb)) return gfx_result::success;
    area = area.crop(cb);
    const raster_source_ref sr = make_raster_source(source), cr = make_raster_source(clip_shape);
    const raster_renderer_ref rr = make_raster_renderer(renderer);
    const uint32_t est_d = sr.estimate(sr.src), est_c = cr.estimate(cr.src);
    if (est_d == 0 || est_c == 0) return gfx_result::success;
    const int total_h = area.y2 - area.y1 + 1;
    const uint32_t want_d = raster_cells::bytes_for(total_h, est_d > 0xFFFEu ? 0xFFFEu : est_d);
    const uint32_t want_c = raster_cells::bytes_for(total_h, est_c > 0xFFFEu ? 0xFFFEu : est_c);
    const uint32_t want = want_d > 0xFFFFFFFFu - want_c - 8u ? 0xFFFFFFFFu : want_d + want_c + 8u;
    const size_t min_bytes = 2u * ((raster_cells::bytes_for(1, 1) + 3u) & ~size_t(3));
    if (cache != nullptr) {
        size_t w = size_t(want);
        if constexpr (sizeof(size_t) < sizeof(uint32_t)) {
            if (want > 0xFFFFu) w = size_t(0xFFFFu);  // 16-bit size_t (AVR)
        }
        (void)cache->reserve(w);
        if (cache->size() >= min_bytes) {
            return raster_run_clipped_core(sr, rule, est_d, cr, clip_rule, est_c, area, cache->data(), cache->size(), rr);
        }
    }
    alignas(max_align) uint8_t stack[GFX_DRAW_CACHE_STACK_SIZE];
    return raster_run_clipped_core(sr, rule, est_d, cr, clip_rule, est_c, area, stack, sizeof(stack), rr);
}

// The edges of a closed polygon through a path's points (spoint16, RAM or
// PROGMEM). Points are pixel corners. Holds the path by reference, or by
// value (Own: the path view is copied, for clips that outlive the call that
// made them; the points themselves are never copied).
template <typename Path, bool Own = false>
class polygon_edges final {
    typename conditional<Own, Path, const Path&>::type m_path;

   public:
    explicit polygon_edges(const Path& path) : m_path(path) {}
    bool bounds(srect16* out) const {
        if (m_path.size() < 3) return false;
        const srect16 b = m_path.bounds();
        // corners: the shape reaches up to, not into, the pixel at x2 + 1
        *out = srect16(b.x1, b.y1, int16_t(b.x2 > b.x1 ? b.x2 - 1 : b.x1), int16_t(b.y2 > b.y1 ? b.y2 - 1 : b.y1));
        return b.x2 > b.x1 && b.y2 > b.y1;
    }
    template <typename Sink>
    void edges(Sink& sink) const {
        const size_t n = m_path.size();
        if (n < 3) return;
        spoint16 a = m_path[n - 1];
        for (size_t i = 0; i < n; ++i) {
            const spoint16 b = m_path[i];
            if (!sink.line(int32_t(a.x) * raster_one, int32_t(a.y) * raster_one, int32_t(b.x) * raster_one, int32_t(b.y) * raster_one)) return;
            a = b;
        }
    }
};

// Draws coverage runs in one solid color. Destinations that can be read are
// blended by coverage; write-only destinations get the pixels at least half
// covered, opaque.
template <typename Destination, typename PixelType>
class solid_span_renderer final {
    static constexpr bool readable = is_draw_source_v<Destination>;
    Destination& m_dst;
    solid_writer<Destination, PixelType> m_w;

   public:
    solid_span_renderer(Destination& dst, PixelType color, const srect16* clip) : m_dst(dst), m_w(dst, color, clip) {}
    bool visible() const { return m_w.visible(); }
    const srect16& clip() const { return m_w.clip(); }
    // len pixels from x, each at its own coverage
    gfx_result cover(int x, int y, int len, const uint8_t* cov) {
        if constexpr (readable) {
            return blend_row(m_dst, x, y, len, m_w.color(), cov, m_w.alpha());
        } else {
            int i = 0;
            while (i < len) {
                while (i < len && cov[i] < 128) ++i;
                const int s = i;
                while (i < len && cov[i] >= 128) ++i;
                if (i > s) {
                    const gfx_result r = m_w.hline(x + s, x + i - 1, y);
                    if (r != gfx_result::success) return r;
                }
            }
            return gfx_result::success;
        }
    }
    // len pixels from x, all at coverage a (1..255)
    gfx_result solid(int x, int y, int len, uint8_t a) {
        if (a == 255) return m_w.hline(x, x + len - 1, y);
        if constexpr (readable) {
            const uint8_t al = uint8_t(div255(uint32_t(a) * m_w.alpha()));
            if (al == 0) return gfx_result::success;
            return blend_row(m_dst, x, y, len, m_w.color(), nullptr, al);
        } else {
            return a >= 128 ? m_w.hline(x, x + len - 1, y) : gfx_result::success;
        }
    }
};

template <typename Destination, typename PixelType, typename Path>
gfx_result filled_polygon(Destination& destination, const Path& path, PixelType color, fill_rule rule, draw_cache* cache, const srect16* clip) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    solid_span_renderer<Destination, PixelType> rn(destination, color, clip);
    if (!rn.visible()) return gfx_result::success;
    const polygon_edges<Path> src(path);
    return rasterize(src, rule, rn.clip(), cache, rn);
}
}  // namespace helpers

/// A clip shape for the anti-aliased draws: draw only inside shape (any edge
/// source: a generator such as rounded_rectangle_edges, or a polygon), and
/// optionally inside a rectangle too. Coverage is the drawn shape's times the
/// clip shape's, anti-aliased (like SVG clip-path). Make one with
/// draw::clip_to(). The shape is held by value; a polygon's points are not
/// copied, so they must outlive the draw.
template <typename Shape>
struct shape_clip {
    /// The clip shape.
    Shape shape;
    /// How the clip shape's overlapping and self-intersecting areas are decided.
    fill_rule rule;
    /// An optional clipping rectangle as well (null: none).
    const srect16* rect;
};

namespace helpers {
// rasterizes source in color through a shape clip
template <typename Destination, typename Source, typename PixelType, typename Shape>
gfx_result rasterize_clipped(Destination& destination, const Source& source, PixelType color, fill_rule rule, draw_cache* cache, const shape_clip<Shape>& clip) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    solid_span_renderer<Destination, PixelType> rn(destination, color, clip.rect);
    if (!rn.visible()) return gfx_result::success;
    return rasterize_clipped(source, rule, clip.shape, clip.rule, rn.clip(), cache, rn);
}
}  // namespace helpers

namespace helpers {
// ---- transforms ----

// a matrix in the rasterizer's units: 16.16 linear terms and a 24.8
// translation. Points map in 32-bit (fx16_mul splits the products).
struct raster_xform final {
    int32_t a, b, c, d, e, f;
    explicit raster_xform(const matrix& m)
        : a(m.a.raw), b(m.b.raw), c(m.c.raw), d(m.d.raw), e(round_div_pow2(m.e.raw)), f(round_div_pow2(m.f.raw)) {}
    bool is_identity() const { return a == 65536 && b == 0 && c == 0 && d == 65536 && e == 0 && f == 0; }
    GFX_FORCE_INLINE void map(int32_t x, int32_t y, int32_t* ox, int32_t* oy) const {
        *ox = fx16_mul(a, x) + fx16_mul(c, y) + e;
        *oy = fx16_mul(b, x) + fx16_mul(d, y) + f;
    }
    // an upper bound on how much the transform stretches any vector, 16.16:
    // max(|a| + |b|, |c| + |d|), which bounds |dx'| + |dy'| by (|dx| + |dy|)
    uint32_t max_scale() const {
        const uint32_t sx = uint32_t(a < 0 ? -a : a) + uint32_t(b < 0 ? -b : b), sy = uint32_t(c < 0 ? -c : c) + uint32_t(d < 0 ? -d : d);
        return sx > sy ? sx : sy;
    }

   private:
    // a 16.16 pixel value in 24.8, rounded
    static int32_t round_div_pow2(int32_t v) { return (v + 128) >> 8; }
};
#ifndef GFX_NO_FLOATING_POINT
// a matrixr as it is: each point maps in float, straight to 24.8, so the
// float transform keeps its precision (a large viewBox scaled down a lot)
// and only the vertices pay for float math, never the pixels
struct raster_xformf final {
    float a, b, c, d, e, f;  // e, f in 24.8 units
    explicit raster_xformf(const matrixr& m) : a(m.a), b(m.b), c(m.c), d(m.d), e(m.e * float(raster_one)), f(m.f * float(raster_one)) {}
    bool is_identity() const { return a == 1 && b == 0 && c == 0 && d == 1 && e == 0 && f == 0; }
    GFX_FORCE_INLINE void map(int32_t x, int32_t y, int32_t* ox, int32_t* oy) const {
        const float fx = float(x), fy = float(y);
        *ox = to24_8(a * fx + c * fy + e);
        *oy = to24_8(b * fx + d * fy + f);
    }
    uint32_t max_scale() const {
        const float s1 = abs_(a) + abs_(b), s2 = abs_(c) + abs_(d), s = s1 > s2 ? s1 : s2;
        return s >= 32767.f ? 0x7FFFFFFFu : uint32_t(s * 65536.f + 0.5f);
    }

   private:
    static float abs_(float v) { return v < 0 ? -v : v; }
    // rounded, and clamped to what the rasterizer's 32-bit math takes
    // (|v| < 2^30: far outside any int16 pixel, but no overflow)
    static int32_t to24_8(float v) {
        if (v >= 1073741824.f) return 1073741824;
        if (v <= -1073741824.f) return -1073741824;
        return int32_t(v < 0 ? v - 0.5f : v + 0.5f);
    }
};
#endif
// the rasterizer's form of a transform: 16.16 for matrix, float for matrixr
GFX_FORCE_INLINE raster_xform make_raster_xform(const matrix& m) { return raster_xform(m); }
#ifndef GFX_NO_FLOATING_POINT
GFX_FORCE_INLINE raster_xformf make_raster_xform(const matrixr& m) { return raster_xformf(m); }
#endif

// true for an edge source with void scale_steps(uint32_t): a generator that
// picks its chord count, told how far a transform stretches it (16.16)
template <typename T, typename = void>
struct has_scale_steps {
    static constexpr bool value = false;
};
template <typename T>
struct has_scale_steps<T, void_t<decltype(declval_helper<T&>().scale_steps(uint32_t(0)))>> {
    static constexpr bool value = true;
};
}  // namespace helpers

/// An edge source drawn through a transform: the inner source's edges, each
/// mapped as the rasterizer asks for it (nothing stored). Make one with
/// draw::transform(). Holds the inner source by value (a polygon's points
/// are not copied, so they must outlive the draw).
template <typename Source, typename Xform>
class transformed_edges final {
    Source m_src;
    Xform m_x;

    template <typename Sink>
    struct mapper final {
        Sink& sink;
        const Xform& x;
        bool line(int32_t x0, int32_t y0, int32_t x1, int32_t y1) {
            int32_t a0, b0, a1, b1;
            x.map(x0, y0, &a0, &b0);
            x.map(x1, y1, &a1, &b1);
            return sink.line(a0, b0, a1, b1);
        }
    };

   public:
    /// Wraps src (a generator adds chords for how far x stretches it).
    transformed_edges(const Source& src, const Xform& x) : m_src(src), m_x(x) {
        if constexpr (helpers::has_scale_steps<Source>::value) m_src.scale_steps(m_x.max_scale());
    }
    /// The pixels the transformed bounds' corners span.
    bool bounds(srect16* out) const {
        srect16 b;
        if (!m_src.bounds(&b)) return false;
        b = b.normalize();
        const int32_t xs[2] = {int32_t(b.x1) * helpers::raster_one, (int32_t(b.x2) + 1) * helpers::raster_one};
        const int32_t ys[2] = {int32_t(b.y1) * helpers::raster_one, (int32_t(b.y2) + 1) * helpers::raster_one};
        int32_t x1 = 0, y1 = 0, x2 = 0, y2 = 0;
        for (int i = 0; i < 4; ++i) {
            int32_t x, y;
            m_x.map(xs[i & 1], ys[i >> 1], &x, &y);
            if (i == 0 || x < x1) x1 = x;
            if (i == 0 || x > x2) x2 = x;
            if (i == 0 || y < y1) y1 = y;
            if (i == 0 || y > y2) y2 = y;
        }
        auto px = [](int32_t v) -> int16_t {
            v = v >> helpers::raster_shift;  // floor
            return int16_t(v < -32768 ? -32768 : (v > 32767 ? 32767 : v));
        };
        // x2/y2 are corners: the last pixel is the one before, unless it's fractional
        *out = srect16(px(x1), px(y1), px(x2 - 1), px(y2 - 1));
        return true;
    }
    /// The source's estimate stretched by the transform, when it has one.
    template <typename S = Source, typename = helpers::enable_if_t<helpers::has_cells_estimate_v<S>>>
    uint32_t cells_estimate() const {
        const uint32_t est = m_src.cells_estimate(), s = m_x.max_scale();
        if (s <= 65536u) return est;
        const uint32_t whole = s >> 16, frac = s & 0xFFFFu;
        if (whole != 0 && est > 0xFFFFFFFFu / (whole + 1u)) return 0xFFFFFFFFu;
        // est * frac / 65536 in 32-bit: est split at bit 16
        return est * whole + (est >> 16) * frac + (((est & 0xFFFFu) * frac) >> 16) + 1u;
    }
    /// Calls sink.line() for each of the source's edges, transformed.
    template <typename Sink>
    void edges(Sink& sink) const {
        mapper<Sink> m{sink, m_x};
        m_src.edges(m);
    }
    /// The inner source.
    const Source& source() const { return m_src; }
};

namespace helpers {
// a user's edge source by reference, so draw::rasterize through a transform
// doesn't copy it
template <typename Source>
class transformed_source_ref final {
    const Source& m_s;

   public:
    explicit transformed_source_ref(const Source& s) : m_s(s) {}
    const Source& source() const { return m_s; }
    bool bounds(srect16* out) const { return m_s.bounds(out); }
    template <typename S = Source, typename = enable_if_t<has_cells_estimate_v<S>>>
    uint32_t cells_estimate() const {
        return m_s.cells_estimate();
    }
    template <typename Sink>
    void edges(Sink& sink) const {
        m_s.edges(sink);
    }
};

// the source a runtime identity draws: a user's source unwrapped, so that
// branch reuses the plain draw's instantiation instead of adding one
template <typename Source>
GFX_FORCE_INLINE const Source& raster_plain(const Source& s) {
    return s;
}
template <typename Source>
GFX_FORCE_INLINE const Source& raster_plain(const transformed_source_ref<Source>& s) {
    return s.source();
}

// draws a source through a transform (identity_matrix: none, at compile
// time; a matrix that is the identity: none, after one check). The transform
// moves the drawn shape only: a clip rect or clip shape stays in destination
// coordinates (place a clip shape with draw::transform()).
template <typename Destination, typename Source, typename PixelType, typename Transform>
gfx_result rasterize_xf(Destination& destination, const Source& source, PixelType color, fill_rule rule, const Transform& m, draw_cache* cache, const srect16* clip) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    solid_span_renderer<Destination, PixelType> rn(destination, color, clip);
    if (!rn.visible()) return gfx_result::success;
    const auto x = make_raster_xform(m);
    if (x.is_identity()) return rasterize(raster_plain(source), rule, rn.clip(), cache, rn);
    return rasterize(transformed_edges<Source, decltype(x)>(source, x), rule, rn.clip(), cache, rn);
}
template <typename Destination, typename Source, typename PixelType, typename Transform, typename Shape>
gfx_result rasterize_xf(Destination& destination, const Source& source, PixelType color, fill_rule rule, const Transform& m, draw_cache* cache,
                        const shape_clip<Shape>& clip) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    solid_span_renderer<Destination, PixelType> rn(destination, color, clip.rect);
    if (!rn.visible()) return gfx_result::success;
    const auto x = make_raster_xform(m);
    if (x.is_identity()) return rasterize_clipped(raster_plain(source), rule, clip.shape, clip.rule, rn.clip(), cache, rn);
    return rasterize_clipped(transformed_edges<Source, decltype(x)>(source, x), rule, clip.shape, clip.rule, rn.clip(), cache, rn);
}
}  // namespace helpers

namespace draw {
/// Rasterizes any edge source (see gfx_draw_raster.hpp) in one color,
/// anti-aliased. This is what the anti-aliased shapes are built on; use it
/// directly for shapes of your own.
/// @param destination the draw destination
/// @param source the edge source
/// @param color the color, in any pixel type
/// @param rule how overlapping and self-intersecting areas are decided
/// @param cache scratch memory (null: a GFX_DRAW_CACHE_STACK_SIZE stack buffer)
/// @param clip optional clipping rectangle
template <typename Destination, typename Source, typename PixelType>
gfx_result rasterize(Destination& destination, const Source& source, PixelType color, fill_rule rule = fill_rule::non_zero, draw_cache* cache = nullptr,
                     const srect16* clip = nullptr) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    helpers::solid_span_renderer<Destination, PixelType> rn(destination, color, clip);
    if (!rn.visible()) return gfx_result::success;
    return helpers::rasterize(source, rule, rn.clip(), cache, rn);
}

/// Fills the polygon through a path's points, anti-aliased. Points are pixel
/// corners: the square (0,0) (4,0) (4,4) (0,4) covers pixels 0 to 3 exactly,
/// the same pixels fast_filled_polygon fills.
/// @param destination the draw destination
/// @param path the points; the last connects back to the first
/// @param color the color, in any pixel type
/// @param rule how overlapping and self-intersecting areas are decided
/// @param cache scratch memory (null: a GFX_DRAW_CACHE_STACK_SIZE stack buffer)
/// @param clip optional clipping rectangle
template <typename Destination, typename PixelType>
gfx_result filled_polygon(Destination& destination, const_spath16 path, PixelType color, fill_rule rule = fill_rule::non_zero, draw_cache* cache = nullptr,
                          const srect16* clip = nullptr) {
    return helpers::filled_polygon(destination, path, color, rule, cache, clip);
}
#ifdef GFX_HAS_PROGMEM
/// The same, for a path over a PROGMEM array.
template <typename Destination, typename PixelType>
gfx_result filled_polygon(Destination& destination, progmem_spath16 path, PixelType color, fill_rule rule = fill_rule::non_zero, draw_cache* cache = nullptr,
                          const srect16* clip = nullptr) {
    return helpers::filled_polygon(destination, path, color, rule, cache, clip);
}
#endif

/// Makes a clip shape for the anti-aliased draws from any edge source.
/// @param shape the clip shape (an edge source such as ellipse_edges or
///   rounded_rectangle_edges); copied into the clip
/// @param rule how the clip shape's overlapping areas are decided
/// @param rect an optional clipping rectangle as well
template <typename Shape>
shape_clip<Shape> clip_to(const Shape& shape, fill_rule rule = fill_rule::non_zero, const srect16* rect = nullptr) {
    return shape_clip<Shape>{shape, rule, rect};
}
/// Makes a clip shape from the polygon through a path's points (pixel
/// corners, as filled_polygon). The points must outlive the draw.
inline shape_clip<helpers::polygon_edges<const_spath16, true>> clip_to(const_spath16 path, fill_rule rule = fill_rule::non_zero, const srect16* rect = nullptr) {
    return shape_clip<helpers::polygon_edges<const_spath16, true>>{helpers::polygon_edges<const_spath16, true>(path), rule, rect};
}
#ifdef GFX_HAS_PROGMEM
/// The same, for a path over a PROGMEM array.
inline shape_clip<helpers::polygon_edges<progmem_spath16, true>> clip_to(progmem_spath16 path, fill_rule rule = fill_rule::non_zero, const srect16* rect = nullptr) {
    return shape_clip<helpers::polygon_edges<progmem_spath16, true>>{helpers::polygon_edges<progmem_spath16, true>(path), rule, rect};
}
#endif

/// rasterize(), drawn only inside a clip shape (see clip_to()).
template <typename Destination, typename Source, typename PixelType, typename Shape>
gfx_result rasterize(Destination& destination, const Source& source, PixelType color, fill_rule rule, draw_cache* cache, const shape_clip<Shape>& clip) {
    return helpers::rasterize_clipped(destination, source, color, rule, cache, clip);
}
/// filled_polygon(), drawn only inside a clip shape (see clip_to()).
template <typename Destination, typename PixelType, typename Shape>
gfx_result filled_polygon(Destination& destination, const_spath16 path, PixelType color, fill_rule rule, draw_cache* cache, const shape_clip<Shape>& clip) {
    return helpers::rasterize_clipped(destination, helpers::polygon_edges<const_spath16>(path), color, rule, cache, clip);
}
#ifdef GFX_HAS_PROGMEM
/// The same, for a path over a PROGMEM array.
template <typename Destination, typename PixelType, typename Shape>
gfx_result filled_polygon(Destination& destination, progmem_spath16 path, PixelType color, fill_rule rule, draw_cache* cache, const shape_clip<Shape>& clip) {
    return helpers::rasterize_clipped(destination, helpers::polygon_edges<progmem_spath16>(path), color, rule, cache, clip);
}
#endif
/// Places an edge source through a transform: the returned edge source has
/// the shape's edges moved by m (mapped as the rasterizer asks; nothing
/// stored). Use it to position a clip shape with its own matrix, since a
/// draw's matrix moves only the drawn shape. Generators add chords for how
/// far m stretches them.
/// @param shape the edge source (copied in; a polygon's points are not)
/// @param m the transform: matrix::identity returns shape itself
template <typename Shape>
Shape transform(const Shape& shape, identity_matrix m) {
    (void)m;
    return shape;
}
/// The same, through a 16.16 matrix.
template <typename Shape>
transformed_edges<Shape, helpers::raster_xform> transform(const Shape& shape, const matrix& m) {
    return transformed_edges<Shape, helpers::raster_xform>(shape, helpers::raster_xform(m));
}
#ifndef GFX_NO_FLOATING_POINT
/// The same, through a float matrix (each vertex mapped in float).
template <typename Shape>
transformed_edges<Shape, helpers::raster_xformf> transform(const Shape& shape, const matrixr& m) {
    return transformed_edges<Shape, helpers::raster_xformf>(shape, helpers::raster_xformf(m));
}
#endif
/// The polygon through a path's points (pixel corners), as an edge source
/// through a transform (matrix::identity: the polygon as it is). The points
/// must outlive the draw.
inline helpers::polygon_edges<const_spath16, true> transform(const_spath16 path, identity_matrix m) {
    (void)m;
    return helpers::polygon_edges<const_spath16, true>(path);
}
/// The same, through a 16.16 matrix.
inline transformed_edges<helpers::polygon_edges<const_spath16, true>, helpers::raster_xform> transform(const_spath16 path, const matrix& m) {
    return transform(helpers::polygon_edges<const_spath16, true>(path), m);
}
#ifndef GFX_NO_FLOATING_POINT
/// The same, through a float matrix.
inline transformed_edges<helpers::polygon_edges<const_spath16, true>, helpers::raster_xformf> transform(const_spath16 path, const matrixr& m) {
    return transform(helpers::polygon_edges<const_spath16, true>(path), m);
}
#endif
#ifdef GFX_HAS_PROGMEM
/// The same, for a path over a PROGMEM array.
inline helpers::polygon_edges<progmem_spath16, true> transform(progmem_spath16 path, identity_matrix m) {
    (void)m;
    return helpers::polygon_edges<progmem_spath16, true>(path);
}
/// The same, through a 16.16 matrix.
inline transformed_edges<helpers::polygon_edges<progmem_spath16, true>, helpers::raster_xform> transform(progmem_spath16 path, const matrix& m) {
    return transform(helpers::polygon_edges<progmem_spath16, true>(path), m);
}
#ifndef GFX_NO_FLOATING_POINT
/// The same, through a float matrix.
inline transformed_edges<helpers::polygon_edges<progmem_spath16, true>, helpers::raster_xformf> transform(progmem_spath16 path, const matrixr& m) {
    return transform(helpers::polygon_edges<progmem_spath16, true>(path), m);
}
#endif
#endif

// Transformed overloads: the matrix comes after the color and fill rule,
// before the cache and clip. Pass matrix::identity to draw untransformed at
// no cost (it is its own type). The matrix moves the drawn shape only: a clip
// rect and a clip shape stay in destination coordinates (place a clip shape
// with transform()).

/// rasterize() through a transform.
/// @param m matrix::identity, a matrix or a matrixr
template <typename Destination, typename Source, typename PixelType, typename Transform>
helpers::enable_if_t<is_transform_v<Transform>, gfx_result> rasterize(Destination& destination, const Source& source, PixelType color, fill_rule rule, const Transform& m,
                                                           draw_cache* cache = nullptr, const srect16* clip = nullptr) {
    if constexpr (helpers::is_same<Transform, identity_matrix>::value) {
        (void)m;
        return rasterize(destination, source, color, rule, cache, clip);  // the untransformed draw, same code
    } else {
        if constexpr (helpers::has_scale_steps<Source>::value) {
            return helpers::rasterize_xf(destination, source, color, rule, m, cache, clip);  // copied, so its curves can be cut finer
        } else {
            return helpers::rasterize_xf(destination, helpers::transformed_source_ref<Source>(source), color, rule, m, cache, clip);
        }
    }
}
/// rasterize() through a transform, drawn only inside a clip shape.
template <typename Destination, typename Source, typename PixelType, typename Transform, typename Shape>
helpers::enable_if_t<is_transform_v<Transform>, gfx_result> rasterize(Destination& destination, const Source& source, PixelType color, fill_rule rule, const Transform& m,
                                                           draw_cache* cache, const shape_clip<Shape>& clip) {
    if constexpr (helpers::is_same<Transform, identity_matrix>::value) {
        (void)m;
        return rasterize(destination, source, color, rule, cache, clip);  // the untransformed draw, same code
    } else {
        if constexpr (helpers::has_scale_steps<Source>::value) {
            return helpers::rasterize_xf(destination, source, color, rule, m, cache, clip);  // copied, so its curves can be cut finer
        } else {
            return helpers::rasterize_xf(destination, helpers::transformed_source_ref<Source>(source), color, rule, m, cache, clip);
        }
    }
}
/// filled_polygon() through a transform.
template <typename Destination, typename PixelType, typename Transform>
helpers::enable_if_t<is_transform_v<Transform>, gfx_result> filled_polygon(Destination& destination, const_spath16 path, PixelType color, fill_rule rule, const Transform& m,
                                                                draw_cache* cache = nullptr, const srect16* clip = nullptr) {
    if constexpr (helpers::is_same<Transform, identity_matrix>::value) {
        (void)m;
        return filled_polygon(destination, path, color, rule, cache, clip);  // the untransformed draw, same code
    } else {
        return helpers::rasterize_xf(destination, helpers::polygon_edges<const_spath16>(path), color, rule, m, cache, clip);
    }
}
/// filled_polygon() through a transform, drawn only inside a clip shape.
template <typename Destination, typename PixelType, typename Transform, typename Shape>
helpers::enable_if_t<is_transform_v<Transform>, gfx_result> filled_polygon(Destination& destination, const_spath16 path, PixelType color, fill_rule rule, const Transform& m,
                                                                draw_cache* cache, const shape_clip<Shape>& clip) {
    if constexpr (helpers::is_same<Transform, identity_matrix>::value) {
        (void)m;
        return filled_polygon(destination, path, color, rule, cache, clip);  // the untransformed draw, same code
    } else {
        return helpers::rasterize_xf(destination, helpers::polygon_edges<const_spath16>(path), color, rule, m, cache, clip);
    }
}
#ifdef GFX_HAS_PROGMEM
/// The same, for a path over a PROGMEM array.
template <typename Destination, typename PixelType, typename Transform>
helpers::enable_if_t<is_transform_v<Transform>, gfx_result> filled_polygon(Destination& destination, progmem_spath16 path, PixelType color, fill_rule rule, const Transform& m,
                                                                draw_cache* cache = nullptr, const srect16* clip = nullptr) {
    if constexpr (helpers::is_same<Transform, identity_matrix>::value) {
        (void)m;
        return filled_polygon(destination, path, color, rule, cache, clip);  // the untransformed draw, same code
    } else {
        return helpers::rasterize_xf(destination, helpers::polygon_edges<progmem_spath16>(path), color, rule, m, cache, clip);
    }
}
/// The same, for a path over a PROGMEM array, drawn only inside a clip shape.
template <typename Destination, typename PixelType, typename Transform, typename Shape>
helpers::enable_if_t<is_transform_v<Transform>, gfx_result> filled_polygon(Destination& destination, progmem_spath16 path, PixelType color, fill_rule rule, const Transform& m,
                                                                draw_cache* cache, const shape_clip<Shape>& clip) {
    if constexpr (helpers::is_same<Transform, identity_matrix>::value) {
        (void)m;
        return filled_polygon(destination, path, color, rule, cache, clip);  // the untransformed draw, same code
    } else {
        return helpers::rasterize_xf(destination, helpers::polygon_edges<progmem_spath16>(path), color, rule, m, cache, clip);
    }
}
#endif

}  // namespace draw
}  // namespace gfx
#endif

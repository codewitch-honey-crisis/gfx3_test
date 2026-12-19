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

// The cells of one band (rows y0..y0+h-1) and tile (columns x1..x2): a sorted
// singly linked list per row, in a caller-supplied block of memory. Edges
// outside the tile on the right are dropped; edges on the left only add their
// cover to the tile's first column, which is all those pixels need from them.
class raster_cells final {
    raster_cell* m_cells;
    uint16_t* m_heads;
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
        uint16_t* link = &m_heads[m_cur_y - m_y0];
        while (*link != raster_none && m_cells[*link].x < m_cur_x) link = &m_cells[*link].next;
        if (*link != raster_none && m_cells[*link].x == m_cur_x) {
            raster_cell& c = m_cells[*link];
            c.cover += m_cur_cover;
            c.area += m_cur_area;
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
        *link = m_count++;
    }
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

    // one row's piece of an edge: from (xa, fya) to (xb, fyb), fy in
    // subpixels from the row's top, 0 <= fya < fyb <= 256. dir is +1 for an
    // edge going down, -1 going up.
    void row(int32_t ey, int32_t xa, int32_t fya, int32_t xb, int32_t fyb, int32_t dir) {
        if (xa >= m_right && xb >= m_right) return;
        const int32_t dy = fyb - fya;
        if (xa <= m_left && xb <= m_left) {
            add(m_x1, ey, dy * dir, 0);
            return;
        }
        if (xa == xb) {
            // vertical, inside the tile
            const int32_t ex = xa >> raster_shift;
            const int32_t fx = xa - ex * raster_one;
            add(ex, ey, dy * dir, 2 * fx * dy * dir);
            return;
        }
        if (xa < xb) {
            const uint32_t adx = uint32_t(xb - xa);
            int32_t c = xa >> raster_shift;
            int32_t last = (xb - 1) >> raster_shift;
            if (c == last) {
                // one cell (can't cross the tile's edges: those are cell boundaries)
                const int32_t base = c * raster_one;
                add(c, ey, dy * dir, (xa - base + xb - base) * dy * dir);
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
                add(m_x1, ey, (y - fya) * dir, 0);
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
                add(c, ey, (y - fy) * dir, (fx + raster_one) * (y - fy) * dir);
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
                add(c, ey, (y - fy) * dir, (fx + raster_one) * (y - fy) * dir);
            } else {
                add(c, ey, (fyb - fy) * dir, (fx + xb - c * raster_one) * (fyb - fy) * dir);
            }
            return;
        }
        // moving left: cells from floor((xa - 1) / 256) down to floor(xb / 256)
        const uint32_t adx = uint32_t(xa - xb);
        int32_t c = (xa - 1) >> raster_shift;
        int32_t last = xb >> raster_shift;
        if (c == last) {
            const int32_t base = c * raster_one;
            add(c, ey, dy * dir, (xa - base + xb - base) * dy * dir);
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
            add(c, ey, (y - fy) * dir, fx * (y - fy) * dir);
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
            add(c, ey, (y - fy) * dir, fx * (y - fy) * dir);
            add(m_x1, ey, (fyb - y) * dir, 0);
        } else {
            add(c, ey, (fyb - fy) * dir, (fx + xb - c * raster_one) * (fyb - fy) * dir);
        }
    }

   public:
    // bytes the heads of h rows take (kept a multiple of 4 so the cells align)
    static size_t heads_size(int h) { return (size_t(h) * sizeof(uint16_t) + 3u) & ~size_t(3); }
    // bytes needed for h rows and n cells
    static uint32_t bytes_for(int32_t h, uint32_t n) { return uint32_t(heads_size(int(h))) + n * uint32_t(sizeof(raster_cell)); }

    // Starts a band in mem. false if mem can't hold the heads and one cell.
    bool begin(void* mem, size_t bytes, int x1, int y0, int x2, int h) {
        const size_t hs = heads_size(h);
        if (bytes < hs + sizeof(raster_cell)) return false;
        m_heads = (uint16_t*)mem;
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
        for (int i = 0; i < h; ++i) m_heads[i] = raster_none;
        return true;
    }
    // Ends the band. false if the cells overflowed.
    bool end() {
        if (m_cur && !m_overflow) flush();
        return !m_overflow;
    }
    uint16_t count() const { return m_count; }
    uint16_t capacity() const { return m_cap; }
    uint16_t head(int row) const { return m_heads[row]; }
    const raster_cell& cell(uint16_t i) const { return m_cells[i]; }

    // Adds an edge, in 24.8, in either direction. Returns false once the
    // cells have overflowed (the band will be redone smaller).
    bool line(int32_t x0, int32_t y0, int32_t x1, int32_t y1) {
        if (m_overflow) return false;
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
                add(m_x1, r, (b - a) * dir, 0);
            }
            return !m_overflow;
        }
        const int32_t dy = y1 - y0;
        if (first == ((y1 - 1) >> raster_shift)) {
            // one row
            row(first, x0, y0 - first * raster_one, x1, y1 - first * raster_one, dir);
            return !m_overflow;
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
            const uint32_t d = uint32_t(top - y0);
            if (d <= 0xFFFFu && adx <= 0xFFFFu) {
                const uint32_t n = adx * d;
                q = n / uint32_t(dy);
                rem = n % uint32_t(dy);
            } else {
                const uint64_t n = uint64_t(adx) * d;
                q = uint32_t(n / uint32_t(dy));
                rem = uint32_t(n % uint32_t(dy));
            }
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
                row(r, xa, ya - rt, x1, y1 - rt, dir);
                break;
            }
            const int32_t xb = x0 + sx * int32_t(q);
            row(r, xa, ya - rt, xb, raster_one, dir);
            if (r == final_row || m_overflow) break;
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
        return !m_overflow;
    }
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

// Emits one band's rows to a renderer: runs of whole pixels at one alpha
// (renderer.solid) and edge pixels with their own alpha (renderer.cover).
template <typename Renderer>
gfx_result raster_sweep(const raster_cells& cells, int x1, int x2, int y0, int h, bool even_odd, Renderer& renderer) {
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
            if (a != 255 && len <= 4) {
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
template <typename Source, typename Renderer>
gfx_result raster_run(const Source& source, const srect16& area, fill_rule rule, void* mem, size_t bytes, uint32_t est_cells, Renderer& renderer) {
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
            const uint32_t row_bytes = uint32_t(sizeof(uint16_t)) + per_row * uint32_t(sizeof(raster_cell));
            uint32_t fit = uint32_t(bytes) / row_bytes;
            if (fit < 1) fit = 1;
            if (fit < uint32_t(h)) h = int(fit);
        }
    }
    int y = area.y1;
    while (y <= area.y2) {
        if (h > area.y2 - y + 1) h = area.y2 - y + 1;
        // the whole width at once
        if (!cells.begin(mem, bytes, area.x1, y, area.x2, h)) return gfx_result::out_of_memory;
        source.edges(cells);
        if (cells.end()) {
            const gfx_result r = raster_sweep(cells, area.x1, area.x2, y, h, even_odd, renderer);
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
            source.edges(cells);
            if (!cells.end()) {
                if (w == 1) return gfx_result::out_of_memory;  // can't happen: one pixel is one cell
                w /= 2;
                continue;
            }
            const gfx_result r = raster_sweep(cells, x, tx2, y, 1, even_odd, renderer);
            if (r != gfx_result::success) return r;
            x = tx2 + 1;
        }
        ++y;
        h = 1;
    }
    return gfx_result::success;
}

// Rasterizes an edge source clipped to clip (pixels, inclusive), with the
// cells in cache, or on the stack when cache is null or too small.
template <typename Source, typename Renderer>
gfx_result rasterize(const Source& source, fill_rule rule, const srect16& clip, draw_cache* cache, Renderer& renderer) {
    srect16 area;
    if (!source.bounds(&area)) return gfx_result::success;
    area = area.normalize();
    if (!area.intersects(clip)) return gfx_result::success;
    area = area.crop(clip);
    raster_estimate_sink est;
    if constexpr (has_cells_estimate_v<Source>) {
        est.cells = source.cells_estimate();  // a generator that knows its size: no walk
    } else {
        source.edges(est);
    }
    if (est.cells == 0) return gfx_result::success;
    const int total_h = area.y2 - area.y1 + 1;
    // one band can't hold more than 65534 cells, so ask for no more than that
    const uint32_t want = raster_cells::bytes_for(total_h, est.cells > 0xFFFEu ? 0xFFFEu : est.cells);
    if (cache != nullptr) {
        size_t w = size_t(want);
        if constexpr (sizeof(size_t) < sizeof(uint32_t)) {
            if (want > uint32_t(size_t(-1))) w = size_t(-1);  // 16-bit size_t (AVR)
        }
        (void)cache->reserve(w);
        if (cache->size() >= raster_cells::bytes_for(1, 1)) {
            return raster_run(source, area, rule, cache->data(), cache->size(), est.cells, renderer);
        }
    }
    alignas(max_align) uint8_t stack[GFX_DRAW_CACHE_STACK_SIZE];
    return raster_run(source, area, rule, stack, sizeof(stack), est.cells, renderer);
}

// The edges of a closed polygon through a path's points (spoint16, RAM or
// PROGMEM). Points are pixel corners.
template <typename Path>
class polygon_edges final {
    const Path& m_path;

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
}  // namespace draw
}  // namespace gfx
#endif

// phase 2 / 4: draw_cache and the anti-aliased cell rasterizer
#include <gfx.hpp>
#include <stdlib.h>
#include <string.h>

#include "bmp_out.hpp"
#include "test_harness.hpp"

using namespace gfx;

namespace {
// an allocator that counts and can be told to fail
struct test_alloc {
    int live = 0, allocs = 0;
    bool fail = false;
    allocator a{do_alloc, nullptr, do_free, this};
    static void* do_alloc(void* s, size_t size, size_t) {
        test_alloc* t = (test_alloc*)s;
        if (t->fail) return nullptr;
        ++t->live;
        ++t->allocs;
        return malloc(size);
    }
    static void do_free(void* s, void* p, size_t) {
        --((test_alloc*)s)->live;
        free(p);
    }
};

using gray = gsc_pixel<8>;
const gray white(uint8_t(255));
constexpr int W = 128, H = 96;
using gbmp = static_bitmap<gray, W, H>;

const uint8_t* pixels(const gbmp& b) { return b.cbuffer().cdata; }
uint8_t at(const gbmp& b, int x, int y) { return pixels(b)[y * W + x]; }
long total(const gbmp& b) {
    long t = 0;
    for (int i = 0; i < W * H; ++i) t += pixels(b)[i];
    return t;
}
// twice the polygon's area (shoelace), absolute
long area2(const spoint16* p, int n) {
    long a = 0;
    for (int i = 0; i < n; ++i) {
        const spoint16 u = p[i], v = p[(i + 1) % n];
        a += long(u.x) * v.y - long(v.x) * u.y;
    }
    return a < 0 ? -a : a;
}
void save(const char* name, const gbmp& b) {
    (void)test::write_bmp(name, W, H, [&](int x, int y) {
        const uint32_t v = at(b, x, y);
        return 0xFF000000u | (v << 16) | (v << 8) | v;
    });
}
// a regular-ish polygon approximating a circle
int circle_points(spoint16* out, int n, int cx, int cy, int r) {
    for (int i = 0; i < n; ++i) {
        const int deg = i * 360 / n;
        out[i] = spoint16(int16_t(cx + r * math::cos_deg(deg) / 32767), int16_t(cy + r * math::sin_deg(deg) / 32767));
    }
    return n;
}

// two square contours, the inner one wound in the given direction
struct two_squares {
    bool inner_same_way;
    bool bounds(srect16* out) const {
        *out = srect16(10, 10, 69, 69);
        return true;
    }
    template <typename Sink>
    void edges(Sink& s) const {
        auto quad = [&](int x1, int y1, int x2, int y2, bool cw) {
            const int32_t o = helpers::raster_one;
            const int32_t xs[4] = {x1, x2, x2, x1}, ys[4] = {y1, y1, y2, y2};
            for (int i = 0; i < 4; ++i) {
                const int a = cw ? i : 3 - i, b = cw ? (i + 1) % 4 : (6 - i) % 4;
                if (!s.line(xs[a] * o, ys[a] * o, xs[b] * o, ys[b] * o)) return;
            }
        };
        quad(10, 10, 70, 70, true);
        quad(30, 30, 50, 50, inner_same_way);
    }
};
}  // namespace

TEST(draw_cache_fixed) {
    alignas(16) uint8_t buf[300];
    draw_cache c(buf + 1, 299);  // misaligned on purpose
    CHECK(c.data() != nullptr && (uintptr_t(c.data()) % max_align) == 0);
    CHECK(c.size() >= 299 - max_align && c.size() <= 299);
    CHECK(!c.can_grow());
    CHECK(c.reserve(100));
    CHECK(!c.reserve(5000));
    CHECK_EQ(c.high_water(), size_t(5000));
    static_draw_cache<256> s;
    CHECK_EQ(s.size(), size_t(256));
    CHECK((uintptr_t(s.data()) % max_align) == 0);
    draw_cache& base = s;
    CHECK(!base.reserve(257) && base.reserve(256));
}

TEST(draw_cache_allocator) {
    test_alloc t;
    {
        draw_cache c(t.a);
        CHECK(c.data() == nullptr && c.size() == 0 && c.can_grow());
        CHECK(c.reserve(1000));
        CHECK_EQ(t.live, 1);
        CHECK(c.reserve(500));  // already big enough: no new block
        CHECK_EQ(t.allocs, 1);
        CHECK(c.reserve(4000));
        CHECK_EQ(t.live, 1);
        CHECK_EQ(c.size(), size_t(4000));
        t.fail = true;
        CHECK(!c.reserve(8000));  // the old block was freed first, so nothing is left
        CHECK_EQ(c.size(), size_t(0));
        t.fail = false;
        c.release();
        CHECK_EQ(t.live, 0);
        CHECK_EQ(c.high_water(), size_t(8000));
    }
    {
        draw_cache c(t.a, 0, 2048);  // capped
        CHECK(!c.reserve(4096));
        CHECK_EQ(c.size(), size_t(2048));
        CHECK(!c.can_grow());
    }
    CHECK_EQ(t.live, 0);
    {
        // a buffer first, then the allocator
        uint8_t buf[512];
        draw_cache c(buf, sizeof(buf), t.a);
        CHECK(c.reserve(256));
        CHECK_EQ(t.allocs, 3);  // no allocation for something that fits
        CHECK(c.reserve(2000));
        CHECK_EQ(t.live, 1);
        t.fail = true;
        CHECK(!c.reserve(9000));
        CHECK(c.data() != nullptr && c.size() >= 512 - max_align);  // back on the buffer
        t.fail = false;
    }
    CHECK_EQ(t.live, 0);
}

TEST(raster_square_matches_fast) {
    // integer corners: an axis-aligned AA square is exactly fast_filled_polygon's pixels, all full
    spoint16 sq[] = {{5, 7}, {45, 7}, {45, 30}, {5, 30}};
    gbmp a, f;
    a.fill(gray(0));
    f.fill(gray(0));
    CHECK(draw::filled_polygon(a, const_spath16(sq), white) == gfx_result::success);
    CHECK(draw::fast_filled_polygon(f, const_spath16(sq), white) == gfx_result::success);
    CHECK(memcmp(pixels(a), pixels(f), gbmp::buffer_size) == 0);
    CHECK_EQ(total(a), 40L * 23 * 255);
    // the reverse winding draws the same
    spoint16 rq[] = {{5, 7}, {5, 30}, {45, 30}, {45, 7}};
    gbmp r;
    r.fill(gray(0));
    CHECK(draw::filled_polygon(r, const_spath16(rq), white) == gfx_result::success);
    CHECK(memcmp(pixels(a), pixels(r), gbmp::buffer_size) == 0);
}

TEST(raster_coverage_is_area) {
    // the sum of coverage is the polygon's area, within rounding at the edges
    spoint16 tri[] = {{3, 4}, {120, 20}, {40, 90}};
    spoint16 thin[] = {{2, 50}, {125, 53}, {124, 54}};
    spoint16 circ[48];
    circle_points(circ, 48, 64, 48, 40);
    struct shape {
        const spoint16* p;
        int n;
    } shapes[] = {{tri, 3}, {thin, 3}, {circ, 48}};
    for (const shape& s : shapes) {
        gbmp b;
        b.fill(gray(0));
        CHECK(draw::filled_polygon(b, const_spath16(size_t(s.n), s.p), white) == gfx_result::success);
        const long want = area2(s.p, s.n) * 255 / 2;
        long perim = 0;
        for (int i = 0; i < s.n; ++i) {
            const spoint16 u = s.p[i], v = s.p[(i + 1) % s.n];
            perim += labs(long(u.x) - v.x) + labs(long(u.y) - v.y) + 1;
        }
        const long got = total(b);
        CHECK(labs(got - want) <= perim + 255);
    }
    // a right triangle's hypotenuse pixels: each is its exact area fraction
    spoint16 rt[] = {{0, 0}, {64, 0}, {0, 64}};
    gbmp b;
    b.fill(gray(0));
    CHECK(draw::filled_polygon(b, const_spath16(rt), white) == gfx_result::success);
    bool diag = true;
    for (int i = 0; i < 64; ++i) {
        diag &= at(b, 63 - i, i) >= 127 && at(b, 63 - i, i) <= 128;  // half covered
        if (i < 63) diag &= at(b, 62 - i, i) == 255;
        diag &= at(b, 64 - i, i) == 0;
    }
    CHECK(diag);
    save("raster_triangle.bmp", b);
}

TEST(raster_fill_rules_and_holes) {
    spoint16 star[] = {{64, 4}, {90, 90}, {20, 36}, {108, 36}, {38, 90}};
    gbmp nz, eo;
    nz.fill(gray(0));
    eo.fill(gray(0));
    CHECK(draw::filled_polygon(nz, const_spath16(star), white, fill_rule::non_zero) == gfx_result::success);
    CHECK(draw::filled_polygon(eo, const_spath16(star), white, fill_rule::even_odd) == gfx_result::success);
    CHECK_EQ(at(nz, 64, 50), 255);
    CHECK_EQ(at(eo, 64, 50), 0);
    CHECK_EQ(at(nz, 64, 20), 255);
    CHECK_EQ(at(eo, 64, 20), 255);
    save("raster_star_nonzero.bmp", nz);
    save("raster_star_evenodd.bmp", eo);
    // holes: opposite winding is a hole under both rules; same winding only under even-odd
    for (int same = 0; same < 2; ++same) {
        for (int rule = 0; rule < 2; ++rule) {
            gbmp b;
            b.fill(gray(0));
            CHECK(draw::rasterize(b, two_squares{same != 0}, white, rule ? fill_rule::even_odd : fill_rule::non_zero) == gfx_result::success);
            const bool hole = !same || rule;
            CHECK_EQ(at(b, 40, 40), hole ? 0 : 255);
            CHECK_EQ(at(b, 20, 20), 255);
            CHECK_EQ(at(b, 70, 40), 0);
            CHECK_EQ(total(b), (hole ? 3600L - 400 : 3600L) * 255);
        }
    }
}

TEST(raster_identical_with_any_cache) {
    // banded and tiled renders write the same pixels as one big pass
    spoint16 star[] = {{64, 4}, {90, 90}, {20, 36}, {108, 36}, {38, 90}};
    spoint16 sliver[] = {{1, 40}, {127, 44}, {126, 45}, {3, 47}, {120, 60}, {2, 41}};
    spoint16 circ[64];
    circle_points(circ, 64, 60, 50, 45);
    spoint16 off[] = {{-30, -20}, {100, 10}, {150, 120}, {20, 70}};  // off every edge
    struct shape {
        const spoint16* p;
        int n;
    } shapes[] = {{star, 5}, {sliver, 6}, {circ, 64}, {off, 4}};
    test_alloc t;
    for (const shape& s : shapes) {
        for (int rule = 0; rule < 2; ++rule) {
            const fill_rule fr = rule ? fill_rule::even_odd : fill_rule::non_zero;
            const const_spath16 path(size_t(s.n), s.p);
            draw_cache big(t.a);
            gbmp ref;
            ref.fill(gray(0));
            CHECK(draw::filled_polygon(ref, path, white, fr, &big) == gfx_result::success);
            CHECK(big.high_water() > 0);
            const size_t sizes[] = {16, 40, 64, 100, 200, 512, 1500};
            for (size_t sz : sizes) {
                alignas(16) uint8_t mem[1500];
                draw_cache c(mem, sz);
                gbmp b;
                b.fill(gray(0));
                CHECK(draw::filled_polygon(b, path, white, fr, &c) == gfx_result::success);
                const bool same = memcmp(pixels(b), pixels(ref), gbmp::buffer_size) == 0;
                CHECK(same);
                if (!same) printf("         cache %u bytes differs\n", unsigned(sz));
            }
            gbmp st;  // no cache: the stack buffer
            st.fill(gray(0));
            CHECK(draw::filled_polygon(st, path, white, fr) == gfx_result::success);
            CHECK(memcmp(pixels(st), pixels(ref), gbmp::buffer_size) == 0);
            // clipped: the same pixels inside the clip, nothing outside
            const srect16 k(17, 9, 83, 61);
            gbmp kb;
            kb.fill(gray(0));
            CHECK(draw::filled_polygon(kb, path, white, fr, nullptr, &k) == gfx_result::success);
            bool clip_ok = true;
            for (int y = 0; y < H; ++y)
                for (int x = 0; x < W; ++x) clip_ok &= at(kb, x, y) == (k.intersects(spoint16(int16_t(x), int16_t(y))) ? at(ref, x, y) : 0);
            CHECK(clip_ok);
        }
    }
    CHECK_EQ(t.live, 0);
    // a cache too small to be used at all falls back to the stack
    uint8_t tiny[8];
    draw_cache c(tiny, sizeof(tiny));
    gbmp b, ref;
    b.fill(gray(0));
    ref.fill(gray(0));
    CHECK(draw::filled_polygon(b, const_spath16(star), white, fill_rule::non_zero, &c) == gfx_result::success);
    CHECK(draw::filled_polygon(ref, const_spath16(star), white) == gfx_result::success);
    CHECK(memcmp(pixels(b), pixels(ref), gbmp::buffer_size) == 0);
}

TEST(raster_offscreen_matches_shifted) {
    // drawn partly off the top-left, the visible part matches the same shape
    // drawn fully on a bitmap, shifted: left clipping and band jumps are exact
    spoint16 circ[40], moved[40];
    circle_points(circ, 40, 50, 45, 40);
    for (int i = 0; i < 40; ++i) moved[i] = spoint16(int16_t(circ[i].x - 37), int16_t(circ[i].y - 29));
    gbmp full, part;
    full.fill(gray(0));
    part.fill(gray(0));
    CHECK(draw::filled_polygon(full, const_spath16(circ), white) == gfx_result::success);
    alignas(16) uint8_t mem[96];
    draw_cache c(mem, sizeof(mem));
    CHECK(draw::filled_polygon(part, const_spath16(moved), white, fill_rule::non_zero, &c) == gfx_result::success);
    bool same = true;
    for (int y = 0; y + 29 < H; ++y)
        for (int x = 0; x + 37 < W; ++x) same &= at(part, x, y) == at(full, x + 37, y + 29);
    CHECK(same);
}

TEST(raster_rgb565_and_alpha) {
    // a translucent fill over a background blends once per pixel, whatever the cache
    using P = rgb_pixel<16>;
    static_bitmap<P, 64, 48> a, b;
    a.fill(color<P>::white);
    b.fill(color<P>::white);
    spoint16 star[] = {{32, 2}, {45, 44}, {10, 17}, {54, 17}, {19, 44}};
    const rgba_pixel<32> ink(255, 0, 0, 128);
    CHECK(draw::filled_polygon(a, const_spath16(star), ink) == gfx_result::success);
    static_draw_cache<64> c;
    CHECK(draw::filled_polygon(b, const_spath16(star), ink, fill_rule::non_zero, &c) == gfx_result::success);
    CHECK(memcmp(a.cbuffer().cdata, b.cbuffer().cdata, a.cbuffer().length) == 0);
    // the center is blended (pinkish), the outside untouched
    const P mid = a.point(point16(32, 25));
    CHECK(mid.channel<0>() == 31 && mid.channel<1>() > 20 && mid.channel<1>() < 44);
    CHECK(a.point(point16(1, 1)) == color<P>::white);
}

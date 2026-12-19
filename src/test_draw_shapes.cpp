// phase 4: the shape generators (ellipse, pie wedge, rounded rectangle) on the
// cell rasterizer
#include <gfx.hpp>
#include <stdio.h>
#include <string.h>

#include "bmp_out.hpp"
#include "test_harness.hpp"

using namespace gfx;

namespace {
using gray = gsc_pixel<8>;
const gray white(uint8_t(255));
const gray black(uint8_t(0));
constexpr int W = 128, H = 96;
using gbmp = static_bitmap<gray, W, H>;

const uint8_t* px(const gbmp& b) { return b.cbuffer().cdata; }
uint8_t at(const gbmp& b, int x, int y) { return px(b)[y * W + x]; }
long total(const gbmp& b) {
    long t = 0;
    for (int i = 0; i < W * H; ++i) t += px(b)[i];
    return t;
}
void clear(gbmp& b) { b.fill(b.bounds(), black); }
bool same(const gbmp& a, const gbmp& b) { return memcmp(px(a), px(b), size_t(W * H)) == 0; }
void save(const char* name, const gbmp& b) {
    (void)test::write_bmp(name, W, H, [&](int x, int y) {
        const uint32_t v = at(b, x, y);
        return 0xFF000000u | (v << 16) | (v << 8) | v;
    });
}
struct rng {
    uint32_t s;
    int next(int lo, int hi) {
        s = s * 1103515245u + 12345u;
        return lo + int((s >> 8) % uint32_t(hi - lo + 1));
    }
};
// pi * 1e6, for areas without floats
constexpr long k_pi_e6 = 3141593;
}  // namespace

TEST(shape_ellipse_area_and_fast_pixels) {
    // coverage sums to the ellipse's area (within the chords' shortfall), and
    // the pixels at least half covered are fast_filled_ellipse's, give or
    // take a few on the boundary
    const srect16 boxes[] = {srect16(10, 10, 109, 79), srect16(5, 5, 20, 20), srect16(40, 30, 46, 34), srect16(0, 0, 127, 95), srect16(60, 10, 61, 90)};
    for (const srect16& r : boxes) {
        gbmp a, f;
        clear(a);
        clear(f);
        CHECK(draw::filled_ellipse(a, r, white) == gfx_result::success);
        CHECK(draw::fast_filled_ellipse(f, r, white) == gfx_result::success);
        const long w = r.x2 - r.x1 + 1, h = r.y2 - r.y1 + 1;
        const long exact = long(int64_t(k_pi_e6) * w * h * 255 / 4 / 1000000);  // area * 255 (64-bit: long is 32 on -m32)
        const long got = total(a);
        // chords cut a little off (at most 1/8 px times the perimeter), rounding adds a little
        const long perim = 2 * (w + h);
        if (!(got <= exact + perim * 4 && got >= exact - perim * 40)) printf("    ellipse %ldx%ld: coverage %ld, area %ld\n", w, h, got, exact);
        CHECK(got <= exact + perim * 4 && got >= exact - perim * 40);
        // (thin shapes cover under half of most pixels, so this only holds from 4 px up)
        const bool thick = w >= 4 && h >= 4;
        long diff = 0;
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) diff += ((at(a, x, y) >= 128) != (at(f, x, y) != 0));
        }
        if (thick && diff > perim / 8 + 2) printf("    ellipse %ldx%ld: %ld pixels differ from fast\n", w, h, diff);
        CHECK(!thick || diff <= perim / 8 + 2);
        // nothing outside the box
        bool inside = true;
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                if (at(a, x, y) && (x < r.x1 || x > r.x2 || y < r.y1 || y > r.y2)) inside = false;
            }
        }
        CHECK(inside);
    }
    gbmp a;
    clear(a);
    (void)draw::filled_ellipse(a, srect16(10, 10, 109, 79), white);
    save("aa_filled_ellipse.bmp", a);
}

TEST(shape_ellipse_symmetric) {
    // the quarters are mirrored, so the coverage is too
    const srect16 r(14, 9, 113, 86);
    gbmp a;
    clear(a);
    (void)draw::filled_ellipse(a, r, white);
    bool ok = true;
    for (int y = r.y1; y <= r.y2; ++y) {
        for (int x = r.x1; x <= r.x2; ++x) {
            const int mx = r.x1 + r.x2 - x, my = r.y1 + r.y2 - y;
            const int d1 = int(at(a, x, y)) - int(at(a, mx, y)), d2 = int(at(a, x, y)) - int(at(a, x, my));
            if (d1 > 1 || d1 < -1 || d2 > 1 || d2 < -1) ok = false;
        }
    }
    CHECK(ok);
}

TEST(shape_identical_with_any_cache) {
    // banding and tiling don't change a pixel, for each generator
    static uint8_t big[64 * 1024];
    const size_t sizes[] = {16, 40, 64, 200, 512, 2048, sizeof(big)};
    for (int shape = 0; shape < 4; ++shape) {
        auto draw = [&](gbmp& b, draw_cache* c, const srect16* clip) {
            switch (shape) {
                case 0: return draw::filled_ellipse(b, srect16(3, 4, 120, 90), white, c, clip);
                case 1: return draw::filled_arc(b, srect16(3, 4, 120, 90), 20, 290, white, c, clip);
                case 2: return draw::filled_rounded_rectangle(b, srect16(6, 5, 117, 88), ssize16(30, 18), white, c, clip);
                default: return draw::filled_arc(b, srect16(-40, -30, 150, 120), -35, 10, white, c, clip);
            }
        };
        gbmp ref;
        clear(ref);
        draw_cache all(big, sizeof(big));
        CHECK(draw(ref, &all, nullptr) == gfx_result::success);
        CHECK(total(ref) > 0);
        bool ok = true;
        for (size_t s : sizes) {
            gbmp b;
            clear(b);
            draw_cache c(big, s);
            CHECK(draw(b, &c, nullptr) == gfx_result::success);
            ok &= same(b, ref);
        }
        gbmp st;
        clear(st);
        CHECK(draw(st, nullptr, nullptr) == gfx_result::success);
        ok &= same(st, ref);
        if (!ok) printf("    shape %d differs with a small cache\n", shape);
        CHECK(ok);
        // clipped matches unclipped inside the clip, and is empty outside
        const srect16 clip(20, 15, 70, 60);
        gbmp k;
        clear(k);
        draw_cache c64(big, 64);
        CHECK(draw(k, &c64, &clip) == gfx_result::success);
        bool kok = true;
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                const bool in = x >= clip.x1 && x <= clip.x2 && y >= clip.y1 && y <= clip.y2;
                kok &= at(k, x, y) == (in ? at(ref, x, y) : 0);
            }
        }
        CHECK(kok);
    }
}

TEST(shape_degenerate_forms_match) {
    // a rounded rectangle with radii of half its size is the ellipse, with
    // radius 0 the plain rectangle; a 360 degree wedge is the ellipse
    const srect16 r(7, 6, 100, 71);
    gbmp e, rr, re, a360, a720, rect, ff;
    clear(e);
    clear(rr);
    clear(re);
    clear(a360);
    clear(a720);
    clear(rect);
    clear(ff);
    (void)draw::filled_ellipse(e, r, white);
    (void)draw::filled_rounded_rectangle(rr, r, ssize16(1000, 1000), white);
    (void)draw::filled_arc(a360, r, 0, 360, white);
    (void)draw::filled_arc(a720, r, 45, 500, white);
    (void)draw::filled_rounded_rectangle(rect, r, int16_t(0), white);
    (void)draw::fast_filled_rectangle(ff, r, white);
    CHECK(same(rr, e));
    CHECK(same(a360, e));
    CHECK(same(a720, e));
    CHECK(same(rect, ff));
    gbmp none;
    clear(none);
    CHECK(draw::filled_arc(none, r, 90, 90, white) == gfx_result::success);
    CHECK(draw::filled_arc(none, r, 90, 10, white) == gfx_result::success);
    CHECK_EQ(total(none), 0L);
    (void)draw::filled_rounded_rectangle(re, srect16(10, 10, 109, 79), ssize16(20, 12), white);
    save("aa_filled_rounded_rectangle.bmp", re);
}

TEST(shape_wedges_tile_the_ellipse) {
    // wedges that split 360 degrees share their edges exactly, so their
    // coverages add up to the ellipse's (each draw rounds once per pixel)
    rng g{4242};
    for (int t = 0; t < 40; ++t) {
        const int w = g.next(3, 120), h = g.next(3, 90);
        const int x = g.next(-10, W - 10), y = g.next(-10, H - 10);
        const srect16 r(int16_t(x), int16_t(y), int16_t(x + w - 1), int16_t(y + h - 1));
        int cuts[5];
        const int n = g.next(2, 5);
        int a = g.next(-360, 360);
        for (int i = 0; i < n; ++i) {
            cuts[i] = a;
            a += g.next(1, (360 - (a - cuts[0])) / (n - i));  // leaves room for the rest
        }
        static long sum[W * H];
        for (long& v : sum) v = 0;
        for (int i = 0; i < n; ++i) {
            const int s = cuts[i], e = i + 1 < n ? cuts[i + 1] : cuts[0] + 360;
            gbmp b;
            clear(b);
            CHECK(draw::filled_arc(b, r, int16_t(s), int16_t(e), white) == gfx_result::success);
            for (int k = 0; k < W * H; ++k) sum[k] += px(b)[k];
        }
        gbmp e;
        clear(e);
        (void)draw::filled_ellipse(e, r, white);
        bool ok = true;
        long worst_in = 0, worst_edge = 0;
        for (int k = 0; k < W * H; ++k) {
            const long d = sum[k] - long(px(e)[k]);
            const long ad = d < 0 ? -d : d;
            if (px(e)[k] == 255) {
                if (ad > worst_in) worst_in = ad;
            } else if (ad > worst_edge) {
                worst_edge = ad;
            }
        }
        ok = worst_in <= n;
        if (!ok) printf("    wedges %dx%d at %d,%d (%d cuts): interior off by %ld, edge by %ld\n", w, h, x, y, n, worst_in, worst_edge);
        CHECK(ok);
    }
}

TEST(shape_wedge_inside_its_sector) {
    // a wedge's pixels lie in the fast_filled_arc sector, plus a pixel of anti-aliasing
    rng g{777};
    for (int t = 0; t < 60; ++t) {
        const int w = g.next(10, 120), h = g.next(10, 90);
        const srect16 r(int16_t(g.next(0, 10)), int16_t(g.next(0, 6)), int16_t(0), int16_t(0));
        const srect16 box(r.x1, r.y1, int16_t(r.x1 + w - 1 < W - 1 ? r.x1 + w - 1 : W - 1), int16_t(r.y1 + h - 1 < H - 1 ? r.y1 + h - 1 : H - 1));
        const int s = g.next(-180, 360), sw = g.next(5, 300);
        gbmp a, f;
        clear(a);
        clear(f);
        (void)draw::filled_arc(a, box, int16_t(s), int16_t(s + sw), white);
        (void)draw::fast_filled_arc(f, box, int16_t(s), int16_t(s + sw), white);
        bool ok = true;
        long full_missing = 0;
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                if (at(a, x, y) == 0) continue;
                // the tip: the pixels touching the exact center are partly
                // covered, but fast_filled_arc gives the center pixel to 0 degrees
                const int cx2 = box.x1 + box.x2 + 1, cy2 = box.y1 + box.y2 + 1;  // twice the center (corners)
                if (2 * x + 1 >= cx2 - 3 && 2 * x + 1 <= cx2 + 3 && 2 * y + 1 >= cy2 - 3 && 2 * y + 1 <= cy2 + 3) continue;
                // some fast pixel within one step
                bool near = false;
                for (int dy = -1; dy <= 1 && !near; ++dy) {
                    for (int dx = -1; dx <= 1 && !near; ++dx) {
                        const int xx = x + dx, yy = y + dy;
                        if (xx >= 0 && yy >= 0 && xx < W && yy < H && at(f, xx, yy)) near = true;
                    }
                }
                // slivers narrower than a pixel (a thin wedge's tip, the acute
                // corner of a flat ellipse) hold no pixel centers, so fast draws
                // nothing there; anti-aliased, they may only be partly covered
                if (!near && at(a, x, y) >= 128) ok = false;
                if (at(a, x, y) == 255 && !at(f, x, y)) ++full_missing;
            }
        }
        if (!ok || full_missing) printf("    wedge %dx%d at %d,%d from %d sweep %d: near %d, full-but-not-fast %ld\n", w, h, box.x1, box.y1, s, sw, int(ok), full_missing);
        CHECK(ok);
        CHECK(full_missing == 0);
    }
}

TEST(shape_rgb565_alpha_and_offscreen) {
    // through the 565 compositor, translucent, and shapes far off the target
    using bmp565 = static_bitmap<rgb_pixel<16>, 64, 48>;
    bmp565 b;
    b.fill(b.bounds(), color<rgb_pixel<16>>::white);
    const rgba_pixel<32> ink(0, 0, 255, 128);
    CHECK(draw::filled_ellipse(b, srect16(4, 4, 59, 43), ink) == gfx_result::success);
    rgb_pixel<16> c;
    (void)b.point(point16(32, 24), &c);
    CHECK(c.channel<channel_name::B>() == 31 && c.channel<channel_name::R>() > 10 && c.channel<channel_name::R>() < 22);
    // a huge ellipse whose edge crosses the bitmap: the middle is covered
    CHECK(draw::filled_ellipse(b, srect16(-20000, -9000, 20031, 9023), color<rgb_pixel<16>>::black) == gfx_result::success);
    (void)b.point(point16(32, 24), &c);
    CHECK(c.value == color<rgb_pixel<16>>::black.value);
    // wholly off the target: nothing happens
    bmp565 o;
    o.fill(o.bounds(), color<rgb_pixel<16>>::white);
    CHECK(draw::filled_rounded_rectangle(o, srect16(100, 100, 300, 200), int16_t(10), color<rgb_pixel<16>>::black) == gfx_result::success);
    CHECK(draw::filled_arc(o, srect16(-300, -300, -100, -100), 0, 90, color<rgb_pixel<16>>::black) == gfx_result::success);
    bool untouched = true;
    for (int y = 0; y < 48; ++y) {
        for (int x = 0; x < 64; ++x) {
            rgb_pixel<16> p;
            (void)o.point(point16(uint16_t(x), uint16_t(y)), &p);
            untouched &= p.value == color<rgb_pixel<16>>::white.value;
        }
    }
    CHECK(untouched);
}

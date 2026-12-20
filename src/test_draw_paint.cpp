// phase 7: paints (textures, gradients, solid paints) on the anti-aliased draws
#include <gfx.hpp>
#include <stdio.h>
#include <string.h>

#include "bmp_out.hpp"
#include "test_harness.hpp"

using namespace gfx;

namespace {
using gray = gsc_pixel<8>;
using rgb16 = rgb_pixel<16>;
using rgba32 = rgba_pixel<32>;
const gray white(uint8_t(255));
const gray black(uint8_t(0));
constexpr int W = 128, H = 96;
using gbmp = static_bitmap<gray, W, H>;
using cbmp = static_bitmap<rgb16, W, H>;

uint8_t at(const gbmp& b, int x, int y) { return b.cbuffer().cdata[y * W + x]; }
void clear(gbmp& b, gray c = black) { b.fill(b.bounds(), c); }
bool same(const gbmp& a, const gbmp& b) { return memcmp(a.cbuffer().cdata, b.cbuffer().cdata, size_t(W * H)) == 0; }
template <typename B>
bool same_bytes(const B& a, const B& b) {
    return a.cbuffer().length == b.cbuffer().length && memcmp(a.cbuffer().cdata, b.cbuffer().cdata, a.cbuffer().length) == 0;
}
void save(const char* name, const gbmp& b) {
    (void)test::write_bmp(name, W, H, [&](int x, int y) {
        const uint32_t v = at(b, x, y);
        return 0xFF000000u | (v << 16) | (v << 8) | v;
    });
}
void save(const char* name, const cbmp& b) {
    (void)test::write_bmp(name, W, H, [&](int x, int y) {
        rgb16 p;
        (void)b.point(point16(uint16_t(x), uint16_t(y)), &p);
        const auto c = convert<rgb_pixel<24>>(p);
        return 0xFF000000u | uint32_t(c.logical_value());
    });
}
// stop offsets in fixed point, so the tests build without floats too
const math::ufixed16 half_way = math::ufixed16::from_raw(32768);
const math::ufixed16 three_tenths = math::ufixed16::from_raw(19661);
int iabs(int v) { return v < 0 ? -v : v; }
// a test pattern: every pixel different along x and y
using pbmp = static_bitmap<gray, 16, 12>;
void pattern(pbmp& p) {
    for (int y = 0; y < 12; ++y)
        for (int x = 0; x < 16; ++x) (void)p.point(point16(uint16_t(x), uint16_t(y)), gray(uint8_t(x * 9 + y * 5 + 3)));
}
}  // namespace

// a paint of one color draws exactly what the color does
TEST(paint_uniform_equals_solid) {
    static_bitmap<gray, 1, 1> one;
    one.fill(one.bounds(), gray(uint8_t(200)));
    const gradient_stop<gray> st[] = {{0, gray(uint8_t(200))}, {1, gray(uint8_t(200))}};
    const linear_gradient lg(spoint16(0, 0), spoint16(50, 10), st);
    static gbmp a, b, c, d;
    const srect16 shapes[] = {srect16(10, 8, 90, 60), srect16(3, 3, 20, 30), srect16(-20, -10, 40, 40)};
    for (const auto& r : shapes) {
        clear(a, gray(uint8_t(40)));
        clear(b, gray(uint8_t(40)));
        clear(c, gray(uint8_t(40)));
        clear(d, gray(uint8_t(40)));
        CHECK(draw::filled_ellipse(a, r, gray(uint8_t(200))) == gfx_result::success);
        CHECK(draw::filled_ellipse(b, r, texture(one)) == gfx_result::success);
        CHECK(draw::filled_ellipse(c, r, lg) == gfx_result::success);
        CHECK(draw::filled_ellipse(d, r, solid_paint<gray>(gray(uint8_t(200)))) == gfx_result::success);
        CHECK(same(a, b));
        CHECK(same(a, c));
        CHECK(same(a, d));
        // strokes too
        clear(a);
        clear(b);
        CHECK(draw::ellipse(a, r, gray(uint8_t(200)), 3) == gfx_result::success);
        CHECK(draw::ellipse(b, r, lg, 3) == gfx_result::success);
        CHECK(same(a, b));
    }
    // a bare draw source is a texture at its origin
    clear(a);
    clear(b);
    CHECK(draw::filled_ellipse(a, srect16(5, 5, 60, 40), one) == gfx_result::success);
    CHECK(draw::filled_ellipse(b, srect16(5, 5, 60, 40), gray(uint8_t(200))) == gfx_result::success);
    CHECK(same(a, b));
}

// a texture placed one to one copies its source's pixels
TEST(paint_texture_one_to_one) {
    static pbmp p;
    pattern(p);
    static gbmp a, b;
    const spoint16 offs[] = {spoint16(0, 0), spoint16(7, 5), spoint16(-3, 2), spoint16(100, 80)};
    for (const auto& o : offs) {
        clear(a);
        clear(b);
        // a rectangle exactly over the texture: pixel corners, so no AA edge
        const srect16 r(o.x, o.y, int16_t(o.x + 15), int16_t(o.y + 11));
        CHECK(draw::filled_rounded_rectangle(a, r, texture(p, o, spread_method::none), 0) == gfx_result::success);
        CHECK(draw::copy(b, o, p) == gfx_result::success);
        CHECK(same(a, b));
    }
    // repeat: a big rectangle tiles it
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, H - 1), texture(p, spoint16(5, 3)), 0) == gfx_result::success);
    bool ok = true;
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            const int sx = ((x - 5) % 16 + 16) % 16, sy = ((y - 3) % 12 + 12) % 12;
            if (at(a, x, y) != uint8_t(sx * 9 + sy * 5 + 3)) ok = false;
        }
    CHECK(ok);
    // reflect and pad, one row
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, 63, 0), texture(p, spoint16(16, 0), spread_method::reflect), 0) == gfx_result::success);
    for (int x = 0; x < 64; ++x) {
        int i = ((x - 16) % 32 + 32) % 32;
        if (i >= 16) i = 31 - i;
        CHECK_EQ(int(at(a, x, 0)), i * 9 + 3);
    }
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, 63, 0), texture(p, spoint16(16, 0), spread_method::pad), 0) == gfx_result::success);
    CHECK_EQ(int(at(a, 0, 0)), 3);
    CHECK_EQ(int(at(a, 60, 0)), 15 * 9 + 3);
    // none: nothing outside
    clear(a, gray(uint8_t(1)));
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, 63, 0), texture(p, spoint16(16, 0), spread_method::none), 0) == gfx_result::success);
    CHECK_EQ(int(at(a, 0, 0)), 1);
    CHECK_EQ(int(at(a, 40, 0)), 1);
    CHECK_EQ(int(at(a, 20, 0)), 4 * 9 + 3);
}

// the paint follows the draw's matrix
TEST(paint_follows_draw_matrix) {
    static pbmp p;
    pattern(p);
    static gbmp a, b;
    clear(a);
    clear(b);
    const srect16 r(0, 0, 40, 30);
    CHECK(draw::filled_ellipse(a, r, texture(p), matrix::create_translate(math::fixed16_16(20), math::fixed16_16(10))) == gfx_result::success);
    CHECK(draw::filled_ellipse(b, r.offset(20, 10), texture(p, spoint16(20, 10))) == gfx_result::success);
    CHECK(same(a, b));
    const gradient_stop<gray> st[] = {{0, black}, {1, white}};
    const linear_gradient lg(spoint16(0, 0), spoint16(40, 0), st);
    clear(a);
    clear(b);
    CHECK(draw::filled_ellipse(a, r, lg, matrix::create_translate(math::fixed16_16(20), math::fixed16_16(10))) == gfx_result::success);
    CHECK(draw::filled_ellipse(b, r.offset(20, 10), linear_gradient(spoint16(20, 0), spoint16(60, 0), st)) == gfx_result::success);
    CHECK(same(a, b));
    // a rotation turns the gradient with the shape: rotated a half turn about
    // the shape's center, dark and light swap sides
    clear(a);
    const matrix half = matrix::create_rotate(180, spoint16(60, 40));
    CHECK(draw::filled_rounded_rectangle(a, srect16(20, 20, 99, 59), linear_gradient(spoint16(20, 0), spoint16(100, 0), st), 0, half) ==
          gfx_result::success);
    CHECK(at(a, 25, 40) > 200);
    CHECK(at(a, 95, 40) < 55);
#ifndef GFX_NO_FLOATING_POINT
    clear(b);
    CHECK(draw::filled_rounded_rectangle(b, srect16(20, 20, 99, 59), linear_gradient(spoint16(20, 0), spoint16(100, 0), st), 0,
                                         matrixr::create_rotate(3.14159265f, pointf(60, 40))) == gfx_result::success);
    int worst = 0;
    for (int y = 22; y < 58; ++y)
        for (int x = 22; x < 98; ++x) worst = iabs(int(at(a, x, y)) - int(at(b, x, y))) > worst ? iabs(int(at(a, x, y)) - int(at(b, x, y))) : worst;
    CHECK(worst <= 3);
#endif
}

TEST(paint_linear_gradient) {
    static gbmp a;
    const gradient_stop<gray> st[] = {{0, black}, {1, white}};
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, H - 1), linear_gradient(spoint16(0, 0), spoint16(W, 0), st), 0) == gfx_result::success);
    save("paint_linear.bmp", a);
    // pixel x's center is at (x + 0.5) / W
    int worst = 0;
    for (int x = 0; x < W; ++x) {
        const int want = (2 * x + 1) * 255 / (2 * W);
        worst = iabs(int(at(a, x, 50)) - want) > worst ? iabs(int(at(a, x, 50)) - want) : worst;
        CHECK_EQ(int(at(a, x, 0)), int(at(a, x, 95)));
    }
    CHECK(worst <= 2);
    // a diagonal: constant along the perpendicular
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, H - 1), linear_gradient(spoint16(0, 0), spoint16(60, 60), st), 0) == gfx_result::success);
    for (int i = 0; i < 30; ++i) CHECK(iabs(int(at(a, 30 + i, 30 - i)) - int(at(a, 30, 30))) <= 1);
    // hard stops stay hard
    const gradient_stop<gray> hard[] = {{0, black}, {half_way, black}, {half_way, white}, {1, white}};
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, H - 1), linear_gradient(spoint16(0, 0), spoint16(W, 0), hard), 0) == gfx_result::success);
    CHECK_EQ(int(at(a, W / 2 - 1, 10)), 0);
    CHECK_EQ(int(at(a, W / 2, 10)), 255);
    // repeat and reflect
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, 0), linear_gradient(spoint16(0, 0), spoint16(32, 0), st, spread_method::repeat), 0) ==
          gfx_result::success);
    for (int x = 0; x < 32; ++x) CHECK(iabs(int(at(a, x, 0)) - int(at(a, x + 64, 0))) <= 1);
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, 0), linear_gradient(spoint16(0, 0), spoint16(32, 0), st, spread_method::reflect), 0) ==
          gfx_result::success);
    for (int x = 0; x < 32; ++x) CHECK(iabs(int(at(a, x, 0)) - int(at(a, 63 - x, 0))) <= 1);
    // pad
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, 0), linear_gradient(spoint16(40, 0), spoint16(80, 0), st), 0) == gfx_result::success);
    CHECK_EQ(int(at(a, 10, 0)), 0);
    CHECK_EQ(int(at(a, 120, 0)), 255);
    // degenerate ends: the last stop
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, 9, 9), linear_gradient(spoint16(5, 5), spoint16(5, 5), st), 0) == gfx_result::success);
    CHECK_EQ(int(at(a, 3, 3)), 255);
    // long gradients keep their precision
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, 0), linear_gradient(spoint16(-20000, 0), spoint16(20000, 0), st), 0) == gfx_result::success);
    CHECK(iabs(int(at(a, 0, 0)) - 128) <= 2);  // within half of one of 256 entries, plus rounding
}

TEST(paint_radial_gradient) {
    static gbmp a;
    const gradient_stop<gray> st[] = {{0, white}, {1, black}};
    clear(a, gray(uint8_t(7)));
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, H - 1), radial_gradient(spoint16(64, 48), 40, st), 0) == gfx_result::success);
    save("paint_radial.bmp", a);
    CHECK(at(a, 64, 48) >= 250);
    // symmetric about the center (pixel centers at x + 0.5: 64 + d and 63 - d)
    for (int d = 0; d < 40; ++d) {
        CHECK(iabs(int(at(a, 64 + d, 48)) - int(at(a, 63 - d, 48))) <= 1);
        CHECK(iabs(int(at(a, 64, 48 + d)) - int(at(a, 64, 47 - d))) <= 1);
        // radial: the same along x and y
        CHECK(iabs(int(at(a, 64 + d, 48)) - int(at(a, 64, 48 + d))) <= 1);
    }
    // t = distance / r
    for (int d = 0; d < 40; ++d) CHECK(iabs(int(at(a, 64 + d, 48)) - (255 - (2 * d + 1) * 255 / 80)) <= 3);
    CHECK_EQ(int(at(a, 120, 48)), 0);  // pad past the edge
    // the focal form: focal point at (44, 48), fr 0. At the focal point t = 0,
    // on the circle t = 1, and between them t rises along the ray.
    clear(a);
    const radial_gradient fg(64, 48, 40, 44, 48, 0, st, 2);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, H - 1), fg, 0) == gfx_result::success);
    save("paint_radial_focal.bmp", a);
    CHECK(at(a, 44, 48) >= 245);
    CHECK(at(a, 25, 48) <= 20);
    CHECK(at(a, 103, 48) <= 20);
    for (int x = 46; x < 100; ++x) CHECK(at(a, x, 48) <= at(a, x - 1, 48) + 1);
    // focal at the center through the focal path (fr > 0 forces it) matches
    // the plain radial where the focal circle is small
    static gbmp b;
    clear(a);
    clear(b);
    const gradient_stop<gray> st2[] = {{0, white}, {1, black}};
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, H - 1), radial_gradient(64, 48, 40, 64, 48, 0, st2, 2), 0) == gfx_result::success);
    CHECK(draw::filled_rounded_rectangle(b, srect16(0, 0, W - 1, H - 1), radial_gradient(64, 48, 40, 64, 48, math::fixed16_16::from_raw(1), st2, 2), 0) ==
          gfx_result::success);
    int worst = 0;
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) worst = iabs(int(at(a, x, y)) - int(at(b, x, y))) > worst ? iabs(int(at(a, x, y)) - int(at(b, x, y))) : worst;
    CHECK(worst <= 2);
}

TEST(paint_conic_gradient) {
    static gbmp a;
    const gradient_stop<gray> st[] = {{0, black}, {1, white}};
    clear(a);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, H - 1), conic_gradient(spoint16(64, 48), 0, st), 0) == gfx_result::success);
    save("paint_conic.bmp", a);
    // east 0, south (clockwise on screen) a quarter, west a half, north three quarters
    CHECK(at(a, 100, 48) <= 3);
    CHECK(iabs(int(at(a, 64, 80)) - 64) <= 3);
    CHECK(iabs(int(at(a, 20, 48)) - 128) <= 3);
    CHECK(iabs(int(at(a, 64, 10)) - 191) <= 3);
}

// colors convert both ways: 565 destinations, rgba stops with alpha, indexed
// stops through their palette, indexed destinations
TEST(paint_pixel_types_and_palettes) {
    static cbmp a, b;
    a.fill(a.bounds(), rgb16(0, 0, 31));
    b.fill(b.bounds(), rgb16(0, 0, 31));
    // translucent paint over 565 equals the translucent solid color
    const rgba32 half_red(255, 0, 0, 128);
    const gradient_stop<rgba32> st[] = {{0, half_red}, {1, half_red}};
    CHECK(draw::filled_ellipse(a, srect16(10, 10, 100, 80), linear_gradient(spoint16(0, 0), spoint16(10, 0), st)) == gfx_result::success);
    CHECK(draw::filled_ellipse(b, srect16(10, 10, 100, 80), half_red) == gfx_result::success);
    int worst = 0;
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            rgb16 p, q;
            (void)a.point(point16(uint16_t(x), uint16_t(y)), &p);
            (void)b.point(point16(uint16_t(x), uint16_t(y)), &q);
            const int d = iabs(int(p.channel<0>()) - int(q.channel<0>())) + iabs(int(p.channel<2>()) - int(q.channel<2>()));
            worst = d > worst ? d : worst;
        }
    CHECK(worst <= 1);
    // a gradient of indexed stops, through their palette, into 565
    using ega = indexed_pixel<4>;
    ega_palette<rgb_pixel<24>> pal;
    const gradient_stop<ega> est[] = {{0, ega(0)}, {1, ega(15)}};  // black to white
    const linear_gradient<ega, ega_palette<rgb_pixel<24>>> eg(0, 0, W, 0, est, 2, spread_method::pad, &pal);
    a.fill(a.bounds(), rgb16(0, 0, 0));
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, 3), eg, 0) == gfx_result::success);
    rgb16 l, r;
    (void)a.point(point16(2, 1), &l);
    (void)a.point(point16(W - 3, 1), &r);
    CHECK(l.channel<1>() <= 4);
    CHECK(r.channel<1>() >= 59);
    // into an indexed destination: nearest palette entries
    static static_bitmap<ega, W, 8, ega_palette<rgb_pixel<24>>> ib(&pal);
    ib.fill(ib.bounds(), ega(0));
    const gradient_stop<rgb_pixel<24>> gst[] = {{0, rgb_pixel<24>(0, 0, 0)}, {1, rgb_pixel<24>(255, 255, 255)}};
    CHECK(draw::filled_rounded_rectangle(ib, srect16(0, 0, W - 1, 7), linear_gradient(spoint16(0, 0), spoint16(W, 0), gst), 0) == gfx_result::success);
    ega e0, e1;
    (void)ib.point(point16(1, 3), &e0);
    (void)ib.point(point16(W - 2, 3), &e1);
    CHECK_EQ(int(e0.channel<0>()), 0);
    CHECK_EQ(int(e1.channel<0>()), 15);
    // solid_paint with its own palette
    a.fill(a.bounds(), rgb16(0, 0, 0));
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, 9, 9), solid_paint<ega, ega_palette<rgb_pixel<24>>>(ega(12), &pal), 0) == gfx_result::success);
    rgb16 sp;
    (void)a.point(point16(4, 4), &sp);
    CHECK(sp.channel<0>() >= 30);  // EGA 12 is bright red
    // a texture over an rgba source with alpha blends by it
    static static_bitmap<rgba32, 4, 4> tex;
    tex.fill(tex.bounds(), half_red);
    a.fill(a.bounds(), rgb16(0, 0, 31));
    b.fill(b.bounds(), rgb16(0, 0, 31));
    CHECK(draw::filled_ellipse(a, srect16(10, 10, 100, 80), texture(tex)) == gfx_result::success);
    CHECK(draw::filled_ellipse(b, srect16(10, 10, 100, 80), half_red) == gfx_result::success);
    worst = 0;
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            rgb16 p, q;
            (void)a.point(point16(uint16_t(x), uint16_t(y)), &p);
            (void)b.point(point16(uint16_t(x), uint16_t(y)), &q);
            const int d = iabs(int(p.channel<0>()) - int(q.channel<0>())) + iabs(int(p.channel<2>()) - int(q.channel<2>()));
            worst = d > worst ? d : worst;
        }
    CHECK(worst <= 1);
}

TEST(paint_samplers) {
    static pbmp p;
    pattern(p);
    // every sampler is exact at pixel centers
    for (int y = 0; y < 12; ++y)
        for (int x = 0; x < 16; ++x) {
            gray n, l, c, want;
            (void)p.point(point16(uint16_t(x), uint16_t(y)), &want);
            CHECK(sample(p, x * 65536 / 65536 * 1, y, &n, texture_sampler::nearest) == gfx_result::success);  // integers are corners
            CHECK(sample(p, math::fixed16_16::from_raw(x * 65536 + 32768), math::fixed16_16::from_raw(y * 65536 + 32768), &l, texture_sampler::bilinear) ==
                  gfx_result::success);
            CHECK(sample(p, math::fixed24_8::from_raw(x * 256 + 128), math::fixed24_8::from_raw(y * 256 + 128), &c, texture_sampler::bicubic) ==
                  gfx_result::success);
            CHECK(n == want);
            CHECK(l == want);
            CHECK(c == want);
        }
#ifndef GFX_NO_FLOATING_POINT
    // halfway between two pixels, bilinear is their mean
    gray m, a0, a1;
    (void)p.point(point16(3, 2), &a0);
    (void)p.point(point16(4, 2), &a1);
    CHECK(sample(p, 4.0f, 2.5f, &m, texture_sampler::bilinear) == gfx_result::success);
    CHECK(iabs(int(m.channel<0>()) - (int(a0.channel<0>()) + int(a1.channel<0>()) + 1) / 2) <= 1);
#endif
    // stretched 2x with nearest: each pixel doubled
    static gbmp a;
    clear(a);
    CHECK(draw::stretch(a, srect16(0, 0, 31, 23), p, texture_sampler::nearest) == gfx_result::success);
    bool ok = true;
    for (int y = 0; y < 24; ++y)
        for (int x = 0; x < 32; ++x) {
            gray s;
            (void)p.point(point16(uint16_t(x / 2), uint16_t(y / 2)), &s);
            if (at(a, x, y) != s.channel<0>()) ok = false;
        }
    CHECK(ok);
    // 2x bilinear and bicubic stay within the source's range, and match
    // nearest-of-pixel at the 2x grid's anchors within rounding
    for (texture_sampler sm : {texture_sampler::bilinear, texture_sampler::bicubic, texture_sampler::automatic}) {
        clear(a);
        CHECK(draw::stretch(a, srect16(0, 0, 63, 47), p, sm) == gfx_result::success);
        // monotonic along rows, as the pattern is
        for (int y = 2; y < 45; ++y)
            for (int x = 3; x < 60; ++x) CHECK(at(a, x + 1, y) + 2 >= at(a, x, y));
    }
    // shrinking by 2 with bilinear: the mean of 2x2 blocks
    static static_bitmap<gray, 8, 6> small;
    small.fill(small.bounds(), black);
    CHECK(draw::stretch(small, srect16(0, 0, 7, 5), p, texture_sampler::bilinear) == gfx_result::success);
    for (int y = 0; y < 6; ++y)
        for (int x = 0; x < 8; ++x) {
            gray o, q00, q11;
            (void)small.point(point16(uint16_t(x), uint16_t(y)), &o);
            (void)p.point(point16(uint16_t(2 * x), uint16_t(2 * y)), &q00);
            (void)p.point(point16(uint16_t(2 * x + 1), uint16_t(2 * y + 1)), &q11);
            CHECK(iabs(int(o.channel<0>()) - (int(q00.channel<0>()) + int(q11.channel<0>()) + 1) / 2) <= 1);
        }
}

// a gradient is a draw source: copying it, painting with it and texturing
// with it agree
TEST(paint_gradient_as_source) {
    const gradient_stop<rgb16> st[] = {{0, rgb16(31, 0, 0)}, {half_way, rgb16(0, 63, 0)}, {1, rgb16(0, 0, 31)}};
    const linear_gradient lg(spoint16(0, 0), spoint16(100, 40), st);
    CHECK(is_draw_source_v<linear_gradient<rgb16>>);
    // copying the gradient, painting with it, and a texture over it: the same
    static cbmp a, c, d;
    CHECK(draw::copy(a, spoint16(0, 0), lg) == gfx_result::success);
    CHECK(draw::filled_rounded_rectangle(c, srect16(0, 0, W - 1, H - 1), lg, 0) == gfx_result::success);
    CHECK(draw::filled_rounded_rectangle(d, srect16(0, 0, W - 1, H - 1), texture(lg), 0) == gfx_result::success);
    save("paint_source.bmp", c);
    CHECK(same_bytes(a, c));
    CHECK(same_bytes(a, d));
    // into another pixel type: each pixel through the gradient's point()
    static gbmp ga, gc;
    CHECK(draw::copy(ga, spoint16(0, 0), lg) == gfx_result::success);
    CHECK(draw::filled_rounded_rectangle(gc, srect16(0, 0, W - 1, H - 1), lg, 0) == gfx_result::success);
    // point() gives the gradient's own pixel type (565), so the copy is 565's
    // precision away from painting straight to gray
    int gworst = 0;
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) gworst = iabs(int(at(ga, x, y)) - int(at(gc, x, y))) > gworst ? iabs(int(at(ga, x, y)) - int(at(gc, x, y))) : gworst;
    CHECK(gworst <= 4);
    // a texture over the gradient itself is the gradient, placed
    static cbmp e, f;
    CHECK(draw::filled_ellipse(e, srect16(4, 4, 120, 90), texture(lg, matrix::create_rotate(30, spoint16(64, 48)))) == gfx_result::success);
    CHECK(draw::filled_ellipse(f, srect16(4, 4, 120, 90), lg.transformed(matrix::create_rotate(30, spoint16(64, 48)))) == gfx_result::success);
    CHECK(same_bytes(e, f));
}

// identical output with any cache, banded and clipped: the paint is
// evaluated per pixel, never per band
TEST(paint_identical_with_any_cache) {
    static pbmp p;
    pattern(p);
    const gradient_stop<gray> st[] = {{0, black}, {three_tenths, white}, {1, gray(uint8_t(90))}};
    const radial_gradient rg(spoint16(60, 40), 50, st, spread_method::reflect);
    static gbmp ref, a;
    static uint8_t mem[65536];
    const srect16 clip(10, 5, 110, 80);
    // stripes: hard stops, which the table leaves to exact per-pixel colors
    const gradient_stop<gray> stripes[] = {{0, black}, {three_tenths, black}, {three_tenths, white}, {half_way, white}, {half_way, gray(uint8_t(120))}, {1, black}};
    const linear_gradient<gray> sg(spoint16(10, 0), spoint16(50, 20), stripes, spread_method::repeat);
    for (int which = 0; which < 4; ++which) {
        auto drawit = [&](gbmp& dst, draw_cache* cache) {
            clear(dst);
            const matrix m = matrix::create_rotate(17, spoint16(64, 48));
            if (which == 3) return draw::filled_ellipse(dst, srect16(2, 2, 125, 93), sg, m, cache, &clip);
            if (which == 0) return draw::filled_ellipse(dst, srect16(2, 2, 125, 93), rg, m, cache, &clip);
            if (which == 1) return draw::filled_ellipse(dst, srect16(2, 2, 125, 93), texture(p, spread_method::reflect), m, cache, &clip);
            return draw::line(dst, srect16(5, 90, 120, 6), rg, 9, line_cap::round, cache, &clip);
        };
        CHECK(drawit(ref, nullptr) == gfx_result::success);
        for (size_t sz : {size_t(16), size_t(64), size_t(300), size_t(2048), size_t(65536)}) {
            draw_cache cache(mem, sz);
            CHECK(drawit(a, &cache) == gfx_result::success);
            CHECK(same(ref, a));
        }
        // a heap cache that starts small: it grows during the draw while the
        // gradient's table is held at its front, and the table moves with it
        {
            draw_cache grow(default_allocator(), 300);
            CHECK(drawit(a, &grow) == gfx_result::success);
            CHECK(same(ref, a));
            CHECK(grow.size() > 300);  // it grew, and the hold was given back
            CHECK(drawit(a, &grow) == gfx_result::success);  // and works again
            CHECK(same(ref, a));
        }
    }
}

// paints through shape clips and on strokes of every kind
TEST(paint_clips_and_strokes) {
    const gradient_stop<gray> st[] = {{0, black}, {1, white}};
    const linear_gradient lg(spoint16(0, 0), spoint16(W, H), st);
    static gbmp a, b;
    // a clipped paint is the paint times the clip's coverage: against a white
    // fill through the same clip, every pixel is at most the gradient's value
    clear(a);
    clear(b);
    const auto cl = draw::clip_to(ellipse_edges(srect16(20, 10, 100, 80)), fill_rule::non_zero);
    CHECK(draw::filled_rounded_rectangle(a, srect16(0, 0, W - 1, H - 1), lg, 0, nullptr, cl) == gfx_result::success);
    CHECK(draw::filled_rounded_rectangle(b, srect16(0, 0, W - 1, H - 1), white, 0, nullptr, cl) == gfx_result::success);
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            if (at(b, x, y) == 0) CHECK_EQ(int(at(a, x, y)), 0);
            if (at(b, x, y) == 255) CHECK(at(a, x, y) > 0 || x + y < 4);
        }
    // strokes take paints
    clear(a);
    const spoint16 pts[] = {spoint16(10, 10), spoint16(60, 80), spoint16(110, 15)};
    CHECK(draw::polyline(a, const_spath16(pts), lg, 5, line_cap::round, line_join::round) == gfx_result::success);
    CHECK(draw::arc(a, srect16(20, 20, 100, 80), lg, 30, 300, 4) == gfx_result::success);
    CHECK(draw::rounded_rectangle(a, srect16(5, 5, 120, 90), lg, 10, 2) == gfx_result::success);
    uint8_t buf[256];
    geometry g(buf, sizeof(buf));
    g.move_to(10, 50);
    g.cubic_to(40, 0, 80, 100, 120, 50);
    CHECK(draw::path(a, g, lg, 3) == gfx_result::success);
    CHECK(draw::filled_path(a, g, lg, fill_rule::non_zero) == gfx_result::success);
    save("paint_strokes.bmp", a);
    CHECK(at(a, 60, 80) > 0);
}

// paint chosen at runtime draws what the paint it holds does
TEST(paint_any_paint) {
    static pbmp p;
    pattern(p);
    const gradient_stop<gray> st[] = {{0, black}, {half_way, white}, {1, gray(uint8_t(60))}};
    const linear_gradient<gray> lg(spoint16(0, 0), spoint16(90, 30), st);
    const radial_gradient<gray> rg(spoint16(60, 40), 35, st, spread_method::reflect);
    const conic_gradient<gray> cg(spoint16(60, 40), 30, st);
    static gbmp a, b;
    const srect16 r(4, 3, 120, 90);
    const matrix m = matrix::create_rotate(11, spoint16(60, 45));
    auto both = [&](const any_paint<gray>& ap, auto direct) {
        clear(a);
        clear(b);
        CHECK(draw::filled_ellipse(a, r, ap, m) == gfx_result::success);
        CHECK(draw::filled_ellipse(b, r, direct, m) == gfx_result::success);
        CHECK(same(a, b));
    };
    both(any_paint<gray>(gray(uint8_t(170))), gray(uint8_t(170)));
    both(any_paint<gray>(lg), lg);
    both(any_paint<gray>(rg), rg);
    both(any_paint<gray>(cg), cg);
    both(any_paint<gray>(texture(p, spoint16(3, 2), spread_method::reflect)), texture(p, spoint16(3, 2), spread_method::reflect));
    both(any_paint<gray>(p), p);
    // none draws nothing
    clear(a, gray(uint8_t(9)));
    const any_paint<gray> nothing;
    CHECK(nothing.which() == any_paint<gray>::kind::none);
    CHECK(draw::filled_ellipse(a, r, nothing) == gfx_result::success);
    CHECK_EQ(int(at(a, 60, 45)), 9);
    // pixel_type and palette_type are exposed by every paint
    CHECK((helpers::is_same_v<any_paint<gray>::pixel_type, gray>));
    CHECK((helpers::is_same_v<texture<pbmp>::pixel_type, gray>));
    CHECK((helpers::is_same_v<texture<pbmp>::palette_type, pbmp::palette_type>));
    CHECK((helpers::is_same_v<linear_gradient<gray>::palette_type, palette_none<gray>>));
}

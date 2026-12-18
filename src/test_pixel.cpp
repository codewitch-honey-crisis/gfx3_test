// phase 1: pixels, conversion, palettes
#include <gfx.hpp>

#include "test_harness.hpp"

using namespace gfx;
using n = channel_name;

// ---- pinned layouts -------------------------------------------------------
// Each row: the pixel, its logical value, and the exact bytes it occupies in a
// 1-pixel (or few-pixel) bitmap. Explicit endian::little / endian::big keep
// the expected bytes the same on every host.
namespace {
template <typename P, size_t N>
bool bytes_of(P px, const uint8_t (&expected)[N]) {
    uint8_t buf[8] = {0};
    bitmap<P> b(size16(1, 1), buf);
    if (b.point(point16(0, 0), px) != gfx_result::success) return false;
    if (memcmp(buf, expected, N) != 0) return false;
    // and it reads back
    return b.point(point16(0, 0)) == px;
}
}  // namespace

TEST(pixel_pinned_layouts) {
    using rgb888le = rgb_pixel<24, endian::little>;
    using rgb888be = rgb_pixel<24, endian::big>;
    CHECK_EQ(rgb888le(0x12, 0x34, 0x56).logical_value(), 0x123456u);
    CHECK_EQ(rgb888be(0x12, 0x34, 0x56).logical_value(), 0x123456u);
    CHECK(bytes_of(rgb888le(0x12, 0x34, 0x56), {0x56, 0x34, 0x12}));
    CHECK(bytes_of(rgb888be(0x12, 0x34, 0x56), {0x12, 0x34, 0x56}));

    using rgba8888le = rgba_pixel<32, endian::little>;
    using rgba8888be = rgba_pixel<32, endian::big>;
    CHECK_EQ(rgba8888le(0x12, 0x34, 0x56, 0x78).logical_value(), 0x12345678u);
    CHECK(bytes_of(rgba8888le(0x12, 0x34, 0x56, 0x78), {0x78, 0x56, 0x34, 0x12}));
    CHECK(bytes_of(rgba8888be(0x12, 0x34, 0x56, 0x78), {0x12, 0x34, 0x56, 0x78}));

    using rgb565le = rgb_pixel<16, endian::little>;
    using rgb565be = rgb_pixel<16, endian::big>;
    CHECK_EQ(rgb565le(0x1F, 0, 1).logical_value(), 0xF801u);
    CHECK(bytes_of(rgb565le(0x1F, 0, 1), {0x01, 0xF8}));
    CHECK(bytes_of(rgb565be(0x1F, 0, 1), {0xF8, 0x01}));

    // 18-bit panel format: each color in the top 6 bits of its byte
    using rgb666be = rgb666_pixel<endian::big>;
    CHECK_EQ(rgb666be(0x3F, 0x15, 0x2A).logical_value(), 0xFC54A8u);
    CHECK(bytes_of(rgb666be(0x3F, 0x15, 0x2A), {0xFC, 0x54, 0xA8}));
    CHECK(bytes_of(rgb666_pixel<endian::little>(0x3F, 0x15, 0x2A), {0xA8, 0x54, 0xFC}));
    // a hand definition with only two inner nops is 22 bits, which no longer
    // lines up with the panel's bytes (the padding now goes on top)
    using rgb666_two_nops = pixel<endian::native,
                                  channel_traits<n::R, 6>, channel_traits<n::nop, 2>,
                                  channel_traits<n::G, 6>, channel_traits<n::nop, 2>,
                                  channel_traits<n::B, 6>>;
    CHECK_EQ(rgb666_two_nops::bit_depth, 22u);
    CHECK_EQ(rgb666_two_nops(0x3F, 0, 0).logical_value(), 0x3F0000u);

    // 18-bit packed: a bitstream, MSB first: 111111 010101 101010
    using rgb18 = rgb_pixel<18>;
    CHECK_EQ(rgb18(0x3F, 0x15, 0x2A).logical_value(), 0x3F56Au);
    CHECK(bytes_of(rgb18(0x3F, 0x15, 0x2A), {0xFD, 0x5A, 0x80}));

    // sub-byte grayscale, several pixels per byte, MSB first
    uint8_t buf[2] = {0, 0};
    bitmap<gsc_pixel<4>> g4(size16(2, 1), buf);
    g4.point(point16(0, 0), gsc_pixel<4>(0xA));
    g4.point(point16(1, 0), gsc_pixel<4>(0x5));
    CHECK_EQ(buf[0], 0xA5);
    buf[0] = 0;
    bitmap<gsc_pixel<2>> g2(size16(4, 1), buf);
    const uint8_t v2[] = {3, 0, 2, 1};
    for (uint16_t i = 0; i < 4; ++i) g2.point(point16(i, 0), gsc_pixel<2>(v2[i]));
    CHECK_EQ(buf[0], 0xC9);
    buf[0] = 0;
    bitmap<gsc_pixel<1>> g1(size16(4, 1), buf);
    const uint8_t v1[] = {1, 0, 1, 1};
    for (uint16_t i = 0; i < 4; ++i) g1.point(point16(i, 0), gsc_pixel<1>(v1[i]));
    CHECK_EQ(buf[0], 0xB0);
}

// ---- constexpr API ----------------------------------------------------------
using rgb565 = rgb_pixel<16>;
using rgb888 = rgb_pixel<24>;
using rgba8888 = rgba_pixel<32>;
static_assert(rgb565(31, 0, 0).channel<n::R>() == 31);
static_assert(rgb888(1, 2, 3).channel<n::G>(200).channel<n::G>() == 200);  // copy
static_assert(rgb888(1, 2, 3).channel<n::R, n::B>(9, 8) == rgb888(9, 2, 8));
static_assert(convert<rgb565>(rgb888(255, 255, 255)) == rgb565(31, 63, 31));
static_assert(convert<rgb888>(color<rgb565>::white) == rgb888(255, 255, 255));
static_assert(color<rgb888>::cornflower_blue == rgb888(100, 149, 237));
static_assert(rgba8888().channel<n::A>() == 255);  // default alpha is opaque
static_assert(color<rgba8888>::transparent.channel<n::A>() == 0);
static_assert(rgb666_pixel<>(0x3F, 0x15, 0x2A).channel<n::G>() == 0x15);  // padding skipped in the constructor

TEST(pixel_copy_vs_in_place) {
    const rgb888 base(10, 20, 30);
    const rgb888 changed = base.channel<n::R>(99);
    CHECK_EQ(base.channel<n::R>(), 10);
    CHECK_EQ(changed.channel<n::R>(), 99);
    rgb888 m = base;
    rgb888& ref = m.channel_in_place<n::B>(77);
    CHECK(&ref == &m);
    CHECK_EQ(m.channel<n::B>(), 77);
    m.channel8_in_place<0>(255);
    CHECK_EQ(m.channel<0>(), 255);
    // values clamp to the channel's range
    CHECK_EQ(rgb565().channel<n::R>(200).channel<n::R>(), 31);
#ifndef GFX_NO_FLOATING_POINT
    CHECK_EQ(rgb888().channelr<n::G>(1.0f).channel<n::G>(), 255);
    CHECK_EQ(rgb565().channelr<n::G>(0.5f).channel<n::G>(), 32);
#endif
}

namespace {
template <typename P>
bool round_trips(rgb888 c, int tolerance) {
    const rgb888 back = convert<rgb888>(convert<P>(c));
    for (int i = 0; i < 3; ++i) {
        const int a = i == 0 ? c.channel<0>() : i == 1 ? c.channel<1>() : c.channel<2>();
        const int b = i == 0 ? back.channel<0>() : i == 1 ? back.channel<1>() : back.channel<2>();
        if (a - b > tolerance || b - a > tolerance) return false;
    }
    return true;
}
}  // namespace

TEST(pixel_color_models) {
    const rgb888 samples[] = {rgb888(0, 0, 0), rgb888(255, 255, 255), rgb888(200, 120, 40),
                              rgb888(12, 200, 99), rgb888(255, 0, 128), rgb888(77, 77, 78)};
    for (const rgb888& c : samples) {
        CHECK(round_trips<rgb_pixel<24, endian::big>>(c, 0));
        CHECK(round_trips<rgba_pixel<32>>(c, 0));
        CHECK(round_trips<rgb_pixel<48>>(c, 0));
        CHECK(round_trips<hsv_pixel<24>>(c, 2));
        CHECK(round_trips<hsl_pixel<24>>(c, 2));
        CHECK(round_trips<ycbcr_pixel<24>>(c, 2));
        CHECK(round_trips<yuv_pixel<24>>(c, 2));
        CHECK(round_trips<cmyk_pixel<32>>(c, 1));
        CHECK(round_trips<rgbw_pixel<32>>(c, 1));
        CHECK(round_trips<rgb666_pixel<>>(c, 4));
        CHECK(round_trips<rgb_pixel<18>>(c, 4));
    }
    // gray: luma weights
    CHECK_EQ(convert<gsc_pixel<8>>(rgb888(255, 0, 0)).channel<0>(), 76);
    CHECK_EQ(convert<gsc_pixel<8>>(rgb888(255, 255, 255)).channel<0>(), 255);
    CHECK_EQ(convert<gsc_pixel<1>>(rgb888(200, 200, 200)).channel<0>(), 1);
    // alpha only: black with that alpha
    const rgba8888 a = convert<rgba8888>(alpha_pixel<8>(64));
    CHECK(a == rgba8888(0, 0, 0, 64));
    CHECK_EQ(convert<alpha_pixel<8>>(rgba8888(1, 2, 3, 200)).channel<0>(), 200);
}

TEST(pixel_alpha_and_blend) {
    // half-transparent red over blue
    const rgb888 over = convert<rgb888>(rgba8888(255, 0, 0, 128), rgb888(0, 0, 255));
    CHECK(over.channel<n::R>() >= 127 && over.channel<n::R>() <= 129);
    CHECK_EQ(over.channel<n::G>(), 0);
    CHECK(over.channel<n::B>() >= 126 && over.channel<n::B>() <= 128);
    // fully transparent leaves the background
    CHECK(convert<rgb888>(rgba8888(255, 0, 0, 0), rgb888(1, 2, 3)) == rgb888(1, 2, 3));
    // blend8 endpoints and midpoint
    const rgb888 red(255, 0, 0), blue(0, 0, 255);
    CHECK(red.blend8(blue, 255) == red);
    CHECK(red.blend8(blue, 0) == blue);
    CHECK(red.blend8(blue, 128) == rgb888(128, 0, 127));
    CHECK_EQ(rgba8888(1, 2, 3, 99).opacity8(), 99);
    CHECK_EQ(rgb888().opacity8(), 255);
    CHECK_EQ(rgba8888(9, 9, 9, 255).premultiply(128).channel<n::R>(), 4);
    CHECK_EQ(rgb888(10, 0, 0).difference8(rgb888(0, 0, 0)), 100u);
    int32_t err[3] = {10, -10, 300};
    CHECK(rgb888(250, 5, 0).diffuse(err) == rgb888(255, 0, 255));
}

TEST(palette_lookup) {
    using pal_t = ega_palette<rgb888>;
    pal_t pal;
    pal_t::pixel_type idx;
    CHECK(pal.nearest(rgb888(0xAA, 0, 0), &idx) == gfx_result::success);
    CHECK(idx == pal_t::red);
    rgb888 c;
    CHECK(pal.map(pal_t::yellow, &c) == gfx_result::success);
    CHECK(c == rgb888(0xFF, 0xFF, 0x55));

    // writable palette with in-object storage
    using ipx = indexed_pixel<2>;
    palette<ipx, rgb565> p4;
    p4.map(ipx(1), color<rgb565>::green);
    p4.map(ipx(2), color<rgb565>::white);
    ipx found;
    p4.nearest(rgb565(30, 62, 30), &found);
    CHECK_EQ(found.value, 2);

    // read-only palette over a constexpr table
    static constexpr rgb888 table[4] = {rgb888(0, 0, 0), rgb888(255, 0, 0), rgb888(0, 255, 0), rgb888(0, 0, 255)};
    const_palette<ipx, rgb888> cp(table);
    cp.nearest(rgb888(10, 10, 240), &found);
    CHECK_EQ(found.value, 3);

    // conversions through a target's palette
    static_bitmap<ipx, 2, 2, const_palette<ipx, rgb888>> ib(&cp);
    ipx out;
    CHECK(convert_palette_from(ib, rgb565(31, 0, 0), &out) == gfx_result::success);
    CHECK_EQ(out.value, 1);
    rgb565 back;
    CHECK(convert_palette_to(ib, ipx(2), &back) == gfx_result::success);
    CHECK(back == rgb565(0, 63, 0));
    bitmap<ipx, const_palette<ipx, rgb888>> no_pal(size16(1, 1), ib.buffer().data);
    CHECK(convert_palette_to(no_pal, ipx(2), &back) == gfx_result::no_palette);

    // grayscale palette is an identity mapping
    gsc_palette<4> gp;
    gsc_palette<4>::pixel_type gi;
    gp.nearest(gsc_pixel<4>(11), &gi);
    CHECK_EQ(gi.value, 11);
}

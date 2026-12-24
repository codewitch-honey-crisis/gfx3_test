// uix's tests. Pass part of a test's name to run only those that have it.
#include <uix.hpp>

#include "test_harness.hpp"

TEST(core_version) {
    const gfx::gfx_version v = uix::version();
    CHECK_EQ(v.major, UIX_VERSION_MAJOR);
    CHECK_EQ(v.minor, UIX_VERSION_MINOR);
    CHECK_EQ(gfx::version().major, 3);
}

// what a control draws on: a surface of the frame at any depth, always one type
TEST(core_nested_controls_share_a_type) {
    using frame_type = gfx::static_bitmap<gfx::rgb_pixel<16>, 40, 30>;
    using target = gfx::surface<frame_type>;
    using ink = gfx::color<gfx::rgb_pixel<16>>;
    static frame_type frame;
    const gfx::srect16 panel(5, 5, 24, 19), button(15, 12, 34, 26);  // it hangs off the panel
    target outer(frame, panel);
    target inner(frame, button, outer.target_bounds());
    CHECK(gfx::draw::filled_rectangle(inner, inner.bounds(), ink::white) == gfx::gfx_result::success);
    CHECK(frame.point(gfx::point16(24, 19)) == ink::white);
    CHECK(frame.point(gfx::point16(25, 19)) == ink::black);
    CHECK(frame.point(gfx::point16(24, 20)) == ink::black);
}

int main(int argc, char** argv) { return test::run_all(argc > 1 ? argv[1] : nullptr); }

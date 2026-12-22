#include <gfx.hpp>

using namespace gfx;

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    // rgb_pixel<endian::big,16> is shorthand for below
    using rgb565_be = pixel<endian::big,
            channel_traits<channel_name::R,5>,
            channel_traits<channel_name::G,6>,
            channel_traits<channel_name::B,5>>;
    auto bmp = create_bitmap<rgb565_be>(size16(64, 64));
    if (!bmp.initialized()) return 1;
    bmp.clear(bmp.bounds());
    free_bitmap(bmp);
    return 0;
}

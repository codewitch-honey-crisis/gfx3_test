#include <gfx.hpp>

using namespace gfx;

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    auto bmp = create_bitmap<rgb_pixel<16>>(size16(64, 64));
    if (!bmp.initialized()) return 1;
    bmp.clear(bmp.bounds());
    free_bitmap(bmp);
    return 0;
}

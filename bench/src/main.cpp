// Desktop runner for the shared bench cases (bench_cases.hpp). Also writes
// out/<case>_aa.bmp and out/<case>_canvas.bmp so the shapes can be checked by eye.
//
// usage: gfx_bench [milliseconds-per-measurement]   (default 300)
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <string>

#include "bench_cases.hpp"

using namespace gfx;
using namespace bench;

static void write_bmp(const bmp_t& bmp, const std::string& path) {
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return;
    const int w = bmp.dimensions().width, h = bmp.dimensions().height;
    const int padn = (4 - (w * 3) % 4) % 4;
    const uint32_t img = (uint32_t)(w * 3 + padn) * (uint32_t)h;
    uint8_t hdr[54] = {'B', 'M'};
    auto p32 = [&](int o, uint32_t v) { for (int i = 0; i < 4; ++i) hdr[o + i] = (uint8_t)(v >> (8 * i)); };
    p32(2, 54 + img); p32(10, 54); p32(14, 40); p32(18, (uint32_t)w); p32(22, (uint32_t)-h);
    hdr[26] = 1; hdr[28] = 24; p32(34, img);
    fwrite(hdr, 1, 54, f);
    const uint8_t pad[3] = {0, 0, 0};
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            rgb_pixel<24> c;
            convert(bmp.point(point16(x, y)), &c);
            const uint8_t b[3] = {(uint8_t)c.channel<2>(), (uint8_t)c.channel<1>(), (uint8_t)c.channel<0>()};
            fwrite(b, 1, 3, f);
        }
        fwrite(pad, 1, padn, f);
    }
    fclose(f);
}

static std::string slug(const char* name) {
    std::string s;
    for (const char* p = name; *p; ++p) {
        const char c = *p;
        s += ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) ? c : '_';
    }
    return s;
}

int main(int argc, char** argv) {
    const double ms = argc > 1 ? atof(argv[1]) : 300.0;
    std::error_code ec;
    std::filesystem::create_directories("out", ec);
    init_geometry();

    void* mem = malloc(bmp_t::sizeof_buffer(k_dim));
    if (!mem) { puts("out of memory"); return 1; }
    bmp_t bmp(k_dim, mem);

    canvas cvs(k_dim);
    if (gfx_result::success != cvs.initialize() || gfx_result::success != draw::canvas(bmp, cvs)) {
        puts("canvas init failed");
        return 1;
    }
    auto now_ns = [] {
        return (int64_t)std::chrono::duration_cast<std::chrono::nanoseconds>(
                   std::chrono::steady_clock::now().time_since_epoch()).count();
    };
    run_all(bmp, cvs, now_ns, (int64_t)(ms * 1e6), [] {}, [&](const bench_case& bc) {
        const std::string base = "out/" + slug(bc.name);
        bmp.fill(bmp.bounds(), color<px_t>::white);
        bc.aa(bmp, nullptr);
        write_bmp(bmp, base + "_aa.bmp");
        bmp.fill(bmp.bounds(), color<px_t>::white);
        bc.cv(cvs);
        write_bmp(bmp, base + "_canvas.bmp");
    });
    free(mem);
    return 0;
}

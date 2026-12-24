// The desktop runner: prints the table, writes out/bench_<lib>.csv for
// ../bench/collate.py, and saves each frame as out/<lib>_<case>.bmp.
// usage: gfx2_espmon | gfx3_espmon [milliseconds-per-case [filter]]
#ifndef ESPMON_DESKTOP_MAIN_HPP
#define ESPMON_DESKTOP_MAIN_HPP
#include <stdlib.h>

#include <type_traits>

#include "bench_desktop.hpp"

inline int espmon_main(int argc, char** argv) {
    const double ms = argc > 1 ? atof(argv[1]) : 300.0;
    std::error_code ec;
    std::filesystem::create_directories("out", ec);
    void* const mem = malloc(bench::buffer_bytes());
    void* const sram_mem = malloc(bench::sram_buffer_bytes());
    if (!mem || !sram_mem) return 1;
    static bench::reporter rep(bench::k_lib, bench::desktop_target());
    rep.begin(bench::k_description);
    auto ctx = bench::make_context(rep, bench::desktop_now_ns, (int64_t)(ms * 1e6), [] {}, argc > 2 ? argv[2] : nullptr);
    const bool ok = bench::run_all(mem, sram_mem, ctx, [](const char* name, const char*, const auto& bmp) {
        bench::write_bmp(std::string("out/") + bench::k_lib + "_" + bench::slug(name) + ".bmp", bmp.dimensions().width, bmp.dimensions().height, [&](int x, int y) {
            typename std::remove_const_t<std::remove_reference_t<decltype(bmp)>>::pixel_type px;
            bmp.point(gfx::point16(uint16_t(x), uint16_t(y)), &px);
            gfx::rgb_pixel<24> c;
            convert(px, &c);
            return (uint32_t(c.template channel<0>()) << 16) | (uint32_t(c.template channel<1>()) << 8) | uint32_t(c.template channel<2>());
        });
    });
    if (!ok) return 1;
    printf("\nwrote %s\n", bench::write_csv(rep).c_str());
    return 0;
}
#endif

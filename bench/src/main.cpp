// gfx 2.x desktop bench runner (cases in bench_cases.hpp). Prints the table,
// writes out/bench_gfx2.csv for collate.py, and saves each case's image as
// out/gfx2_<case>[_<variant>].bmp to compare by eye with the gfx3 run.
//
// usage: gfx2_bench [milliseconds-per-case [filter]]   (default 300; filter keeps
//        cases whose group or name contains the text)
#include <cstdlib>

#include "bench_cases.hpp"
#include "bench_desktop.hpp"

using namespace gfx;

int main(int argc, char** argv) {
    const double ms = argc > 1 ? atof(argv[1]) : 300.0;
    std::error_code ec;
    std::filesystem::create_directories("out", ec);

    void* mem = malloc(bench::buffer_bytes());
    void* sram_mem = malloc(bench::sram_buffer_bytes());
    if (!mem || !sram_mem) {
        puts("out of memory");
        return 1;
    }
    bench::reporter rep(bench::k_lib, bench::desktop_target());
    rep.begin(bench::k_description);
    auto ctx = bench::make_context(rep, bench::desktop_now_ns, (int64_t)(ms * 1e6), [] {}, argc > 2 ? argv[2] : nullptr);
    const bool ok = bench::run_all(mem, sram_mem, ctx, [](const char* name, const char* variant, const bench::bmp_t& bmp) {
        std::string path = std::string("out/") + bench::k_lib + "_" + bench::slug(name);
        if (*variant) path += "_" + bench::slug(variant);
        bench::write_bmp(path + ".bmp", bmp.dimensions().width, bmp.dimensions().height, [&](int x, int y) {
            rgb_pixel<24> c;
            convert(bmp.point(point16(uint16_t(x), uint16_t(y))), &c);
            return (uint32_t(c.channel<0>()) << 16) | (uint32_t(c.channel<1>()) << 8) | uint32_t(c.channel<2>());
        });
    });
    free(mem);
    free(sram_mem);
    if (!ok) return 1;
    const std::string csv = bench::write_csv(rep);
    printf("\nwrote %s\n", csv.empty() ? "(could not write the csv)" : csv.c_str());
    if (!getenv("GFX_BENCH_COMPARE")) printf("This was %s only. To run both libraries and see them side by side:\n"
           "  cmake --build <bench build folder> --config Release --target compare\n",
           bench::k_lib);
    return 0;
}

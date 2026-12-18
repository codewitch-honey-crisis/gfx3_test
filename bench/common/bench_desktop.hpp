// Desktop-only helpers shared by the gfx2 and gfx3 runners: the target name,
// a monotonic clock, a 24-bit BMP writer and the CSV file. No gfx dependency.
#ifndef GFX_BENCH_DESKTOP_HPP
#define GFX_BENCH_DESKTOP_HPP
#include <chrono>
#include <filesystem>
#include <string>

#include "bench_report.hpp"

namespace bench {
// names the compiler, so desktop runs of gfx2 and gfx3 built with the same
// compiler collate together
inline const char* desktop_target() {
#if defined(__clang__)
    return "desktop-clang";
#elif defined(_MSC_VER)
    return "desktop-msvc";
#elif defined(__GNUC__)
    return "desktop-gcc";
#else
    return "desktop";
#endif
}

inline int64_t desktop_now_ns() {
    return (int64_t)std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

// a case name made safe for a file name
inline std::string slug(const char* name) {
    std::string s;
    for (const char* p = name; *p; ++p) {
        const char c = *p;
        s += ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) ? c : '_';
    }
    return s;
}

// writes a 24-bit top-down BMP; rgb(x, y) returns 0xRRGGBB
template <typename Rgb>
bool write_bmp(const std::string& path, int w, int h, Rgb rgb) {
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return false;
    const int padn = (4 - (w * 3) % 4) % 4;
    const uint32_t img = (uint32_t)(w * 3 + padn) * (uint32_t)h;
    uint8_t hdr[54] = {'B', 'M'};
    auto p32 = [&](int o, uint32_t v) {
        for (int i = 0; i < 4; ++i) hdr[o + i] = (uint8_t)(v >> (8 * i));
    };
    p32(2, 54 + img);
    p32(10, 54);
    p32(14, 40);
    p32(18, (uint32_t)w);
    p32(22, (uint32_t)-h);
    hdr[26] = 1;
    hdr[28] = 24;
    p32(34, img);
    fwrite(hdr, 1, 54, f);
    const uint8_t pad[3] = {0, 0, 0};
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const uint32_t c = rgb(x, y);
            const uint8_t b[3] = {(uint8_t)c, (uint8_t)(c >> 8), (uint8_t)(c >> 16)};
            fwrite(b, 1, 3, f);
        }
        fwrite(pad, 1, (size_t)padn, f);
    }
    fclose(f);
    return true;
}

// writes the reporter's CSV to out/bench_<lib>.csv; returns the path
inline std::string write_csv(const reporter& rep) {
    const std::string path = std::string("out/bench_") + rep.lib() + ".csv";
    FILE* f = fopen(path.c_str(), "w");
    if (!f) return std::string();
    rep.csv([&](const char* line) { fprintf(f, "%s\n", line); });
    fclose(f);
    return path;
}
}  // namespace bench
#endif

// The cases on a PC: to see that both libraries draw the same thing (its times say little
// about a device's). Writes out/<group>_<case>_<lib>.ppm. See README.md.
#ifndef ARDUINO
#define BENCH_CSV_LIVE  // (its rows say which library)
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

#include "runner.hpp"

namespace cmp {
void* scratch_alloc(size_t bytes) { return malloc(bytes); }
void scratch_free(void* p) { free(p); }
}  // namespace cmp

int main(int argc, char** argv) {
    static uint8_t strip[cmp::k_strip_bytes], screen[cmp::k_screen_bytes];
    std::filesystem::create_directories("out");
    std::map<std::string, std::vector<uint8_t>> pictures;
    const auto now = [] { return int64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count()); };
    cmp::run_all(
        strip, screen, "desktop", now, int64_t((argc > 1 ? atof(argv[1]) : 20) * 1e6), [] {},
        [&](const char* group, const char* name, const char* lib, const cmp::window& w) {
            std::string file = std::string("out/") + group + "_" + name + "_" + lib + ".ppm";
            for (char& c : file)
                if (c == ' ' || c == ':' || c == '%' || c == '(' || c == ')') c = '-';
            std::vector<uint8_t>& p = pictures[file];
            if (p.empty()) p.assign(320 * 240 * 3, 128);
            const uint16_t* from = reinterpret_cast<const uint16_t*>(w.pixels);
            for (int y = w.y; y < w.y + w.h; ++y) {
                for (int x = w.x; x < w.x + w.w; ++x, ++from) {
                    uint8_t* const d = &p[size_t(y * 320 + x) * 3];
                    d[0] = uint8_t((*from >> 11) * 255 / 31);
                    d[1] = uint8_t((*from >> 5 & 63) * 255 / 63);
                    d[2] = uint8_t((*from & 31) * 255 / 31);
                }
            }
        },
        argc > 2 ? argv[2] : nullptr);
    for (const auto& [file, p] : pictures) {
        if (FILE* f = fopen(file.c_str(), "wb")) {
            fprintf(f, "P6 320 240 255\n");
            fwrite(p.data(), 1, p.size(), f);
            fclose(f);
        }
    }
}
#endif

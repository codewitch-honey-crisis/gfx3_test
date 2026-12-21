#include <gfx_encoding.hpp>
namespace gfx {
namespace {
// Unicode for bytes 128 to 255
const uint16_t cp437_high[128] GFX_PROGMEM = {
    0x00C7, 0x00FC, 0x00E9, 0x00E2, 0x00E4, 0x00E0, 0x00E5, 0x00E7, 0x00EA, 0x00EB, 0x00E8, 0x00EF,
    0x00EE, 0x00EC, 0x00C4, 0x00C5, 0x00C9, 0x00E6, 0x00C6, 0x00F4, 0x00F6, 0x00F2, 0x00FB, 0x00F9,
    0x00FF, 0x00D6, 0x00DC, 0x00A2, 0x00A3, 0x00A5, 0x20A7, 0x0192, 0x00E1, 0x00ED, 0x00F3, 0x00FA,
    0x00F1, 0x00D1, 0x00AA, 0x00BA, 0x00BF, 0x2310, 0x00AC, 0x00BD, 0x00BC, 0x00A1, 0x00AB, 0x00BB,
    0x2591, 0x2592, 0x2593, 0x2502, 0x2524, 0x2561, 0x2562, 0x2556, 0x2555, 0x2563, 0x2551, 0x2557,
    0x255D, 0x255C, 0x255B, 0x2510, 0x2514, 0x2534, 0x252C, 0x251C, 0x2500, 0x253C, 0x255E, 0x255F,
    0x255A, 0x2554, 0x2569, 0x2566, 0x2560, 0x2550, 0x256C, 0x2567, 0x2568, 0x2564, 0x2565, 0x2559,
    0x2558, 0x2552, 0x2553, 0x256B, 0x256A, 0x2518, 0x250C, 0x2588, 0x2584, 0x258C, 0x2590, 0x2580,
    0x03B1, 0x00DF, 0x0393, 0x03C0, 0x03A3, 0x03C3, 0x00B5, 0x03C4, 0x03A6, 0x0398, 0x03A9, 0x03B4,
    0x221E, 0x03C6, 0x03B5, 0x2229, 0x2261, 0x00B1, 0x2265, 0x2264, 0x2320, 0x2321, 0x00F7, 0x2248,
    0x00B0, 0x2219, 0x00B7, 0x221A, 0x207F, 0x00B2, 0x25A0, 0x00A0,
};
// Unicode for the symbols at bytes 1 to 31
const uint16_t cp437_low[31] GFX_PROGMEM = {
    0x263A, 0x263B, 0x2665, 0x2666, 0x2663, 0x2660, 0x2022, 0x25D8, 0x25CB, 0x25D9, 0x2642, 0x2640,
    0x266A, 0x266B, 0x263C, 0x25BA, 0x25C4, 0x2195, 0x203C, 0x00B6, 0x00A7, 0x25AC, 0x21A8, 0x2191,
    0x2193, 0x2192, 0x2190, 0x221F, 0x2194, 0x25B2, 0x25BC,
};
// Unicode for bytes 128 to 159; the rest are Latin-1
const uint16_t cp1252_high[32] GFX_PROGMEM = {
    0x20AC, 0x0081, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021, 0x02C6, 0x2030, 0x0160, 0x2039,
    0x0152, 0x008D, 0x017D, 0x008F, 0x0090, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014,
    0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0x009D, 0x017E, 0x0178,
};
// (GFX_TABLE_AT needs the table's own name: a pointer won't do in flash)
uint16_t oem_high(int i) { return GFX_TABLE_AT(cp437_high, i); }
uint16_t oem_low(int i) { return GFX_TABLE_AT(cp437_low, i); }
uint16_t ansi_high(int i) { return GFX_TABLE_AT(cp1252_high, i); }
int find(uint16_t (*table)(int), int count, int32_t codepoint) {
    for (int i = 0; i < count; ++i) {
        if (int32_t(table(i)) == codepoint) return i;
    }
    return -1;
}
class page_encoder final : public text_encoder {
    bool m_oem;

   public:
    constexpr explicit page_encoder(bool oem) : m_oem(oem) {}
    text_result to_utf32(const void* in, int32_t* out_codepoint, size_t* in_out_length) const override {
        if (in == nullptr || out_codepoint == nullptr || in_out_length == nullptr) return text_result::invalid_argument;
        const uint8_t b = *static_cast<const uint8_t*>(in);
        *in_out_length = 1;
        *out_codepoint = b;
        if (m_oem && b >= 128) {
            *out_codepoint = oem_high(b - 128);
        } else if (!m_oem && b >= 128 && b < 160) {
            *out_codepoint = ansi_high(b - 128);
        }
        return text_result::success;
    }
    text_result from_utf32(int32_t codepoint, void* out, size_t* in_out_length) const override {
        if (in_out_length == nullptr) return text_result::invalid_argument;
        int b = -1;
        if (codepoint >= 0 && codepoint < 128) {
            b = int(codepoint);
        } else if (m_oem) {
            b = find(oem_high, 128, codepoint);
            if (b >= 0) {
                b += 128;
            } else {
                b = find(oem_low, 31, codepoint);
                if (b >= 0) ++b;
                if (codepoint == 0x2302) b = 127;
            }
        } else if (codepoint >= 160 && codepoint < 256) {
            b = int(codepoint);
        } else {
            b = find(ansi_high, 32, codepoint);
            if (b >= 0) b += 128;
        }
        if (b < 0) {
            *in_out_length = 0;
            return text_result::invalid_format;
        }
        const size_t room = *in_out_length;
        *in_out_length = 1;
        if (room < 1) return text_result::out_of_space;
        if (out == nullptr) return text_result::invalid_argument;
        *static_cast<uint8_t*>(out) = uint8_t(b);
        return text_result::success;
    }
    size_t sequence_length(const void*) const override { return 1; }
    size_t min_length() const override { return 1; }
    size_t max_length() const override { return 1; }
    const char* name() const override { return m_oem ? "cp437" : "windows-1252"; }
};
const page_encoder s_cp437(true);
const page_encoder s_cp1252(false);
}  // namespace
const text_encoder& code_page::cp437 = s_cp437;
const text_encoder& code_page::cp1252 = s_cp1252;
}  // namespace gfx

// What the text cases write, and in which fonts: the same for gfx2 and gfx3.
// No gfx dependency.
#ifndef GFX_BENCH_TEXT_HPP
#define GFX_BENCH_TEXT_HPP
#include "../../test_fonts/test_fonts.hpp"
namespace bench {
static constexpr const char* k_label = "Settings 12:45";
// Lines that fit 310 pixels in either font: 2.x starts a wrapped line with the
// space it broke at, and gfx3 doesn't, so only text that isn't wrapped can
// come out the same.
static constexpr const char* k_paragraph =
    "The quick brown fox jumps over the lazy\n"
    "dog. Pack my box with five dozen liquor\n"
    "jugs! How vexingly quick daft zebras\n"
    "jump; 0123456789 (sphinx of black\n"
    "quartz) judge my vow? #42 & 100% =\n"
    "fine, \"quoted\" and [bracketed] text.\n"
    "Heater: 72.5 F  Fan: 40%  Pump: on\n"
    "Jackdaws love my big sphinx of quartz.\n"
    "We promptly judged antique ivory\n"
    "buckles for the next prize.";
// the first three of those, for the 48-row strip
static constexpr const char* k_lines =
    "The quick brown fox jumps over the lazy\n"
    "dog. Pack my box with five dozen liquor\n"
    "jugs! How vexingly quick daft zebras";
// the same with nothing broken by hand, for gfx3's own wrapping
static constexpr const char* k_flowing =
    "The quick brown fox jumps over the lazy dog. Pack my box with five dozen liquor jugs! How vexingly quick "
    "daft zebras jump; 0123456789 (sphinx of black quartz) judge my vow? #42 & 100% = fine, \"quoted\" and "
    "[bracketed] text. Heater: 72.5 F  Fan: 40%  Pump: on Jackdaws love my big sphinx of quartz. We promptly "
    "judged antique ivory buckles for the next prize.";
}  // namespace bench
#endif

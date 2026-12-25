#ifndef UIX_THEME_HPP
#define UIX_THEME_HPP
/// @file uix_theme.hpp
/// How controls look.
#include "uix_core.hpp"

namespace uix {
/// @brief Which way a control runs.
enum struct orientation : uint8_t {
    /// @brief Left to right.
    horizontal,
    /// @brief Bottom to top.
    vertical
};

/// @brief How a control looks in one state. To change a thing or two, copy one that there is:
///
///     static uix::control_theme mine = uix::default_theme;
///     mine.normal.accent = uix::uix_pixel(255, 128, 0, 255);
///     main_panel.theme(&mine);
struct control_style final {
    /// @brief What it's on: a button's face, a slider's track.
    uix_pixel background;
    /// @brief Its outline.
    uix_pixel border;
    /// @brief Text and icons.
    uix_pixel foreground;
    /// @brief What stands out: the filled part of a slider, a switch that's on.
    uix_pixel accent;
    /// @brief What's held: the end of a slider, the round part of a switch.
    uix_pixel handle;
    /// @brief The outline's width in pixels, or 0 for none.
    uint8_t border_width;
    /// @brief The corners' radius in pixels: 0 for square ones, and 255 for as round as can be.
    uint8_t radius;
};
/// @brief How a control looks. One theme does for all of them, and can be constexpr, in flash.
struct control_theme final {
    /// @brief When nothing's happening to it.
    control_style normal;
    /// @brief While it's pressed.
    control_style pressed;
    /// @brief When it isn't enabled(), or something that it's in isn't.
    control_style disabled;
};
/// @brief The theme of controls that aren't given one, and aren't in anything that has one: light on dark.
inline constexpr control_theme default_theme = {
    {uix_pixel(44, 50, 60, 255), uix_pixel(84, 94, 110, 255), uix_pixel(240, 244, 248, 255), uix_pixel(33, 150, 243, 255), uix_pixel(250, 250, 250, 255), 1, 6},
    {uix_pixel(25, 103, 170, 255), uix_pixel(33, 150, 243, 255), uix_pixel(255, 255, 255, 255), uix_pixel(66, 170, 255, 255), uix_pixel(200, 228, 255, 255), 1, 6},
    {uix_pixel(32, 35, 41, 255), uix_pixel(52, 57, 66, 255), uix_pixel(104, 112, 124, 255), uix_pixel(72, 82, 94, 255), uix_pixel(112, 120, 132, 255), 1, 6},
};
/// @brief The same, dark on light.
inline constexpr control_theme light_theme = {
    {uix_pixel(228, 232, 238, 255), uix_pixel(176, 184, 196, 255), uix_pixel(28, 32, 38, 255), uix_pixel(25, 118, 210, 255), uix_pixel(255, 255, 255, 255), 1, 6},
    {uix_pixel(173, 210, 247, 255), uix_pixel(25, 118, 210, 255), uix_pixel(10, 14, 20, 255), uix_pixel(13, 92, 172, 255), uix_pixel(236, 246, 255, 255), 1, 6},
    {uix_pixel(240, 242, 245, 255), uix_pixel(214, 219, 226, 255), uix_pixel(160, 168, 178, 255), uix_pixel(190, 198, 208, 255), uix_pixel(248, 249, 251, 255), 1, 6},
};
}  // namespace uix
#endif

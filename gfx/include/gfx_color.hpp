#ifndef GFX_COLOR_HPP
#define GFX_COLOR_HPP
/// @file gfx_color.hpp
/// Named colors (the X11/CSS set) for any non-indexed pixel type.
///
///     auto c = color<rgb_pixel<16>>::cornflower_blue;
///
/// Each color is computed at compile time from exact 8-bit RGB values.
#include "gfx_pixel.hpp"

namespace gfx {
/// @brief Named colors for PixelType. PixelType must not be indexed.
template <typename PixelType>
struct color final {
    /// @brief The pixel type the colors are expressed in.
    using pixel_type = PixelType;
    /// @brief The type the colors are defined in before conversion.
    using source_type = rgb_pixel<24>;
    /// @brief All channels zero: transparent for pixels with alpha, black otherwise.
    static constexpr PixelType transparent = PixelType::from_logical(0);
    /// @brief alice blue (#F0F8FF).
    static constexpr PixelType alice_blue = convert<PixelType>(source_type(240, 248, 255));
    /// @brief antique white (#FAEBD7).
    static constexpr PixelType antique_white = convert<PixelType>(source_type(250, 235, 215));
    /// @brief aqua (#00FFFF).
    static constexpr PixelType aqua = convert<PixelType>(source_type(0, 255, 255));
    /// @brief aquamarine (#7FFFD4).
    static constexpr PixelType aquamarine = convert<PixelType>(source_type(127, 255, 212));
    /// @brief azure (#F0FFFF).
    static constexpr PixelType azure = convert<PixelType>(source_type(240, 255, 255));
    /// @brief beige (#F5F5DC).
    static constexpr PixelType beige = convert<PixelType>(source_type(245, 245, 220));
    /// @brief bisque (#FFE4C4).
    static constexpr PixelType bisque = convert<PixelType>(source_type(255, 228, 196));
    /// @brief black (#000000).
    static constexpr PixelType black = convert<PixelType>(source_type(0, 0, 0));
    /// @brief blanched almond (#FFEBCD).
    static constexpr PixelType blanched_almond = convert<PixelType>(source_type(255, 235, 205));
    /// @brief blue (#0000FF).
    static constexpr PixelType blue = convert<PixelType>(source_type(0, 0, 255));
    /// @brief blue violet (#8A2BE2).
    static constexpr PixelType blue_violet = convert<PixelType>(source_type(138, 43, 226));
    /// @brief brown (#A52A2A).
    static constexpr PixelType brown = convert<PixelType>(source_type(165, 42, 42));
    /// @brief burly wood (#DEB887).
    static constexpr PixelType burly_wood = convert<PixelType>(source_type(222, 184, 135));
    /// @brief cadet blue (#5F9EA0).
    static constexpr PixelType cadet_blue = convert<PixelType>(source_type(95, 158, 160));
    /// @brief chartreuse (#7FFF00).
    static constexpr PixelType chartreuse = convert<PixelType>(source_type(127, 255, 0));
    /// @brief chocolate (#D2691E).
    static constexpr PixelType chocolate = convert<PixelType>(source_type(210, 105, 30));
    /// @brief coral (#FF7F50).
    static constexpr PixelType coral = convert<PixelType>(source_type(255, 127, 80));
    /// @brief cornflower blue (#6495ED).
    static constexpr PixelType cornflower_blue = convert<PixelType>(source_type(100, 149, 237));
    /// @brief cornsilk (#FFF8DC).
    static constexpr PixelType cornsilk = convert<PixelType>(source_type(255, 248, 220));
    /// @brief crimson (#DC143C).
    static constexpr PixelType crimson = convert<PixelType>(source_type(220, 20, 60));
    /// @brief cyan (#00FFFF).
    static constexpr PixelType cyan = convert<PixelType>(source_type(0, 255, 255));
    /// @brief dark blue (#00008B).
    static constexpr PixelType dark_blue = convert<PixelType>(source_type(0, 0, 139));
    /// @brief dark cyan (#008B8B).
    static constexpr PixelType dark_cyan = convert<PixelType>(source_type(0, 139, 139));
    /// @brief dark goldenrod (#B8860B).
    static constexpr PixelType dark_goldenrod = convert<PixelType>(source_type(184, 134, 11));
    /// @brief dark gray (#A9A9A9).
    static constexpr PixelType dark_gray = convert<PixelType>(source_type(169, 169, 169));
    /// @brief dark green (#006400).
    static constexpr PixelType dark_green = convert<PixelType>(source_type(0, 100, 0));
    /// @brief dark khaki (#BDB76B).
    static constexpr PixelType dark_khaki = convert<PixelType>(source_type(189, 183, 107));
    /// @brief dark magenta (#8B008B).
    static constexpr PixelType dark_magenta = convert<PixelType>(source_type(139, 0, 139));
    /// @brief dark olive green (#556B2F).
    static constexpr PixelType dark_olive_green = convert<PixelType>(source_type(85, 107, 47));
    /// @brief dark orange (#FF8C00).
    static constexpr PixelType dark_orange = convert<PixelType>(source_type(255, 140, 0));
    /// @brief dark orchid (#9932CC).
    static constexpr PixelType dark_orchid = convert<PixelType>(source_type(153, 50, 204));
    /// @brief dark red (#8B0000).
    static constexpr PixelType dark_red = convert<PixelType>(source_type(139, 0, 0));
    /// @brief dark salmon (#E9967A).
    static constexpr PixelType dark_salmon = convert<PixelType>(source_type(233, 150, 122));
    /// @brief dark sea green (#8FBC8B).
    static constexpr PixelType dark_sea_green = convert<PixelType>(source_type(143, 188, 139));
    /// @brief dark slate blue (#483D8B).
    static constexpr PixelType dark_slate_blue = convert<PixelType>(source_type(72, 61, 139));
    /// @brief dark slate gray (#2F4F4F).
    static constexpr PixelType dark_slate_gray = convert<PixelType>(source_type(47, 79, 79));
    /// @brief dark turquoise (#00CED1).
    static constexpr PixelType dark_turquoise = convert<PixelType>(source_type(0, 206, 209));
    /// @brief dark violet (#9400D3).
    static constexpr PixelType dark_violet = convert<PixelType>(source_type(148, 0, 211));
    /// @brief deep pink (#FF1493).
    static constexpr PixelType deep_pink = convert<PixelType>(source_type(255, 20, 147));
    /// @brief deep sky blue (#00BFFF).
    static constexpr PixelType deep_sky_blue = convert<PixelType>(source_type(0, 191, 255));
    /// @brief dim gray (#696969).
    static constexpr PixelType dim_gray = convert<PixelType>(source_type(105, 105, 105));
    /// @brief dodger blue (#1E90FF).
    static constexpr PixelType dodger_blue = convert<PixelType>(source_type(30, 144, 255));
    /// @brief firebrick (#B22222).
    static constexpr PixelType firebrick = convert<PixelType>(source_type(178, 34, 34));
    /// @brief floral white (#FFFAF0).
    static constexpr PixelType floral_white = convert<PixelType>(source_type(255, 250, 240));
    /// @brief forest green (#228B22).
    static constexpr PixelType forest_green = convert<PixelType>(source_type(34, 139, 34));
    /// @brief fuchsia (#FF00FF).
    static constexpr PixelType fuchsia = convert<PixelType>(source_type(255, 0, 255));
    /// @brief gainsboro (#DCDCDC).
    static constexpr PixelType gainsboro = convert<PixelType>(source_type(220, 220, 220));
    /// @brief ghost white (#F8F8FF).
    static constexpr PixelType ghost_white = convert<PixelType>(source_type(248, 248, 255));
    /// @brief gold (#FFD700).
    static constexpr PixelType gold = convert<PixelType>(source_type(255, 215, 0));
    /// @brief goldenrod (#DAA520).
    static constexpr PixelType goldenrod = convert<PixelType>(source_type(218, 165, 32));
    /// @brief gray (#808080).
    static constexpr PixelType gray = convert<PixelType>(source_type(128, 128, 128));
    /// @brief green (#008000).
    static constexpr PixelType green = convert<PixelType>(source_type(0, 128, 0));
    /// @brief green yellow (#ADFF2F).
    static constexpr PixelType green_yellow = convert<PixelType>(source_type(173, 255, 47));
    /// @brief honeydew (#F0FFF0).
    static constexpr PixelType honeydew = convert<PixelType>(source_type(240, 255, 240));
    /// @brief hot pink (#FF69B4).
    static constexpr PixelType hot_pink = convert<PixelType>(source_type(255, 105, 180));
    /// @brief indian red (#CD5C5C).
    static constexpr PixelType indian_red = convert<PixelType>(source_type(205, 92, 92));
    /// @brief indigo (#4B0082).
    static constexpr PixelType indigo = convert<PixelType>(source_type(75, 0, 130));
    /// @brief ivory (#FFFFF0).
    static constexpr PixelType ivory = convert<PixelType>(source_type(255, 255, 240));
    /// @brief khaki (#F0E68C).
    static constexpr PixelType khaki = convert<PixelType>(source_type(240, 230, 140));
    /// @brief lavender (#E6E6FA).
    static constexpr PixelType lavender = convert<PixelType>(source_type(230, 230, 250));
    /// @brief lavender blush (#FFF0F5).
    static constexpr PixelType lavender_blush = convert<PixelType>(source_type(255, 240, 245));
    /// @brief lawn green (#7CFC00).
    static constexpr PixelType lawn_green = convert<PixelType>(source_type(124, 252, 0));
    /// @brief lemon chiffon (#FFFACD).
    static constexpr PixelType lemon_chiffon = convert<PixelType>(source_type(255, 250, 205));
    /// @brief light blue (#ADD8E6).
    static constexpr PixelType light_blue = convert<PixelType>(source_type(173, 216, 230));
    /// @brief light coral (#F08080).
    static constexpr PixelType light_coral = convert<PixelType>(source_type(240, 128, 128));
    /// @brief light cyan (#E0FFFF).
    static constexpr PixelType light_cyan = convert<PixelType>(source_type(224, 255, 255));
    /// @brief light goldenrod yellow (#FAFAD2).
    static constexpr PixelType light_goldenrod_yellow = convert<PixelType>(source_type(250, 250, 210));
    /// @brief light green (#90EE90).
    static constexpr PixelType light_green = convert<PixelType>(source_type(144, 238, 144));
    /// @brief light gray (#D3D3D3).
    static constexpr PixelType light_gray = convert<PixelType>(source_type(211, 211, 211));
    /// @brief light pink (#FFB6C1).
    static constexpr PixelType light_pink = convert<PixelType>(source_type(255, 182, 193));
    /// @brief light salmon (#FFA07A).
    static constexpr PixelType light_salmon = convert<PixelType>(source_type(255, 160, 122));
    /// @brief light sea green (#20B2AA).
    static constexpr PixelType light_sea_green = convert<PixelType>(source_type(32, 178, 170));
    /// @brief light sky blue (#87CEFA).
    static constexpr PixelType light_sky_blue = convert<PixelType>(source_type(135, 206, 250));
    /// @brief light slate gray (#778899).
    static constexpr PixelType light_slate_gray = convert<PixelType>(source_type(119, 136, 153));
    /// @brief light steel blue (#B0C4DE).
    static constexpr PixelType light_steel_blue = convert<PixelType>(source_type(176, 196, 222));
    /// @brief light yellow (#FFFFE0).
    static constexpr PixelType light_yellow = convert<PixelType>(source_type(255, 255, 224));
    /// @brief lime (#00FF00).
    static constexpr PixelType lime = convert<PixelType>(source_type(0, 255, 0));
    /// @brief lime green (#32CD32).
    static constexpr PixelType lime_green = convert<PixelType>(source_type(50, 205, 50));
    /// @brief linen (#FAF0E6).
    static constexpr PixelType linen = convert<PixelType>(source_type(250, 240, 230));
    /// @brief magenta (#FF00FF).
    static constexpr PixelType magenta = convert<PixelType>(source_type(255, 0, 255));
    /// @brief maroon (#800000).
    static constexpr PixelType maroon = convert<PixelType>(source_type(128, 0, 0));
    /// @brief medium aquamarine (#66CDAA).
    static constexpr PixelType medium_aquamarine = convert<PixelType>(source_type(102, 205, 170));
    /// @brief medium blue (#0000CD).
    static constexpr PixelType medium_blue = convert<PixelType>(source_type(0, 0, 205));
    /// @brief medium orchid (#BA55D3).
    static constexpr PixelType medium_orchid = convert<PixelType>(source_type(186, 85, 211));
    /// @brief medium purple (#9370DB).
    static constexpr PixelType medium_purple = convert<PixelType>(source_type(147, 112, 219));
    /// @brief medium sea green (#3CB371).
    static constexpr PixelType medium_sea_green = convert<PixelType>(source_type(60, 179, 113));
    /// @brief medium slate blue (#7B68EE).
    static constexpr PixelType medium_slate_blue = convert<PixelType>(source_type(123, 104, 238));
    /// @brief medium spring green (#00FA9A).
    static constexpr PixelType medium_spring_green = convert<PixelType>(source_type(0, 250, 154));
    /// @brief medium turquoise (#48D1CC).
    static constexpr PixelType medium_turquoise = convert<PixelType>(source_type(72, 209, 204));
    /// @brief medium violet red (#C71585).
    static constexpr PixelType medium_violet_red = convert<PixelType>(source_type(199, 21, 133));
    /// @brief midnight blue (#191970).
    static constexpr PixelType midnight_blue = convert<PixelType>(source_type(25, 25, 112));
    /// @brief mint cream (#F5FFFA).
    static constexpr PixelType mint_cream = convert<PixelType>(source_type(245, 255, 250));
    /// @brief misty rose (#FFE4E1).
    static constexpr PixelType misty_rose = convert<PixelType>(source_type(255, 228, 225));
    /// @brief moccasin (#FFE4B5).
    static constexpr PixelType moccasin = convert<PixelType>(source_type(255, 228, 181));
    /// @brief navajo white (#FFDEAD).
    static constexpr PixelType navajo_white = convert<PixelType>(source_type(255, 222, 173));
    /// @brief navy (#000080).
    static constexpr PixelType navy = convert<PixelType>(source_type(0, 0, 128));
    /// @brief old lace (#FDF5E6).
    static constexpr PixelType old_lace = convert<PixelType>(source_type(253, 245, 230));
    /// @brief olive (#808000).
    static constexpr PixelType olive = convert<PixelType>(source_type(128, 128, 0));
    /// @brief olive drab (#6B8E23).
    static constexpr PixelType olive_drab = convert<PixelType>(source_type(107, 142, 35));
    /// @brief orange (#FFA500).
    static constexpr PixelType orange = convert<PixelType>(source_type(255, 165, 0));
    /// @brief orange red (#FF4500).
    static constexpr PixelType orange_red = convert<PixelType>(source_type(255, 69, 0));
    /// @brief orchid (#DA70D6).
    static constexpr PixelType orchid = convert<PixelType>(source_type(218, 112, 214));
    /// @brief pale goldenrod (#EEE8AA).
    static constexpr PixelType pale_goldenrod = convert<PixelType>(source_type(238, 232, 170));
    /// @brief pale green (#98FB98).
    static constexpr PixelType pale_green = convert<PixelType>(source_type(152, 251, 152));
    /// @brief pale turquoise (#AFEEEE).
    static constexpr PixelType pale_turquoise = convert<PixelType>(source_type(175, 238, 238));
    /// @brief pale violet red (#DB7093).
    static constexpr PixelType pale_violet_red = convert<PixelType>(source_type(219, 112, 147));
    /// @brief papaya whip (#FFEFD5).
    static constexpr PixelType papaya_whip = convert<PixelType>(source_type(255, 239, 213));
    /// @brief peach puff (#FFDAB9).
    static constexpr PixelType peach_puff = convert<PixelType>(source_type(255, 218, 185));
    /// @brief peru (#CD853F).
    static constexpr PixelType peru = convert<PixelType>(source_type(205, 133, 63));
    /// @brief pink (#FFC0CB).
    static constexpr PixelType pink = convert<PixelType>(source_type(255, 192, 203));
    /// @brief plum (#DDA0DD).
    static constexpr PixelType plum = convert<PixelType>(source_type(221, 160, 221));
    /// @brief powder blue (#B0E0E6).
    static constexpr PixelType powder_blue = convert<PixelType>(source_type(176, 224, 230));
    /// @brief purple (#800080).
    static constexpr PixelType purple = convert<PixelType>(source_type(128, 0, 128));
    /// @brief red (#FF0000).
    static constexpr PixelType red = convert<PixelType>(source_type(255, 0, 0));
    /// @brief rosy brown (#BC8F8F).
    static constexpr PixelType rosy_brown = convert<PixelType>(source_type(188, 143, 143));
    /// @brief royal blue (#4169E1).
    static constexpr PixelType royal_blue = convert<PixelType>(source_type(65, 105, 225));
    /// @brief saddle brown (#8B4513).
    static constexpr PixelType saddle_brown = convert<PixelType>(source_type(139, 69, 19));
    /// @brief salmon (#FA8072).
    static constexpr PixelType salmon = convert<PixelType>(source_type(250, 128, 114));
    /// @brief sandy brown (#F4A460).
    static constexpr PixelType sandy_brown = convert<PixelType>(source_type(244, 164, 96));
    /// @brief sea green (#2E8B57).
    static constexpr PixelType sea_green = convert<PixelType>(source_type(46, 139, 87));
    /// @brief sea shell (#FFF5EE).
    static constexpr PixelType sea_shell = convert<PixelType>(source_type(255, 245, 238));
    /// @brief sienna (#A0522D).
    static constexpr PixelType sienna = convert<PixelType>(source_type(160, 82, 45));
    /// @brief silver (#C0C0C0).
    static constexpr PixelType silver = convert<PixelType>(source_type(192, 192, 192));
    /// @brief sky blue (#87CEEB).
    static constexpr PixelType sky_blue = convert<PixelType>(source_type(135, 206, 235));
    /// @brief slate blue (#6A5ACD).
    static constexpr PixelType slate_blue = convert<PixelType>(source_type(106, 90, 205));
    /// @brief slate gray (#708090).
    static constexpr PixelType slate_gray = convert<PixelType>(source_type(112, 128, 144));
    /// @brief snow (#FFFAFA).
    static constexpr PixelType snow = convert<PixelType>(source_type(255, 250, 250));
    /// @brief spring green (#00FF7F).
    static constexpr PixelType spring_green = convert<PixelType>(source_type(0, 255, 127));
    /// @brief steel blue (#4682B4).
    static constexpr PixelType steel_blue = convert<PixelType>(source_type(70, 130, 180));
    /// @brief tan (#D2B48C).
    static constexpr PixelType tan = convert<PixelType>(source_type(210, 180, 140));
    /// @brief teal (#008080).
    static constexpr PixelType teal = convert<PixelType>(source_type(0, 128, 128));
    /// @brief thistle (#D8BFD8).
    static constexpr PixelType thistle = convert<PixelType>(source_type(216, 191, 216));
    /// @brief tomato (#FF6347).
    static constexpr PixelType tomato = convert<PixelType>(source_type(255, 99, 71));
    /// @brief turquoise (#40E0D0).
    static constexpr PixelType turquoise = convert<PixelType>(source_type(64, 224, 208));
    /// @brief violet (#EE82EE).
    static constexpr PixelType violet = convert<PixelType>(source_type(238, 130, 238));
    /// @brief wheat (#F5DEB3).
    static constexpr PixelType wheat = convert<PixelType>(source_type(245, 222, 179));
    /// @brief white (#FFFFFF).
    static constexpr PixelType white = convert<PixelType>(source_type(255, 255, 255));
    /// @brief white smoke (#F5F5F5).
    static constexpr PixelType white_smoke = convert<PixelType>(source_type(245, 245, 245));
    /// @brief yellow (#FFFF00).
    static constexpr PixelType yellow = convert<PixelType>(source_type(255, 255, 0));
    /// @brief yellow green (#9ACD32).
    static constexpr PixelType yellow_green = convert<PixelType>(source_type(154, 205, 50));
};
}  // namespace gfx
#endif

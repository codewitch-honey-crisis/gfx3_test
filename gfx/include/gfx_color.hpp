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
/// Named colors for PixelType. PixelType must not be indexed.
template <typename PixelType>
struct color final {
    /// The pixel type the colors are expressed in.
    using pixel_type = PixelType;
    /// The type the colors are defined in before conversion.
    using source_type = rgb_pixel<24>;
    /// All channels zero: transparent for pixels with alpha, black otherwise.
    static constexpr PixelType transparent = PixelType::from_logical(0);
    /// alice blue (#F0F8FF).
    static constexpr PixelType alice_blue = convert<PixelType>(source_type(240, 248, 255));
    /// antique white (#FAEBD7).
    static constexpr PixelType antique_white = convert<PixelType>(source_type(250, 235, 215));
    /// aqua (#00FFFF).
    static constexpr PixelType aqua = convert<PixelType>(source_type(0, 255, 255));
    /// aquamarine (#7FFFD4).
    static constexpr PixelType aquamarine = convert<PixelType>(source_type(127, 255, 212));
    /// azure (#F0FFFF).
    static constexpr PixelType azure = convert<PixelType>(source_type(240, 255, 255));
    /// beige (#F5F5DC).
    static constexpr PixelType beige = convert<PixelType>(source_type(245, 245, 220));
    /// bisque (#FFE4C4).
    static constexpr PixelType bisque = convert<PixelType>(source_type(255, 228, 196));
    /// black (#000000).
    static constexpr PixelType black = convert<PixelType>(source_type(0, 0, 0));
    /// blanched almond (#FFEBCD).
    static constexpr PixelType blanched_almond = convert<PixelType>(source_type(255, 235, 205));
    /// blue (#0000FF).
    static constexpr PixelType blue = convert<PixelType>(source_type(0, 0, 255));
    /// blue violet (#8A2BE2).
    static constexpr PixelType blue_violet = convert<PixelType>(source_type(138, 43, 226));
    /// brown (#A52A2A).
    static constexpr PixelType brown = convert<PixelType>(source_type(165, 42, 42));
    /// burly wood (#DEB887).
    static constexpr PixelType burly_wood = convert<PixelType>(source_type(222, 184, 135));
    /// cadet blue (#5F9EA0).
    static constexpr PixelType cadet_blue = convert<PixelType>(source_type(95, 158, 160));
    /// chartreuse (#7FFF00).
    static constexpr PixelType chartreuse = convert<PixelType>(source_type(127, 255, 0));
    /// chocolate (#D2691E).
    static constexpr PixelType chocolate = convert<PixelType>(source_type(210, 105, 30));
    /// coral (#FF7F50).
    static constexpr PixelType coral = convert<PixelType>(source_type(255, 127, 80));
    /// cornflower blue (#6495ED).
    static constexpr PixelType cornflower_blue = convert<PixelType>(source_type(100, 149, 237));
    /// cornsilk (#FFF8DC).
    static constexpr PixelType cornsilk = convert<PixelType>(source_type(255, 248, 220));
    /// crimson (#DC143C).
    static constexpr PixelType crimson = convert<PixelType>(source_type(220, 20, 60));
    /// cyan (#00FFFF).
    static constexpr PixelType cyan = convert<PixelType>(source_type(0, 255, 255));
    /// dark blue (#00008B).
    static constexpr PixelType dark_blue = convert<PixelType>(source_type(0, 0, 139));
    /// dark cyan (#008B8B).
    static constexpr PixelType dark_cyan = convert<PixelType>(source_type(0, 139, 139));
    /// dark goldenrod (#B8860B).
    static constexpr PixelType dark_goldenrod = convert<PixelType>(source_type(184, 134, 11));
    /// dark gray (#A9A9A9).
    static constexpr PixelType dark_gray = convert<PixelType>(source_type(169, 169, 169));
    /// dark green (#006400).
    static constexpr PixelType dark_green = convert<PixelType>(source_type(0, 100, 0));
    /// dark khaki (#BDB76B).
    static constexpr PixelType dark_khaki = convert<PixelType>(source_type(189, 183, 107));
    /// dark magenta (#8B008B).
    static constexpr PixelType dark_magenta = convert<PixelType>(source_type(139, 0, 139));
    /// dark olive green (#556B2F).
    static constexpr PixelType dark_olive_green = convert<PixelType>(source_type(85, 107, 47));
    /// dark orange (#FF8C00).
    static constexpr PixelType dark_orange = convert<PixelType>(source_type(255, 140, 0));
    /// dark orchid (#9932CC).
    static constexpr PixelType dark_orchid = convert<PixelType>(source_type(153, 50, 204));
    /// dark red (#8B0000).
    static constexpr PixelType dark_red = convert<PixelType>(source_type(139, 0, 0));
    /// dark salmon (#E9967A).
    static constexpr PixelType dark_salmon = convert<PixelType>(source_type(233, 150, 122));
    /// dark sea green (#8FBC8B).
    static constexpr PixelType dark_sea_green = convert<PixelType>(source_type(143, 188, 139));
    /// dark slate blue (#483D8B).
    static constexpr PixelType dark_slate_blue = convert<PixelType>(source_type(72, 61, 139));
    /// dark slate gray (#2F4F4F).
    static constexpr PixelType dark_slate_gray = convert<PixelType>(source_type(47, 79, 79));
    /// dark turquoise (#00CED1).
    static constexpr PixelType dark_turquoise = convert<PixelType>(source_type(0, 206, 209));
    /// dark violet (#9400D3).
    static constexpr PixelType dark_violet = convert<PixelType>(source_type(148, 0, 211));
    /// deep pink (#FF1493).
    static constexpr PixelType deep_pink = convert<PixelType>(source_type(255, 20, 147));
    /// deep sky blue (#00BFFF).
    static constexpr PixelType deep_sky_blue = convert<PixelType>(source_type(0, 191, 255));
    /// dim gray (#696969).
    static constexpr PixelType dim_gray = convert<PixelType>(source_type(105, 105, 105));
    /// dodger blue (#1E90FF).
    static constexpr PixelType dodger_blue = convert<PixelType>(source_type(30, 144, 255));
    /// firebrick (#B22222).
    static constexpr PixelType firebrick = convert<PixelType>(source_type(178, 34, 34));
    /// floral white (#FFFAF0).
    static constexpr PixelType floral_white = convert<PixelType>(source_type(255, 250, 240));
    /// forest green (#228B22).
    static constexpr PixelType forest_green = convert<PixelType>(source_type(34, 139, 34));
    /// fuchsia (#FF00FF).
    static constexpr PixelType fuchsia = convert<PixelType>(source_type(255, 0, 255));
    /// gainsboro (#DCDCDC).
    static constexpr PixelType gainsboro = convert<PixelType>(source_type(220, 220, 220));
    /// ghost white (#F8F8FF).
    static constexpr PixelType ghost_white = convert<PixelType>(source_type(248, 248, 255));
    /// gold (#FFD700).
    static constexpr PixelType gold = convert<PixelType>(source_type(255, 215, 0));
    /// goldenrod (#DAA520).
    static constexpr PixelType goldenrod = convert<PixelType>(source_type(218, 165, 32));
    /// gray (#808080).
    static constexpr PixelType gray = convert<PixelType>(source_type(128, 128, 128));
    /// green (#008000).
    static constexpr PixelType green = convert<PixelType>(source_type(0, 128, 0));
    /// green yellow (#ADFF2F).
    static constexpr PixelType green_yellow = convert<PixelType>(source_type(173, 255, 47));
    /// honeydew (#F0FFF0).
    static constexpr PixelType honeydew = convert<PixelType>(source_type(240, 255, 240));
    /// hot pink (#FF69B4).
    static constexpr PixelType hot_pink = convert<PixelType>(source_type(255, 105, 180));
    /// indian red (#CD5C5C).
    static constexpr PixelType indian_red = convert<PixelType>(source_type(205, 92, 92));
    /// indigo (#4B0082).
    static constexpr PixelType indigo = convert<PixelType>(source_type(75, 0, 130));
    /// ivory (#FFFFF0).
    static constexpr PixelType ivory = convert<PixelType>(source_type(255, 255, 240));
    /// khaki (#F0E68C).
    static constexpr PixelType khaki = convert<PixelType>(source_type(240, 230, 140));
    /// lavender (#E6E6FA).
    static constexpr PixelType lavender = convert<PixelType>(source_type(230, 230, 250));
    /// lavender blush (#FFF0F5).
    static constexpr PixelType lavender_blush = convert<PixelType>(source_type(255, 240, 245));
    /// lawn green (#7CFC00).
    static constexpr PixelType lawn_green = convert<PixelType>(source_type(124, 252, 0));
    /// lemon chiffon (#FFFACD).
    static constexpr PixelType lemon_chiffon = convert<PixelType>(source_type(255, 250, 205));
    /// light blue (#ADD8E6).
    static constexpr PixelType light_blue = convert<PixelType>(source_type(173, 216, 230));
    /// light coral (#F08080).
    static constexpr PixelType light_coral = convert<PixelType>(source_type(240, 128, 128));
    /// light cyan (#E0FFFF).
    static constexpr PixelType light_cyan = convert<PixelType>(source_type(224, 255, 255));
    /// light goldenrod yellow (#FAFAD2).
    static constexpr PixelType light_goldenrod_yellow = convert<PixelType>(source_type(250, 250, 210));
    /// light green (#90EE90).
    static constexpr PixelType light_green = convert<PixelType>(source_type(144, 238, 144));
    /// light gray (#D3D3D3).
    static constexpr PixelType light_gray = convert<PixelType>(source_type(211, 211, 211));
    /// light pink (#FFB6C1).
    static constexpr PixelType light_pink = convert<PixelType>(source_type(255, 182, 193));
    /// light salmon (#FFA07A).
    static constexpr PixelType light_salmon = convert<PixelType>(source_type(255, 160, 122));
    /// light sea green (#20B2AA).
    static constexpr PixelType light_sea_green = convert<PixelType>(source_type(32, 178, 170));
    /// light sky blue (#87CEFA).
    static constexpr PixelType light_sky_blue = convert<PixelType>(source_type(135, 206, 250));
    /// light slate gray (#778899).
    static constexpr PixelType light_slate_gray = convert<PixelType>(source_type(119, 136, 153));
    /// light steel blue (#B0C4DE).
    static constexpr PixelType light_steel_blue = convert<PixelType>(source_type(176, 196, 222));
    /// light yellow (#FFFFE0).
    static constexpr PixelType light_yellow = convert<PixelType>(source_type(255, 255, 224));
    /// lime (#00FF00).
    static constexpr PixelType lime = convert<PixelType>(source_type(0, 255, 0));
    /// lime green (#32CD32).
    static constexpr PixelType lime_green = convert<PixelType>(source_type(50, 205, 50));
    /// linen (#FAF0E6).
    static constexpr PixelType linen = convert<PixelType>(source_type(250, 240, 230));
    /// magenta (#FF00FF).
    static constexpr PixelType magenta = convert<PixelType>(source_type(255, 0, 255));
    /// maroon (#800000).
    static constexpr PixelType maroon = convert<PixelType>(source_type(128, 0, 0));
    /// medium aquamarine (#66CDAA).
    static constexpr PixelType medium_aquamarine = convert<PixelType>(source_type(102, 205, 170));
    /// medium blue (#0000CD).
    static constexpr PixelType medium_blue = convert<PixelType>(source_type(0, 0, 205));
    /// medium orchid (#BA55D3).
    static constexpr PixelType medium_orchid = convert<PixelType>(source_type(186, 85, 211));
    /// medium purple (#9370DB).
    static constexpr PixelType medium_purple = convert<PixelType>(source_type(147, 112, 219));
    /// medium sea green (#3CB371).
    static constexpr PixelType medium_sea_green = convert<PixelType>(source_type(60, 179, 113));
    /// medium slate blue (#7B68EE).
    static constexpr PixelType medium_slate_blue = convert<PixelType>(source_type(123, 104, 238));
    /// medium spring green (#00FA9A).
    static constexpr PixelType medium_spring_green = convert<PixelType>(source_type(0, 250, 154));
    /// medium turquoise (#48D1CC).
    static constexpr PixelType medium_turquoise = convert<PixelType>(source_type(72, 209, 204));
    /// medium violet red (#C71585).
    static constexpr PixelType medium_violet_red = convert<PixelType>(source_type(199, 21, 133));
    /// midnight blue (#191970).
    static constexpr PixelType midnight_blue = convert<PixelType>(source_type(25, 25, 112));
    /// mint cream (#F5FFFA).
    static constexpr PixelType mint_cream = convert<PixelType>(source_type(245, 255, 250));
    /// misty rose (#FFE4E1).
    static constexpr PixelType misty_rose = convert<PixelType>(source_type(255, 228, 225));
    /// moccasin (#FFE4B5).
    static constexpr PixelType moccasin = convert<PixelType>(source_type(255, 228, 181));
    /// navajo white (#FFDEAD).
    static constexpr PixelType navajo_white = convert<PixelType>(source_type(255, 222, 173));
    /// navy (#000080).
    static constexpr PixelType navy = convert<PixelType>(source_type(0, 0, 128));
    /// old lace (#FDF5E6).
    static constexpr PixelType old_lace = convert<PixelType>(source_type(253, 245, 230));
    /// olive (#808000).
    static constexpr PixelType olive = convert<PixelType>(source_type(128, 128, 0));
    /// olive drab (#6B8E23).
    static constexpr PixelType olive_drab = convert<PixelType>(source_type(107, 142, 35));
    /// orange (#FFA500).
    static constexpr PixelType orange = convert<PixelType>(source_type(255, 165, 0));
    /// orange red (#FF4500).
    static constexpr PixelType orange_red = convert<PixelType>(source_type(255, 69, 0));
    /// orchid (#DA70D6).
    static constexpr PixelType orchid = convert<PixelType>(source_type(218, 112, 214));
    /// pale goldenrod (#EEE8AA).
    static constexpr PixelType pale_goldenrod = convert<PixelType>(source_type(238, 232, 170));
    /// pale green (#98FB98).
    static constexpr PixelType pale_green = convert<PixelType>(source_type(152, 251, 152));
    /// pale turquoise (#AFEEEE).
    static constexpr PixelType pale_turquoise = convert<PixelType>(source_type(175, 238, 238));
    /// pale violet red (#DB7093).
    static constexpr PixelType pale_violet_red = convert<PixelType>(source_type(219, 112, 147));
    /// papaya whip (#FFEFD5).
    static constexpr PixelType papaya_whip = convert<PixelType>(source_type(255, 239, 213));
    /// peach puff (#FFDAB9).
    static constexpr PixelType peach_puff = convert<PixelType>(source_type(255, 218, 185));
    /// peru (#CD853F).
    static constexpr PixelType peru = convert<PixelType>(source_type(205, 133, 63));
    /// pink (#FFC0CB).
    static constexpr PixelType pink = convert<PixelType>(source_type(255, 192, 203));
    /// plum (#DDA0DD).
    static constexpr PixelType plum = convert<PixelType>(source_type(221, 160, 221));
    /// powder blue (#B0E0E6).
    static constexpr PixelType powder_blue = convert<PixelType>(source_type(176, 224, 230));
    /// purple (#800080).
    static constexpr PixelType purple = convert<PixelType>(source_type(128, 0, 128));
    /// red (#FF0000).
    static constexpr PixelType red = convert<PixelType>(source_type(255, 0, 0));
    /// rosy brown (#BC8F8F).
    static constexpr PixelType rosy_brown = convert<PixelType>(source_type(188, 143, 143));
    /// royal blue (#4169E1).
    static constexpr PixelType royal_blue = convert<PixelType>(source_type(65, 105, 225));
    /// saddle brown (#8B4513).
    static constexpr PixelType saddle_brown = convert<PixelType>(source_type(139, 69, 19));
    /// salmon (#FA8072).
    static constexpr PixelType salmon = convert<PixelType>(source_type(250, 128, 114));
    /// sandy brown (#F4A460).
    static constexpr PixelType sandy_brown = convert<PixelType>(source_type(244, 164, 96));
    /// sea green (#2E8B57).
    static constexpr PixelType sea_green = convert<PixelType>(source_type(46, 139, 87));
    /// sea shell (#FFF5EE).
    static constexpr PixelType sea_shell = convert<PixelType>(source_type(255, 245, 238));
    /// sienna (#A0522D).
    static constexpr PixelType sienna = convert<PixelType>(source_type(160, 82, 45));
    /// silver (#C0C0C0).
    static constexpr PixelType silver = convert<PixelType>(source_type(192, 192, 192));
    /// sky blue (#87CEEB).
    static constexpr PixelType sky_blue = convert<PixelType>(source_type(135, 206, 235));
    /// slate blue (#6A5ACD).
    static constexpr PixelType slate_blue = convert<PixelType>(source_type(106, 90, 205));
    /// slate gray (#708090).
    static constexpr PixelType slate_gray = convert<PixelType>(source_type(112, 128, 144));
    /// snow (#FFFAFA).
    static constexpr PixelType snow = convert<PixelType>(source_type(255, 250, 250));
    /// spring green (#00FF7F).
    static constexpr PixelType spring_green = convert<PixelType>(source_type(0, 255, 127));
    /// steel blue (#4682B4).
    static constexpr PixelType steel_blue = convert<PixelType>(source_type(70, 130, 180));
    /// tan (#D2B48C).
    static constexpr PixelType tan = convert<PixelType>(source_type(210, 180, 140));
    /// teal (#008080).
    static constexpr PixelType teal = convert<PixelType>(source_type(0, 128, 128));
    /// thistle (#D8BFD8).
    static constexpr PixelType thistle = convert<PixelType>(source_type(216, 191, 216));
    /// tomato (#FF6347).
    static constexpr PixelType tomato = convert<PixelType>(source_type(255, 99, 71));
    /// turquoise (#40E0D0).
    static constexpr PixelType turquoise = convert<PixelType>(source_type(64, 224, 208));
    /// violet (#EE82EE).
    static constexpr PixelType violet = convert<PixelType>(source_type(238, 130, 238));
    /// wheat (#F5DEB3).
    static constexpr PixelType wheat = convert<PixelType>(source_type(245, 222, 179));
    /// white (#FFFFFF).
    static constexpr PixelType white = convert<PixelType>(source_type(255, 255, 255));
    /// white smoke (#F5F5F5).
    static constexpr PixelType white_smoke = convert<PixelType>(source_type(245, 245, 245));
    /// yellow (#FFFF00).
    static constexpr PixelType yellow = convert<PixelType>(source_type(255, 255, 0));
    /// yellow green (#9ACD32).
    static constexpr PixelType yellow_green = convert<PixelType>(source_type(154, 205, 50));
};
}  // namespace gfx
#endif

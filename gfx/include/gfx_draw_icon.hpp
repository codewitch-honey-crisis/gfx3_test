#ifndef GFX_DRAW_ICON_HPP
#define GFX_DRAW_ICON_HPP
#include "gfx_draw_raster.hpp"
namespace gfx {
namespace draw {
template <typename Destination, typename Transform, typename Source, typename PixelType>
helpers::enable_if_t<is_transform_v<Transform>, gfx_result> icon(Destination& destination, const srect16& bounds, Source& source, PixelType color, const Transform& m,
                                              bool invert=false,draw_cache* cache = nullptr, const srect16* clip = nullptr) {
    // TODO: ...
}

}  // namespace draw
} // namespace gfx
#endif // GFX_DRAW_ICON_HPP
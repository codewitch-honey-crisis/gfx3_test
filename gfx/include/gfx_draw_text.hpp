#ifndef GFX_DRAW_TEXT_HPP
#define GFX_DRAW_TEXT_HPP
/// @file gfx_draw_text.hpp
/// Drawing text: draw::fast_text() in one color at whole pixels, and
/// draw::text() in any paint, through any transform and clip. Each draws the
/// glyphs a text_layout places, one at a time: no picture of the text is made.
///
/// Pass a font_glyph_cache when text is drawn more than once. Without one, or
/// for a glyph it has no room for, glyphs are read from the font through a
/// GFX_GLYPH_STACK_SIZE stack buffer, so a draw never needs a heap.
#include "gfx_draw_icon.hpp"
#include "gfx_text.hpp"
namespace gfx {
namespace helpers {
// what one text draw carries from glyph to glyph
template <typename Draw>
struct text_run final {
    const font* f;
    font_glyph_cache* glyphs;
    srect16 visible;  // glyphs outside it aren't rendered
    bool cull;
    Draw draw;  // gfx_result(const glyph_source& or an alpha bitmap, spoint16, rotation)

    static gfx_result load(const void* c, const rect16& window, uint8_t* out, size_t stride) {
        const text_run& r = *static_cast<const text_run*>(c);
        return r.f->render(*r.current, window, out, stride);
    }
    const font_glyph* current;
    static gfx_result glyph(const text_glyph& g, void* state) {
        text_run& r = *static_cast<text_run*>(state);
        if (r.cull) {
            const size16 d = rotate_size(g.glyph.dimensions, g.turned);
            const int32_t x2 = int32_t(g.location.x) + d.width - 1, y2 = int32_t(g.location.y) + d.height - 1;
            if (g.location.x > r.visible.x2 || g.location.y > r.visible.y2 || x2 < r.visible.x1 || y2 < r.visible.y1) return gfx_result::success;
        }
        if (r.glyphs != nullptr) {
            const font_glyph_cache::entry* const e = r.glyphs->get(*r.f, g.glyph, g.turned);
            // (an entry kept turned is drawn as it is)
            if (e != nullptr) return r.draw.kept(*e, g.location, e->turned() == g.turned ? rotation::r0 : g.turned);
        }
        uint8_t buffer[GFX_GLYPH_STACK_SIZE];
        r.current = &g.glyph;
        coverage_window w(&r, &text_run::load, buffer, sizeof(buffer), g.glyph.dimensions, g.glyph.depth);
        const gfx_result res = r.draw(glyph_source(nullptr, &w, g.glyph.dimensions, g.glyph.depth, g.turned), g.location, rotation::r0);
        return w.status != gfx_result::success ? w.status : res;
    }
};
// one color, whole pixels
template <typename Destination, typename PixelType>
struct fast_text_draw final {
    Destination& destination;
    PixelType color;
    srect16 clip;
    template <typename Source>
    gfx_result operator()(const Source& source, spoint16 location, rotation rot) const {
        return fast_icon_impl(destination, location, source, source.bounds(), color, rot, false, &clip);
    }
    // a kept glyph, as the bitmap it is, so its rows go straight to the blenders
    gfx_result kept(const font_glyph_cache::entry& e, spoint16 location, rotation rot) const {
        switch (e.depth()) {
            case 1: return (*this)(const_bitmap<alpha_pixel<1>, palette_none<alpha_pixel<1>>, 1>(e.dimensions(), e.data()), location, rot);
            case 4: return (*this)(const_bitmap<alpha_pixel<4>, palette_none<alpha_pixel<4>>, 1>(e.dimensions(), e.data()), location, rot);
            default: return (*this)(const_bitmap<alpha_pixel<8>>(e.dimensions(), e.data()), location, rot);
        }
    }
};
// any paint, transform and clip
template <typename Destination, typename Paint, typename Transform, typename Clip>
struct text_draw final {
    Destination& destination;
    const Paint& paint;
    const Transform& m;
    resample_mode interpolation;
    draw_cache* cache;
    const Clip& clip;
    gfx_result operator()(const glyph_source& source, spoint16 location, rotation) const {
        return icon_draw(destination, location, source, source.bounds(), paint, m, interpolation, false, cache, clip);
    }
    gfx_result kept(const font_glyph_cache::entry& e, spoint16 location, rotation rot) const {
        return (*this)(glyph_source(e.data(), nullptr, e.dimensions(), e.depth(), rot), location, rotation::r0);
    }
};
template <typename Destination, typename PixelType>
gfx_result fast_text_impl(Destination& destination, const srect16& bounds, const text_info& info, const text_layout& layout, PixelType color,
                          font_glyph_cache* glyphs, const srect16* clip) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    // text that doesn't fit stops at its rectangle
    srect16 c = bounds.normalize();
    const srect16 all = (srect16)destination.bounds();
    if (!c.intersects(all)) return gfx_result::success;
    c = c.crop(all);
    if (clip != nullptr) {
        const srect16 k = clip->normalize();
        if (!c.intersects(k)) return gfx_result::success;
        c = c.crop(k);
    }
    using draw_type = fast_text_draw<Destination, PixelType>;
    text_run<draw_type> run{info.text_font, glyphs, c, true, draw_type{destination, color, c}, nullptr};
    return layout.layout(info, bounds, &text_run<draw_type>::glyph, &run);
}
template <typename Destination, typename Paint, typename Transform, typename Clip>
gfx_result text_impl(Destination& destination, const srect16& bounds, const text_info& info, const text_layout& layout, const Paint& paint, const Transform& m,
                     resample_mode interpolation, font_glyph_cache* glyphs, draw_cache* cache, const Clip& clip) {
    static_assert(is_draw_destination_v<Destination>, "destination must be a draw destination (see gfx_target.hpp)");
    using draw_type = text_draw<Destination, Paint, Transform, Clip>;
    text_run<draw_type> run{info.text_font, glyphs, (srect16)destination.bounds(), is_same<Transform, identity_matrix>::value,
                            draw_type{destination, paint, m, interpolation, cache, clip}, nullptr};
    return layout.layout(info, bounds, &text_run<draw_type>::glyph, &run);
}
}  // namespace helpers

namespace draw {
/// @brief Writes text in one color at whole pixels: the fast way for user interfaces.
/// Glyphs a cache holds go straight to the blenders. Text that doesn't fit its
/// rectangle is clipped to it.
/// @param destination the draw destination
/// @param bounds the rectangle to write in
/// @param info the text, its font and size
/// @param layout how it is laid out
/// @param color the color, in any pixel type
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename PixelType, typename Clip = no_clip>
helpers::enable_if_t<is_pixel_v<PixelType> && helpers::fast_clip_check<Clip, helpers::is_draw_clip_v<Clip>>::value, gfx_result> fast_text(
    Destination& destination, const srect16& bounds, const text_info& info, const text_layout& layout, PixelType color, const Clip& clip = Clip()) {
    return helpers::fast_text_impl(destination, bounds, info, layout, color, nullptr, helpers::clip_rect(clip));
}
/// @brief fast_text() with a glyph cache.
/// @param destination the draw destination
/// @param bounds the rectangle to write in
/// @param info the text, its font and size
/// @param layout how it is laid out
/// @param color the color, in any pixel type
/// @param glyphs keeps rendered glyphs from one draw to the next
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename PixelType, typename Clip = no_clip>
helpers::enable_if_t<is_pixel_v<PixelType> && helpers::fast_clip_check<Clip, helpers::is_draw_clip_v<Clip>>::value, gfx_result> fast_text(
    Destination& destination, const srect16& bounds, const text_info& info, const text_layout& layout, PixelType color, font_glyph_cache& glyphs, const Clip& clip = Clip()) {
    return helpers::fast_text_impl(destination, bounds, info, layout, color, &glyphs, helpers::clip_rect(clip));
}
/// @brief fast_text() laid out as default_text_layout does: from the top left, wrapping
/// between words.
/// @param destination the draw destination
/// @param bounds the rectangle to write in
/// @param info the text, its font and size
/// @param color the color, in any pixel type
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename PixelType, typename Clip = no_clip>
helpers::enable_if_t<is_pixel_v<PixelType> && helpers::fast_clip_check<Clip, helpers::is_draw_clip_v<Clip>>::value, gfx_result> fast_text(
    Destination& destination, const srect16& bounds, const text_info& info, PixelType color, const Clip& clip = Clip()) {
    return helpers::fast_text_impl(destination, bounds, info, default_text_layout(), color, nullptr, helpers::clip_rect(clip));
}
/// @brief fast_text() laid out as default_text_layout does, with a glyph cache.
/// @param destination the draw destination
/// @param bounds the rectangle to write in
/// @param info the text, its font and size
/// @param color the color, in any pixel type
/// @param glyphs keeps rendered glyphs from one draw to the next
/// @param clip an optional clipping rectangle
/// @return the result of the draw
template <typename Destination, typename PixelType, typename Clip = no_clip>
helpers::enable_if_t<is_pixel_v<PixelType> && helpers::fast_clip_check<Clip, helpers::is_draw_clip_v<Clip>>::value, gfx_result> fast_text(
    Destination& destination, const srect16& bounds, const text_info& info, PixelType color, font_glyph_cache& glyphs, const Clip& clip = Clip()) {
    return helpers::fast_text_impl(destination, bounds, info, default_text_layout(), color, &glyphs, helpers::clip_rect(clip));
}
/// @brief Writes text in any paint, anti-aliased. The paint lies across the whole text
/// in the bounds' coordinates, so a gradient or texture runs from one glyph to
/// the next. Text isn't clipped to its rectangle: pass a clip for that.
/// @param destination the draw destination
/// @param bounds the rectangle to write in
/// @param info the text, its font and size
/// @param layout how it is laid out
/// @param paint a color in any pixel type, or a paint; it lies across the whole text
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> text(Destination& destination, const srect16& bounds, const text_info& info,
    const text_layout& layout, const Paint& paint, const Clip& clip = Clip()) {
    return helpers::text_impl(destination, bounds, info, layout, paint, identity_matrix(), resample_mode::automatic, nullptr, nullptr, clip);
}
/// @brief text() with a glyph cache and a draw cache.
/// @param destination the draw destination
/// @param bounds the rectangle to write in
/// @param info the text, its font and size
/// @param layout how it is laid out
/// @param paint a color in any pixel type, or a paint; it lies across the whole text
/// @param glyphs keeps rendered glyphs from one draw to the next
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Clip = no_clip>
helpers::enable_if_t<helpers::is_draw_clip_v<Clip>, gfx_result> text(Destination& destination, const srect16& bounds, const text_info& info,
    const text_layout& layout, const Paint& paint, font_glyph_cache& glyphs, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::text_impl(destination, bounds, info, layout, paint, identity_matrix(), resample_mode::automatic, &glyphs, &cache, clip);
}
/// @brief text() through a transform, which moves the text and its paint (not the clip).
/// @param destination the draw destination
/// @param bounds the rectangle to write in
/// @param info the text, its font and size
/// @param layout how it is laid out
/// @param paint a color in any pixel type, or a paint; it lies across the whole text
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param interpolation how glyphs are resampled under m
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> text(Destination& destination, const srect16& bounds, const text_info& info,
    const text_layout& layout, const Paint& paint, const Transform& m, resample_mode interpolation = resample_mode::automatic, const Clip& clip = Clip()) {
    return helpers::text_impl(destination, bounds, info, layout, paint, m, interpolation, nullptr, nullptr, clip);
}
/// @brief text() through a transform with a glyph cache and a draw cache.
/// @param destination the draw destination
/// @param bounds the rectangle to write in
/// @param info the text, its font and size
/// @param layout how it is laid out
/// @param paint a color in any pixel type, or a paint; it lies across the whole text
/// @param m matrix::identity (no cost), a matrix or a matrixr
/// @param interpolation how glyphs are resampled under m
/// @param glyphs keeps rendered glyphs from one draw to the next
/// @param cache scratch memory for the draw (draw_cache_none: the same as leaving it out)
/// @param clip an optional clipping rectangle or clip shape (see clip_to())
/// @return the result of the draw
template <typename Destination, typename Paint, typename Transform, typename Clip = no_clip>
helpers::enable_if_t<is_transform_v<Transform> && helpers::is_draw_clip_v<Clip>, gfx_result> text(Destination& destination, const srect16& bounds, const text_info& info,
    const text_layout& layout, const Paint& paint, const Transform& m, resample_mode interpolation, font_glyph_cache& glyphs, draw_cache& cache, const Clip& clip = Clip()) {
    return helpers::text_impl(destination, bounds, info, layout, paint, m, interpolation, &glyphs, &cache, clip);
}
}  // namespace draw
}  // namespace gfx
#endif  // GFX_DRAW_TEXT_HPP

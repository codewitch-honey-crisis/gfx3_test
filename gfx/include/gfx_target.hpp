#ifndef GFX_TARGET_HPP
#define GFX_TARGET_HPP
/// @file gfx_target.hpp
/// Draw targets: the contract that bitmaps, surfaces, displays and anything
/// else gfx draws to or from must meet, plus compile-time checks for it.
///
/// A draw source (readable target) has:
///
///     using pixel_type = ...;                // a gfx pixel
///     using palette_type = ...;              // palette_none<pixel_type> if not indexed
///     size16 dimensions() const;
///     rect16 bounds() const;
///     const palette_type* palette() const;
///     gfx_result point(point16 location, pixel_type* out_pixel) const;
///
/// A draw destination (writable target) has pixel_type, palette_type,
/// dimensions(), bounds() and palette(), plus:
///
///     gfx_result point(point16 location, pixel_type pixel);
///
/// Optional members. Draw routines detect these and use them when present:
///
///     gfx_result fill(const rect16& area, pixel_type pixel);   // destinations
///     gfx_result clear(const rect16& area);                     // destinations
///     gfx_span span(point16 location) const;                    // raw row memory, writable
///     gfx_cspan cspan(point16 location) const;                  // raw row memory, read-only
///     template <typename D> gfx_result copy_to(const rect16&, D&, point16) const;  // sources
///
/// span()/cspan() return the bytes from location to the end of its row (or the
/// target's edge), or an empty span where there is no directly addressable memory.
#include "gfx_palette.hpp"
#include "gfx_positioning.hpp"

namespace gfx {
namespace helpers {
template <typename...>
using void_t = void;
template <typename T>
T&& declval_helper() noexcept;

template <typename T, typename = void>
struct is_source_impl { static constexpr bool value = false; };
template <typename T>
struct is_source_impl<T, void_t<typename T::pixel_type, typename T::palette_type,
                                decltype(declval_helper<const T&>().dimensions()),
                                decltype(declval_helper<const T&>().bounds()),
                                decltype(declval_helper<const T&>().palette()),
                                decltype(declval_helper<const T&>().point(point16(), (typename T::pixel_type*)nullptr))>> {
    static constexpr bool value = is_pixel_v<typename T::pixel_type>;
};
template <typename T, typename = void>
struct is_destination_impl { static constexpr bool value = false; };
template <typename T>
struct is_destination_impl<T, void_t<typename T::pixel_type, typename T::palette_type,
                                     decltype(declval_helper<const T&>().dimensions()),
                                     decltype(declval_helper<const T&>().bounds()),
                                     decltype(declval_helper<const T&>().palette()),
                                     decltype(declval_helper<T&>().point(point16(), typename T::pixel_type()))>> {
    static constexpr bool value = is_pixel_v<typename T::pixel_type>;
};
template <typename T, typename = void>
struct has_fill_impl { static constexpr bool value = false; };
template <typename T>
struct has_fill_impl<T, void_t<decltype(declval_helper<T&>().fill(rect16(), typename T::pixel_type()))>> { static constexpr bool value = true; };
template <typename T, typename = void>
struct has_clear_impl { static constexpr bool value = false; };
template <typename T>
struct has_clear_impl<T, void_t<decltype(declval_helper<T&>().clear(rect16()))>> { static constexpr bool value = true; };
template <typename T, typename = void>
struct has_span_impl { static constexpr bool value = false; };
template <typename T>
struct has_span_impl<T, void_t<decltype(declval_helper<const T&>().span(point16()))>> {
    static constexpr bool value = is_same_v<decltype(declval_helper<const T&>().span(point16())), gfx_span>;
};
template <typename T, typename = void>
struct has_cspan_impl { static constexpr bool value = false; };
template <typename T>
struct has_cspan_impl<T, void_t<decltype(declval_helper<const T&>().cspan(point16()))>> {
    static constexpr bool value = is_same_v<decltype(declval_helper<const T&>().cspan(point16())), gfx_cspan>;
};
template <typename S, typename D, typename = void>
struct has_copy_to_impl { static constexpr bool value = false; };
template <typename S, typename D>
struct has_copy_to_impl<S, D, void_t<decltype(declval_helper<const S&>().copy_to(rect16(), declval_helper<D&>(), point16()))>> { static constexpr bool value = true; };
}  // namespace helpers

/// True if T is a draw source: it can be read from (see the file comment).
template <typename T>
inline constexpr bool is_draw_source_v = helpers::is_source_impl<T>::value;
/// True if T is a draw destination: it can be written to (see the file comment).
template <typename T>
inline constexpr bool is_draw_destination_v = helpers::is_destination_impl<T>::value;
/// True if T has fill(const rect16&, pixel_type).
template <typename T>
inline constexpr bool has_fill_v = helpers::has_fill_impl<T>::value;
/// True if T has clear(const rect16&).
template <typename T>
inline constexpr bool has_clear_v = helpers::has_clear_impl<T>::value;
/// True if T has span(point16) returning writable row memory.
template <typename T>
inline constexpr bool has_span_v = helpers::has_span_impl<T>::value;
/// True if T has cspan(point16) returning read-only row memory.
template <typename T>
inline constexpr bool has_cspan_v = helpers::has_cspan_impl<T>::value;
/// True if Source has copy_to(const rect16&, Destination&, point16).
template <typename Source, typename Destination>
inline constexpr bool has_copy_to_v = helpers::has_copy_to_impl<Source, Destination>::value;

namespace helpers {
// Fills a rectangle (already cropped to dst) with fill() if dst has it,
// otherwise pixel by pixel.
template <typename Destination>
gfx_result fill_rect(Destination& dst, const rect16& area, typename Destination::pixel_type pixel) {
    if constexpr (has_fill_v<Destination>) {
        return dst.fill(area, pixel);
    } else {
        for (uint32_t y = area.top(); y <= area.bottom(); ++y) {
            for (uint32_t x = area.left(); x <= area.right(); ++x) {
                const gfx_result r = dst.point(point16(uint16_t(x), uint16_t(y)), pixel);
                if (r != gfx_result::success) return r;
            }
        }
        return gfx_result::success;
    }
}
// Copies pixel by pixel between any source and destination. Both rectangles
// are already cropped and the same size. Pixels convert through palettes, and
// a source with alpha is composited over the destination when the destination
// can be read.
template <typename Source, typename Destination>
gfx_result copy_pixels(const Source& src, const rect16& srcr, Destination& dst, const rect16& dstr) {
    using spx = typename Source::pixel_type;
    using dpx = typename Destination::pixel_type;
    const uint16_t w = srcr.width(), h = srcr.height();
    for (uint16_t y = 0; y < h; ++y) {
        for (uint16_t x = 0; x < w; ++x) {
            const point16 sp(uint16_t(srcr.left() + x), uint16_t(srcr.top() + y));
            const point16 dp(uint16_t(dstr.left() + x), uint16_t(dstr.top() + y));
            spx px;
            gfx_result r = src.point(sp, &px);
            if (r != gfx_result::success) return r;
            dpx out;
            if constexpr (spx::has_alpha && is_draw_source_v<Destination>) {
                dpx bg;
                r = dst.point(dp, &bg);
                if (r != gfx_result::success) return r;
                r = convert_palette(dst, src, px, &out, &bg);
            } else {
                r = convert_palette(dst, src, px, &out);
            }
            if (r != gfx_result::success) return r;
            r = dst.point(dp, out);
            if (r != gfx_result::success) return r;
        }
    }
    return gfx_result::success;
}
}  // namespace helpers
}  // namespace gfx
#endif

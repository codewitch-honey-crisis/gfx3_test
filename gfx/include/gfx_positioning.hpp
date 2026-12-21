#ifndef GFX_POSITIONING_HPP
#define GFX_POSITIONING_HPP
/// @file gfx_positioning.hpp
/// Points, sizes, rectangles and paths.
///
/// Scalar types (pointx, sizex, rectx) copy by default: a plain verb returns a
/// modified copy and is [[nodiscard]], so a 2.x-style call that expected
/// mutation produces a warning. The `_in_place` verb mutates and returns `*this`.
///
/// Paths are views over caller storage and never copy their points, so every
/// path operation is in place and exists only in its `_in_place` form.
#include "gfx_core.hpp"

namespace gfx {
namespace helpers {
// the smallest and largest values of a coordinate type. (htcw_bits'
// num_metrics<int16_t>::max comes out -1: (mask << 1) >> 1 promotes to int,
// so the shift back keeps the top bit.)
// (split by signedness so neither form is compiled for the other: MSVC warns
// about a negated unsigned in the branch a conditional never takes.)
template <typename T, bool Signed = (T(-1) < T(0))>
struct pos_limits {
    using U = bits::unsignedx<T>;
    static constexpr bool is_signed = true;
    static constexpr T max = T(U(U(~U(0)) >> 1));
    static constexpr T min = T(-max - 1);
};
template <typename T>
struct pos_limits<T, false> {
    using U = bits::unsignedx<T>;
    static constexpr bool is_signed = false;
    static constexpr T max = T(U(~U(0)));
    static constexpr T min = T(0);
};
#ifndef GFX_NO_FLOATING_POINT
template <>
struct pos_limits<float, true> {
    static constexpr bool is_signed = true;
    static constexpr float max = 3.402823466e+38f;
    static constexpr float min = -3.402823466e+38f;
};
#endif
}  // namespace helpers

namespace helpers {
// wide enough for products of two coordinate differences
template <typename T>
using pos_wide_t = conditional_t<is_floating_v<T>, T, conditional_t<(sizeof(T) <= 2), int32_t, int64_t>>;
}  // namespace helpers

template <typename T>
struct rectx;

/// @brief A 2D point.
/// @tparam T the coordinate type (int16_t, uint16_t, int32_t, uint32_t or float)
template <typename T>
struct pointx final {
    /// @brief This type.
    using type = pointx;
    /// @brief The coordinate type.
    using value_type = T;
    /// @brief The signed counterpart of the coordinate type, used for offsets.
    using signed_type = bits::signedx<value_type>;
    /// @brief The x coordinate.
    T x;
    /// @brief The y coordinate.
    T y;
    /// @brief Constructs the point (0,0).
    constexpr pointx() : x(0), y(0) {}
    /// @brief Constructs a point at (x,y).
    /// @param x the x coordinate
    /// @param y the y coordinate
    constexpr pointx(T x, T y) : x(x), y(y) {}
    /// @brief Converts to a point with another coordinate type (for example
    /// `(spoint16)pt`, `(pointf)pt`). Values out of range wrap or truncate.
    /// @return the converted point
    template <typename U>
    constexpr explicit operator pointx<U>() const { return pointx<U>(U(x), U(y)); }
    /// @brief True if both coordinates are equal.
    /// @param rhs the other operand
    /// @return true if both coordinates are equal
    constexpr bool operator==(const type& rhs) const { return x == rhs.x && y == rhs.y; }
    /// @brief True if either coordinate differs.
    /// @param rhs the other operand
    /// @return true if either coordinate differs
    constexpr bool operator!=(const type& rhs) const { return !(*this == rhs); }

    /// @brief Returns a copy moved by (dx,dy).
    /// @param dx the horizontal offset
    /// @param dy the vertical offset
    /// @return a copy moved by (dx,dy)
    [[nodiscard]] constexpr pointx offset(signed_type dx, signed_type dy) const { return type(T(x + dx), T(y + dy)); }
    /// @brief Returns a copy moved by adjust.
    /// @param adjust the adjustment
    /// @return a copy moved by adjust
    [[nodiscard]] constexpr pointx offset(pointx<signed_type> adjust) const { return offset(adjust.x, adjust.y); }
    /// @brief Moves this point by (dx,dy).
    /// @param dx the horizontal offset
    /// @param dy the vertical offset
    /// @return *this
    constexpr type& offset_in_place(signed_type dx, signed_type dy) {
        x = T(x + dx);
        y = T(y + dy);
        return *this;
    }
    /// @brief Moves this point by adjust.
    /// @param adjust the adjustment
    /// @return *this
    constexpr type& offset_in_place(pointx<signed_type> adjust) { return offset_in_place(adjust.x, adjust.y); }

    /// @brief The point with both coordinates at the type's minimum.
    static const pointx min_;
    /// @brief The point (0,0).
    static const pointx zero;
    /// @brief The point with both coordinates at the type's maximum.
    static const pointx max_;
};
// pointx's constants. Declared const in the class (it can't hold a constexpr
// member of its own type) and defined constexpr here. clang won't fold this
// generic definition in constant expressions, so gfx's coordinate types get
// explicit specializations at the end of this file, which every compiler
// folds; other T are constexpr on gcc and work at runtime everywhere.
template <typename T>
constexpr pointx<T> pointx<T>::min_{helpers::pos_limits<T>::min, helpers::pos_limits<T>::min};
template <typename T>
constexpr pointx<T> pointx<T>::zero{T(0), T(0)};
template <typename T>
constexpr pointx<T> pointx<T>::max_{helpers::pos_limits<T>::max, helpers::pos_limits<T>::max};

/// @brief A width and height.
/// @tparam T the value type (int16_t, uint16_t, int32_t, uint32_t or float)
template <typename T>
struct sizex final {
    /// @brief This type.
    using type = sizex;
    /// @brief The value type.
    using value_type = T;
    /// @brief The signed counterpart of the value type, used for adjustments.
    using signed_type = bits::signedx<value_type>;
    /// @brief The width.
    T width;
    /// @brief The height.
    T height;
    /// @brief Constructs a 0x0 size.
    constexpr sizex() : width(0), height(0) {}
    /// @brief Constructs a size of width x height.
    /// @param width the width
    /// @param height the height
    constexpr sizex(T width, T height) : width(width), height(height) {}

    /// @brief Returns a copy with dw added to the width and dh to the height.
    /// @param dw the width change
    /// @param dh the height change
    /// @return a copy with dw added to the width and dh to the height
    [[nodiscard]] constexpr sizex inflate(signed_type dw, signed_type dh) const { return sizex(T(width + dw), T(height + dh)); }
    /// @brief Adds dw to the width and dh to the height.
    /// @param dw the width change
    /// @param dh the height change
    /// @return *this
    constexpr type& inflate_in_place(signed_type dw, signed_type dh) {
        width = T(width + dw);
        height = T(height + dh);
        return *this;
    }
    /// @brief Returns a copy with width and height swapped.
    /// @return a copy with width and height swapped
    [[nodiscard]] constexpr sizex flip() const { return {height, width}; }
    /// @brief Swaps width and height.
    /// @return *this
    constexpr type& flip_in_place() {
        const T t = width;
        width = height;
        height = t;
        return *this;
    }
    /// @brief Returns the rectangle at (0,0) with this size.
    /// @return the rectangle at (0,0) with this size
    [[nodiscard]] constexpr rectx<T> bounds() const;

    /// @brief Converts to a size with another value type. Values out of range wrap or truncate.
    /// @return the converted size
    template <typename U>
    constexpr explicit operator sizex<U>() const { return sizex<U>(U(width), U(height)); }
#ifndef GFX_NO_FLOATING_POINT
    /// @brief The width divided by the height.
    /// @return the width divided by the height
    constexpr float aspect_ratio() const { return (float)width / (float)height; }
#endif
    /// @brief True if width and height are equal.
    /// @param rhs the other operand
    /// @return true if width and height are equal
    constexpr bool operator==(const sizex& rhs) const { return width == rhs.width && height == rhs.height; }
    /// @brief True if width or height differs.
    /// @param rhs the other operand
    /// @return true if width or height differs
    constexpr bool operator!=(const sizex& rhs) const { return !(*this == rhs); }
    /// @brief width * height.
    /// @return the area
    constexpr size_t area() const { return size_t(width) * size_t(height); }

    /// @brief The size with both values at the type's minimum.
    static const sizex min_;
    /// @brief The size 0x0.
    static const sizex zero;
    /// @brief The size with both values at the type's maximum.
    static const sizex max_;
};
// sizex's constants, as pointx's (see there; specialized at the end of this
// file for gfx's coordinate types).
template <typename T>
constexpr sizex<T> sizex<T>::min_{helpers::pos_limits<T>::min, helpers::pos_limits<T>::min};
template <typename T>
constexpr sizex<T> sizex<T>::zero{T(0), T(0)};
template <typename T>
constexpr sizex<T> sizex<T>::max_{helpers::pos_limits<T>::max, helpers::pos_limits<T>::max};

/// @brief Describes which axes of a rectangle run backward (x1 > x2 or y1 > y2).
enum struct rect_orientation {
    /// @brief x1 <= x2 and y1 <= y2.
    normalized = 0,
    /// @brief At least one axis is flipped.
    denormalized = 1,
    /// @brief x1 > x2.
    flipped_horizontal = 2 | denormalized,
    /// @brief y1 > y2.
    flipped_vertical = 4 | denormalized,
    /// @brief x1 > x2 and y1 > y2.
    flipped_all = flipped_horizontal | flipped_vertical
};

/// @brief A rectangle with inclusive corners (x1,y1) and (x2,y2). The corners may be
/// in either order; a flipped rectangle draws mirrored where drawing supports it.
/// @tparam T the coordinate type (int16_t, uint16_t, int32_t, uint32_t or float)
template <typename T>
struct rectx final {
    /// @brief This type.
    using type = rectx;
    /// @brief The coordinate type.
    using value_type = T;
    /// @brief The signed counterpart of the coordinate type, used for offsets.
    using signed_type = bits::signedx<value_type>;
    /// @brief The first corner's x.
    T x1;
    /// @brief The first corner's y.
    T y1;
    /// @brief The second corner's x (inclusive).
    T x2;
    /// @brief The second corner's y (inclusive).
    T y2;
    /// @brief Constructs the single-pixel rectangle at (0,0).
    constexpr rectx() : x1(0), y1(0), x2(0), y2(0) {}
    /// @brief Constructs a rectangle from inclusive corners.
    /// @param x1 the first x coordinate
    /// @param y1 the first y coordinate
    /// @param x2 the second x coordinate
    /// @param y2 the second y coordinate
    constexpr rectx(T x1, T y1, T x2, T y2) : x1(x1), y1(y1), x2(x2), y2(y2) {}
    /// @brief Constructs a rectangle at location with the given size.
    /// @param location the top left corner
    /// @param size the size
    constexpr rectx(pointx<T> location, sizex<T> size)
        : x1(location.x), y1(location.y), x2(T(location.x + size.width - 1)), y2(T(location.y + size.height - 1)) {}
    /// @brief Constructs a rectangle from two inclusive corner points.
    /// @param point1 one corner
    /// @param point2 the opposite corner
    constexpr rectx(pointx<T> point1, pointx<T> point2) : x1(point1.x), y1(point1.y), x2(point2.x), y2(point2.y) {}
    /// @brief Constructs a square around center, with distance from the center to each side.
    /// Useful as the bounds of a circle.
    /// @param center the center
    /// @param distance half the square's side
    constexpr rectx(pointx<T> center, T distance)
        : x1(T(center.x - distance)), y1(T(center.y - distance)), x2(T(center.x + distance - 1)), y2(T(center.y + distance - 1)) {}

    /// @brief True if all four coordinates are equal.
    /// @param rhs the other operand
    /// @return true if all four coordinates are equal
    constexpr bool operator==(const type& rhs) const { return x1 == rhs.x1 && y1 == rhs.y1 && x2 == rhs.x2 && y2 == rhs.y2; }
    /// @brief True if any coordinate differs.
    /// @param rhs the other operand
    /// @return true if any coordinate differs
    constexpr bool operator!=(const type& rhs) const { return !(*this == rhs); }

    /// @brief The smaller x.
    /// @return the smaller x
    constexpr T left() const { return (x1 <= x2) ? x1 : x2; }
    /// @brief The larger x.
    /// @return the larger x
    constexpr T right() const { return (x1 > x2) ? x1 : x2; }
    /// @brief The smaller y.
    /// @return the smaller y
    constexpr T top() const { return (y1 <= y2) ? y1 : y2; }
    /// @brief The larger y.
    /// @return the larger y
    constexpr T bottom() const { return (y1 > y2) ? y1 : y2; }
    /// @brief The width, counting both edges.
    /// @return the width, counting both edges
    constexpr T width() const { return x2 >= x1 ? T(x2 - x1 + 1) : T(x1 - x2 + 1); }
    /// @brief The height, counting both edges.
    /// @return the height, counting both edges
    constexpr T height() const { return y2 >= y1 ? T(y2 - y1 + 1) : T(y1 - y2 + 1); }
    /// @brief The corner (x1,y1).
    /// @return the corner (x1,y1)
    constexpr pointx<T> point1() const { return pointx<T>(x1, y1); }
    /// @brief The corner (x2,y2).
    /// @return the corner (x2,y2)
    constexpr pointx<T> point2() const { return pointx<T>(x2, y2); }
    /// @brief The top left corner, regardless of orientation.
    /// @return the top left corner, regardless of orientation
    constexpr pointx<T> top_left() const { return pointx<T>(left(), top()); }
    /// @brief The top right corner, regardless of orientation.
    /// @return the top right corner, regardless of orientation
    constexpr pointx<T> top_right() const { return pointx<T>(right(), top()); }
    /// @brief The bottom left corner, regardless of orientation.
    /// @return the bottom left corner, regardless of orientation
    constexpr pointx<T> bottom_left() const { return pointx<T>(left(), bottom()); }
    /// @brief The bottom right corner, regardless of orientation.
    /// @return the bottom right corner, regardless of orientation
    constexpr pointx<T> bottom_right() const { return pointx<T>(right(), bottom()); }
    /// @brief The top left corner.
    /// @return the top left corner
    constexpr pointx<T> location() const { return top_left(); }
    /// @brief The width and height.
    /// @return the width and height
    constexpr sizex<T> dimensions() const { return sizex<T>(width(), height()); }
    /// @brief width() * height().
    /// @return the area
    constexpr size_t area() const { return size_t(width()) * size_t(height()); }
    /// @brief The step (+1 or -1) that moves x1 toward x2.
    /// @return the step (+1 or -1) that moves x1 toward x2
    constexpr signed_type delta_x() const { return x2 >= x1 ? signed_type(1) : signed_type(-1); }
    /// @brief The step (+1 or -1) that moves y1 toward y2.
    /// @return the step (+1 or -1) that moves y1 toward y2
    constexpr signed_type delta_y() const { return y2 >= y1 ? signed_type(1) : signed_type(-1); }
#ifndef GFX_NO_FLOATING_POINT
    /// @brief The width divided by the height.
    /// @return the width divided by the height
    constexpr float aspect_ratio() const { return (float)width() / (float)height(); }
#endif

    /// @brief True if pt lies inside or on the edge of the rectangle.
    /// @param pt the point
    /// @return true if pt lies inside or on the edge of the rectangle
    constexpr bool intersects(pointx<T> pt) const {
        return pt.x >= left() && pt.x <= right() && pt.y >= top() && pt.y <= bottom();
    }
    /// @brief True if the two rectangles share at least one point.
    /// @param rect the other rectangle
    /// @return true if the two rectangles share at least one point
    constexpr bool intersects(const rectx& rect) const {
        return left() <= rect.right() && right() >= rect.left() && top() <= rect.bottom() && bottom() >= rect.top();
    }
    /// @brief True if this rectangle entirely contains other.
    /// @param other the other value
    /// @return true if this rectangle entirely contains other
    constexpr bool contains(const rectx& other) const { return intersects(other.point1()) && intersects(other.point2()); }

    /// @brief Which axes run backward.
    /// @return the orientation
    constexpr rect_orientation orientation() const {
        int result = (int)rect_orientation::normalized;
        if (x1 > x2) result |= (int)rect_orientation::flipped_horizontal;
        if (y1 > y2) result |= (int)rect_orientation::flipped_vertical;
        return (rect_orientation)result;
    }

    /// @brief Moves every side outward by dx (left and right) and dy (top and bottom),
    /// keeping the orientation. Negative values shrink. The width grows by 2*dx.
    /// @param dx the horizontal offset
    /// @param dy the vertical offset
    /// @return *this
    constexpr type& inflate_in_place(signed_type dx, signed_type dy) {
        if (x1 <= x2) { x1 = T(x1 - dx); x2 = T(x2 + dx); } else { x1 = T(x1 + dx); x2 = T(x2 - dx); }
        if (y1 <= y2) { y1 = T(y1 - dy); y2 = T(y2 + dy); } else { y1 = T(y1 + dy); y2 = T(y2 - dy); }
        return *this;
    }
    /// @brief Moves every side outward by adjust.width and adjust.height.
    /// @param adjust the adjustment
    /// @return *this
    constexpr type& inflate_in_place(sizex<signed_type> adjust) { return inflate_in_place(adjust.width, adjust.height); }
    /// @brief Returns a copy with every side moved outward by dx and dy.
    /// @param dx the horizontal offset
    /// @param dy the vertical offset
    /// @return a copy with every side moved outward by dx and dy
    [[nodiscard]] constexpr rectx inflate(signed_type dx, signed_type dy) const { return rectx(*this).inflate_in_place(dx, dy); }
    /// @brief Returns a copy with every side moved outward by adjust.
    /// @param adjust the adjustment
    /// @return a copy with every side moved outward by adjust
    [[nodiscard]] constexpr rectx inflate(sizex<signed_type> adjust) const { return inflate(adjust.width, adjust.height); }

    /// @brief Moves the rectangle by (dx,dy).
    /// @param dx the horizontal offset
    /// @param dy the vertical offset
    /// @return *this
    constexpr type& offset_in_place(signed_type dx, signed_type dy) {
        x1 = T(x1 + dx); y1 = T(y1 + dy); x2 = T(x2 + dx); y2 = T(y2 + dy);
        return *this;
    }
    /// @brief Moves the rectangle by adjust.
    /// @param adjust the adjustment
    /// @return *this
    constexpr type& offset_in_place(pointx<signed_type> adjust) { return offset_in_place(adjust.x, adjust.y); }
    /// @brief Returns a copy moved by (dx,dy).
    /// @param dx the horizontal offset
    /// @param dy the vertical offset
    /// @return a copy moved by (dx,dy)
    [[nodiscard]] constexpr rectx offset(signed_type dx, signed_type dy) const { return rectx(*this).offset_in_place(dx, dy); }
    /// @brief Returns a copy moved by adjust.
    /// @param adjust the adjustment
    /// @return a copy moved by adjust
    [[nodiscard]] constexpr rectx offset(pointx<signed_type> adjust) const { return offset(adjust.x, adjust.y); }

    /// @brief Moves the rectangle horizontally so it is centered within bounds.
    /// @param bounds the bounding rectangle
    /// @return *this
    constexpr type& center_horizontal_in_place(const rectx& bounds) {
        offset_in_place(signed_type(bounds.left() - left() + (bounds.width() - width()) / 2), 0);
        return *this;
    }
    /// @brief Moves the rectangle vertically so it is centered within bounds.
    /// @param bounds the bounding rectangle
    /// @return *this
    constexpr type& center_vertical_in_place(const rectx& bounds) {
        offset_in_place(0, signed_type(bounds.top() - top() + (bounds.height() - height()) / 2));
        return *this;
    }
    /// @brief Moves the rectangle so it is centered within bounds.
    /// @param bounds the bounding rectangle
    /// @return *this
    constexpr type& center_in_place(const rectx& bounds) { return center_horizontal_in_place(bounds).center_vertical_in_place(bounds); }
    /// @brief Returns a copy centered horizontally within bounds.
    /// @param bounds the bounding rectangle
    /// @return a copy centered horizontally within bounds
    [[nodiscard]] constexpr rectx center_horizontal(const rectx& bounds) const { return rectx(*this).center_horizontal_in_place(bounds); }
    /// @brief Returns a copy centered vertically within bounds.
    /// @param bounds the bounding rectangle
    /// @return a copy centered vertically within bounds
    [[nodiscard]] constexpr rectx center_vertical(const rectx& bounds) const { return rectx(*this).center_vertical_in_place(bounds); }
    /// @brief Returns a copy centered within bounds.
    /// @param bounds the bounding rectangle
    /// @return a copy centered within bounds
    [[nodiscard]] constexpr rectx center(const rectx& bounds) const { return rectx(*this).center_in_place(bounds); }

    /// @brief Swaps corners as needed so that x1 <= x2 and y1 <= y2.
    /// @return *this
    constexpr type& normalize_in_place() {
        if (x1 > x2) { const T t = x1; x1 = x2; x2 = t; }
        if (y1 > y2) { const T t = y1; y1 = y2; y2 = t; }
        return *this;
    }
    /// @brief Returns a normalized copy (x1 <= x2 and y1 <= y2).
    /// @return a normalized copy (x1 <= x2 and y1 <= y2)
    [[nodiscard]] constexpr rectx normalize() const { return rectx(*this).normalize_in_place(); }

    /// @brief Normalizes, then moves the rectangle so its top left is at least (0,0).
    /// @return *this
    constexpr type& clamp_top_left_to_at_least_zero_in_place() {
        normalize_in_place();
        if constexpr (bits::num_metrics<T>::is_signed) {
            offset_in_place(x1 < 0 ? signed_type(-x1) : signed_type(0), y1 < 0 ? signed_type(-y1) : signed_type(0));
        }
        return *this;
    }
    /// @brief Returns a normalized copy moved so its top left is at least (0,0).
    /// @return a normalized copy moved so its top left is at least (0,0)
    [[nodiscard]] constexpr rectx clamp_top_left_to_at_least_zero() const { return rectx(*this).clamp_top_left_to_at_least_zero_in_place(); }

    /// @brief Clips the rectangle to bounds, keeping its orientation. The result is
    /// only meaningful when the rectangles intersect.
    /// @param bounds the bounding rectangle
    /// @return *this
    constexpr type& crop_in_place(const rectx& bounds) {
        T& lx = x1 <= x2 ? x1 : x2;
        T& hx = x1 <= x2 ? x2 : x1;
        T& ly = y1 <= y2 ? y1 : y2;
        T& hy = y1 <= y2 ? y2 : y1;
        if (lx < bounds.left()) lx = bounds.left();
        if (hx > bounds.right()) hx = bounds.right();
        if (ly < bounds.top()) ly = bounds.top();
        if (hy > bounds.bottom()) hy = bounds.bottom();
        return *this;
    }
    /// @brief Returns a copy clipped to bounds, keeping its orientation.
    /// @param bounds the bounding rectangle
    /// @return a copy clipped to bounds, keeping its orientation
    [[nodiscard]] constexpr rectx crop(const rectx& bounds) const { return rectx(*this).crop_in_place(bounds); }

    /// @brief Swaps x1 and x2.
    /// @return *this
    constexpr type& flip_horizontal_in_place() { const T t = x1; x1 = x2; x2 = t; return *this; }
    /// @brief Swaps y1 and y2.
    /// @return *this
    constexpr type& flip_vertical_in_place() { const T t = y1; y1 = y2; y2 = t; return *this; }
    /// @brief Swaps both corners.
    /// @return *this
    constexpr type& flip_all_in_place() { return flip_horizontal_in_place().flip_vertical_in_place(); }
    /// @brief Returns a copy with x1 and x2 swapped.
    /// @return a copy with x1 and x2 swapped
    [[nodiscard]] constexpr rectx flip_horizontal() const { return rectx(x2, y1, x1, y2); }
    /// @brief Returns a copy with y1 and y2 swapped.
    /// @return a copy with y1 and y2 swapped
    [[nodiscard]] constexpr rectx flip_vertical() const { return rectx(x1, y2, x2, y1); }
    /// @brief Returns a copy with both corners swapped.
    /// @return a copy with both corners swapped
    [[nodiscard]] constexpr rectx flip_all() const { return rectx(x2, y2, x1, y1); }

    /// @brief Grows to the smallest normalized rectangle containing both rectangles.
    /// @param other the other value
    /// @return *this
    constexpr type& merge_in_place(const rectx& other) {
        const rectx o = other.normalize();
        normalize_in_place();
        if (o.x1 < x1) x1 = o.x1;
        if (o.x2 > x2) x2 = o.x2;
        if (o.y1 < y1) y1 = o.y1;
        if (o.y2 > y2) y2 = o.y2;
        return *this;
    }
    /// @brief Returns the smallest normalized rectangle containing both rectangles.
    /// @param other the other value
    /// @return the smallest normalized rectangle containing both rectangles
    [[nodiscard]] constexpr rectx merge(const rectx& other) const { return rectx(*this).merge_in_place(other); }

    /// @brief Splits this rectangle into the pieces left over after removing split_rect.
    /// @param split_rect the area to cut out
    /// @param out_count the capacity of out_rects
    /// @param out_rects receives up to 4 non-overlapping pieces
    /// @return the number of pieces written (0 if the rectangles don't intersect)
    constexpr size_t split(const rectx& split_rect, size_t out_count, rectx* out_rects) const {
        if (0 == out_count || !intersects(split_rect)) return 0;
        size_t result = 0;
        if (split_rect.top() > top()) {
            out_rects[result++] = rectx(left(), top(), right(), T(split_rect.top() - 1));
            if (result == out_count) return result;
        }
        const T mid_top = split_rect.top() > top() ? split_rect.top() : top();
        const T mid_bottom = split_rect.bottom() < bottom() ? split_rect.bottom() : bottom();
        if (split_rect.left() > left()) {
            out_rects[result++] = rectx(left(), mid_top, T(split_rect.left() - 1), mid_bottom);
            if (result == out_count) return result;
        }
        if (split_rect.right() < right()) {
            out_rects[result++] = rectx(T(split_rect.right() + 1), mid_top, right(), mid_bottom);
            if (result == out_count) return result;
        }
        if (split_rect.bottom() < bottom()) {
            out_rects[result++] = rectx(left(), T(split_rect.bottom() + 1), right(), bottom());
        }
        return result;
    }
    /// @brief Splits this rectangle into the pieces left over after removing split_rect.
    /// @param split_rect the area to cut out
    /// @param out receives up to 4 non-overlapping pieces (its size is the capacity)
    /// @return the number of pieces written (0 if the rectangles don't intersect)
    constexpr size_t split(const rectx& split_rect, array_view<rectx> out) const { return split(split_rect, out.size(), out.data()); }

    /// @brief Converts to a rectangle with another coordinate type. Values out of range wrap or truncate.
    /// @return the converted rectangle
    template <typename U>
    constexpr explicit operator rectx<U>() const { return rectx<U>(U(x1), U(y1), U(x2), U(y2)); }
};

template <typename T>
constexpr rectx<T> sizex<T>::bounds() const {
    return rectx<T>(pointx<T>(0, 0), *this);
}

namespace helpers {
// a path's storage: an array_view in RAM, or a read-only PROGMEM view
template <typename PointT, memory_space Space>
using path_view_t = conditional_t<Space == memory_space::ram, array_view<PointT>, progmem_array_view<PointT, Space>>;
}  // namespace helpers

/// @brief A view over a caller-owned array of points. Nothing here copies or allocates.
/// Use pathx<T> for a mutable view and const_pathx<T> for a read-only one; a
/// mutable path converts implicitly to a const one. progmem_pathx<T> is a
/// read-only view of a PROGMEM array: its points are read with memcpy_P and
/// returned by value, and it has no data()/begin()/end(). Where flash reads
/// like RAM (no GFX_HAS_PROGMEM), it is const_pathx<T>.
/// @tparam PointT pointx<T>, or const pointx<T> for a read-only view
/// @tparam Space where the points live
template <typename PointT, memory_space Space = memory_space::ram>
struct basic_path final : helpers::path_view_t<PointT, Space> {
    using view_type = helpers::path_view_t<PointT, Space>;
    static_assert(Space == memory_space::ram || helpers::is_const_v<PointT>, "A PROGMEM path is read-only: use a const point type");

   private:
    static view_type view_from(progmem_address points, size_t size) {
        if constexpr (Space == memory_space::ram) {
            return view_type(static_cast<PointT*>(points.pointer()), size);
        } else {
            return view_type(points, size);
        }
    }

   public:
    /// @brief The point type, without const.
    using point_type = helpers::remove_const_t<PointT>;
    /// @brief The coordinate type.
    using value_type = typename point_type::value_type;
    /// @brief The signed counterpart of the coordinate type, used for offsets.
    using signed_type = bits::signedx<value_type>;
    /// @brief True for a read-only view.
    static constexpr bool is_const_path = helpers::is_const_v<PointT>;

    // size(), empty(), subview() and operator[] come from the view; in RAM,
    // so do data(), begin() and end() (plain pointers)

    /// @brief Constructs an empty path.
    constexpr basic_path() : view_type() {}
    /// @brief Constructs a view of size points starting at points.
    /// @param size the number of points
    /// @param points the points
    constexpr basic_path(size_t size, PointT* points) : view_type(points, size) {}
    /// @brief Constructs a read-only view of size points in flash, at
    /// GFX_PROGMEM_ADDRESS(array). Use it for progmem_pathx; on an AVR with
    /// more than 64 KB of flash it reaches all of flash. Where flash reads
    /// like RAM, it is a plain view of the array.
    /// @param size the number of points
    /// @param points the points
    template <typename P = PointT, typename = helpers::enable_if_t<helpers::is_const_v<P>>>
    basic_path(size_t size, progmem_address points) : view_type(view_from(points, size)) {}
    /// @brief Constructs a view of a whole array, taking its size from the array type.
    /// @param points the points
    /// @return the result
    template <size_t N>
    constexpr basic_path(PointT (&points)[N]) : view_type(points, N) {}
    /// @brief Converts a mutable path to a read-only one (in RAM).
    /// @param rhs the other operand
    template <typename P = PointT, typename = helpers::enable_if_t<helpers::is_const_v<P> && Space == memory_space::ram>>
    constexpr basic_path(const basic_path<point_type>& rhs) : view_type(rhs.data(), rhs.size()) {}

    /// @brief The smallest normalized rectangle containing every point; (0,0,0,0) when empty.
    /// @return the smallest normalized rectangle containing every point; (0,0,0,0) when empty
    constexpr rectx<value_type> bounds() const {
        if (0 == this->size()) return rectx<value_type>(0, 0, 0, 0);
        const point_type first = (*this)[0];
        rectx<value_type> result(first, first);
        for (size_t i = 1; i < this->size(); ++i) {
            const point_type p = (*this)[i];
            if (p.x < result.x1) result.x1 = p.x;
            if (p.x > result.x2) result.x2 = p.x;
            if (p.y < result.y1) result.y1 = p.y;
            if (p.y > result.y2) result.y2 = p.y;
        }
        return result;
    }
    /// @brief The size of bounds(); 0x0 when empty.
    /// @return the size of bounds(); 0x0 when empty
    constexpr sizex<value_type> dimensions() const {
        return 0 == this->size() ? sizex<value_type>(0, 0) : bounds().dimensions();
    }
    /// @brief Tests a point against the path.
    /// @param location the point to test
    /// @param polygon when true, treat the path as a closed polygon and also
    ///   return true for points inside it (even-odd rule)
    /// @return true if location is on a vertex or edge, or inside when polygon is true
    constexpr bool intersects(point_type location, bool polygon = false) const {
        using w = helpers::pos_wide_t<value_type>;
        if (0 == this->size()) return false;
        size_t j = this->size() - 1;
        bool inside = false;
        for (size_t i = 0; i < this->size(); ++i) {
            const point_type pi = (*this)[i];
            const point_type pj = (*this)[j];
            if (location.x == pi.x && location.y == pi.y) return true;
            if ((pi.y > location.y) != (pj.y > location.y)) {
                const w cross = (w(location.x) - w(pi.x)) * (w(pj.y) - w(pi.y)) - (w(pj.x) - w(pi.x)) * (w(location.y) - w(pi.y));
                if (cross == 0) return true;
                if ((cross < 0) != (pj.y < pi.y)) inside = !inside;
            }
            j = i;
        }
        return inside && polygon;
    }

    /// @brief Moves every point by (dx,dy). Mutable paths only.
    /// @param dx the horizontal offset
    /// @param dy the vertical offset
    /// @return *this
    template <typename P = PointT, typename = helpers::enable_if_t<!helpers::is_const_v<P>>>
    constexpr basic_path& offset_in_place(signed_type dx, signed_type dy) {
        for (size_t i = 0; i < this->size(); ++i) (*this)[i].offset_in_place(dx, dy);
        return *this;
    }
    /// @brief Moves every point by adjust. Mutable paths only.
    /// @param adjust the adjustment
    /// @return *this
    template <typename P = PointT, typename = helpers::enable_if_t<!helpers::is_const_v<P>>>
    constexpr basic_path& offset_in_place(pointx<signed_type> adjust) {
        return offset_in_place(adjust.x, adjust.y);
    }
#ifndef GFX_NO_FLOATING_POINT
    /// @brief Multiplies every x by sx and every y by sy, about the origin. Mutable paths only.
    /// @param sx the sx
    /// @param sy the sy
    /// @return *this
    template <typename P = PointT, typename = helpers::enable_if_t<!helpers::is_const_v<P>>>
    constexpr basic_path& scale_in_place(float sx, float sy) {
        for (size_t i = 0; i < this->size(); ++i) {
            (*this)[i].x = value_type((*this)[i].x * sx);
            (*this)[i].y = value_type((*this)[i].y * sy);
        }
        return *this;
    }
    /// @brief Multiplies every coordinate by s, about the origin. Mutable paths only.
    /// @param s the s
    /// @return *this
    template <typename P = PointT, typename = helpers::enable_if_t<!helpers::is_const_v<P>>>
    constexpr basic_path& scale_in_place(float s) {
        return scale_in_place(s, s);
    }
#endif
};

/// @brief A mutable path of pointx<T>.
template <typename T> using pathx = basic_path<pointx<T>>;
/// @brief A read-only path of pointx<T>.
template <typename T> using const_pathx = basic_path<const pointx<T>>;
/// @brief A read-only path of pointx<T> over a PROGMEM array (const_pathx<T> where
/// flash reads like RAM).
template <typename T> using progmem_pathx = basic_path<const pointx<T>, memory_space::progmem>;

/// @brief A point with 16-bit signed coordinates.
using spoint16 = pointx<int16_t>;
/// @brief A size with 16-bit signed values.
using ssize16 = sizex<int16_t>;
/// @brief A rectangle with 16-bit signed coordinates.
using srect16 = rectx<int16_t>;
/// @brief A mutable path with 16-bit signed coordinates.
using spath16 = pathx<int16_t>;
/// @brief A read-only path with 16-bit signed coordinates.
using const_spath16 = const_pathx<int16_t>;
/// @brief A read-only path with 16-bit signed coordinates over a PROGMEM array.
using progmem_spath16 = progmem_pathx<int16_t>;
/// @brief A point with 16-bit unsigned coordinates.
using point16 = pointx<uint16_t>;
/// @brief A size with 16-bit unsigned values.
using size16 = sizex<uint16_t>;
/// @brief The size of a w by h rectangle after r.
/// @param size the size before turning
/// @param r the rotation
/// @return size, with width and height swapped when r turns by an odd number of quarters
constexpr size16 rotate_size(size16 size, rotation r) { return rotation_swaps_axes(r) ? size16(size.height, size.width) : size; }
/// @brief A rectangle with 16-bit unsigned coordinates.
using rect16 = rectx<uint16_t>;
/// @brief A mutable path with 16-bit unsigned coordinates.
using path16 = pathx<uint16_t>;
/// @brief A read-only path with 16-bit unsigned coordinates.
using const_path16 = const_pathx<uint16_t>;
/// @brief A read-only path with 16-bit unsigned coordinates over a PROGMEM array.
using progmem_path16 = progmem_pathx<uint16_t>;

// 32-bit coordinates are supported by all positioning types. Drawing still
// takes 16-bit geometry.
/// @brief A point with 32-bit signed coordinates.
using spoint32 = pointx<int32_t>;
/// @brief A size with 32-bit signed values.
using ssize32 = sizex<int32_t>;
/// @brief A rectangle with 32-bit signed coordinates.
using srect32 = rectx<int32_t>;
/// @brief A mutable path with 32-bit signed coordinates.
using spath32 = pathx<int32_t>;
/// @brief A read-only path with 32-bit signed coordinates.
using const_spath32 = const_pathx<int32_t>;
/// @brief A read-only path with 32-bit signed coordinates over a PROGMEM array.
using progmem_spath32 = progmem_pathx<int32_t>;
/// @brief A point with 32-bit unsigned coordinates.
using point32 = pointx<uint32_t>;
/// @brief A size with 32-bit unsigned values.
using size32 = sizex<uint32_t>;
/// @brief A rectangle with 32-bit unsigned coordinates.
using rect32 = rectx<uint32_t>;
/// @brief A mutable path with 32-bit unsigned coordinates.
using path32 = pathx<uint32_t>;
/// @brief A read-only path with 32-bit unsigned coordinates.
using const_path32 = const_pathx<uint32_t>;
/// @brief A read-only path with 32-bit unsigned coordinates over a PROGMEM array.
using progmem_path32 = progmem_pathx<uint32_t>;

#ifndef GFX_NO_FLOATING_POINT
/// @brief A point with floating point coordinates.
using pointf = pointx<float>;
/// @brief A size with floating point values.
using sizef = sizex<float>;
/// @brief A rectangle with floating point coordinates.
using rectf = rectx<float>;
/// @brief A mutable path with floating point coordinates.
using pathf = pathx<float>;
/// @brief A read-only path with floating point coordinates.
using const_pathf = const_pathx<float>;
/// @brief A read-only path with floating point coordinates over a PROGMEM array.
using progmem_pathf = progmem_pathx<float>;
#endif

/// @cond
// The constants for gfx's coordinate types, specialized so clang folds them
// in constant expressions too (see pointx).
template <>
inline constexpr pointx<int16_t> pointx<int16_t>::min_{helpers::pos_limits<int16_t>::min, helpers::pos_limits<int16_t>::min};
template <>
inline constexpr pointx<int16_t> pointx<int16_t>::zero{int16_t(0), int16_t(0)};
template <>
inline constexpr pointx<int16_t> pointx<int16_t>::max_{helpers::pos_limits<int16_t>::max, helpers::pos_limits<int16_t>::max};
template <>
inline constexpr sizex<int16_t> sizex<int16_t>::min_{helpers::pos_limits<int16_t>::min, helpers::pos_limits<int16_t>::min};
template <>
inline constexpr sizex<int16_t> sizex<int16_t>::zero{int16_t(0), int16_t(0)};
template <>
inline constexpr sizex<int16_t> sizex<int16_t>::max_{helpers::pos_limits<int16_t>::max, helpers::pos_limits<int16_t>::max};
template <>
inline constexpr pointx<uint16_t> pointx<uint16_t>::min_{helpers::pos_limits<uint16_t>::min, helpers::pos_limits<uint16_t>::min};
template <>
inline constexpr pointx<uint16_t> pointx<uint16_t>::zero{uint16_t(0), uint16_t(0)};
template <>
inline constexpr pointx<uint16_t> pointx<uint16_t>::max_{helpers::pos_limits<uint16_t>::max, helpers::pos_limits<uint16_t>::max};
template <>
inline constexpr sizex<uint16_t> sizex<uint16_t>::min_{helpers::pos_limits<uint16_t>::min, helpers::pos_limits<uint16_t>::min};
template <>
inline constexpr sizex<uint16_t> sizex<uint16_t>::zero{uint16_t(0), uint16_t(0)};
template <>
inline constexpr sizex<uint16_t> sizex<uint16_t>::max_{helpers::pos_limits<uint16_t>::max, helpers::pos_limits<uint16_t>::max};
template <>
inline constexpr pointx<int32_t> pointx<int32_t>::min_{helpers::pos_limits<int32_t>::min, helpers::pos_limits<int32_t>::min};
template <>
inline constexpr pointx<int32_t> pointx<int32_t>::zero{int32_t(0), int32_t(0)};
template <>
inline constexpr pointx<int32_t> pointx<int32_t>::max_{helpers::pos_limits<int32_t>::max, helpers::pos_limits<int32_t>::max};
template <>
inline constexpr sizex<int32_t> sizex<int32_t>::min_{helpers::pos_limits<int32_t>::min, helpers::pos_limits<int32_t>::min};
template <>
inline constexpr sizex<int32_t> sizex<int32_t>::zero{int32_t(0), int32_t(0)};
template <>
inline constexpr sizex<int32_t> sizex<int32_t>::max_{helpers::pos_limits<int32_t>::max, helpers::pos_limits<int32_t>::max};
template <>
inline constexpr pointx<uint32_t> pointx<uint32_t>::min_{helpers::pos_limits<uint32_t>::min, helpers::pos_limits<uint32_t>::min};
template <>
inline constexpr pointx<uint32_t> pointx<uint32_t>::zero{uint32_t(0), uint32_t(0)};
template <>
inline constexpr pointx<uint32_t> pointx<uint32_t>::max_{helpers::pos_limits<uint32_t>::max, helpers::pos_limits<uint32_t>::max};
template <>
inline constexpr sizex<uint32_t> sizex<uint32_t>::min_{helpers::pos_limits<uint32_t>::min, helpers::pos_limits<uint32_t>::min};
template <>
inline constexpr sizex<uint32_t> sizex<uint32_t>::zero{uint32_t(0), uint32_t(0)};
template <>
inline constexpr sizex<uint32_t> sizex<uint32_t>::max_{helpers::pos_limits<uint32_t>::max, helpers::pos_limits<uint32_t>::max};
#ifndef GFX_NO_FLOATING_POINT
template <>
inline constexpr pointx<float> pointx<float>::min_{helpers::pos_limits<float>::min, helpers::pos_limits<float>::min};
template <>
inline constexpr pointx<float> pointx<float>::zero{float(0), float(0)};
template <>
inline constexpr pointx<float> pointx<float>::max_{helpers::pos_limits<float>::max, helpers::pos_limits<float>::max};
template <>
inline constexpr sizex<float> sizex<float>::min_{helpers::pos_limits<float>::min, helpers::pos_limits<float>::min};
template <>
inline constexpr sizex<float> sizex<float>::zero{float(0), float(0)};
template <>
inline constexpr sizex<float> sizex<float>::max_{helpers::pos_limits<float>::max, helpers::pos_limits<float>::max};
#endif
/// @endcond

}  // namespace gfx
#endif

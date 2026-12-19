#ifndef GFX_MATRIX_HPP
#define GFX_MATRIX_HPP
/// @file gfx_matrix.hpp
/// 2D affine transforms: matrix (16.16 fixed point, whole-degree angles) and
/// matrixr (float, angles in radians; compiled out under GFX_NO_FLOATING_POINT).
///
/// Both follow gfx 2.x's matrix: six values a, b, c, d, e, f map a point as
///   x' = a*x + c*y + e
///   y' = b*x + d*y + f
/// and A * B is A first, then B. The operations (translate, scale, skew,
/// rotate) return a copy with the step applied *before* this transform, as
/// 2.x does; the _in_place variants change this one. Angles grow clockwise on
/// screen (y down): matrix takes whole degrees (through gfx's sine table, as
/// fast_arc does), matrixr takes radians, as 2.x's matrix does.
///
/// matrix::identity and matrixr::identity are identity_matrix, a type of its
/// own: a draw passed one compiles to the untransformed draw, with nothing
/// multiplied. It converts to either matrix type where one is needed.
///
/// matrix does no 64-bit arithmetic: products are split into 16-bit halves,
/// and inverting takes one 32-bit divide.
#include "gfx_core.hpp"
#include "gfx_math.hpp"
#include "gfx_positioning.hpp"
#ifndef GFX_NO_FLOATING_POINT
#include <math.h>
#endif

namespace gfx {
/// The identity transform as a type of its own (see matrix::identity). Draws
/// passed one compile to their untransformed form.
struct identity_matrix final {};

namespace helpers {
// floor(a * b / 65536) for 16.16 raws (or a 16.16 raw times a 24.8 value, for
// a 24.8 result), in 32-bit: both are split into 16-bit halves, and the sum
// is taken mod 2^32, which is exact whenever the true result fits
GFX_FORCE_INLINE int32_t fx16_mul(int32_t a, int32_t b) {
    const uint32_t al = uint32_t(a) & 0xFFFFu, bl = uint32_t(b) & 0xFFFFu;
    const uint32_t ah = uint32_t(a >> 16), bh = uint32_t(b >> 16);
    const uint32_t r = ((ah * bh) << 16) + ah * bl + al * bh + ((al * bl) >> 16);
    return int32_t(r);
}
// a Q15 trig value (32767 = 1.0) as a 16.16 raw, with 32767 exactly 1.0
GFX_FORCE_INLINE int32_t q15_to_fx16(int32_t q) {
    const bool neg = q < 0;
    const uint32_t u = uint32_t(neg ? -q : q);
    const uint32_t r = (u * 65536u + 16383u) / 32767u;
    return neg ? -int32_t(r) : int32_t(r);
}
}  // namespace helpers

/// A 2D affine transform in 16.16 fixed point. See gfx_matrix.hpp.
struct matrix final {
    /// The x scale (and rotation) term.
    math::fixed16_16 a;
    /// The y shear (and rotation) term.
    math::fixed16_16 b;
    /// The x shear (and rotation) term.
    math::fixed16_16 c;
    /// The y scale (and rotation) term.
    math::fixed16_16 d;
    /// The x translation, in pixels.
    math::fixed16_16 e;
    /// The y translation, in pixels.
    math::fixed16_16 f;

    /// The identity transform, as identity_matrix: draws passed it skip the
    /// transform at compile time. Converts to a matrix where one is needed.
    static constexpr identity_matrix identity{};

    /// Constructs the identity transform.
    constexpr matrix()
        : a(math::fixed16_16::from_raw(65536)), b(), c(), d(math::fixed16_16::from_raw(65536)), e(), f() {}
    /// Constructs the identity transform.
    constexpr matrix(identity_matrix) : matrix() {}
    /// Constructs a transform from its six values.
    constexpr matrix(math::fixed16_16 a_, math::fixed16_16 b_, math::fixed16_16 c_, math::fixed16_16 d_, math::fixed16_16 e_, math::fixed16_16 f_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_) {}
    /// Constructs a transform from the raw 16.16 values of its six terms.
    static constexpr matrix from_raw(int32_t a_, int32_t b_, int32_t c_, int32_t d_, int32_t e_, int32_t f_) {
        return matrix(math::fixed16_16::from_raw(a_), math::fixed16_16::from_raw(b_), math::fixed16_16::from_raw(c_), math::fixed16_16::from_raw(d_),
                      math::fixed16_16::from_raw(e_), math::fixed16_16::from_raw(f_));
    }

    /// True if this is exactly the identity.
    constexpr bool is_identity() const {
        return a.raw == 65536 && b.raw == 0 && c.raw == 0 && d.raw == 65536 && e.raw == 0 && f.raw == 0;
    }
    /// True if this keeps axis-aligned rectangles axis-aligned (no rotation
    /// other than multiples of 180 degrees, no shear).
    constexpr bool is_axis_aligned() const { return b.raw == 0 && c.raw == 0; }

    /// This transform, then rhs.
    matrix operator*(const matrix& rhs) const {
        using helpers::fx16_mul;
        return from_raw(fx16_mul(a.raw, rhs.a.raw) + fx16_mul(b.raw, rhs.c.raw), fx16_mul(a.raw, rhs.b.raw) + fx16_mul(b.raw, rhs.d.raw),
                        fx16_mul(c.raw, rhs.a.raw) + fx16_mul(d.raw, rhs.c.raw), fx16_mul(c.raw, rhs.b.raw) + fx16_mul(d.raw, rhs.d.raw),
                        fx16_mul(e.raw, rhs.a.raw) + fx16_mul(f.raw, rhs.c.raw) + rhs.e.raw,
                        fx16_mul(e.raw, rhs.b.raw) + fx16_mul(f.raw, rhs.d.raw) + rhs.f.raw);
    }
    /// Applies rhs after this transform.
    /// @return *this
    matrix& operator*=(const matrix& rhs) { return *this = *this * rhs; }
    /// True if every term is the same.
    constexpr bool operator==(const matrix& rhs) const {
        return a == rhs.a && b == rhs.b && c == rhs.c && d == rhs.d && e == rhs.e && f == rhs.f;
    }
    /// True if any term differs.
    constexpr bool operator!=(const matrix& rhs) const { return !(*this == rhs); }

    /// Inverts a transform.
    /// @param m the transform
    /// @param out_inverted receives the inverse (may be null to only test)
    /// @return false if m can't be inverted (it squashes to a line or point,
    ///   or its determinant is too small for 16.16)
    static bool invert(const matrix& m, matrix* out_inverted) {
        using helpers::fx16_mul;
        const int32_t det = fx16_mul(m.a.raw, m.d.raw) - fx16_mul(m.b.raw, m.c.raw);
        const uint32_t ad = uint32_t(det < 0 ? -det : det);
        if (ad < 2u) return false;
        // 1 / det in 16.16 is 2^32 / det: one 32-bit divide (one ulp short of
        // exact at most). Under 2^31 so it stays a positive int32.
        const uint32_t inv = 0xFFFFFFFFu / ad;
        if (inv > 0x7FFFFFFFu) return false;
        if (out_inverted == nullptr) return true;
        const int32_t s = det < 0 ? -int32_t(inv) : int32_t(inv);
        const int32_t ia = fx16_mul(m.d.raw, s), ib = -fx16_mul(m.b.raw, s), ic = -fx16_mul(m.c.raw, s), id = fx16_mul(m.a.raw, s);
        const int32_t ie = -(fx16_mul(m.e.raw, ia) + fx16_mul(m.f.raw, ic));
        const int32_t iff = -(fx16_mul(m.e.raw, ib) + fx16_mul(m.f.raw, id));
        *out_inverted = from_raw(ia, ib, ic, id, ie, iff);
        return true;
    }

    /// Maps a point.
    void map(math::fixed16_16 x, math::fixed16_16 y, math::fixed16_16* out_x, math::fixed16_16* out_y) const {
        using helpers::fx16_mul;
        const int32_t xx = fx16_mul(a.raw, x.raw) + fx16_mul(c.raw, y.raw) + e.raw;
        const int32_t yy = fx16_mul(b.raw, x.raw) + fx16_mul(d.raw, y.raw) + f.raw;
        *out_x = math::fixed16_16::from_raw(xx);
        *out_y = math::fixed16_16::from_raw(yy);
    }
    /// Maps a point, rounding to whole pixels.
    void map_point(spoint16 src, spoint16* out_dst) const {
        math::fixed16_16 x, y;
        map(math::fixed16_16(src.x), math::fixed16_16(src.y), &x, &y);
        *out_dst = spoint16(int16_t(x.round()), int16_t(y.round()));
    }
    /// Maps size points from src to out_dst (which may be src).
    void map_points(const spoint16* src, spoint16* out_dst, size_t size) const {
        for (size_t i = 0; i < size; ++i) map_point(src[i], out_dst + i);
    }
    /// The pixels the transformed rectangle covers: the bounding box of its
    /// four corners, where src's pixels run from corner (x1, y1) to (x2 + 1, y2 + 1).
    void map_rect(const srect16& src, srect16* out_dst) const {
        const srect16 r = src.normalize();
        const int16_t xs[2] = {r.x1, int16_t(r.x2 + 1)}, ys[2] = {r.y1, int16_t(r.y2 + 1)};
        int32_t x1 = 0, y1 = 0, x2 = 0, y2 = 0;
        for (int i = 0; i < 4; ++i) {
            math::fixed16_16 x, y;
            map(math::fixed16_16(xs[i & 1]), math::fixed16_16(ys[i >> 1]), &x, &y);
            if (i == 0 || x.raw < x1) x1 = x.raw;
            if (i == 0 || x.raw > x2) x2 = x.raw;
            if (i == 0 || y.raw < y1) y1 = y.raw;
            if (i == 0 || y.raw > y2) y2 = y.raw;
        }
        *out_dst = srect16(int16_t(math::fx_floor<16>(x1)), int16_t(math::fx_floor<16>(y1)), int16_t(math::fx_ceil<16>(x2) - 1),
                           int16_t(math::fx_ceil<16>(y2) - 1));
    }

    /// A translation, in pixels.
    static matrix create_translate(math::fixed16_16 x, math::fixed16_16 y) { return matrix(math::fixed16_16::from_raw(65536), {}, {}, math::fixed16_16::from_raw(65536), x, y); }
    /// A translation by whole pixels.
    static matrix create_translate(int16_t x, int16_t y) { return create_translate(math::fixed16_16(x), math::fixed16_16(y)); }
    /// A scale about the origin.
    static matrix create_scale(math::fixed16_16 xs, math::fixed16_16 ys) { return matrix(xs, {}, {}, ys, {}, {}); }
    /// A shear: x by the tangent of xa degrees, y by the tangent of ya degrees.
    static matrix create_skew(int16_t xa, int16_t ya) {
        return matrix(math::fixed16_16::from_raw(65536), math::fixed16_16::from_raw(tan_deg(ya)), math::fixed16_16::from_raw(tan_deg(xa)), math::fixed16_16::from_raw(65536), {}, {});
    }
    /// A horizontal shear by the tangent of angle degrees.
    static matrix create_skew_x(int16_t angle) { return create_skew(angle, 0); }
    /// A vertical shear by the tangent of angle degrees.
    static matrix create_skew_y(int16_t angle) { return create_skew(0, angle); }
    /// A rotation about the origin, in whole degrees, clockwise on screen.
    static matrix create_rotate(int16_t angle) {
        const int32_t co = helpers::q15_to_fx16(math::cos_deg(angle)), si = helpers::q15_to_fx16(math::sin_deg(angle));
        return from_raw(co, si, -si, co, 0, 0);
    }
    /// A rotation about center, in whole degrees, clockwise on screen.
    static matrix create_rotate(int16_t angle, spoint16 center) {
        return create_translate(int16_t(-center.x), int16_t(-center.y)) * create_rotate(angle) * create_translate(center.x, center.y);
    }
    /// Scales and moves content of the given size to fill bounds (stretching).
    static matrix create_fit_to(ssize16 dimensions, const srect16& bounds) {
        const srect16 b = bounds.normalize();
        const math::fixed16_16 sx = ratio(int32_t(b.x2) - b.x1 + 1, dimensions.width), sy = ratio(int32_t(b.y2) - b.y1 + 1, dimensions.height);
        return create_scale(sx, sy) * create_translate(b.x1, b.y1);
    }
    /// Scales content of the given size to fit bounds, keeping its aspect
    /// ratio, and centers it on the other axis.
    static matrix create_fit_preserve(ssize16 dimensions, const srect16& bounds) {
        const srect16 b = bounds.normalize();
        const int32_t dw = int32_t(b.x2) - b.x1 + 1, dh = int32_t(b.y2) - b.y1 + 1;
        const int32_t w = dimensions.width > 0 ? dimensions.width : 1, h = dimensions.height > 0 ? dimensions.height : 1;
        const math::fixed16_16 sx = ratio(dw, int16_t(w)), sy = ratio(dh, int16_t(h));
        const math::fixed16_16 s = sx < sy ? sx : sy;
        const math::fixed16_16 ox = math::fixed16_16(int32_t(b.x1)) + (math::fixed16_16(dw) - s * w) / 2;
        const math::fixed16_16 oy = math::fixed16_16(int32_t(b.y1)) + (math::fixed16_16(dh) - s * h) / 2;
        return create_scale(s, s) * create_translate(ox, oy);
    }

    /// This with a translation applied first.
    matrix translate(math::fixed16_16 x, math::fixed16_16 y) const { return create_translate(x, y) * *this; }
    /// This with a translation by whole pixels applied first.
    matrix translate(int16_t x, int16_t y) const { return create_translate(x, y) * *this; }
    /// This with a scale applied first.
    matrix scale(math::fixed16_16 xs, math::fixed16_16 ys) const { return create_scale(xs, ys) * *this; }
    /// This with a shear applied first.
    matrix skew(int16_t xa, int16_t ya) const { return create_skew(xa, ya) * *this; }
    /// This with a horizontal shear applied first.
    matrix skew_x(int16_t angle) const { return create_skew_x(angle) * *this; }
    /// This with a vertical shear applied first.
    matrix skew_y(int16_t angle) const { return create_skew_y(angle) * *this; }
    /// This with a rotation about the origin applied first.
    matrix rotate(int16_t angle) const { return create_rotate(angle) * *this; }
    /// This with a rotation about center applied first.
    matrix rotate(int16_t angle, spoint16 center) const { return create_rotate(angle, center) * *this; }

    /// Applies a translation first. @return *this
    matrix& translate_in_place(math::fixed16_16 x, math::fixed16_16 y) { return *this = translate(x, y); }
    /// Applies a translation by whole pixels first. @return *this
    matrix& translate_in_place(int16_t x, int16_t y) { return *this = translate(x, y); }
    /// Applies a scale first. @return *this
    matrix& scale_in_place(math::fixed16_16 xs, math::fixed16_16 ys) { return *this = scale(xs, ys); }
    /// Applies a shear first. @return *this
    matrix& skew_in_place(int16_t xa, int16_t ya) { return *this = skew(xa, ya); }
    /// Applies a horizontal shear first. @return *this
    matrix& skew_x_in_place(int16_t angle) { return *this = skew_x(angle); }
    /// Applies a vertical shear first. @return *this
    matrix& skew_y_in_place(int16_t angle) { return *this = skew_y(angle); }
    /// Applies a rotation about the origin first. @return *this
    matrix& rotate_in_place(int16_t angle) { return *this = rotate(angle); }
    /// Applies a rotation about center first. @return *this
    matrix& rotate_in_place(int16_t angle, spoint16 center) { return *this = rotate(angle, center); }

   private:
    // num / den as 16.16 (num 1..65536, den taken as at least 1), with one
    // 32-bit divide; saturates at the 16.16 maximum
    static math::fixed16_16 ratio(int32_t num, int16_t den) {
        const uint32_t d = uint32_t(den > 0 ? den : 1), n = uint32_t(num > 0 ? num : 0);
        const uint32_t whole = n / d, rem = n - whole * d;  // rem < d < 2^15, so rem << 16 fits
        if (whole > 0x7FFFu) return math::fixed16_16::from_raw(0x7FFFFFFF);
        return math::fixed16_16::from_raw(int32_t((whole << 16) + (rem << 16) / d));
    }
    // tan of whole degrees as a 16.16 raw, from the sine table; saturates
    // near 90 degrees
    static int32_t tan_deg(int16_t angle) {
        const int32_t s = math::sin_deg(angle), co = math::cos_deg(angle);
        if (co == 0) return s < 0 ? -0x7FFFFFFF : 0x7FFFFFFF;
        const uint32_t us = uint32_t(s < 0 ? -s : s), uc = uint32_t(co < 0 ? -co : co);
        if (us >= uc * 32767u) return (s < 0) != (co < 0) ? -0x7FFFFFFF : 0x7FFFFFFF;
        const int32_t r = int32_t((us * 65536u + uc / 2u) / uc);  // us < 2^15: fits
        return (s < 0) != (co < 0) ? -r : r;
    }
};

#ifndef GFX_NO_FLOATING_POINT
/// A 2D affine transform in float, with any angle. The same operations as
/// matrix (see gfx_matrix.hpp), with float values and angles in radians. Draws
/// take it as it is; it is converted to 16.16 once per draw, so the per-point
/// work stays integer.
struct matrixr final {
    /// The x scale (and rotation) term.
    float a;
    /// The y shear (and rotation) term.
    float b;
    /// The x shear (and rotation) term.
    float c;
    /// The y scale (and rotation) term.
    float d;
    /// The x translation, in pixels.
    float e;
    /// The y translation, in pixels.
    float f;

    /// The identity transform, as identity_matrix (see matrix::identity).
    static constexpr identity_matrix identity{};

    /// Constructs the identity transform.
    constexpr matrixr() : a(1), b(0), c(0), d(1), e(0), f(0) {}
    /// Constructs the identity transform.
    constexpr matrixr(identity_matrix) : matrixr() {}
    /// Constructs a transform from its six values.
    constexpr matrixr(float a_, float b_, float c_, float d_, float e_, float f_) : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_) {}
    /// Constructs the float form of a fixed-point transform (exact).
    constexpr matrixr(const matrix& m)
        : a(m.a.to_float()), b(m.b.to_float()), c(m.c.to_float()), d(m.d.to_float()), e(m.e.to_float()), f(m.f.to_float()) {}
    /// The nearest fixed-point transform (16.16, rounded).
    explicit operator matrix() const {
        return matrix(math::fixed16_16(a), math::fixed16_16(b), math::fixed16_16(c), math::fixed16_16(d), math::fixed16_16(e), math::fixed16_16(f));
    }

    /// True if this is exactly the identity.
    constexpr bool is_identity() const { return a == 1 && b == 0 && c == 0 && d == 1 && e == 0 && f == 0; }
    /// True if this keeps axis-aligned rectangles axis-aligned.
    constexpr bool is_axis_aligned() const { return b == 0 && c == 0; }

    /// This transform, then rhs.
    matrixr operator*(const matrixr& rhs) const {
        return matrixr(a * rhs.a + b * rhs.c, a * rhs.b + b * rhs.d, c * rhs.a + d * rhs.c, c * rhs.b + d * rhs.d, e * rhs.a + f * rhs.c + rhs.e,
                       e * rhs.b + f * rhs.d + rhs.f);
    }
    /// Applies rhs after this transform. @return *this
    matrixr& operator*=(const matrixr& rhs) { return *this = *this * rhs; }
    /// True if every term is the same.
    constexpr bool operator==(const matrixr& rhs) const { return a == rhs.a && b == rhs.b && c == rhs.c && d == rhs.d && e == rhs.e && f == rhs.f; }
    /// True if any term differs.
    constexpr bool operator!=(const matrixr& rhs) const { return !(*this == rhs); }

    /// Inverts a transform.
    /// @param m the transform
    /// @param out_inverted receives the inverse (may be null to only test)
    /// @return false if m can't be inverted
    static bool invert(const matrixr& m, matrixr* out_inverted) {
        const float det = m.a * m.d - m.b * m.c;
        if (det == 0.f) return false;
        if (out_inverted == nullptr) return true;
        const float id = 1.f / det;
        const float ia = m.d * id, ib = -m.b * id, ic = -m.c * id, idd = m.a * id;
        *out_inverted = matrixr(ia, ib, ic, idd, -(m.e * ia + m.f * ic), -(m.e * ib + m.f * idd));
        return true;
    }
    /// Maps a point.
    void map(float x, float y, float* out_x, float* out_y) const {
        *out_x = a * x + c * y + e;
        *out_y = b * x + d * y + f;
    }
    /// Maps a point.
    void map_point(const pointf& src, pointf* out_dst) const { map(src.x, src.y, &out_dst->x, &out_dst->y); }
    /// Maps size points from src to out_dst (which may be src).
    void map_points(const pointf* src, pointf* out_dst, size_t size) const {
        for (size_t i = 0; i < size; ++i) map_point(src[i], out_dst + i);
    }
    /// The bounding box of the transformed rectangle's four corners.
    void map_rect(const rectf& src, rectf* out_dst) const {
        const float xs[2] = {src.x1, src.x2}, ys[2] = {src.y1, src.y2};
        float x1 = 0, y1 = 0, x2 = 0, y2 = 0;
        for (int i = 0; i < 4; ++i) {
            float x, y;
            map(xs[i & 1], ys[i >> 1], &x, &y);
            if (i == 0 || x < x1) x1 = x;
            if (i == 0 || x > x2) x2 = x;
            if (i == 0 || y < y1) y1 = y;
            if (i == 0 || y > y2) y2 = y;
        }
        *out_dst = rectf(x1, y1, x2, y2);
    }

    /// A translation, in pixels.
    static matrixr create_translate(float x, float y) { return matrixr(1, 0, 0, 1, x, y); }
    /// A scale about the origin.
    static matrixr create_scale(float xs, float ys) { return matrixr(xs, 0, 0, ys, 0, 0); }
    /// A shear: x by the tangent of xa, y by the tangent of ya (radians).
    static matrixr create_skew(float xa, float ya) { return matrixr(1, tanf(ya), tanf(xa), 1, 0, 0); }
    /// A horizontal shear by the tangent of angle radians.
    static matrixr create_skew_x(float angle) { return create_skew(angle, 0); }
    /// A vertical shear by the tangent of angle radians.
    static matrixr create_skew_y(float angle) { return create_skew(0, angle); }
    /// A rotation about the origin, in radians, clockwise on screen.
    static matrixr create_rotate(float angle) {
        const float co = cosf(angle), si = sinf(angle);
        return matrixr(co, si, -si, co, 0, 0);
    }
    /// A rotation about center, in radians, clockwise on screen.
    static matrixr create_rotate(float angle, pointf center) {
        return create_translate(-center.x, -center.y) * create_rotate(angle) * create_translate(center.x, center.y);
    }
    /// Scales and moves content of the given size to fill bounds (stretching).
    static matrixr create_fit_to(sizef dimensions, const rectf& bounds) {
        const float sx = bounds.width() / dimensions.width, sy = bounds.height() / dimensions.height;
        return create_scale(sx, sy) * create_translate(bounds.x1, bounds.y1);
    }
    /// Scales content of the given size to fit bounds, keeping its aspect
    /// ratio, and centers it on the other axis.
    static matrixr create_fit_preserve(sizef dimensions, const rectf& bounds) {
        const float dw = bounds.width(), dh = bounds.height();
        const float sx = dw / dimensions.width, sy = dh / dimensions.height;
        const float s = sx < sy ? sx : sy;
        return create_scale(s, s) * create_translate(bounds.x1 + (dw - dimensions.width * s) * 0.5f, bounds.y1 + (dh - dimensions.height * s) * 0.5f);
    }

    /// This with a translation applied first.
    matrixr translate(float x, float y) const { return create_translate(x, y) * *this; }
    /// This with a scale applied first.
    matrixr scale(float xs, float ys) const { return create_scale(xs, ys) * *this; }
    /// This with a shear applied first.
    matrixr skew(float xa, float ya) const { return create_skew(xa, ya) * *this; }
    /// This with a horizontal shear applied first.
    matrixr skew_x(float angle) const { return create_skew_x(angle) * *this; }
    /// This with a vertical shear applied first.
    matrixr skew_y(float angle) const { return create_skew_y(angle) * *this; }
    /// This with a rotation about the origin applied first.
    matrixr rotate(float angle) const { return create_rotate(angle) * *this; }
    /// This with a rotation about center applied first.
    matrixr rotate(float angle, pointf center) const { return create_rotate(angle, center) * *this; }

    /// Applies a translation first. @return *this
    matrixr& translate_in_place(float x, float y) { return *this = translate(x, y); }
    /// Applies a scale first. @return *this
    matrixr& scale_in_place(float xs, float ys) { return *this = scale(xs, ys); }
    /// Applies a shear first. @return *this
    matrixr& skew_in_place(float xa, float ya) { return *this = skew(xa, ya); }
    /// Applies a horizontal shear first. @return *this
    matrixr& skew_x_in_place(float angle) { return *this = skew_x(angle); }
    /// Applies a vertical shear first. @return *this
    matrixr& skew_y_in_place(float angle) { return *this = skew_y(angle); }
    /// Applies a rotation about the origin first. @return *this
    matrixr& rotate_in_place(float angle) { return *this = rotate(angle); }
    /// Applies a rotation about center first. @return *this
    matrixr& rotate_in_place(float angle, pointf center) { return *this = rotate(angle, center); }
};
#endif

/// True for the types draws accept as a transform: identity_matrix, matrix
/// and (with floating point) matrixr.
template <typename T>
struct is_transform {
    static constexpr bool value = false;
};
template <>
struct is_transform<identity_matrix> {
    static constexpr bool value = true;
};
template <>
struct is_transform<matrix> {
    static constexpr bool value = true;
};
#ifndef GFX_NO_FLOATING_POINT
template <>
struct is_transform<matrixr> {
    static constexpr bool value = true;
};
#endif
/// is_transform<T>::value.
template <typename T>
inline constexpr bool is_transform_v = is_transform<helpers::remove_const_t<helpers::remove_reference_t<T>>>::value;
}  // namespace gfx
#endif

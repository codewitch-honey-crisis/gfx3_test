#ifndef GFX_MATH_HPP
#define GFX_MATH_HPP
/// @file gfx_math.hpp
/// gfx::math : the integer and fixed-point arithmetic the library shares.
///
/// Two layers:
///  * Free functions on plain integers, with the number of fraction bits as a
///    template argument: math::fx_mul<16>(a, b) multiplies two 16.16 values.
///    These are what the pixel conversions and the draw routines use. Values
///    stay ordinary integers, so there is no wrapper cost and everything is
///    constexpr.
///  * math::fixed<T, Frac>, a value type built on those functions, with
///    arithmetic operators and conversions, for code that reads better with
///    a type (the anti-aliased overloads, public geometry).
///
/// Fixed-point results round to nearest with halves rounded up (toward
/// positive infinity): one add and an arithmetic shift, with no sign branch,
/// to keep code small. Integer division (round_div, mul_div) rounds halves
/// away from zero. Division by zero is the caller's problem, as with
/// built-in integers.
///
/// Products are taken in a wider type: 64 bits for operands of 32 bits or
/// less. 64-bit operands are multiplied in 64 bits, so their product must fit.
///
/// 64-bit division is a slow library call on 32-bit MCUs (ESP32 among them),
/// so every division here checks whether 64-bit operands fit in 32 bits and
/// divides in 32 bits when they do. Where the width is known at compile time,
/// pick the type with uint_for_bits instead.
///
/// Nothing here allocates. Float conversions are compiled out by
/// GFX_NO_FLOATING_POINT.
#include "gfx_core.hpp"

namespace gfx {
namespace math {
namespace helpers {
template <typename T>
constexpr bool is_signed_v = T(-1) < T(0);
// the type products and quotients of T are computed in
template <typename T>
using wide_t = gfx::helpers::conditional_t<(sizeof(T) >= 8), T, gfx::helpers::conditional_t<is_signed_v<T>, int64_t, uint64_t>>;
// the 32-bit type of T's signedness
template <typename T>
using narrow_t = gfx::helpers::conditional_t<is_signed_v<T>, int32_t, uint32_t>;
// v fits narrow_t<T> (signed: INT32_MIN is excluded, so INT32_MIN / -1 can't occur)
template <typename T>
constexpr bool fits32(T v) {
    if constexpr (is_signed_v<T>) {
        return v > T(INT32_MIN) && v <= T(INT32_MAX);
    } else {
        return v <= T(UINT32_MAX);
    }
}
}  // namespace helpers

/// The smallest unsigned type of 32 or 64 bits that holds Bits bits: for
/// intermediate math whose width is known at compile time.
template <size_t Bits>
using uint_for_bits = gfx::helpers::conditional_t<(Bits <= 32), uint32_t, uint64_t>;

// ---------------------------------------------------------------------------
// integers

/// A value limited to [lo, hi].
template <typename T>
constexpr T clamp(T v, T lo, T hi) { return v < lo ? lo : (hi < v ? hi : v); }
/// The absolute value. The most negative value of a signed type has none.
template <typename T>
constexpr T abs(T v) {
    if constexpr (helpers::is_signed_v<T>) {
        return v < T(0) ? T(-v) : v;
    } else {
        return v;
    }
}

/// n / d truncated toward zero, like the / operator, but 64-bit operands
/// that fit in 32 bits are divided in 32 bits. d must not be 0.
template <typename T>
constexpr T trunc_div(T n, T d) {
    if constexpr (sizeof(T) > 4) {
        if (helpers::fits32(n) && helpers::fits32(d)) return T(helpers::narrow_t<T>(n) / helpers::narrow_t<T>(d));
    }
    return T(n / d);
}
/// n / d rounded toward negative infinity. d must not be 0.
template <typename T>
constexpr T floor_div(T n, T d) {
    const T q = trunc_div(n, d);
    if constexpr (helpers::is_signed_v<T>) {
        return (q * d != n && ((n < T(0)) != (d < T(0)))) ? T(q - 1) : q;
    } else {
        return q;
    }
}
/// n / d rounded toward positive infinity. d must not be 0.
template <typename T>
constexpr T ceil_div(T n, T d) {
    const T q = trunc_div(n, d);
    if constexpr (helpers::is_signed_v<T>) {
        return (q * d != n && ((n < T(0)) == (d < T(0)))) ? T(q + 1) : q;
    } else {
        return q * d != n ? T(q + 1) : q;
    }
}
/// n / d rounded to nearest, halves away from zero. d must not be 0.
template <typename T>
constexpr T round_div(T n, T d) {
    if constexpr (helpers::is_signed_v<T>) {
        const bool neg = (n < T(0)) != (d < T(0));
        const T an = abs(n), ad = abs(d);
        const T q = trunc_div(T(an + ad / 2), ad);
        return neg ? T(-q) : q;
    } else {
        return trunc_div(T(n + d / 2), d);
    }
}
/// a * b / c, rounded to nearest, computed in a wider type so the product
/// doesn't overflow (for operands of 32 bits or less). c must not be 0.
template <typename T>
constexpr T mul_div(T a, T b, T c) {
    using W = helpers::wide_t<T>;
    return T(round_div(W(W(a) * W(b)), W(c)));
}
/// floor(sqrt(v)). Values below 2^32 take a 32-bit loop.
constexpr uint32_t isqrt(uint64_t v) {
    if (v <= UINT32_MAX) {
        uint32_t v32 = uint32_t(v), res = 0, bit = uint32_t(1) << 30;
        while (bit > v32) bit >>= 2;
        while (bit != 0) {
            if (v32 >= res + bit) {
                v32 -= res + bit;
                res = (res >> 1) + bit;
            } else {
                res >>= 1;
            }
            bit >>= 2;
        }
        return res;
    }
    uint64_t res = 0, bit = uint64_t(1) << 62;
    while (bit > v) bit >>= 2;
    while (bit != 0) {
        if (v >= res + bit) {
            v -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return uint32_t(res);
}

// ---------------------------------------------------------------------------
// fixed point on plain integers. Frac is the number of fraction bits.

/// 1.0 with Frac fraction bits.
template <int Frac, typename T = int32_t>
constexpr T fx_one = T(T(1) << Frac);
/// 0.5 with Frac fraction bits (Frac > 0).
template <int Frac, typename T = int32_t>
constexpr T fx_half = T(T(1) << (Frac - 1));

/// An integer as a fixed-point value.
template <int Frac, typename T>
constexpr T fx_from_int(T v) { return T(v * fx_one<Frac, T>); }
/// The largest integer not above v. Negative values shift arithmetically, as
/// on every target gfx supports.
template <int Frac, typename T>
constexpr T fx_floor(T v) { return T(v >> Frac); }
/// The smallest integer not below v.
template <int Frac, typename T>
constexpr T fx_ceil(T v) { return T((v + T(fx_one<Frac, T> - 1)) >> Frac); }
/// v rounded to the nearest integer, halves up.
template <int Frac, typename T>
constexpr T fx_round(T v) { return T((v + fx_half<Frac, T>) >> Frac); }
/// The fraction bits of v (v minus its floor).
template <int Frac, typename T>
constexpr T fx_frac(T v) { return T(v & T(fx_one<Frac, T> - 1)); }
/// a * b, both with Frac fraction bits, rounded.
template <int Frac, typename T>
constexpr T fx_mul(T a, T b) {
    using W = helpers::wide_t<T>;
    const W p = W(a) * W(b);
    return T((p + (W(1) << (Frac - 1))) >> Frac);
}
/// a * b, both with Frac fraction bits, rounded, computed in T itself rather
/// than a type twice as wide. The caller guarantees a * b + 2^(Frac-1) fits
/// in T (two Q16 values of at most 1.0 and 65535/65536, say). On 32-bit MCUs
/// this is one 32-bit multiply where fx_mul<Frac, uint32_t> is a 64-bit one
/// (a library call on Cortex-M0).
template <int Frac, typename T>
constexpr T fx_mul_narrow(T a, T b) {
    return T((a * b + (T(1) << (Frac - 1))) >> Frac);
}
/// a / b, both with Frac fraction bits, rounded. b must not be 0.
template <int Frac, typename T>
constexpr T fx_div(T a, T b) {
    using W = helpers::wide_t<T>;
    return T(round_div(W(W(a) * (W(1) << Frac)), W(b)));
}
/// A value with From fraction bits converted to To fraction bits, rounded.
template <int From, int To, typename T>
constexpr T fx_rescale(T v) {
    if constexpr (To >= From) {
        return T(v * T(T(1) << (To - From)));
    } else {
        constexpr int s = From - To;
        return T((v + T(T(1) << (s - 1))) >> s);
    }
}
/// a + (b - a) * t, with t in [0, 1] at Frac fraction bits. a and b may be
/// plain integers or fixed point of any precision.
template <int Frac, typename T>
constexpr T fx_lerp(T a, T b, T t) { return T(a + fx_mul<Frac>(T(b - a), t)); }
/// floor(sqrt(v)) of a non-negative value with Frac fraction bits, with Frac
/// fraction bits. v << Frac must fit in 64 bits.
template <int Frac, typename T>
constexpr T fx_sqrt(T v) { return T(isqrt(uint64_t(v) << Frac)); }

#ifndef GFX_NO_FLOATING_POINT
/// A float as a fixed-point value, rounded.
template <int Frac, typename T = int32_t>
constexpr T fx_from_float(float v) {
    const float s = v * float(fx_one<Frac, int64_t>);
    return T(s < 0.0f ? s - 0.5f : s + 0.5f);
}
/// A fixed-point value as a float.
template <int Frac, typename T>
constexpr float fx_to_float(T v) { return float(v) / float(fx_one<Frac, int64_t>); }
#endif

// ---------------------------------------------------------------------------
// trigonometry in whole degrees

/// The scale of sin_deg() and cos_deg(): 32767 represents 1.0.
constexpr int32_t trig_one = 32767;
/// Shift right by this to divide by (about) trig_one.
constexpr int trig_shift = 15;

namespace helpers {
// sin of 0..90 degrees scaled by 32767: the 2.x (and LVGL) table.
#define GFX_SIN_TABLE_VALUES \
    0, 572, 1144, 1715, 2286, 2856, 3425, 3993, 4560, 5126, 5690, 6252, 6813, \
    7371, 7927, 8481, 9032, 9580, 10126, 10668, 11207, 11743, 12275, 12803, 13328, 13848, \
    14364, 14876, 15383, 15886, 16383, 16876, 17364, 17846, 18323, 18794, 19260, 19720, 20173, \
    20621, 21062, 21497, 21925, 22347, 22762, 23170, 23571, 23964, 24351, 24730, 25101, 25465, \
    25821, 26169, 26509, 26841, 27165, 27481, 27788, 28087, 28377, 28659, 28932, 29196, 29451, \
    29697, 29934, 30162, 30381, 30591, 30791, 30982, 31163, 31335, 31498, 31650, 31794, 31927, \
    32051, 32165, 32269, 32364, 32448, 32523, 32587, 32642, 32687, 32722, 32747, 32762, 32767
// One copy in flash: an inline variable (not a local, which could be copied
// to the stack). Where it's in PROGMEM, it's defined once in gfx_core.cpp
// instead: inline variables in a named section (PROGMEM) can lose their
// definitions at link time when source files use different tables.
#ifdef GFX_HAS_PROGMEM
extern const int16_t sin_table[91] GFX_PROGMEM;
#else
inline constexpr int16_t sin_table[91] = {GFX_SIN_TABLE_VALUES};
#endif
}  // namespace helpers
/// The sine of an angle in whole degrees, scaled by trig_one. Any angle is
/// accepted. Angles quantize as in 2.x, and the result is symmetric:
/// sin_deg(a + 180) == -sin_deg(a) exactly. constexpr except where the
/// table is in PROGMEM (GFX_HAS_PROGMEM).
GFX_TABLE_CONSTEXPR int16_t sin_deg(int degrees) {
    int a = degrees % 360;
    if (a < 0) a += 360;
    int i = 0;
    bool negate = false;
    if (a < 90) {
        i = a;
    } else if (a < 180) {
        i = 180 - a;
    } else if (a < 270) {
        i = a - 180;
        negate = true;
    } else {
        i = 360 - a;
        negate = true;
    }
    const int16_t v = GFX_TABLE_AT(helpers::sin_table, i);
    return negate ? int16_t(-v) : v;
}
/// The cosine of an angle in whole degrees, scaled by trig_one. constexpr
/// except where the table is in PROGMEM.
GFX_TABLE_CONSTEXPR int16_t cos_deg(int degrees) { return sin_deg(degrees % 360 + 90); }

// ---------------------------------------------------------------------------
// fixed<T, Frac>

/// A fixed-point number: an integer of type T holding the value times
/// 2^Frac. Arithmetic rounds as the fx_ functions do. Values of different
/// types or precisions convert explicitly.
/// @tparam T the underlying integer type
/// @tparam Frac the number of fraction bits
template <typename T, int Frac>
struct fixed final {
    static_assert(Frac > 0 && Frac < int(sizeof(T) * 8), "Frac must leave at least the sign or one integer bit");
    /// The underlying integer type.
    using int_type = T;
    /// The number of fraction bits.
    static constexpr int frac_bits = Frac;
    /// The raw value of 1.0.
    static constexpr T raw_one = fx_one<Frac, T>;

    /// The value times 2^Frac.
    T raw;

    /// Zero.
    constexpr fixed() : raw(0) {}
    /// An integer value.
    template <typename I, typename = gfx::helpers::enable_if_t<(I(1) / I(2) == I(0))>>
    constexpr explicit fixed(I value) : raw(fx_from_int<Frac>(T(value))) {}
    /// A value of another precision or type, rounded.
    template <typename T2, int Frac2>
    constexpr explicit fixed(fixed<T2, Frac2> value) : raw(0) {
        using W = helpers::wide_t<T2>;
        raw = T(fx_rescale<Frac2, Frac>(W(value.raw)));
    }
#ifndef GFX_NO_FLOATING_POINT
    /// A float value, rounded.
    constexpr explicit fixed(float value) : raw(fx_from_float<Frac, T>(value)) {}
    /// This value as a float.
    constexpr float to_float() const { return fx_to_float<Frac>(raw); }
#endif
    /// A value from its raw representation.
    static constexpr fixed from_raw(T raw_value) {
        fixed f;
        f.raw = raw_value;
        return f;
    }

    /// The largest integer not above this value.
    constexpr T floor() const { return fx_floor<Frac>(raw); }
    /// The smallest integer not below this value.
    constexpr T ceil() const { return fx_ceil<Frac>(raw); }
    /// The nearest integer, halves up.
    constexpr T round() const { return fx_round<Frac>(raw); }
    /// The fractional part, as a fixed value in [0, 1).
    constexpr fixed frac() const { return from_raw(fx_frac<Frac>(raw)); }

    constexpr fixed operator+() const { return *this; }
    constexpr fixed operator-() const { return from_raw(T(-raw)); }
    constexpr fixed operator+(fixed o) const { return from_raw(T(raw + o.raw)); }
    constexpr fixed operator-(fixed o) const { return from_raw(T(raw - o.raw)); }
    constexpr fixed operator*(fixed o) const { return from_raw(fx_mul<Frac>(raw, o.raw)); }
    constexpr fixed operator/(fixed o) const { return from_raw(fx_div<Frac>(raw, o.raw)); }
    /// Multiplies by an integer exactly.
    constexpr fixed operator*(T i) const { return from_raw(T(raw * i)); }
    /// Divides by an integer, rounded.
    constexpr fixed operator/(T i) const { return from_raw(round_div(raw, i)); }
    constexpr fixed& operator+=(fixed o) { return *this = *this + o; }
    constexpr fixed& operator-=(fixed o) { return *this = *this - o; }
    constexpr fixed& operator*=(fixed o) { return *this = *this * o; }
    constexpr fixed& operator/=(fixed o) { return *this = *this / o; }
    constexpr bool operator==(fixed o) const { return raw == o.raw; }
    constexpr bool operator!=(fixed o) const { return raw != o.raw; }
    constexpr bool operator<(fixed o) const { return raw < o.raw; }
    constexpr bool operator<=(fixed o) const { return raw <= o.raw; }
    constexpr bool operator>(fixed o) const { return raw > o.raw; }
    constexpr bool operator>=(fixed o) const { return raw >= o.raw; }
};
/// 16.16, signed.
using fixed16_16 = fixed<int32_t, 16>;
/// 24.8, signed: the precision of subpixel geometry.
using fixed24_8 = fixed<int32_t, 8>;
/// Q16 unsigned: 0..65536 is 0..1, the intermediate of color conversion.
using ufixed16 = fixed<uint32_t, 16>;
}  // namespace math
}  // namespace gfx
#endif

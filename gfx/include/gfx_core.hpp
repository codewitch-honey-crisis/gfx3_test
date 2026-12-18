#ifndef GFX_CORE_HPP
#define GFX_CORE_HPP
// gfx3 core: language checks, platform plumbing, shared enums, small type
// traits and the allocator interface.
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#ifdef __has_include
#if __has_include("gfx_conf.h")
#include "gfx_conf.h"
#endif
#endif

#if !((defined(__cplusplus) && __cplusplus >= 201703L) || (defined(_MSVC_LANG) && _MSVC_LANG >= 201703L))
#error "gfx3 requires C++17 or better"
#endif

#define GFX_VERSION_MAJOR 3
#define GFX_VERSION_MINOR 0
#define GFX_VERSION_PATCH 0

#if defined(_MSC_VER) && !defined(__clang__)
#define GFX_FORCE_INLINE __forceinline
#elif defined(__GNUC__) || defined(__clang__)
#define GFX_FORCE_INLINE inline __attribute__((always_inline))
#else
#define GFX_FORCE_INLINE inline
#endif

// gfx's own defines carry no HTCW_ prefix. htcw_bits still reads its own
// HTCW_BIG_ENDIAN / HTCW_LITTLE_ENDIAN, so the gfx overrides are forwarded.
#ifdef GFX_BIG_ENDIAN
#define HTCW_BIG_ENDIAN
#endif
#ifdef GFX_LITTLE_ENDIAN
#define HTCW_LITTLE_ENDIAN
#endif
#include <htcw_bits.hpp>
#include <io_stream.hpp>

// Define GFX_NO_FLOATING_POINT to compile out every public float API
// (float channel accessors, pointf/rectf/pathf, and later matrix,
// path_builder and the v_ routines). The integer core is unaffected.
//
// Define GFX_STRICT to make every ignored gfx_result a compiler warning.
// Without it, only calls that can realistically fail at runtime (those that
// allocate or do I/O) are [[nodiscard]].
#ifdef GFX_STRICT
#define GFX_RESULT_NODISCARD [[nodiscard]]
#else
#define GFX_RESULT_NODISCARD
#endif

namespace gfx {
static_assert(bits::endianness() != bits::endian_mode::none,
              "Define GFX_LITTLE_ENDIAN or GFX_BIG_ENDIAN to give the platform byte order.");

/// The byte order of a pixel's in-memory form.
enum struct endian {
    /// Least significant byte first.
    little = 0,
    /// Most significant byte first.
    big = 1,
    /// The platform's own order (equal to little or big).
    native = (bits::endianness() == bits::endian_mode::big_endian) ? 1 : 0
};

/// A readable and/or writable byte stream (from htcw_io).
using stream = io::stream;
using seek_origin = io::seek_origin;
using stream_caps = io::stream_caps;
using buffer_stream = io::buffer_stream;
using const_buffer_stream = io::const_buffer_stream;
#ifndef IO_NO_FS
using file_stream = io::file_stream;
#endif

/// The result of a gfx operation. With GFX_STRICT defined, ignoring one is a
/// warning; otherwise only calls that allocate or do I/O warn.
enum struct GFX_RESULT_NODISCARD gfx_result {
    /// The operation succeeded.
    success = 0,
    /// The operation was canceled by a callback.
    canceled,
    /// An argument was out of range or otherwise invalid.
    invalid_argument,
    /// The operation is not supported by this type or target.
    not_supported,
    /// A stream read or write failed.
    io_error,
    /// A device reported an error.
    device_error,
    /// A memory allocation failed, or a supplied buffer was too small.
    out_of_memory,
    /// Input data was malformed.
    invalid_format,
    /// An indexed pixel was used without a palette.
    no_palette,
    /// The object is not in a state that allows the operation (e.g. uninitialized).
    invalid_state,
    /// Any other failure.
    unknown_error
};

/// A run of mutable pixel memory: a pointer and a length in bytes. Empty
/// (null data, zero length) when the memory isn't available.
struct gfx_span final {
    /// The first byte, or null.
    uint8_t* data;
    /// The number of bytes.
    size_t length;
    /// True if the span holds memory.
    constexpr explicit operator bool() const { return data != nullptr && length != 0; }
};
/// A run of read-only pixel memory: a pointer and a length in bytes. Empty
/// (null data, zero length) when the memory isn't available.
struct gfx_cspan final {
    /// The first byte, or null.
    const uint8_t* cdata;
    /// The number of bytes.
    size_t length;
    /// True if the span holds memory.
    constexpr explicit operator bool() const { return cdata != nullptr && length != 0; }
};

/// A library version number.
struct gfx_version final {
    /// Major version: incompatible API changes.
    uint16_t major;
    /// Minor version: compatible additions.
    uint16_t minor;
    /// Patch version: fixes.
    uint16_t patch;
};
/// The version of the gfx library that was linked.
gfx_version version();

/// A type-erased memory allocator. Routines that need memory take one of these
/// instead of calling the heap directly, so callers can supply pools or arenas.
/// Sizes are passed back to reallocate and deallocate, so pool and arena
/// allocators need no per-block header.
struct allocator final {
    /// Allocates size bytes aligned to align. Returns null on failure.
    void* (*allocate)(void* state, size_t size, size_t align);
    /// Resizes a block from old_size to new_size bytes, or returns null on
    /// failure (leaving the block intact). May itself be null, in which case
    /// callers allocate, copy and deallocate instead.
    void* (*reallocate)(void* state, void* ptr, size_t old_size, size_t new_size, size_t align);
    /// Frees a block of size bytes.
    void (*deallocate)(void* state, void* ptr, size_t size);
    /// Passed as the first argument to each function.
    void* state;
};
/// The heap allocator (malloc, realloc and free).
allocator& default_allocator();

namespace helpers {
// minimal traits, so the core does not depend on the STL
template <typename T, typename U> struct is_same { static constexpr bool value = false; };
template <typename T> struct is_same<T, T> { static constexpr bool value = true; };
template <typename T, typename U> inline constexpr bool is_same_v = is_same<T, U>::value;

template <typename T> struct remove_const { using type = T; };
template <typename T> struct remove_const<const T> { using type = T; };
template <typename T> using remove_const_t = typename remove_const<T>::type;

template <typename T> struct is_const { static constexpr bool value = false; };
template <typename T> struct is_const<const T> { static constexpr bool value = true; };
template <typename T> inline constexpr bool is_const_v = is_const<T>::value;

template <bool B, typename T = void> struct enable_if {};
template <typename T> struct enable_if<true, T> { using type = T; };
template <bool B, typename T = void> using enable_if_t = typename enable_if<B, T>::type;

template <bool B, typename T, typename F> struct conditional { using type = T; };
template <typename T, typename F> struct conditional<false, T, F> { using type = F; };
template <bool B, typename T, typename F> using conditional_t = typename conditional<B, T, F>::type;

template <typename T> inline constexpr bool is_floating_v = is_same_v<T, float> || is_same_v<T, double> || is_same_v<T, long double>;

template <typename T> struct type_identity { using type = T; };
// blocks template argument deduction for a parameter
template <typename T> using type_identity_t = typename type_identity<T>::type;

template <typename T> struct remove_reference { using type = T; };
template <typename T> struct remove_reference<T&> { using type = T; };
template <typename T> struct remove_reference<T&&> { using type = T; };
template <typename T>
constexpr typename remove_reference<T>::type&& gfx_move(T&& arg) noexcept {
    return static_cast<typename remove_reference<T>::type&&>(arg);
}

template <typename ValueType>
constexpr inline ValueType clamp(ValueType value, ValueType min, ValueType max) {
    return value < min ? min : value > max ? max : value;
}

// reverses the low `Bytes` bytes of value; bytes above them are dropped
template <size_t Bytes, typename IntType>
constexpr inline IntType swap_bytes(IntType value) {
    IntType result = 0;
    for (size_t i = 0; i < Bytes; ++i) {
        result = IntType((result << 8) | ((value >> (8 * i)) & 0xFF));
    }
    return result;
}
}  // namespace helpers
}  // namespace gfx
#endif

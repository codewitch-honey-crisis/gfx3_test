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
#ifndef GFX_NO_STL
#ifdef __has_include
#if __has_include(<iterator>)
#include <iterator>
#define GFX_STL_ITERATORS 1
#endif
#endif
#endif

// Define GFX_NO_FLOATING_POINT to compile out every public float API
// (float channel accessors, pointf/rectf/pathf, and later matrix,
// path_builder and the v_ routines). The integer core is unaffected.
//
// Define GFX_STRICT to make every ignored gfx_result a compiler warning.
// Without it, only calls that can realistically fail at runtime (those that
// allocate or do I/O) are [[nodiscard]].
//
// Iterators work with the standard library's algorithms (std::sort,
// std::find, ...) when <iterator> is available: they then carry
// iterator_category. It costs compile time only, no code. Define
// GFX_NO_STL to leave <iterator> out.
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
/// The heap allocator (malloc, realloc and free). Alignments above what malloc
/// guarantees (max_align in gfx_memory.hpp) fail.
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
// an expression of type Fn& for decltype, like std::declval (never called)
template <typename Fn>
Fn& declval_fn() noexcept;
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

// ---------------------------------------------------------------------------
// iterators and ranges

/// The base of gfx's random access iterators. It supplies every operator
/// (*, [], ++, --, +=, -=, +, -, comparisons) from three members the derived
/// class defines, public or with this base as a friend:
///
///     reference deref() const;                      // the current element
///     void advance(difference_type n);              // move n elements
///     difference_type distance_to(const Derived&) const;  // other - this
///
/// A derived class may also define increment() and decrement() when a step
/// of one is cheaper than advance(1) (a bitmap iterator steps without
/// dividing, say). Reference may be a proxy or a value: such iterators still
/// work with most standard algorithms, as std::vector<bool>'s do.
/// @tparam Derived the iterator class (CRTP)
/// @tparam Value the element type
/// @tparam Reference what dereferencing returns
template <typename Derived, typename Value, typename Reference = Value&>
class random_access_iterator_base {
   public:
    /// The element type, without const.
    using value_type = typename helpers::remove_const<Value>::type;
    /// Signed distance between iterators.
    using difference_type = ptrdiff_t;
    /// What dereferencing returns.
    using reference = Reference;
    /// Not provided (elements may have no address).
    using pointer = void;
#ifdef GFX_STL_ITERATORS
    /// The standard category, when <iterator> is available.
    using iterator_category = std::random_access_iterator_tag;
#endif
    /// The current element.
    constexpr reference operator*() const { return self().deref(); }
    /// The element n positions away.
    constexpr reference operator[](difference_type n) const {
        Derived t = self();
        t.advance(n);
        return t.deref();
    }
    /// Steps forward one element.
    constexpr Derived& operator++() {
        self().increment();
        return self();
    }
    /// Steps forward one element, returning the old position.
    constexpr Derived operator++(int) {
        Derived t = self();
        self().increment();
        return t;
    }
    /// Steps back one element.
    constexpr Derived& operator--() {
        self().decrement();
        return self();
    }
    /// Steps back one element, returning the old position.
    constexpr Derived operator--(int) {
        Derived t = self();
        self().decrement();
        return t;
    }
    /// Moves n elements.
    constexpr Derived& operator+=(difference_type n) {
        self().advance(n);
        return self();
    }
    /// Moves -n elements.
    constexpr Derived& operator-=(difference_type n) {
        self().advance(-n);
        return self();
    }
    /// An iterator n elements on.
    friend constexpr Derived operator+(Derived it, difference_type n) { return it += n; }
    /// An iterator n elements on.
    friend constexpr Derived operator+(difference_type n, Derived it) { return it += n; }
    /// An iterator n elements back.
    friend constexpr Derived operator-(Derived it, difference_type n) { return it -= n; }
    /// The number of elements from b to a.
    friend constexpr difference_type operator-(const Derived& a, const Derived& b) { return b.distance_to(a); }
    friend constexpr bool operator==(const Derived& a, const Derived& b) { return a.distance_to(b) == 0; }
    friend constexpr bool operator!=(const Derived& a, const Derived& b) { return a.distance_to(b) != 0; }
    friend constexpr bool operator<(const Derived& a, const Derived& b) { return a.distance_to(b) > 0; }
    friend constexpr bool operator>(const Derived& a, const Derived& b) { return a.distance_to(b) < 0; }
    friend constexpr bool operator<=(const Derived& a, const Derived& b) { return a.distance_to(b) >= 0; }
    friend constexpr bool operator>=(const Derived& a, const Derived& b) { return a.distance_to(b) <= 0; }

   protected:
    // defaults; a derived class's own increment()/decrement() hide these
    constexpr void increment() { self().advance(1); }
    constexpr void decrement() { self().advance(-1); }

   private:
    constexpr Derived& self() { return static_cast<Derived&>(*this); }
    constexpr const Derived& self() const { return static_cast<const Derived&>(*this); }
};

/// A random access iterator over an index: element i is fn(i). For elements
/// that are computed rather than stored (a palette's colors, say).
/// @tparam Fn a callable taking size_t; what it returns is the element
template <typename Fn>
class index_iterator final : public random_access_iterator_base<index_iterator<Fn>, decltype(helpers::declval_fn<Fn>()(size_t(0))),
                                                                decltype(helpers::declval_fn<Fn>()(size_t(0)))> {
    using base = random_access_iterator_base<index_iterator<Fn>, decltype(helpers::declval_fn<Fn>()(size_t(0))), decltype(helpers::declval_fn<Fn>()(size_t(0)))>;
    friend base;
    Fn m_fn;
    size_t m_index;

   public:
    /// Constructs an iterator at index.
    constexpr index_iterator(Fn fn, size_t index) : m_fn(fn), m_index(index) {}
    /// The current index.
    constexpr size_t index() const { return m_index; }
    /// The current element.
    constexpr typename base::reference deref() const { return m_fn(m_index); }
    /// Moves n elements.
    constexpr void advance(typename base::difference_type n) { m_index = size_t(typename base::difference_type(m_index) + n); }
    /// The distance from this iterator to rhs.
    constexpr typename base::difference_type distance_to(const index_iterator& rhs) const {
        return typename base::difference_type(rhs.m_index) - typename base::difference_type(m_index);
    }
};

/// A pair of iterators, usable in a range-based for loop.
/// @tparam It the iterator type
template <typename It>
class range final {
    It m_first;
    It m_last;

   public:
    /// The iterator type.
    using iterator = It;
    /// Constructs a range from first up to (not including) last.
    constexpr range(It first, It last) : m_first(first), m_last(last) {}
    /// The first element.
    constexpr It begin() const { return m_first; }
    /// One past the last element.
    constexpr It end() const { return m_last; }
    /// The number of elements (random access iterators only).
    constexpr size_t size() const { return size_t(m_last - m_first); }
    /// True if there are no elements.
    constexpr bool empty() const { return !(m_first != m_last); }
    /// The element at index i (random access iterators only). Not bounds checked.
    constexpr decltype(auto) operator[](size_t i) const { return m_first[ptrdiff_t(i)]; }
};

/// A non-owning view of contiguous elements: a pointer and a count. Its
/// iterators are plain pointers. T may be const for a read-only view.
/// @tparam T the element type
template <typename T>
class array_view {
    T* m_data;
    size_t m_size;

   public:
    /// The element type, without const.
    using value_type = typename helpers::remove_const<T>::type;
    /// The iterator type (a pointer).
    using iterator = T*;
    /// Constructs an empty view.
    constexpr array_view() : m_data(nullptr), m_size(0) {}
    /// Constructs a view of size elements starting at data.
    constexpr array_view(T* data, size_t size) : m_data(data), m_size(size) {}
    /// Constructs a view of a whole array, taking its size from the array type.
    template <size_t N>
    constexpr array_view(T (&data)[N]) : m_data(data), m_size(N) {}
    /// Converts a mutable view to a read-only one.
    template <typename U = T, typename = helpers::enable_if_t<helpers::is_const<U>::value>>
    constexpr array_view(const array_view<value_type>& rhs) : m_data(rhs.data()), m_size(rhs.size()) {}
    /// The first element, or null when empty.
    constexpr T* data() const { return m_data; }
    /// The number of elements.
    constexpr size_t size() const { return m_size; }
    /// True if there are no elements.
    constexpr bool empty() const { return m_size == 0; }
    /// A pointer to the first element.
    constexpr T* begin() const { return m_data; }
    /// A pointer one past the last element.
    constexpr T* end() const { return m_data + m_size; }
    /// The element at index. Not bounds checked.
    constexpr T& operator[](size_t index) const { return m_data[index]; }
    /// count elements starting at offset, cut to what the view holds.
    constexpr array_view subview(size_t offset, size_t count = size_t(-1)) const {
        if (offset > m_size) offset = m_size;
        if (count > m_size - offset) count = m_size - offset;
        return array_view(m_data + offset, count);
    }
};
}  // namespace gfx
#endif

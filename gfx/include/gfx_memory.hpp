#ifndef GFX_MEMORY_HPP
#define GFX_MEMORY_HPP
/// @file gfx_memory.hpp
/// Allocators. gfx never allocates on its own: routines that need memory take
/// an `allocator&` (see gfx_core.hpp), and these supply one from a caller
/// buffer, static storage, or blocks carved out of another allocator.
///
/// Every allocator here:
/// - converts to `allocator&`, so it can be passed straight to anything that
///   takes one (`create_bitmap(size, arena)`)
/// - returns null on failure (no exceptions)
/// - is not thread safe
/// - can't be copied or moved, because its `allocator` points back at it
///
/// Nothing here is tied to a platform. To use a particular heap (a second RAM
/// bank, external RAM, DMA-capable memory), wrap that heap's functions in an
/// `allocator` and pass it to chunked_arena_allocator, or use it directly.
#include "gfx_core.hpp"
#include "gfx_math.hpp"

namespace gfx {
// TODO: add caps to allocators. we can use them in routines like font caches so we know when we can/have to recycle old memory vs freeing it.
struct allocator_caps final {
    int deallocate : 1; // heap can deallocate blocks it has allocated
    int fixed_size : 1; // can only grow to a fixed amount
    int reallocate_recent : 1; // reallocates can happen on most recent block 
    int reallocate_any : 1; // reallocs can happen freely
    int fragmentation : 1 ; // heap runs risk of fragmentation
    // TODO: add or adjust caps here to help make downstream optimizations
};
// TODO: add an allocator wrapper like stats_allocator that can gather valuable data for performance optimizing
// TODO: might want ways to get basic info off each allocator like total size, used, free, and "wasted" or something
/// @brief The alignment the standard heap (malloc) guarantees: C's max_align_t.
/// Define GFX_MAX_ALIGN to set it on a toolchain whose <stddef.h> lacks
/// max_align_t.
#ifdef GFX_MAX_ALIGN
constexpr size_t max_align = GFX_MAX_ALIGN;
#elif defined(_MSC_VER) && !defined(__clang__)
// the CRT's malloc alignment (MEMORY_ALLOCATION_ALIGNMENT): 8 on x86, 16 on x64
constexpr size_t max_align = sizeof(void*) * 2;
#else
constexpr size_t max_align = alignof(::max_align_t);
#endif

namespace helpers {
// a block's address and size in an arena, as the arena last handed it out
struct arena_block {
    uint8_t* ptr;
    size_t size;
};
}  // namespace helpers

/// @brief Resizes a block with any allocator: its reallocate when it has one, or
/// allocate, copy and deallocate when it doesn't. On failure the old block is
/// left intact and null is returned. A null ptr allocates; a new_size of 0
/// frees and returns null.
/// @param alloc the allocator that owns the block
/// @param ptr the block, or null
/// @param old_size the block's current size
/// @param new_size the size wanted
/// @param align the block's alignment (a power of two)
/// @return the resized block (it may move), or null on failure (the old block is kept)
inline void* reallocate_or_copy(allocator& alloc, void* ptr, size_t old_size, size_t new_size, size_t align) {
    if (ptr == nullptr) return new_size ? alloc.allocate(alloc.state, new_size, align) : nullptr;
    if (new_size == 0) {
        alloc.deallocate(alloc.state, ptr, old_size);
        return nullptr;
    }
    if (alloc.reallocate != nullptr) return alloc.reallocate(alloc.state, ptr, old_size, new_size, align);
    void* const p = alloc.allocate(alloc.state, new_size, align);
    if (p == nullptr) return nullptr;
    memcpy(p, ptr, old_size < new_size ? old_size : new_size);
    alloc.deallocate(alloc.state, ptr, old_size);
    return p;
}
/// @brief Allocates count objects of type T (uninitialized; T should be trivial).
/// @param alloc the allocator
/// @param count the number of elements
/// @return the array, or null on failure or overflow
template <typename T>
T* allocate_array(allocator& alloc, size_t count) {
    if (count == 0 || count > size_t(-1) / sizeof(T)) return nullptr;
    return (T*)alloc.allocate(alloc.state, count * sizeof(T), alignof(T));
}
/// @brief Resizes an array from allocate_array, keeping its contents up to the
/// smaller count. On failure the old array is left intact and null is returned.
/// @param alloc the allocator
/// @param array the array
/// @param old_count its current number of elements
/// @param new_count the number of elements wanted
/// @return the resized array, or null on failure (the old array is kept)
template <typename T>
T* reallocate_array(allocator& alloc, T* array, size_t old_count, size_t new_count) {
    if (new_count > size_t(-1) / sizeof(T)) return nullptr;
    return (T*)reallocate_or_copy(alloc, array, old_count * sizeof(T), new_count * sizeof(T), alignof(T));
}
/// @brief Frees an array from allocate_array.
/// @param alloc the allocator
/// @param array the array
/// @param count the number of elements
template <typename T>
void deallocate_array(allocator& alloc, T* array, size_t count) {
    if (array != nullptr) alloc.deallocate(alloc.state, array, count * sizeof(T));
}

/// @brief A bump allocator over one caller buffer. Allocation is a pointer bump;
/// nothing is freed one block at a time except the most recent block, so it
/// suits scratch memory with a clear end: one frame, one draw, one decode.
///
/// The most recent block can grow and shrink in place, which covers an array
/// that grows as items are added. Resizing an older block copies it to the
/// top; its old space is reclaimed by reset() (or rewind()).
class arena_allocator final {
    uint8_t* m_begin;
    uint8_t* m_end;
    uint8_t* m_top;
    helpers::arena_block m_last;
    size_t m_high_water;
    allocator m_alloc;

    static void* do_allocate(void* state, size_t size, size_t align) { return ((arena_allocator*)state)->allocate(size, align); }
    static void* do_reallocate(void* state, void* ptr, size_t old_size, size_t new_size, size_t align) {
        return ((arena_allocator*)state)->reallocate(ptr, old_size, new_size, align);
    }
    static void do_deallocate(void* state, void* ptr, size_t size) { ((arena_allocator*)state)->deallocate(ptr, size); }
    void note_high_water() {
        const size_t u = used();
        if (u > m_high_water) m_high_water = u;
    }

   public:
    /// @brief A saved position, for rewind().
    struct mark final {
        uint8_t* top;
        helpers::arena_block last;
    };
    /// @brief Constructs an arena over size bytes at buffer.
    /// @param buffer the memory
    /// @param size the buffer's size in bytes
    arena_allocator(void* buffer, size_t size)
        : m_begin((uint8_t*)buffer), m_end((uint8_t*)buffer + (buffer ? size : 0)), m_top((uint8_t*)buffer), m_last{nullptr, 0}, m_high_water(0),
          m_alloc{do_allocate, do_reallocate, do_deallocate, this} {}
    /// @brief Not copyable.
    arena_allocator(const arena_allocator&) = delete;
    /// @brief Not copyable.
    /// @return *this
    arena_allocator& operator=(const arena_allocator&) = delete;

    /// @brief This arena as a type-erased allocator.
    /// @return this arena as a type-erased allocator
    allocator& as_allocator() { return m_alloc; }
    /// @brief This arena as a type-erased allocator.
    operator allocator&() { return m_alloc; }

    /// @brief Allocates size bytes aligned to align (a power of two).
    /// @param size the size in bytes
    /// @param align the alignment in bytes (a power of two)
    /// @return the block, or null when the buffer is full
    void* allocate(size_t size, size_t align = max_align) {
        if (size == 0 || !math::is_pow2(align)) return nullptr;
        const uintptr_t p = math::align_up(uintptr_t(m_top), align);
        if (p == 0 || p < uintptr_t(m_top) || p > uintptr_t(m_end) || size > size_t(uintptr_t(m_end) - p)) return nullptr;
        m_last = helpers::arena_block{(uint8_t*)p, size};
        m_top = (uint8_t*)p + size;
        note_high_water();
        return (void*)p;
    }
    /// @brief Resizes a block. The most recent block grows or shrinks in place when
    /// the buffer has room; other blocks are copied to the top (their old
    /// space is reclaimed by reset). On failure the block is left intact.
    /// @param ptr the block
    /// @param old_size the block's current size in bytes
    /// @param new_size the size wanted in bytes
    /// @param align the alignment in bytes (a power of two)
    /// @return the resized block, or null on failure
    void* reallocate(void* ptr, size_t old_size, size_t new_size, size_t align = max_align) {
        if (ptr == nullptr) return allocate(new_size, align);
        if (new_size == 0) {
            deallocate(ptr, old_size);
            return nullptr;
        }
        if (ptr == m_last.ptr && ((uintptr_t)ptr & (align - 1)) == 0) {
            if (new_size <= size_t(m_end - (uint8_t*)ptr)) {
                m_last.size = new_size;
                m_top = (uint8_t*)ptr + new_size;
                note_high_water();
                return ptr;
            }
            return nullptr;  // the top block can't move anywhere with more room
        }
        void* const p = allocate(new_size, align);
        if (p != nullptr) memcpy(p, ptr, old_size < new_size ? old_size : new_size);
        return p;
    }
    /// @brief Frees a block. Only the most recent block's space comes back at once;
    /// the rest comes back with reset() or rewind().
    /// @param ptr the block
    void deallocate(void* ptr, size_t /*size*/) {
        if (ptr != nullptr && ptr == m_last.ptr) {
            m_top = m_last.ptr;
            m_last = helpers::arena_block{nullptr, 0};
        }
    }
    /// @brief The current position, to return to with rewind().
    /// @return the current position, to return to with rewind()
    mark save() const { return mark{m_top, m_last}; }
    /// @brief Frees everything allocated since m was saved.
    /// @param m the transform
    void rewind(const mark& m) {
        m_top = m.top;
        m_last = m.last;
    }
    /// @brief Frees everything.
    void reset() {
        m_top = m_begin;
        m_last = helpers::arena_block{nullptr, 0};
    }
    /// @brief Bytes in use, alignment padding included.
    /// @return the bytes in use
    size_t used() const { return size_t(m_top - m_begin); }
    /// @brief The buffer's size.
    /// @return the buffer's size
    size_t capacity() const { return size_t(m_end - m_begin); }
    /// @brief Bytes left (before alignment padding).
    /// @return the bytes left
    size_t remaining() const { return size_t(m_end - m_top); }
    /// @brief The most bytes ever in use at once (since construction).
    /// @return the most bytes ever in use at once (since construction)
    size_t high_water() const { return m_high_water; }
};

/// @brief An arena that grows by taking chunks from another allocator (the backing
/// allocator: a heap, usually). Blocks never move once handed out, so
/// pointers stay valid until reset() or the arena is destroyed.
///
/// Growing collections are the common case it's built for:
/// - The most recent block grows in place while its chunk has room.
/// - A block that has a chunk to itself (large blocks, or one that was
///   allocated first in a fresh chunk) grows by reallocating that chunk
///   through the backing allocator, so the heap can extend it in place
///   instead of fragmenting.
/// - Otherwise it moves to fresh space and its old space is reclaimed on reset.
///
/// An optional caller buffer serves as the first chunk, so small workloads
/// never touch the backing allocator at all.
class chunked_arena_allocator final {
    // each chunk starts with this header
    struct chunk {
        chunk* prev;
        uint8_t* prev_top;  // where the previous chunk's free space began when this one was added
        size_t capacity;    // bytes after the header
        bool owned;         // from the backing allocator (not the caller's buffer)
        uint8_t* data() { return (uint8_t*)this + header_size; }
    };
    static constexpr size_t header_size = (sizeof(chunk) + max_align - 1) & ~(max_align - 1);

    allocator* m_backing;
    size_t m_chunk_size;
    chunk* m_current;  // the newest chunk; allocation happens here
    uint8_t* m_top;    // the next free byte in m_current
    helpers::arena_block m_last;
    bool m_last_alone;  // m_last starts its chunk's data (nothing else in that chunk)
    size_t m_used;      // bytes handed out across chunks (padding included)
    size_t m_high_water;
    size_t m_chunk_count;
    allocator m_alloc;

    static void* do_allocate(void* state, size_t size, size_t align) { return ((chunked_arena_allocator*)state)->allocate(size, align); }
    static void* do_reallocate(void* state, void* ptr, size_t old_size, size_t new_size, size_t align) {
        return ((chunked_arena_allocator*)state)->reallocate(ptr, old_size, new_size, align);
    }
    static void do_deallocate(void* state, void* ptr, size_t size) { ((chunked_arena_allocator*)state)->deallocate(ptr, size); }

    uint8_t* chunk_end(chunk* c) const { return c->data() + c->capacity; }
    void note_high_water() {
        if (m_used > m_high_water) m_high_water = m_used;
    }
    // a new chunk with room for size bytes at align, becoming current
    bool add_chunk(size_t size, size_t align) {
        if (m_backing == nullptr) return false;
        const size_t pad = align > max_align ? align - 1 : 0;
        if (size > size_t(-1) - header_size - pad) return false;
        size_t cap = size + pad;
        if (cap < m_chunk_size) cap = m_chunk_size;
        chunk* const c = (chunk*)m_backing->allocate(m_backing->state, header_size + cap, max_align);
        if (c == nullptr) return false;
        c->prev = m_current;
        c->prev_top = m_top;
        c->capacity = cap;
        c->owned = true;
        m_current = c;
        m_top = c->data();
        ++m_chunk_count;
        return true;
    }
    // the chunk holding the most recent block when it's alone there: m_current
    // when nothing was allocated after it
    chunk* lone_chunk_of_last() const { return (m_last_alone && m_last.ptr != nullptr) ? m_current : nullptr; }

   public:
    /// @brief Constructs an arena that takes chunks of at least chunk_size bytes from
    /// backing (which must outlive it).
    /// @param backing the allocator chunks come from
    /// @param chunk_size the smallest chunk to request (larger blocks get a chunk of their own size)
    /// @param first_buffer optional caller memory to use before any chunk is requested
    /// @param first_size the size of first_buffer
    chunked_arena_allocator(allocator& backing, size_t chunk_size = 4096, void* first_buffer = nullptr, size_t first_size = 0)
        : m_backing(&backing), m_chunk_size(chunk_size), m_current(nullptr), m_top(nullptr), m_last{nullptr, 0}, m_last_alone(false), m_used(0),
          m_high_water(0), m_chunk_count(0), m_alloc{do_allocate, do_reallocate, do_deallocate, this} {
        // the caller's buffer becomes the first chunk, header and all
        const uintptr_t p = first_buffer ? math::align_up(uintptr_t(first_buffer), max_align) : 0;
        if (p != 0 && first_size > header_size + (p - uintptr_t(first_buffer))) {
            chunk* const c = (chunk*)p;
            c->prev = nullptr;
            c->prev_top = nullptr;
            c->capacity = first_size - header_size - size_t(p - uintptr_t(first_buffer));
            c->owned = false;
            m_current = c;
            m_top = c->data();
        }
    }
    /// @brief Not copyable.
    chunked_arena_allocator(const chunked_arena_allocator&) = delete;
    /// @brief Not copyable.
    /// @return *this
    chunked_arena_allocator& operator=(const chunked_arena_allocator&) = delete;
    /// @brief Returns every chunk to the backing allocator.
    ~chunked_arena_allocator() { release(); }

    /// @brief This arena as a type-erased allocator.
    /// @return this arena as a type-erased allocator
    allocator& as_allocator() { return m_alloc; }
    /// @brief This arena as a type-erased allocator.
    operator allocator&() { return m_alloc; }

    /// @brief Allocates size bytes aligned to align (a power of two), taking a new
    /// chunk from the backing allocator when the current one is full.
    /// @param size the size in bytes
    /// @param align the alignment in bytes (a power of two)
    /// @return the block, or null when the backing allocator fails
    void* allocate(size_t size, size_t align = max_align) {
        if (size == 0 || !math::is_pow2(align)) return nullptr;
        for (int attempt = 0; attempt < 2; ++attempt) {
            if (m_current != nullptr) {
                const uintptr_t p = math::align_up(uintptr_t(m_top), align);
                const uintptr_t e = uintptr_t(chunk_end(m_current));
                if (p != 0 && p >= uintptr_t(m_top) && p <= e && size <= size_t(e - p)) {
                    m_used += size_t(p - uintptr_t(m_top)) + size;
                    m_last_alone = m_top == m_current->data() && p == uintptr_t(m_top);
                    m_last = helpers::arena_block{(uint8_t*)p, size};
                    m_top = (uint8_t*)p + size;
                    note_high_water();
                    return (void*)p;
                }
            }
            if (attempt == 0 && !add_chunk(size, align)) return nullptr;
        }
        return nullptr;
    }
    /// @brief Resizes a block, keeping its contents. See the class notes for when it
    /// grows in place, grows its chunk through the backing allocator, or
    /// moves. On failure the block is left intact and null is returned.
    /// @param ptr the block
    /// @param old_size the block's current size in bytes
    /// @param new_size the size wanted in bytes
    /// @param align the alignment in bytes (a power of two)
    /// @return the resized block, or null on failure
    void* reallocate(void* ptr, size_t old_size, size_t new_size, size_t align = max_align) {
        if (ptr == nullptr) return allocate(new_size, align);
        if (new_size == 0) {
            deallocate(ptr, old_size);
            return nullptr;
        }
        if (ptr == m_last.ptr && ((uintptr_t)ptr & (align - 1)) == 0) {
            // the newest block: grow or shrink in place when its chunk has room
            if (new_size <= size_t(chunk_end(m_current) - (uint8_t*)ptr)) {
                m_used = m_used - m_last.size + new_size;
                m_last.size = new_size;
                m_top = (uint8_t*)ptr + new_size;
                note_high_water();
                return ptr;
            }
            // alone in an owned chunk: ask the backing allocator to resize the
            // chunk itself (the heap may extend it without moving)
            chunk* const c = lone_chunk_of_last();
            if (c != nullptr && c->owned && m_backing->reallocate != nullptr && align <= max_align &&
                new_size <= size_t(-1) - header_size) {
                const size_t old_bytes = header_size + c->capacity;
                size_t cap = new_size;
                // grow by at least half again, so repeated pushes are amortized
                const size_t step = c->capacity + c->capacity / 2;
                if (step > cap && step <= size_t(-1) - header_size) cap = step;
                chunk* nc = (chunk*)m_backing->reallocate(m_backing->state, c, old_bytes, header_size + cap, max_align);
                if (nc == nullptr && cap != new_size) {
                    cap = new_size;  // try again without the headroom
                    nc = (chunk*)m_backing->reallocate(m_backing->state, c, old_bytes, header_size + cap, max_align);
                }
                if (nc != nullptr) {
                    nc->capacity = cap;
                    m_current = nc;
                    uint8_t* const np = nc->data();
                    m_used = m_used - m_last.size + new_size;
                    m_last = helpers::arena_block{np, new_size};
                    m_top = np + new_size;
                    note_high_water();
                    return np;
                }
                return nullptr;
            }
        }
        // anything else moves to fresh space (the top of this chunk, or a new
        // one); the old space comes back with reset()
        void* const p = allocate(new_size, align);
        if (p == nullptr) return nullptr;
        memcpy(p, ptr, old_size < new_size ? old_size : new_size);
        return p;
    }
    /// @brief Frees a block. The most recent block's space comes back at once (and
    /// its chunk, if the block had it to itself and it isn't the first
    /// chunk); the rest comes back with reset().
    /// @param ptr the block
    void deallocate(void* ptr, size_t /*size*/) {
        if (ptr == nullptr || ptr != m_last.ptr) return;
        m_used -= m_last.size;
        chunk* const c = lone_chunk_of_last();
        if (c != nullptr && c->owned && c->prev != nullptr) {
            // the whole chunk was this block: give it back
            m_current = c->prev;
            m_top = c->prev_top;  // the previous chunk's free space is usable again
            m_backing->deallocate(m_backing->state, c, header_size + c->capacity);
            --m_chunk_count;
        } else {
            m_top = m_last.ptr;
        }
        m_last = helpers::arena_block{nullptr, 0};
        m_last_alone = false;
    }
    /// @brief Frees every block. Keeps the first chunk (the caller's buffer, or the
    /// first chunk taken) for reuse and returns the rest to the backing allocator.
    void reset() {
        while (m_current != nullptr && m_current->prev != nullptr) {
            chunk* const prev = m_current->prev;
            if (m_current->owned) m_backing->deallocate(m_backing->state, m_current, header_size + m_current->capacity);
            m_current = prev;
            --m_chunk_count;
        }
        m_top = m_current != nullptr ? m_current->data() : nullptr;
        m_last = helpers::arena_block{nullptr, 0};
        m_last_alone = false;
        m_used = 0;
    }
    /// @brief Frees every block and returns every chunk to the backing allocator.
    /// The caller's first buffer, if any, is kept.
    void release() {
        reset();
        if (m_current != nullptr && m_current->owned) {
            m_backing->deallocate(m_backing->state, m_current, header_size + m_current->capacity);
            m_current = nullptr;
            m_top = nullptr;
            --m_chunk_count;
        }
    }
    /// @brief Bytes handed out, alignment padding included.
    /// @return the bytes handed out
    size_t used() const { return m_used; }
    /// @brief The most bytes ever handed out at once (since construction).
    /// @return the most bytes ever handed out at once (since construction)
    size_t high_water() const { return m_high_water; }
    /// @brief Chunks taken from the backing allocator and still held.
    /// @return the number of chunks held
    size_t chunk_count() const { return m_chunk_count; }
};

/// @brief Same-size blocks on a free list, in storage inside the object (static or
/// on a stack frame). Allocation and freeing are O(1) and never fragment.
/// Suits many long-lived objects of one size, such as glyph cache entries.
/// @tparam BlockSize the largest block (requests up to this size succeed)
/// @tparam Count the number of blocks
/// @tparam Align the blocks' alignment
template <size_t BlockSize, size_t Count, size_t Align = max_align>
class fixed_pool_allocator final {
    static_assert(math::is_pow2(Align), "Align must be a power of two");
    static_assert(Count > 0, "Count must be at least 1");
    // each block is big enough to hold the free list link, and a multiple of Align
    static constexpr size_t link = sizeof(void*) > BlockSize ? sizeof(void*) : BlockSize;
    static constexpr size_t stride = (link + Align - 1) & ~(Align - 1);

    alignas(Align) uint8_t m_storage[stride * Count];
    void* m_free;
    size_t m_in_use;
    size_t m_high_water;
    allocator m_alloc;

    static void* do_allocate(void* state, size_t size, size_t align) { return ((fixed_pool_allocator*)state)->allocate(size, align); }
    static void* do_reallocate(void* state, void* ptr, size_t old_size, size_t new_size, size_t align) {
        return ((fixed_pool_allocator*)state)->reallocate(ptr, old_size, new_size, align);
    }
    static void do_deallocate(void* state, void* ptr, size_t size) { ((fixed_pool_allocator*)state)->deallocate(ptr, size); }

   public:
    /// @brief The size of each block.
    static constexpr size_t block_size = BlockSize;
    /// @brief The number of blocks.
    static constexpr size_t block_count = Count;
    /// @brief Constructs a pool with every block free.
    fixed_pool_allocator() : m_free(nullptr), m_in_use(0), m_high_water(0), m_alloc{do_allocate, do_reallocate, do_deallocate, this} { reset(); }
    /// @brief Not copyable.
    fixed_pool_allocator(const fixed_pool_allocator&) = delete;
    /// @brief Not copyable.
    /// @return *this
    fixed_pool_allocator& operator=(const fixed_pool_allocator&) = delete;

    /// @brief This pool as a type-erased allocator.
    /// @return this pool as a type-erased allocator
    allocator& as_allocator() { return m_alloc; }
    /// @brief This pool as a type-erased allocator.
    operator allocator&() { return m_alloc; }

    /// @brief Takes a block for size bytes (at most BlockSize, aligned to at most Align).
    /// @param size the size in bytes
    /// @param align the alignment in bytes (a power of two)
    /// @return the block, or null when the pool is empty or the request doesn't fit a block
    void* allocate(size_t size, size_t align = Align) {
        if (size == 0 || size > BlockSize || align > Align || m_free == nullptr) return nullptr;
        void* const p = m_free;
        memcpy(&m_free, p, sizeof(void*));
        if (++m_in_use > m_high_water) m_high_water = m_in_use;
        return p;
    }
    /// @brief Resizes a block: in place while new_size fits a block, otherwise fails.
    /// @param ptr the block
    /// @param old_size the block's current size in bytes
    /// @param new_size the size wanted in bytes
    /// @param align the alignment in bytes (a power of two)
    /// @return the block, or null when new_size doesn't fit
    void* reallocate(void* ptr, size_t old_size, size_t new_size, size_t align = Align) {
        if (ptr == nullptr) return allocate(new_size, align);
        if (new_size == 0) {
            deallocate(ptr, old_size);
            return nullptr;
        }
        return (new_size <= BlockSize && align <= Align) ? ptr : nullptr;
    }
    /// @brief Returns a block to the pool. Pointers from elsewhere are ignored.
    /// @param ptr the block
    void deallocate(void* ptr, size_t /*size*/) {
        if (!owns(ptr)) return;
        // addressed through m_storage, so the compiler sees the block's bounds
        uint8_t* const q = m_storage + ((uintptr_t(ptr) - uintptr_t(m_storage)) / stride) * stride;
        memcpy(q, &m_free, sizeof(void*));
        m_free = q;
        --m_in_use;
    }
    /// @brief True if ptr is the start of one of this pool's blocks.
    /// @param ptr the block
    /// @return true if ptr is the start of one of this pool's blocks
    bool owns(const void* ptr) const {
        const uintptr_t p = uintptr_t(ptr), b = uintptr_t(m_storage);
        return p >= b && p < b + sizeof(m_storage) && (p - b) % stride == 0;
    }
    /// @brief Frees every block.
    void reset() {
        m_free = nullptr;
        for (size_t i = Count; i-- > 0;) {
            void* const p = m_storage + i * stride;
            memcpy(p, &m_free, sizeof(void*));
            m_free = p;
        }
        m_in_use = 0;
    }
    /// @brief Blocks in use.
    /// @return the number of blocks in use
    size_t in_use() const { return m_in_use; }
    /// @brief The most blocks ever in use at once.
    /// @return the most blocks ever in use at once
    size_t high_water() const { return m_high_water; }
};

/// @brief One block at a time over a caller buffer: it fails while a block is live.
/// For a routine that needs exactly one scratch buffer (a row, a lookup
/// table) and should get it from memory the caller already set aside. The
/// block can be resized in place up to the buffer's size.
class buffer_allocator final {
    uint8_t* m_buffer;
    size_t m_size;
    void* m_live;
    allocator m_alloc;

    static void* do_allocate(void* state, size_t size, size_t align) { return ((buffer_allocator*)state)->allocate(size, align); }
    static void* do_reallocate(void* state, void* ptr, size_t old_size, size_t new_size, size_t align) {
        return ((buffer_allocator*)state)->reallocate(ptr, old_size, new_size, align);
    }
    static void do_deallocate(void* state, void* ptr, size_t size) { ((buffer_allocator*)state)->deallocate(ptr, size); }

   public:
    /// @brief Constructs an allocator over size bytes at buffer.
    /// @param buffer the memory
    /// @param size the buffer's size in bytes
    buffer_allocator(void* buffer, size_t size) : m_buffer((uint8_t*)buffer), m_size(buffer ? size : 0), m_live(nullptr), m_alloc{do_allocate, do_reallocate, do_deallocate, this} {}
    /// @brief Not copyable.
    buffer_allocator(const buffer_allocator&) = delete;
    /// @brief Not copyable.
    /// @return *this
    buffer_allocator& operator=(const buffer_allocator&) = delete;

    /// @brief This allocator as a type-erased allocator.
    /// @return this allocator as a type-erased allocator
    allocator& as_allocator() { return m_alloc; }
    /// @brief This allocator as a type-erased allocator.
    operator allocator&() { return m_alloc; }

    /// @brief Hands out the buffer (aligned to align) if no block is live and it fits.
    /// @param size the size in bytes
    /// @param align the alignment in bytes (a power of two)
    /// @return the buffer, or null
    void* allocate(size_t size, size_t align = max_align) {
        if (m_live != nullptr || size == 0 || !math::is_pow2(align)) return nullptr;
        const uintptr_t p = math::align_up(uintptr_t(m_buffer), align);
        if (p == 0 || p - uintptr_t(m_buffer) > m_size || size > m_size - size_t(p - uintptr_t(m_buffer))) return nullptr;
        m_live = (void*)p;
        return m_live;
    }
    /// @brief Resizes the live block in place while it fits the buffer.
    /// @param ptr the block
    /// @param old_size the block's current size in bytes
    /// @param new_size the size wanted in bytes
    /// @param align the alignment in bytes (a power of two)
    /// @return the block, or null when new_size doesn't fit the buffer
    void* reallocate(void* ptr, size_t old_size, size_t new_size, size_t align = max_align) {
        if (ptr == nullptr) return allocate(new_size, align);
        if (new_size == 0) {
            deallocate(ptr, old_size);
            return nullptr;
        }
        if (ptr != m_live || ((uintptr_t)ptr & (align - 1)) != 0) return nullptr;
        return new_size <= m_size - size_t((uint8_t*)ptr - m_buffer) ? ptr : nullptr;
    }
    /// @brief Frees the live block.
    /// @param ptr the block
    void deallocate(void* ptr, size_t /*size*/) {
        if (ptr != nullptr && ptr == m_live) m_live = nullptr;
    }
    /// @brief True while a block is live.
    /// @return true while a block is live
    bool busy() const { return m_live != nullptr; }
};
}  // namespace gfx
#endif

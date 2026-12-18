#include <gfx_core.hpp>
#include <gfx_memory.hpp>
#include <stdlib.h>
namespace gfx {
gfx_version version() {
    return gfx_version{GFX_VERSION_MAJOR, GFX_VERSION_MINOR, GFX_VERSION_PATCH};
}
// malloc only guarantees max_align: larger alignments fail rather than hand
// back misaligned memory
static void* default_allocate(void*, size_t size, size_t align) {
    return align > max_align ? nullptr : ::malloc(size);
}
static void* default_reallocate(void*, void* ptr, size_t, size_t new_size, size_t align) {
    return align > max_align ? nullptr : ::realloc(ptr, new_size);
}
static void default_deallocate(void*, void* ptr, size_t) {
    ::free(ptr);
}
allocator& default_allocator() {
    static allocator result{default_allocate, default_reallocate, default_deallocate, nullptr};
    return result;
}
}  // namespace gfx

#include <gfx_core.hpp>
#include <stdlib.h>
namespace gfx {
gfx_version version() {
    return gfx_version{GFX_VERSION_MAJOR, GFX_VERSION_MINOR, GFX_VERSION_PATCH};
}
static void* default_allocate(void*, size_t size, size_t) {
    return ::malloc(size);
}
static void* default_reallocate(void*, void* ptr, size_t, size_t new_size, size_t) {
    return ::realloc(ptr, new_size);
}
static void default_deallocate(void*, void* ptr, size_t) {
    ::free(ptr);
}
allocator& default_allocator() {
    static allocator result{default_allocate, default_reallocate, default_deallocate, nullptr};
    return result;
}
}  // namespace gfx

#include <uix_core.hpp>

static_assert(GFX_VERSION_MAJOR == 3, "uix 2 needs gfx 3");

namespace uix {
gfx::gfx_version version() { return gfx::gfx_version{UIX_VERSION_MAJOR, UIX_VERSION_MINOR, UIX_VERSION_PATCH}; }
}  // namespace uix

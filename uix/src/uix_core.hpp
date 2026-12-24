#ifndef UIX_CORE_HPP
#define UIX_CORE_HPP
/// @file uix_core.hpp
/// What the rest of uix is built on.
#include <gfx.hpp>

/// @brief The major version.
#define UIX_VERSION_MAJOR 2
/// @brief The minor version.
#define UIX_VERSION_MINOR 0
/// @brief The patch version.
#define UIX_VERSION_PATCH 0

namespace uix {
/// @brief The version of uix that was compiled (rather than the headers', which are the
/// UIX_VERSION_ macros). They differ if a build has two copies of the library in it.
/// @return the version
gfx::gfx_version version();
}  // namespace uix
#endif

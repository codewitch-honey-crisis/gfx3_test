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
/// @brief What uix's calls return: gfx's result, so that there's one set of errors to handle.
using uix_result = gfx::gfx_result;

// gfx's positions, so that code with a using namespace uix has them. They're gfx's own types
/// @brief A location (unsigned).
using point16 = gfx::point16;
/// @brief A width and height (unsigned).
using size16 = gfx::size16;
/// @brief A rectangle (unsigned).
using rect16 = gfx::rect16;
/// @brief A path over points that can be changed (unsigned).
using path16 = gfx::path16;
/// @brief A path over points that can't be changed (unsigned).
using const_path16 = gfx::const_path16;
/// @brief A path over points in PROGMEM (unsigned).
using progmem_path16 = gfx::progmem_path16;
/// @brief A location. Controls' coordinates are these.
using spoint16 = gfx::spoint16;
/// @brief A width and height.
using ssize16 = gfx::ssize16;
/// @brief A rectangle. Controls' bounds are these.
using srect16 = gfx::srect16;
/// @brief A path over points that can be changed.
using spath16 = gfx::spath16;
/// @brief A path over points that can't be changed.
using const_spath16 = gfx::const_spath16;
/// @brief A path over points in PROGMEM.
using progmem_spath16 = gfx::progmem_spath16;
#ifndef GFX_NO_FLOATING_POINT
/// @brief A floating point location.
using pointr = gfx::pointr;
/// @brief A floating point width and height.
using sizer = gfx::sizer;
/// @brief A floating point rectangle.
using rectr = gfx::rectr;
/// @brief A floating point path over points that can be changed.
using pathr = gfx::pathr;
/// @brief A floating point path over points that can't be changed.
using const_pathr = gfx::const_pathr;
#endif
/// @brief Which way up a rectangle's content is.
using rect_orientation = gfx::rect_orientation;
/// @brief Maps text's bytes to characters.
using text_encoder = gfx::text_encoder;
/// @brief The encodings that come with gfx.
using text_encoding = gfx::text_encoding;
/// @brief The standard UIX pixel type
using uix_pixel = gfx::rgba_pixel<32>;
using uix_version = gfx::gfx_version;
/// @brief The version of uix that was compiled (rather than the headers', which are the
/// UIX_VERSION_ macros). They differ if a build has two copies of the library in it.
/// @return the version
uix_version version();
/// @brief The clock: milliseconds, from any time, that never jump. It's Arduino's millis(), ESP-IDF's
/// esp_timer or Zephyr's uptime. Define UIX_MILLISECONDS() to be something else.
/// @return the time
uint32_t milliseconds();
}  // namespace uix
#endif

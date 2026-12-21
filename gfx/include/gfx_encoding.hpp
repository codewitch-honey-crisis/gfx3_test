#ifndef GFX_ENCODING_HPP
#define GFX_ENCODING_HPP
/// @file gfx_encoding.hpp
/// The PC code pages Windows 3.x fonts are drawn in, as text encoders beside
/// htcw_io's text_encoding (which has UTF-8, UTF-16, Latin-1 and ASCII).
/// Fonts map codepoints to characters through them, and they work as a
/// text_info's encoding too. (Candidates to move to htcw_io.)
#include "gfx_core.hpp"
namespace gfx {
/// @brief Single-byte code pages, as text encoders.
struct code_page final {
    code_page() = delete;
    /// @brief The IBM PC's code page 437 (Windows' OEM character set). Its
    /// symbols below 32 are encoded from Unicode (U+263A is 1), while the bytes
    /// below 32 decode as control characters, so text can still hold newlines.
    static const text_encoder& cp437;
    /// @brief Windows-1252 (Windows' ANSI character set).
    static const text_encoder& cp1252;
};
}  // namespace gfx
#endif  // GFX_ENCODING_HPP

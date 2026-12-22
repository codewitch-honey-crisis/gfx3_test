#ifndef GFX_WIN_FONT_HPP
#define GFX_WIN_FONT_HPP
/// @file gfx_win_font.hpp
/// Windows 3.x raster fonts: .fon files and bare .fnt resources.
#include "gfx_font.hpp"
namespace gfx {
/// @brief Reads Windows raster fonts (versions 2 and 3): a .fon, with every
/// size in it as a strike, or a .fnt. Vector fonts in the file are skipped,
/// and .fon files built as 32-bit (PE) libraries aren't supported.
///
/// These fonts are drawn in a PC code page. Codepoints are mapped to it
/// through a text encoder: the one for the character set the file names
/// (code_page::cp437 or code_page::cp1252), or one you pass. text_encoding::latin1
/// takes codepoints 0 to 255 as the font's own characters.
class win_font_decoder final : public raster_font_decoder {
    struct table final {
        uint32_t offset;
        raster_strike info;
        uint8_t first, last, fallback, charset;
        bool wide;  // version 3's 6-byte character entries
    };
    stream* m_stream;
    allocator* m_alloc;
    const text_encoder* m_encoding;
    table* m_tables;
    size_t m_count, m_capacity;

    bool read_at(uint32_t position, void* out, size_t size) const;
    gfx_result add(uint32_t offset);
    gfx_result character(const table& t, uint8_t ch, raster_glyph* out_glyph) const;

   public:
    /// @brief A decoder over a stream that can read and seek.
    /// @param source the stream (it must outlive the decoder)
    /// @param encoding how codepoints map to characters (null: by the character set the file names)
    /// @param alloc where its table of sizes goes (about 24 bytes each)
    explicit win_font_decoder(stream& source, const text_encoder* encoding = nullptr, allocator& alloc = default_allocator())
        : m_stream(&source), m_alloc(&alloc), m_encoding(encoding), m_tables(nullptr), m_count(0), m_capacity(0) {}
    /// @brief Not copyable.
    win_font_decoder(const win_font_decoder&) = delete;
    /// @brief Not copyable.
    /// @return nothing
    win_font_decoder& operator=(const win_font_decoder&) = delete;
    /// @brief Frees its table.
    ~win_font_decoder() { deinitialize(); }
    [[nodiscard]] gfx_result initialize() override;
    bool initialized() const override { return m_count != 0; }
    void deinitialize() override;
    size_t strikes() const override { return m_count; }
    raster_strike strike(size_t index) const override { return m_tables[index].info; }
    gfx_result glyph(size_t strike, int32_t codepoint, raster_glyph* out_glyph) const override;
    gfx_result default_glyph(size_t strike, raster_glyph* out_glyph) const override;
    gfx_result decode(size_t strike, const raster_glyph& glyph, const rect16& window, uint8_t* out, size_t stride) const override;
};
}  // namespace gfx
#endif  // GFX_WIN_FONT_HPP

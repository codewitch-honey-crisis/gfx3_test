#ifndef GFX_VLW_FONT_HPP
#define GFX_VLW_FONT_HPP
/// @file gfx_vlw_font.hpp
/// VLW fonts: Processing's smooth fonts, as TFT_eSPI uses them.
#include "gfx_font.hpp"
namespace gfx {
/// @brief Reads VLW fonts: one size, with 256 levels of coverage.
class vlw_font_decoder final : public raster_font_decoder {
    // where the scan for a glyph starts, every k_step glyphs
    struct mark final {
        int32_t codepoint;
        uint32_t data;
    };
    static constexpr uint32_t k_step = 16;
    stream* m_stream;
    allocator* m_alloc;
    mark* m_marks;
    uint32_t m_count;  // glyphs
    raster_strike m_info;
    bool m_sorted;
    int16_t m_space;

    size_t marks() const { return size_t((m_count + k_step - 1) / k_step); }

   public:
    /// @brief A decoder over a stream that can read and seek.
    /// @param source the stream (it must outlive the decoder)
    /// @param alloc where its lookup table goes (8 bytes for every 16 glyphs)
    explicit vlw_font_decoder(stream& source, allocator& alloc = default_allocator())
        : m_stream(&source), m_alloc(&alloc), m_marks(nullptr), m_count(0), m_info(), m_sorted(true), m_space(0) {}
    /// @brief Not copyable.
    vlw_font_decoder(const vlw_font_decoder&) = delete;
    /// @brief Not copyable.
    /// @return nothing
    vlw_font_decoder& operator=(const vlw_font_decoder&) = delete;
    /// @brief Frees its table.
    ~vlw_font_decoder() { deinitialize(); }
    [[nodiscard]] gfx_result initialize() override;
    bool initialized() const override { return m_marks != nullptr; }
    void deinitialize() override;
    size_t strikes() const override { return initialized() ? 1 : 0; }
    raster_strike strike(size_t index) const override {
        (void)index;
        return m_info;
    }
    gfx_result glyph(size_t strike, int32_t codepoint, raster_glyph* out_glyph) const override;
    gfx_result default_glyph(size_t strike, raster_glyph* out_glyph) const override;
    gfx_result decode(size_t strike, const raster_glyph& glyph, const rect16& window, uint8_t* out, size_t stride) const override;
};
}  // namespace gfx
#endif  // GFX_VLW_FONT_HPP

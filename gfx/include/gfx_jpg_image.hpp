#ifndef GFX_JPG_IMAGE_HPP
#define GFX_JPG_IMAGE_HPP
/// @file gfx_jpg_image.hpp
/// JPEG images.
#include "gfx_image.hpp"
namespace gfx {
/// @brief Reads JPEG images: baseline (and extended sequential) files with 8-bit
/// channels, gray, YCbCr or RGB, in any of the usual subsamplings.
/// initialize() returns not_supported for the rest: progressive files (which
/// have to be held whole), arithmetic coding, 12 bits, CMYK.
///
/// It decodes a block at a time, so a draw takes the same memory for a picture
/// of any size: about 8 KB with the default GFX_HUFFMAN_BITS (9), 5 KB with 6.
/// It can halve a picture up to three times as it decodes, for much less work
/// than decoding it whole. A photo's EXIF orientation isn't applied: draw it
/// with a rotation.
class jpg_image_decoder final : public raster_image_decoder {
    struct component final {
        uint8_t id, across, down, quant;  // how many of its blocks are in an MCU
    };
    struct run;
    stream* m_stream;
    allocator* m_alloc;
    size16 m_size;
    component m_parts[3];
    uint8_t m_count;            // components
    uint8_t m_across, m_down;  // the most blocks across and down an MCU

    gfx_result headers(run& r) const;
    gfx_result picture(run& r, unsigned reduction, const rect16& wanted, raster_image_sink& sink) const;

   public:
    /// @brief A decoder over a stream that can read and seek.
    /// @param source the stream (it must outlive the decoder)
    /// @param alloc where its memory comes from during a draw
    explicit jpg_image_decoder(stream& source, allocator& alloc = default_allocator())
        : m_stream(&source), m_alloc(&alloc), m_size(0, 0), m_parts(), m_count(0), m_across(1), m_down(1) {}
    /// @brief Not copyable.
    jpg_image_decoder(const jpg_image_decoder&) = delete;
    /// @brief Not copyable.
    /// @return nothing
    jpg_image_decoder& operator=(const jpg_image_decoder&) = delete;
    [[nodiscard]] gfx_result initialize() override;
    bool initialized() const override { return m_size.width != 0; }
    void deinitialize() override { m_size = size16(0, 0); }
    size16 dimensions() const override { return m_size; }
    image_pixels pixels() const override { return m_count == 1 ? image_pixels::gray8 : image_pixels::rgb888; }
    unsigned reductions() const override { return 3; }
    uint16_t block_height(unsigned reduction) const override { return uint16_t((8u >> reduction) * m_down); }
    [[nodiscard]] gfx_result decode(unsigned reduction, const rect16& window, raster_image_sink& sink) const override;
};
}  // namespace gfx
#endif  // GFX_JPG_IMAGE_HPP

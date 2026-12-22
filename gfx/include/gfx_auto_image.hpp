#ifndef GFX_AUTO_IMAGE_HPP
#define GFX_AUTO_IMAGE_HPP
/// @file gfx_auto_image.hpp
/// A decoder for images of any kind made of pixels. gfx.hpp includes it, but a
/// program that doesn't use it doesn't pay for it: naming png_image_decoder or
/// jpg_image_decoder links that one alone.
#include "gfx_compression.hpp"
#include "gfx_jpg_image.hpp"
#include "gfx_png_image.hpp"
namespace gfx {
/// @brief Reads a PNG or a JPEG: whichever the stream turns out to hold. It links both.
class auto_image_decoder final : public raster_image_decoder {
    stream* m_stream;
    allocator* m_alloc;
    raster_image_decoder* m_decoder;
    image_format m_format;
    // room for either. (A union, not bytes with alignas: MSVC warns about the padding, C4324)
    union either {
        png_image_decoder png;
        jpg_image_decoder jpg;
        either() {}
        ~either() {}  // (neither has anything to destroy)
    } m_either;

   public:
    /// @brief A decoder over a stream that can read and seek.
    /// @param source the stream (it must outlive the decoder)
    /// @param alloc where its memory comes from during a draw
    explicit auto_image_decoder(stream& source, allocator& alloc = default_allocator())
        : m_stream(&source), m_alloc(&alloc), m_decoder(nullptr), m_format(image_format::unknown), m_either() {}
    /// @brief Not copyable.
    auto_image_decoder(const auto_image_decoder&) = delete;
    /// @brief Not copyable.
    /// @return nothing
    auto_image_decoder& operator=(const auto_image_decoder&) = delete;
    /// @brief What kind of image the stream holds.
    /// @return the format, once initialize() has looked (even if it couldn't read it)
    image_format format() const { return m_format; }
    [[nodiscard]] gfx_result initialize() override {
        if (initialized()) return gfx_result::success;
        m_format = detect_image(*m_stream);
        if (m_format == image_format::png) m_decoder = new (helpers::place{&m_either.png}) png_image_decoder(*m_stream, *m_alloc);
        else if (m_format == image_format::jpg) m_decoder = new (helpers::place{&m_either.jpg}) jpg_image_decoder(*m_stream, *m_alloc);
        else return gfx_result::not_supported;
        return m_decoder->initialize();
    }
    bool initialized() const override { return m_decoder != nullptr && m_decoder->initialized(); }
    void deinitialize() override { m_decoder = nullptr; }
    size16 dimensions() const override { return initialized() ? m_decoder->dimensions() : size16(0, 0); }
    image_pixels pixels() const override { return initialized() ? m_decoder->pixels() : image_pixels::gray8; }
    unsigned reductions() const override { return initialized() ? m_decoder->reductions() : 0; }
    uint16_t block_height(unsigned reduction) const override { return initialized() ? m_decoder->block_height(reduction) : uint16_t(0); }
    [[nodiscard]] gfx_result decode(unsigned reduction, const rect16& window, raster_image_sink& sink) const override {
        return initialized() ? m_decoder->decode(reduction, window, sink) : gfx_result::invalid_state;
    }
};
}  // namespace gfx
#endif  // GFX_AUTO_IMAGE_HPP

// Proposal only I'm really not sure about any of this.
// However, here's what i would like (remove these comments as things are done, or they become no longer necessary for guidance)
// Pluggable decoder system.
// Glyph caching system, maybe edge caching too, not sure, but probably not.
// The tricky parts are as follows:
/*
draw::text() and draw::fast_text(). 

Draw fast text is easy because it takes roughly the same stuff as the other fast_ draw routines, (a text_info gives it the text specifics) and uses raster glyphs with draw::fast_icon()
At some point in the pipeline even with fast_text a vector font may use the rasterizer to satisfy a glyph request, but it comes out as an alpha transparency glyph and may be cached.

draw::text() is where it gets tricky, particularly for raster. I *want* gradients, textures, transforms and irregular clip rectangles to work on raster test. Fortunately it shouldn't be too bad since they are alpha maps but it probably will require a specialized subpath

although when doing clips and transformations do not create a whole image first. do a sort of windowed transform and clip over each glyph in turn so you're not eating gobs of memory.


*/
#ifndef GFX_FONT_HPP
#define GFX_FONT_HPP
#include "gfx_bitmap.hpp"
#include "gfx_memory.hpp"
#include "gfx_draw_shapes.hpp"
namespace gfx {
    enum struct font_bit_depth {
        alpha8 = 8,
        alpha4= 4,
        alpha1 = 1,
        default = alpha8
    };
    struct font_glyph_info final {
        size16 dimensions;
        int16_t advance_width;
        spoint16 offset;
        int glyph_index1; // not sure about these types
        int glyph_index2; // not sure about these types
    };
    struct glyph_data {
        size16 dimensions;
        uint8_t* data; // the glyph bitmap data in an alpha transparency map
    };
    // decoders don't typically cache much, relying primarily on streaming to save memory, but typically require stream caps.seek and rely on font glyph caching downstream for performance
    // they may cache certain performance critical LUTs for important stream offsets or other data in memory but they shouldn't be large, and should use an allocator
    class font_decoder {
        // not sure about the types, or if this is exhastive
        virtual math::fixed16_16 baseline(math::fixed16_16 size) const = 0;
        virtual math::fixed16_16 ascent(math::fixed16_16 size) const = 0;
        virtual math::fixed16_16 descent(math::fixed16_16 size) const = 0;
        virtual math::fixed16_16 line_advance(math::fixed16_16 size) const = 0;
        virtual math::fixed16_16 em(math::fixed16_16 size) const = 0;
        virtual bool monospace() const = 0;
        virtual gfx_result initialize() = 0;
        virtual bool initialized() = 0;
        virtual void deinitialize()  = 0;
    };
    // hard implementations probably need allocators
    class raster_font_decoder : public font_decoder {
    public:
        // TODO: if vector_decoder::glyph gets templatized, templatize this and replace the glyph_data with bitmap<alpha_pixel<font_bit_depth>>
        gfx_result glyph(int32_t codepoint, math::fixed16_16 subpixel_x, math::fixed16_16 subpixel_y, math::fixed16_16 font_size, uint8_t rotation = 0,resample_mode interpolation = resample_mode::automatic, font_bit_depth bit_depth = font_bit_depth::default, glyph_data* out_glyph_data);
    };
    class vector_font_decoder : public font_decoder {
    public:
        // TODO: i'd prefer this method not be templatized but if it must be, so be it. if you do templatize it templatize matrix as well. I'm considering allowing for a uint8_t rotation (like TFT_eSPI) in lieu of a transform for fast paths
        // TODO: I'd also prefer that glyphs come directly from the file as some kind of streaming edge source if it's realistic such that it doesn't need an intermediary buffer to read edges out of the file
        gfx_result glyph(int32_t codepoint, math::fixed16_16 subpixel_x, math::fixed16_16 subpixel_y, math::fixed16_16 font_size, matrix transform = matrix::identity, void* out_edge_source); // not sure about the out_edges type 
        // TODO: i think vector font decoders should be able to produce raster glyphs basically because draw::fast_text should still be able to use vector fonts. internally (perhaps the default implementation) will use draw::rasterize or the internal equiv to produce a glyph
        gfx_result glyph(int32_t codepoint, math::fixed16_16 subpixel_x, math::fixed16_16 subpixel_y, math::fixed16_16 font_size, uint8_t rotation = 0, font_bit_depth bit_depth = font_bit_depth::default, glyph_data* out_glyph_data);
        // TODO: alternate, from font_decoder base:
        // TODO: if you wind up making this method part of the font_decoder, that's fine, but ignore interpolation parameter for these since we can rasterize it at the specified size directly
        // gfx_result glyph(int32_t codepoint, math::fixed16_16 subpixel_x, math::fixed16_16 subpixel_y, math::fixed16_16 font_size, uint8_t rotation = 0,resample_mode interpolation = resample_mode::automatic, font_bit_depth bit_depth = font_bit_depth::default, glyph_data* out_glyph_data);
    };
    // TODO: for raster encoders, need a win31_decoder and a vlw_decoder (see gfx 2) 
    // TODO: for vector decoders: need a TTF/OTF decoder (can use stb_truetype as a guide - should stream like gfx2), and potentially a woff2_decoder if it's releastic (for SVG support primarily)
    class font;
    // we need hashtables anyway and i'm not sure i like the htcw_data dependency. replace it maybe with something internal that uses 
    // proposal only: adjust this as necessary
    // keyed on codepoint, font, rotation, bit_depth and glypth size (line_height or whatever, but the dimension used (height/width) depends on rotation&1)
    // might use different buckets for font/rotation/bit_depth/font_size such that we're not duplicating data in the entries
    // rotation is the same as TFT_eSPI screen rotation. data is prerotated, sized, etc.
    struct font_glyph_cache_entry {
        int accessed;
        glyph_data data;
    } ;
    
    class font_glyph_cache { // LRU cache, with eviction and settable maximums (maximum memory and or maximum glyphs like gfx v2. if the allocator runs out of memory start evicting/recycling)
        using cache_entry_type = font_glyph_cache_entry;
        allocator& m_allocator;
    public:
        // font_glyph_cache(void*(allocator)(size_t)=::malloc, void*(reallocator)(void*,size_t)=::realloc, void(deallocator)(void*)=::free);
        // font_glyph_cache(font_glyph_cache&& rhs);
        // virtual ~font_glyph_cache();
        // font_glyph_cache& operator=(font_glyph_cache&& rhs);
        // size_t max_memory_size() const;
        // void max_memory_size(size_t value);
        // size_t memory_size() const;
        // size_t max_entries() const;
        // void max_entries(size_t value);
        // size_t entries() const;
        // the two following methods need to be adjusted to take a font glyph key which is a combination of the keyed items enumerated above in this file
        // gfx_result add(int32_t codepoint, size16 dimensions, const uint8_t* data);
        // gfx_result find(int32_t codepoint, size16* out_dimensions, uint8_t ** out_bitmap);
        // void clear();
        // // Makes sure the entries belong to the given font at its current size
        // // (font::cache_stamp()); if not, the cache is cleared and rebound. rotation too
        // // font::draw() and font::measure() call this, so a cache can be
        // // shared between fonts or kept across a size change.
        // i'm not sure we need a public font::measure anymore, with the text_layout system being what it is
        // void validate(const void* font, uint32_t stamp);
        // gfx_result initialize();
        // bool initialized() const;
        // void deinitialize();
    };
        
    class font {
        // not sure about the types
        virtual int16_t baseline() const = 0;
        virtual int16_t ascent() const = 0;
        virtual int16_t descent() const = 0;
        virtual int16_t line_advance() const = 0;
        virtual bool monospace() const = 0;
        // not sure how to make this in a thread safe matter
        virtual uint16_t cache_id();
    };
    class raster_font : public font {

    };
    class vector_font : public font {

    };
}

#endif // GFX_FONT_HPP

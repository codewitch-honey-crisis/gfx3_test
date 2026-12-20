// Proposal, not final
#ifndef GFX_TEXT_HPP
#define GFX_TEXT_HPP
#include "gfx_core.hpp"
#include "gfx_math.hpp"
#include "gfx_positioning.hpp"
namespace gfx {
    // TODO: I am using TFT_eSPI's convention for rotation (0-7) for font glyph rotation. it may need to be an enum struct but i can't think of any good names for the members of text_rotation
    using margins16 = rect16;
    using smargins16 = srect16;
    enum struct text_justify {
        top_left,
        top_center,
        top_right,
        center_left,
        center,
        center_right,
        bottom_left,
        bottom_center,
        bottom_right
    };
    class font;
    /// @brief Describes some text for draw::text and similar functions that need text and font information as a unit
    struct text_info final {
        text_handle text;
        size_t text_byte_count; // might need to be codepoint count? but i think it's byte count, because it was before in gfx2
        math::fixed24_8 font_size; // negative numbers are invalid
        // a font_size of zero is valid, indicates no size, and is typically used for auto sizing wherein it fits the entire text within the margins provided
        // when doing so overflow should be clipped, and justified as indicatedsize_t text_byte_count;
        const font* text_font;
        const text_encoder* encoding;
        inline text_info() : text_font(nullptr) {
            text = nullptr;
            text_byte_count = 0;
            //layout  = text_layout::default;
            encoding = &text_encoding::utf8;
        }
        // the following methods could potentially be moved to a .cpp
        inline text_info(const text_handle text, size_t text_byte_count, const ::gfx::font& font, const text_encoder& encoding = text_encoding::utf8) {
            this->text = text;
            this->text_byte_count = text_byte_count;
            this->text_font = &font;
            this->encoding = &encoding;
        }
        inline text_info(const char* text, const ::gfx::font& font, const text_layout& layout, const text_encoder& encoding = text_encoding::utf8 ) {
            this->text = (text_handle)text;
            this->text_byte_count = encoding.byte_length(text);
            this->text_font = &font;
            this->encoding = &encoding;
        }
        inline void set_text(const char* txt) {
            this->text = (text_handle)txt;
            if(txt!=nullptr && encoding!=nullptr) {
                this->text_byte_count=this->encoding->byte_length(txt);
            } else {
                this->text_byte_count = 0;
            }
        }
        // make similar methods for setting the font size (in pixels 24.8 but overload here for whole numbers - common, and floats unless no floating point is indicated)
        // set_font_size();
        
        
    };
    /// @brief Used by the layout so codepoints or codepoint pairs don't have to be looked up again while measureing. each entry is dependent on font and font size, as well as up to two codepoints.
    class text_layout_cache {

    };
    /// @brief Provides facilities for laying out text
    class text_layout {
         text_layout_cache& m_cache;
    public:
        virtual uint16_t tab_stops() const = 0; // not sure about this, also if you want to support things like form feed, backspace and page feed etc be my guest
         /// @brief Advances the cursor to the next position
         /// @param info The information about the text and the font
         /// @param bounds The bounding box of layout on the draw destination
         /// @param position The position in bytes within the text (codepoints is cleaner but i think slower)
         /// @param in_out_x The position of the x coord, in = current, out = next = supports subpixels
         /// @param in_out_y The position of the y coord, in = current, out = next = supports subpixels
         /// @return true if there's more room to advance, otherwise false // TODO: return might be true if advanced, otherwise false (subtle difference)
         virtual bool advance(const text_info* info, const srect16& bounds, unsigned int position, math::fixed24_8* in_out_x, math::fixed24_8* in_out_y) = 0;
         // look at gfx2's text layouting for an example. i think it's in gfx_font. it doesn't do justification or anything tho
    };
    // TODO: word wrap might be better off as a separate text_layout derivative?
    /// @brief Standard LTR text layout
    class default_text_layout : public text_layout {
         smargins16 m_margins;
         // margins should be evident
         bool m_word_wrap;
         // word wrap does basic word wrapping on whitespace (excepting non-breaking whitespace). this may require lookahead or a pass during justification or something
         text_justify m_justify;
         // fpr justification each line must be centered properly (unlike how LVGL does it, more like how MS Word does it)
         // it might be worth memoizing the first N characters (limited by stack) when justification is centered so you don't have to go back and measure each again after centering the entire line
    };
        
}
#endif // GFX_TEXT_HPP
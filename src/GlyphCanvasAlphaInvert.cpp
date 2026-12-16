// Glyph canvas alpha inversion for the BGRA32, RGB555A1 and RGBA4444 pixel
// formats. Pixels whose new alpha is zero lose their color. The fourth
// argument is unused; its meaning is unknown.
#include "TextProtocol.hpp"
#include "AflDIB.hpp"
#include <cstdint>
namespace th20 {
struct GlyphPixel4444 { std::uint16_t rgb:12;std::uint16_t alpha:4; };
struct GlyphPixel1555 { std::uint16_t blue:5;std::uint16_t green:5;std::uint16_t red:5;std::uint16_t alpha:1; };
struct BGRA32GlyphPixel { std::uint8_t b,g,r,a; };
#if defined(_M_IX86)
static_assert(sizeof(GlyphPixel1555)==2);
static_assert(sizeof(GlyphPixel4444)==2);
static_assert(sizeof(BGRA32GlyphPixel)==4);
#endif
bool AflDIB::invert_alpha(
    std::int32_t rows,std::int32_t start,
    std::int32_t span,std::int32_t unknown_flag) {
    const std::int32_t count=pixel_stride()*rows;
    auto* pixels=bitmap_pixels();
    switch(format) {
      case glyph_format::a8r8g8b8: {
        for (std::int32_t y=0;y<rows;++y) {
            auto* row=reinterpret_cast<std::uint32_t*>(pixels) + canvas_width()*y;
            row += start;
            for(std::int32_t x=0;x<span;++x,++row) {
                reinterpret_cast<BGRA32GlyphPixel*>(row)->a ^= 0xff;
            }
        }
        break;
      }
      case glyph_format::a1r5g5b5: {
        auto* words=reinterpret_cast<std::uint16_t*>(pixels);
        for (std::int32_t i=0;i<count;i+=2,++words) {
            reinterpret_cast<GlyphPixel1555*>(words)->alpha ^= 1;
            if (reinterpret_cast<GlyphPixel1555*>(words)->alpha != 0) {
                // Keep the color when the new alpha bit is set.
            } else {
                // Alpha is now off: clear the red, green and blue fields.
                reinterpret_cast<GlyphPixel1555*>(words)->red=0;
                reinterpret_cast<GlyphPixel1555*>(words)->green=0;
                reinterpret_cast<GlyphPixel1555*>(words)->blue=0;
            }
        }
        break;
      }
      case glyph_format::a4r4g4b4: {
        auto* row=reinterpret_cast<std::uint16_t*>(pixels);
        for (std::int32_t y=0;y<rows;++y) {
            row=reinterpret_cast<std::uint16_t*>(pixels)+canvas_width()*y;
            row += start;
            for (std::int32_t x=0;x<span;++x,++row) {
                reinterpret_cast<GlyphPixel4444*>(row)->alpha ^= 0xf;
            }
        }
        break;
      }
      default: return false;
    }
    return true;
}
}

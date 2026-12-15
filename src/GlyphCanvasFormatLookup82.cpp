// Complete original 82B native glyph pixel-format table selection.
// Iterate the 24-byte descriptors until their signed -1 sentinel or the
// requested format matches, then return null only when querying -1 itself.
#include "NativeGlyphCanvasStorage.hpp"
#include "NativeGlyphPixelFormat.hpp"
namespace th20 {
// Actual physical descriptor table starts at PE VA 0x005AE078. The PE owns
// the contents, this translation unit only declares the borrowed data.
extern const NativeGlyphPixelFormat glyph_pixel_formats[];
const NativeGlyphPixelFormat* AflDIB::find_pixel_format(
    std::int32_t format) {
    std::int32_t index=0;
    for (; glyph_pixel_formats[index].code!=-1 &&
           glyph_pixel_formats[index].code!=format; ++index) {}
    if (format==-1) return nullptr;
    return &glyph_pixel_formats[index];
}
}

// Glyph pixel-format lookup: scans the 24-byte descriptors until the -1
// sentinel or a match. Only a query for -1 itself returns null.
#include "AflDIB.hpp"
#include "GlyphPixelFormat.hpp"
namespace th20 {
// Descriptor table at 0x005AE078.
extern const GlyphPixelFormat glyph_pixel_formats[];
const GlyphPixelFormat* AflDIB::find_pixel_format(
    std::int32_t format) {
    std::int32_t index=0;
    for (; glyph_pixel_formats[index].code!=-1 &&
           glyph_pixel_formats[index].code!=format; ++index) {}
    if (format==-1) return nullptr;
    return &glyph_pixel_formats[index];
}
}

#pragma once
#include <cstdint>
namespace th20 {
// Glyph pixel-format table entry. The table ends with code -1; the bit depth
// and channel masks feed the GDI bitmap creation.
struct GlyphPixelFormat {
    std::int32_t code;
    std::uint32_t bits_per_pixel, alpha_mask, red_mask, green_mask, blue_mask;
};
static_assert(sizeof(GlyphPixelFormat)==0x18);
}

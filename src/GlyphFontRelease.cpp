// Glyph font release (0x004155B0): deletes the 22 HFONT handles held in
// the static std::array.
#include "GlyphFontResources.hpp"
namespace th20 {
void release_glyph_fonts() {
    for (auto& handle : glyph_fonts) {
        DeleteObject(handle);
    }
}
}

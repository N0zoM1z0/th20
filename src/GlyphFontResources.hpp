#pragma once
#include <windows.h>
#include <array>
namespace th20 {
// The 22 glyph fonts (0x005B66F0, 0x58 bytes).
extern std::array<HFONT,22> glyph_fonts;
void initialize_glyph_fonts();
void release_glyph_fonts();
}

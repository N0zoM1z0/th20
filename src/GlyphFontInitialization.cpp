#include "NativeGlyphFontResources.hpp"
#include "FontDetection.hpp"
#include <cstring>
#include <cwchar>

namespace th20 {

std::uint8_t meiryo_available;
std::uint8_t yu_gothic_available;
std::uint8_t yu_mincho_available;
std::array<HFONT, 22> native_glyph_fonts_5b66f0;
std::uint8_t* current_font_probe;

void initialize_glyph_fonts() {
    HDC dc = GetDC(nullptr);
    LOGFONTW font;
    std::memset(&font, 0, sizeof(font));
    const wchar_t* faces[2];
    current_font_probe = &meiryo_available;
    wcscpy_s(font.lfFaceName, LF_FACESIZE, L"\u30e1\u30a4\u30ea\u30aa");
    EnumFontFamiliesExW(dc, &font, mark_font_available, 0, 0);
    current_font_probe = &yu_mincho_available;
    wcscpy_s(font.lfFaceName, LF_FACESIZE, L"\u6e38\u660e\u671d");
    EnumFontFamiliesExW(dc, &font, mark_font_available, 0, 0);

    if (yu_gothic_available) {
        faces[0] = L"\u6e38\u30b4\u30b7\u30c3\u30af";
        native_glyph_fonts_5b66f0[0] = CreateFontW(24, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[1] = CreateFontW(30, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[2] = CreateFontW(36, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[3] = CreateFontW(42, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[4] = CreateFontW(48, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[5] = CreateFontW(54, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[6] = CreateFontW(60, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[7] = CreateFontW(66, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[8] = CreateFontW(72, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[9] = CreateFontW(90, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[10] = CreateFontW(96, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[11] = CreateFontW(48, 0, 0, 0, 600, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
    } else if (meiryo_available) {
        faces[0] = L"\u30e1\u30a4\u30ea\u30aa";
        native_glyph_fonts_5b66f0[2] = CreateFontW(36, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[3] = CreateFontW(42, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[4] = CreateFontW(48, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[5] = CreateFontW(54, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[6] = CreateFontW(60, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[7] = CreateFontW(66, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[8] = CreateFontW(72, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[9] = CreateFontW(90, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[10] = CreateFontW(96, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[11] = CreateFontW(48, 0, 0, 0, 600, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
    } else {
        faces[0] = L"\uff2d\uff33 \u30b4\u30b7\u30c3\u30af";
        native_glyph_fonts_5b66f0[2] = CreateFontW(24, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[3] = CreateFontW(28, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[4] = CreateFontW(32, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[5] = CreateFontW(36, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[6] = CreateFontW(40, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[7] = CreateFontW(44, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[8] = CreateFontW(48, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[9] = CreateFontW(60, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[10] = CreateFontW(64, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
        native_glyph_fonts_5b66f0[11] = CreateFontW(32, 0, 0, 0, 600, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
    }
    if (yu_mincho_available)
        faces[1] = L"Yu Mincho";
    else
        faces[1] = L"\uff2d\uff33 \u660e\u671d";
    ReleaseDC(nullptr, dc);
    native_glyph_fonts_5b66f0[13] = CreateFontW(32, 0, 0, 0, 700, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[1]);
    native_glyph_fonts_5b66f0[14] = CreateFontW(40, 0, 0, 0, 700, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[1]);
    native_glyph_fonts_5b66f0[15] = CreateFontW(48, 0, 0, 0, 700, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[1]);
    native_glyph_fonts_5b66f0[16] = CreateFontW(60, 0, 0, 0, 700, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[1]);
    native_glyph_fonts_5b66f0[17] = CreateFontW(64, 0, 0, 0, 700, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[1]);
    native_glyph_fonts_5b66f0[20] = CreateFontW(15, 0, 0, 0, 700, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[1]);
    native_glyph_fonts_5b66f0[21] = CreateFontW(15, 0, 0, 0, 700, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[1]);
    native_glyph_fonts_5b66f0[18] = CreateFontW(15, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
    native_glyph_fonts_5b66f0[19] = CreateFontW(15, 0, 0, 0, 400, 0, 0, 0, SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_ROMAN, faces[0]);
}

} // namespace th20

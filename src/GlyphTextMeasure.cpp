// GDI text extent measurement (0x004156E0): converts CP932 text, selects the
// font into the window DC and returns the padded SIZE.
#include "TextJob.hpp"
#include "GlyphFontResources.hpp"
#include "WindowState.hpp"
#include <windows.h>
#include <cstdint>
#include <cstring>
#include <cwchar>
namespace th20 {
JapaneseStrInf::Extent __cdecl measure_glyph_text(const char* encoded,
                                                  std::int32_t font) {
    HFONT selected_font=glyph_fonts[font];
    wchar_t unicode[257];
    std::memset(unicode,0,0x202);
    MultiByteToWideChar(932,0,encoded,-1,unicode,0x100);
    HDC dc=GetDC(window_state.window_handle());
    HGDIOBJ previous=SelectObject(dc,selected_font);
    std::uint32_t length=static_cast<std::uint32_t>(std::wcslen(unicode));
    SIZE extent;
    GetTextExtentPoint32W(dc,unicode,length,&extent);
    extent.cx+=4;
    extent.cy+=4;
    SelectObject(dc,previous);
    // The two 32-bit SIZE fields are returned in EDX:EAX.
    return *reinterpret_cast<const JapaneseStrInf::Extent*>(&extent);
}
}

#pragma once
#include "TextTypes.hpp"
#include <cstdint>
#include <functional>
namespace th20 {
// Renders text with GDI and queues its texture upload. Returns the text
// extent in EDX:EAX. text_color_word is the GDI text color, outline_color
// the glyph outline color; the render job sets *completion_flag when done.
TextExtent __cdecl render_gdi_text(
    const TextRect* transform, std::int32_t horizontal_offset,
    std::int32_t text_color_word, std::uint32_t outline_color, const char* formatted,
    IDirect3DBaseTexture9* texture, std::int32_t font, std::int32_t align,
    std::int32_t is_special, std::uint8_t* completion_flag,
    std::function<void()> callback);
}

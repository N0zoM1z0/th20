// Text submission: renders through the GDI text core, with or without color
// depending on bit 10. The callback is passed by value.
#include "TextTypes.hpp"
#include "SprtCtrlInf.hpp"
#include "GlyphTextCore.hpp"
#include <cstdint>
#include <functional>
namespace th20 {
// The core returns its two-word extent in EDX:EAX; this function returns it
// through a caller-provided result object.
#if defined(_M_IX86)
static_assert(sizeof(TextExtent) == sizeof(std::uint64_t));
#endif
TextExtent SprtCtrlInf::submit_text(
    IDirect3DBaseTexture9* texture, SprtDataInf* sprite,
    std::int32_t horizontal_offset, std::int32_t layer,
    std::uint32_t color, const char* formatted,
    std::int32_t outline_disabled, std::int32_t font,
    std::int32_t align, const TextRect* transform,
    std::int32_t mode, std::function<void()> callback)
{
    if (outline_disabled == 0) {
        return render_gdi_text(
            transform, horizontal_offset, layer, color, formatted,
            texture, font, align, 1, reinterpret_cast<std::uint8_t*>(mode), callback);
    } else {
        return render_gdi_text(
            transform, horizontal_offset, layer, 0, formatted,
            texture, font, align, 0, reinterpret_cast<std::uint8_t*>(mode), callback);
    }
}

} // namespace th20

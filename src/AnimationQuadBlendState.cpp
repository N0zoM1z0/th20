// Quad renderer texture-stage state machine (0x00446690). Mode changes flush
// queued draws, then set the stage states through SetTextureStageState
// (vtable +0x10C).
#include "AnimationProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "Graphics.hpp"
#include <cstdint>

namespace th20 {
void SprtCtrlInf::select_render_color_mode(std::uint8_t mode) {
    // The mode byte is compared directly through this; a reference local
    // would add stack traffic.
    if (mode != *reinterpret_cast<std::uint8_t*>(this)) {
        flush_draws();
        switch (mode) {
        // Modes 0..3 dispatch through a four-entry jump table; the default
        // shares mode zero's code.
        case anm_texture_combine_mode::modulate:
        default:
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, 2);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG2, 0);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, 2);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG2, 0);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, 4);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, 4);
            break;
        case anm_texture_combine_mode::modulate_texture_factor:
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, 2);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG2, 3);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, 2);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG2, 3);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, 4);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, 4);
            break;
        case anm_texture_combine_mode::diffuse_only:
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, 0);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG2, 0);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, 0);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG2, 0);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, 2);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, 2);
            break;
        case anm_texture_combine_mode::modulate_color_diffuse_alpha:
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, 2);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG2, 0);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, 2);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG2, 0);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, 3);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, 4);
            break;
        }
        *reinterpret_cast<std::uint8_t*>(this) = mode;
    }
}
} // namespace th20

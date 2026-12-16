// Quad renderer texture-stage state machine (0x00446690). Mode changes flush
// queued draws, then set the stage states through SetTextureStageState
// (IDirect3DDevice9 vtable slot +0x10C).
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
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            break;
        case anm_texture_combine_mode::modulate_texture_factor:
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            break;
        case anm_texture_combine_mode::diffuse_only:
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            break;
        case anm_texture_combine_mode::modulate_color_diffuse_alpha:
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
            process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            break;
        }
        *reinterpret_cast<std::uint8_t*>(this) = mode;
    }
}
} // namespace th20

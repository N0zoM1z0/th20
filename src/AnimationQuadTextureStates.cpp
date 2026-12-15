// Renderer texture-state update (0x00445BC0).
#include "AnimationProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "Graphics.hpp"
#include "GraphicsApi.hpp"
#include <cstdint>

namespace th20 {
#define D3D_SET_RENDER(state, value) (process_graphics.get_device()->SetRenderState( \
    static_cast<D3DRENDERSTATETYPE>(state), value))
#define D3D_SET_SAMPLER(state, value) (process_graphics.get_device()->SetSamplerState( \
    0, static_cast<D3DSAMPLERSTATETYPE>(state), value))

void SprtCtrlInf::bind_native_texture_state(SprtInf* animation) {
    // Each cached render state is set again only when the animation's own
    // setting differs; a change first flushes the queued quads.
    if (blend_mode_cache != animation->base.flags.modes.blend_mode) {
        flush_draws();
        blend_mode_cache = animation->base.flags.modes.blend_mode;
        D3D_SET_RENDER(0x0F, 1);
        D3D_SET_RENDER(0xCE, 1);
        D3D_SET_RENDER(0xCF, 2);
        D3D_SET_RENDER(0xD0, 1);
        D3D_SET_RENDER(0xD1, 1);
        switch (blend_mode_cache) {
        case anm_blend_mode::normal:
        default:
            D3D_SET_RENDER(0x13, 5);
            D3D_SET_RENDER(0x14, 6);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case anm_blend_mode::additive:
            D3D_SET_RENDER(0x13, 5);
            D3D_SET_RENDER(0x14, 2);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case anm_blend_mode::subtractive:
            D3D_SET_RENDER(0x13, 5);
            D3D_SET_RENDER(0x14, 2);
            D3D_SET_RENDER(0xAB, 3);
            break;
        case anm_blend_mode::replace:
            D3D_SET_RENDER(0xF, 0);
            D3D_SET_RENDER(0x13, 2);
            D3D_SET_RENDER(0x14, 1);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case anm_blend_mode::screen:
            D3D_SET_RENDER(0x13, 10);
            D3D_SET_RENDER(0x14, 4);
            D3D_SET_RENDER(0xAB, 1);
            break;
        // Case 6 comes before case 5 to keep the original code order of the
        // case bodies.
        case anm_blend_mode::inverse_source:
            D3D_SET_RENDER(0x13, 4);
            D3D_SET_RENDER(0x14, 6);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case anm_blend_mode::multiply:
            D3D_SET_RENDER(0x13, 9);
            D3D_SET_RENDER(0x14, 1);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case anm_blend_mode::destination_alpha:
            D3D_SET_RENDER(0x13, 7);
            D3D_SET_RENDER(0x14, 8);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case anm_blend_mode::darken_min:
            D3D_SET_RENDER(0x13, 5);
            D3D_SET_RENDER(0x14, 2);
            D3D_SET_RENDER(0xAB, 4);
            break;
        case anm_blend_mode::lighten_max:
            D3D_SET_RENDER(0x13, 5);
            D3D_SET_RENDER(0x14, 2);
            D3D_SET_RENDER(0xAB, 5);
            break;
        }
    }
    // Sampler MAG/MIN (5/6) state cache, from SprtInf+0x4A0 bits 2-3.
    if (filter_mode_cache != animation->base.flags.render_bits.filter_mode) {
        flush_draws();
        filter_mode_cache = animation->base.flags.render_bits.filter_mode;
        if (filter_mode_cache == 0) {
            D3D_SET_SAMPLER(5, 2);
            D3D_SET_SAMPLER(6, 2);
        } else {
            D3D_SET_SAMPLER(5, 1);
            D3D_SET_SAMPLER(6, 1);
        }
    }
    // Sampler state 1 from +0x4A2 bits 0..1.
    if (address_u_cache != animation->base.flags.orientation_bits.address_mode_u) {
        flush_draws();
        address_u_cache = animation->base.flags.orientation_bits.address_mode_u;
        switch (address_u_cache) {
        case anm_texture_address_mode::wrap:
            D3D_SET_SAMPLER(1, 1);
            break;
        case anm_texture_address_mode::clamp:
            D3D_SET_SAMPLER(1, 3);
            break;
        case anm_texture_address_mode::mirror:
            D3D_SET_SAMPLER(1, 2);
            break;
        default: break;
        }
    }
    // Sampler state 2 from +0x4A1 bits 5..6.
    if (address_v_cache != animation->base.flags.script_bits.address_mode_v) {
        flush_draws();
        address_v_cache = animation->base.flags.script_bits.address_mode_v;
        switch (address_v_cache) {
        case anm_texture_address_mode::wrap:
            D3D_SET_SAMPLER(2, 1);
            break;
        case anm_texture_address_mode::clamp:
            D3D_SET_SAMPLER(2, 3);
            break;
        case anm_texture_address_mode::mirror:
            D3D_SET_SAMPLER(2, 2);
            break;
        default: break;
        }
    }
    ++texture_state_bind_count;
}
#undef D3D_SET_RENDER
#undef D3D_SET_SAMPLER
} // namespace th20

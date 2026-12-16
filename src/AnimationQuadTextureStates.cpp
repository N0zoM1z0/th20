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
        D3D_SET_RENDER(D3DRS_ALPHATESTENABLE, TRUE);
        D3D_SET_RENDER(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
        D3D_SET_RENDER(D3DRS_SRCBLENDALPHA, D3DBLEND_ONE);
        D3D_SET_RENDER(D3DRS_DESTBLENDALPHA, D3DBLEND_ZERO);
        D3D_SET_RENDER(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
        switch (blend_mode_cache) {
        case anm_blend_mode::normal:
        default:
            D3D_SET_RENDER(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            D3D_SET_RENDER(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            D3D_SET_RENDER(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case anm_blend_mode::additive:
            D3D_SET_RENDER(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            D3D_SET_RENDER(D3DRS_DESTBLEND, D3DBLEND_ONE);
            D3D_SET_RENDER(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case anm_blend_mode::subtractive:
            D3D_SET_RENDER(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            D3D_SET_RENDER(D3DRS_DESTBLEND, D3DBLEND_ONE);
            D3D_SET_RENDER(D3DRS_BLENDOP, D3DBLENDOP_REVSUBTRACT);
            break;
        case anm_blend_mode::replace:
            D3D_SET_RENDER(D3DRS_ALPHATESTENABLE, FALSE);
            D3D_SET_RENDER(D3DRS_SRCBLEND, D3DBLEND_ONE);
            D3D_SET_RENDER(D3DRS_DESTBLEND, D3DBLEND_ZERO);
            D3D_SET_RENDER(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case anm_blend_mode::screen:
            D3D_SET_RENDER(D3DRS_SRCBLEND, D3DBLEND_INVDESTCOLOR);
            D3D_SET_RENDER(D3DRS_DESTBLEND, D3DBLEND_INVSRCCOLOR);
            D3D_SET_RENDER(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        // Case 6 comes before case 5 to keep the original code order of the
        // case bodies.
        case anm_blend_mode::inverse_source:
            D3D_SET_RENDER(D3DRS_SRCBLEND, D3DBLEND_INVSRCCOLOR);
            D3D_SET_RENDER(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            D3D_SET_RENDER(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case anm_blend_mode::multiply:
            D3D_SET_RENDER(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            D3D_SET_RENDER(D3DRS_DESTBLEND, D3DBLEND_ZERO);
            D3D_SET_RENDER(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case anm_blend_mode::destination_alpha:
            D3D_SET_RENDER(D3DRS_SRCBLEND, D3DBLEND_DESTALPHA);
            D3D_SET_RENDER(D3DRS_DESTBLEND, D3DBLEND_INVDESTALPHA);
            D3D_SET_RENDER(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case anm_blend_mode::darken_min:
            D3D_SET_RENDER(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            D3D_SET_RENDER(D3DRS_DESTBLEND, D3DBLEND_ONE);
            D3D_SET_RENDER(D3DRS_BLENDOP, D3DBLENDOP_MIN);
            break;
        case anm_blend_mode::lighten_max:
            D3D_SET_RENDER(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            D3D_SET_RENDER(D3DRS_DESTBLEND, D3DBLEND_ONE);
            D3D_SET_RENDER(D3DRS_BLENDOP, D3DBLENDOP_MAX);
            break;
        }
    }
    // Sampler MAG/MIN (5/6) state cache, from render_bits.filter_mode.
    if (filter_mode_cache != animation->base.flags.render_bits.filter_mode) {
        flush_draws();
        filter_mode_cache = animation->base.flags.render_bits.filter_mode;
        if (filter_mode_cache == 0) {
            D3D_SET_SAMPLER(D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
            D3D_SET_SAMPLER(D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        } else {
            D3D_SET_SAMPLER(D3DSAMP_MAGFILTER, D3DTEXF_POINT);
            D3D_SET_SAMPLER(D3DSAMP_MINFILTER, D3DTEXF_POINT);
        }
    }
    // Sampler state 1 from orientation_bits.address_mode_u.
    if (address_u_cache != animation->base.flags.orientation_bits.address_mode_u) {
        flush_draws();
        address_u_cache = animation->base.flags.orientation_bits.address_mode_u;
        switch (address_u_cache) {
        case anm_texture_address_mode::wrap:
            D3D_SET_SAMPLER(D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
            break;
        case anm_texture_address_mode::clamp:
            D3D_SET_SAMPLER(D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
            break;
        case anm_texture_address_mode::mirror:
            D3D_SET_SAMPLER(D3DSAMP_ADDRESSU, D3DTADDRESS_MIRROR);
            break;
        default: break;
        }
    }
    // Sampler state 2 from script_bits.address_mode_v.
    if (address_v_cache != animation->base.flags.script_bits.address_mode_v) {
        flush_draws();
        address_v_cache = animation->base.flags.script_bits.address_mode_v;
        switch (address_v_cache) {
        case anm_texture_address_mode::wrap:
            D3D_SET_SAMPLER(D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
            break;
        case anm_texture_address_mode::clamp:
            D3D_SET_SAMPLER(D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
            break;
        case anm_texture_address_mode::mirror:
            D3D_SET_SAMPLER(D3DSAMP_ADDRESSV, D3DTADDRESS_MIRROR);
            break;
        default: break;
        }
    }
    ++texture_state_bind_count;
}
#undef D3D_SET_RENDER
#undef D3D_SET_SAMPLER
} // namespace th20

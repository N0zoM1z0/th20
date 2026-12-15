// Complete original 2,725-byte /699-instruction native game texture-state
// boss at 0x00445BC0, reproduced with 50 real E8 call roles and 57 genuine
// original PE HIGHLOW fields. Canonical comparison MUST include the complete
// 2,768-byte COFF contribution: executable body, 3-byte alignment and ten
// original 32-bit after-RET mode table pointers. The parent 3,159-byte quad
// submit is also WHOLE STRICT EXACT; only the separate 5,993-byte
// SprtInf Draw dispatcher remains NONEXACT. Keep independent coverage.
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
        case 0:
        default:
            D3D_SET_RENDER(0x13, 5);
            D3D_SET_RENDER(0x14, 6);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case 1:
            D3D_SET_RENDER(0x13, 5);
            D3D_SET_RENDER(0x14, 2);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case 2:
            D3D_SET_RENDER(0x13, 5);
            D3D_SET_RENDER(0x14, 2);
            D3D_SET_RENDER(0xAB, 3);
            break;
        case 3:
            D3D_SET_RENDER(0xF, 0);
            D3D_SET_RENDER(0x13, 2);
            D3D_SET_RENDER(0x14, 1);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case 4:
            D3D_SET_RENDER(0x13, 10);
            D3D_SET_RENDER(0x14, 4);
            D3D_SET_RENDER(0xAB, 1);
            break;
        // The real native case 6 body precedes case 5 in .text. Preserve
        // this non-numerical source ordering to retain all four original
        // DWORD immediate bytes and the genuine 10-pointer jump targets.
        case 6:
            D3D_SET_RENDER(0x13, 4);
            D3D_SET_RENDER(0x14, 6);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case 5:
            D3D_SET_RENDER(0x13, 9);
            D3D_SET_RENDER(0x14, 1);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case 7:
            D3D_SET_RENDER(0x13, 7);
            D3D_SET_RENDER(0x14, 8);
            D3D_SET_RENDER(0xAB, 1);
            break;
        case 8:
            D3D_SET_RENDER(0x13, 5);
            D3D_SET_RENDER(0x14, 2);
            D3D_SET_RENDER(0xAB, 4);
            break;
        case 9:
            D3D_SET_RENDER(0x13, 5);
            D3D_SET_RENDER(0x14, 2);
            D3D_SET_RENDER(0xAB, 5);
            break;
        }
    }
    // Real sampler MAG/MIN (5/6) state cache uses SprtInf+0x4A0 bits2-3.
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
    // Original +0x4A2 bit 0..1 sampler state 1.
    if (address_u_cache != animation->base.flags.orientation_bits.address_mode_u) {
        flush_draws();
        address_u_cache = animation->base.flags.orientation_bits.address_mode_u;
        switch (address_u_cache) {
        case 0:
            D3D_SET_SAMPLER(1, 1);
            break;
        case 1:
            D3D_SET_SAMPLER(1, 3);
            break;
        case 2:
            D3D_SET_SAMPLER(1, 2);
            break;
        default: break;
        }
    }
    // Original +0x4A1 bits 5..6 sampler state 2.
    if (address_v_cache != animation->base.flags.script_bits.address_mode_v) {
        flush_draws();
        address_v_cache = animation->base.flags.script_bits.address_mode_v;
        switch (address_v_cache) {
        case 0:
            D3D_SET_SAMPLER(2, 1);
            break;
        case 1:
            D3D_SET_SAMPLER(2, 3);
            break;
        case 2:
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

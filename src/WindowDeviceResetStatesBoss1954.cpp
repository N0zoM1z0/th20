// Native 1954-byte D3D9 reset-state initialization: 24 render states,
// eight texture-stage states, six sampler states and five renderer hooks.
// The original scoped fog-density value and reused fog-distance value
// preserve the actual float bit representation and compiler stack lifetime.
#include "Graphics.hpp"
#include "NativeAnimationResetHooksView.hpp"
#include <cstdint>
#include <d3d9.h>
namespace th20 {
void __cdecl window_frame_initialize_41a2c0() {
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x7),1);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x89),0);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x16),1);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x1B),1);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0xCE),1);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x9),2);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x13),5);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x14),6);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x17),8);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0xAB),1);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0xCF),2);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0xD0),1);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0xD1),1);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0xF),1);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x18),1);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x19),7);
    process_graphics.get_device()->SetRenderState(D3DRS_FOGENABLE,1);
    {
        float fog_density = 1.0f;
        process_graphics.get_device()->SetRenderState(D3DRS_FOGDENSITY,*reinterpret_cast<DWORD*>(&fog_density));
    }
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x23),0);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x8C),3);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x22),0xFFA0A0A0);
    float fog_distance = 1000.0f;
    process_graphics.get_device()->SetRenderState(D3DRS_FOGSTART,*reinterpret_cast<DWORD*>(&fog_distance));
    fog_distance = 5000.0f;
    process_graphics.get_device()->SetRenderState(D3DRS_FOGEND,*reinterpret_cast<DWORD*>(&fog_distance));
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0xA1),0);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(0x4),4);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(0x5),2);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(0x6),3);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(0x1),4);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(0x2),2);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(0x3),3);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(0x18),2);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(0xB),0);
    process_graphics.get_device()->SetSamplerState(0,static_cast<D3DSAMPLERSTATETYPE>(0x7),0);
    process_graphics.get_device()->SetSamplerState(0,static_cast<D3DSAMPLERSTATETYPE>(0x5),2);
    process_graphics.get_device()->SetSamplerState(0,static_cast<D3DSAMPLERSTATETYPE>(0x6),2);
    process_graphics.get_device()->SetSamplerState(0,static_cast<D3DSAMPLERSTATETYPE>(0x3),3);
    process_graphics.get_device()->SetSamplerState(0,static_cast<D3DSAMPLERSTATETYPE>(0x1),1);
    process_graphics.get_device()->SetSamplerState(0,static_cast<D3DSAMPLERSTATETYPE>(0x2),1);
    if (current_animation_pool) {
        reinterpret_cast<NativeAnimationResetHooks*>(current_animation_pool)->restart_state_41db40();
        reinterpret_cast<NativeAnimationResetHooks*>(current_animation_pool)->restart_state_41db60();
        reinterpret_cast<NativeAnimationResetHooks*>(current_animation_pool)->restart_state_41db80();
        reinterpret_cast<NativeAnimationResetHooks*>(current_animation_pool)->restart_state_41dba0();
        reinterpret_cast<NativeAnimationResetHooks*>(current_animation_pool)->restart_state_41dbc0();
    }
}
}

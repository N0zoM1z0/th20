// D3D9 render-state initialization after device creation or reset: 24 render
// states, eight texture-stage states, six sampler states and five renderer
// cache resets.
#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"
#include <cstdint>
#include <d3d9.h>
namespace th20 {
void __cdecl window_frame_initialize() {
    process_graphics.get_device()->SetRenderState(D3DRS_ZENABLE,D3DZB_TRUE);
    process_graphics.get_device()->SetRenderState(D3DRS_LIGHTING,FALSE);
    process_graphics.get_device()->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
    process_graphics.get_device()->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
    process_graphics.get_device()->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE,TRUE);
    process_graphics.get_device()->SetRenderState(D3DRS_SHADEMODE,D3DSHADE_GOURAUD);
    process_graphics.get_device()->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA);
    process_graphics.get_device()->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA);
    process_graphics.get_device()->SetRenderState(D3DRS_ZFUNC,D3DCMP_ALWAYS);
    process_graphics.get_device()->SetRenderState(D3DRS_BLENDOP,D3DBLENDOP_ADD);
    process_graphics.get_device()->SetRenderState(D3DRS_SRCBLENDALPHA,D3DBLEND_ONE);
    process_graphics.get_device()->SetRenderState(D3DRS_DESTBLENDALPHA,D3DBLEND_ZERO);
    process_graphics.get_device()->SetRenderState(D3DRS_BLENDOPALPHA,D3DBLENDOP_ADD);
    process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE,TRUE);
    process_graphics.get_device()->SetRenderState(D3DRS_ALPHAREF,1);
    process_graphics.get_device()->SetRenderState(D3DRS_ALPHAFUNC,D3DCMP_GREATEREQUAL);
    process_graphics.get_device()->SetRenderState(D3DRS_FOGENABLE,TRUE);
    {
        float fog_density = 1.0f;
        process_graphics.get_device()->SetRenderState(D3DRS_FOGDENSITY,*reinterpret_cast<DWORD*>(&fog_density));
    }
    process_graphics.get_device()->SetRenderState(D3DRS_FOGTABLEMODE,D3DFOG_NONE);
    process_graphics.get_device()->SetRenderState(D3DRS_FOGVERTEXMODE,D3DFOG_LINEAR);
    process_graphics.get_device()->SetRenderState(D3DRS_FOGCOLOR,0xFFA0A0A0);
    float fog_distance = 1000.0f;
    process_graphics.get_device()->SetRenderState(D3DRS_FOGSTART,*reinterpret_cast<DWORD*>(&fog_distance));
    fog_distance = 5000.0f;
    process_graphics.get_device()->SetRenderState(D3DRS_FOGEND,*reinterpret_cast<DWORD*>(&fog_distance));
    process_graphics.get_device()->SetRenderState(D3DRS_MULTISAMPLEANTIALIAS,FALSE);
    process_graphics.get_device()->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_MODULATE);
    process_graphics.get_device()->SetTextureStageState(0,D3DTSS_ALPHAARG1,D3DTA_TEXTURE);
    process_graphics.get_device()->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_TFACTOR);
    process_graphics.get_device()->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE);
    process_graphics.get_device()->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TEXTURE);
    process_graphics.get_device()->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_TFACTOR);
    process_graphics.get_device()->SetTextureStageState(0,D3DTSS_TEXTURETRANSFORMFLAGS,D3DTTFF_COUNT2);
    process_graphics.get_device()->SetTextureStageState(0,D3DTSS_TEXCOORDINDEX,0);
    process_graphics.get_device()->SetSamplerState(0,D3DSAMP_MIPFILTER,D3DTEXF_NONE);
    process_graphics.get_device()->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR);
    process_graphics.get_device()->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_LINEAR);
    process_graphics.get_device()->SetSamplerState(0,D3DSAMP_ADDRESSW,D3DTADDRESS_CLAMP);
    process_graphics.get_device()->SetSamplerState(0,D3DSAMP_ADDRESSU,D3DTADDRESS_WRAP);
    process_graphics.get_device()->SetSamplerState(0,D3DSAMP_ADDRESSV,D3DTADDRESS_WRAP);
    if (current_animation_pool) {
        current_animation_pool->invalidate_blend_mode_cache();
        current_animation_pool->invalidate_state_cache();
        current_animation_pool->invalidate_vertex_stream_cache();
        current_animation_pool->invalidate_texture_cache();
        current_animation_pool->invalidate_draw_mode();
    }
}
}

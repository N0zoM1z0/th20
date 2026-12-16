// Screen-space triangle fan (anm_draw_mode::textured_fan): updates 28-byte vertices and sets the
// D3D FVF and texture stage state.
#include "AnimationProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "Graphics.hpp"
#include "GraphicsApi.hpp"
#include "SpriteVertices.hpp"
#include <cstdint>

namespace th20 {
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

std::int32_t SprtCtrlInf::draw_screen_fan(SprtInf* animation,
        void* stream, std::int32_t vertex_count) {
    if (vertex_count<3) return -1;
    if (quad_count)
        flush_draws();
    if (((animation->base.flags.state_flags>>anm_state_flag::strip_offset_applied_bit)&1u)==0) {
        animation->base.flags.state_flags |= anm_state_flag::strip_offset_applied;
        auto* current=reinterpret_cast<sprtVERTEXC*>(stream);
        for (std::int32_t i=0; i<vertex_count; ++i) {
            current->position.x+=viewport_offset_x;
            current->position.y+=viewport_offset_y;
            ++current;
        }
    }
    if (vertex_stream_cache!=3) {
        process_graphics.get_device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        vertex_stream_cache=3;
    }
    this->prepare_texture_states(animation);
    SprtDataInf* sprite=animation->sprite_data();
    if (texture_id!=sprite->texture_id) {
        texture_id=sprite->texture_id;
        process_graphics.get_device()->SetTexture(0,
            this->texture_for_sprite(
                texture_id));
    }
    graphics_disable_depth_writes(&process_graphics);
    if (vertex_stream_cache!=1) {
        process_graphics.get_device()->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_DIFFUSE);
        process_graphics.get_device()->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_DIFFUSE);
        vertex_stream_cache=1;
    }
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,vertex_count-2,stream,sizeof(sprtVERTEXC));
    return 0;
}
} // namespace th20

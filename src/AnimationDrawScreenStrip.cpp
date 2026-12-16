// Screen-space triangle strip: draw modes textured_circle, textured_strip_mesh
// and textured_arc_even, and the curve laser body.
#include "AnimationProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "Graphics.hpp"
#include "GraphicsApi.hpp"
#include "SpriteVertices.hpp"
#include <cstdint>

namespace th20 {
std::uint32_t __fastcall animation_draw_enabled(SprtInf*);

std::int32_t SprtCtrlInf::draw_screen_strip(SprtInf* animation,
        void* stream, std::int32_t vertex_count) {
    if (vertex_count<3) return -1;
    if (!animation_draw_enabled(animation)) return -1;
    if ((animation->base.flags.state_flags&anm_state_flag::drawing_enabled)==0) return -1;
    if (animation->base.color_channels.alpha==0) return -1;
    if (quad_count)
        flush_draws();
    if (((animation->base.flags.state_flags>>anm_state_flag::strip_offset_applied_bit)&1u)==0) {
        animation->base.flags.state_flags |= anm_state_flag::strip_offset_applied;
        auto* vertex=reinterpret_cast<sprtVERTEXC*>(stream);
        for (std::int32_t i=0;i<vertex_count;++i) {
            vertex->position.x+=viewport_offset_x;
            vertex->position.y+=viewport_offset_y;
            ++vertex;
        }
    }
    SprtDataInf* sprite=animation->sprite_data();
    if (texture_id!=sprite->texture_id) {
        texture_id=sprite->texture_id;
        process_graphics.get_device()->SetTexture(0,
            this->texture_for_sprite(
                texture_id));
    }
    if (vertex_stream_cache!=3) {
        process_graphics.get_device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        process_graphics.get_device()->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_DIFFUSE);
        process_graphics.get_device()->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_DIFFUSE);
        vertex_stream_cache=3;
    }

    std::uint8_t render_mode;
    // The texture-state call runs before render_bits.texture_combine_mode is
    // read; the comma expression keeps that order in a single statement.
    if ((this->prepare_texture_states(animation), animation->base.flags.render_bits.texture_combine_mode) !=3)
        render_mode=anm_texture_combine_mode::modulate;
    else
        render_mode=anm_texture_combine_mode::modulate_color_diffuse_alpha;
    this->select_render_color_mode(render_mode);
    process_graphics.get_device()->DrawPrimitiveUP(
        D3DPT_TRIANGLESTRIP,vertex_count-2,stream,sizeof(sprtVERTEXC));
    return 0;
}
}

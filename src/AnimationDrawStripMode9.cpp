// Whole original 612B/182-i386 SprtInf strip9 renderer, strict exact.
// Eleven real E8 and five Graphics PE HIGHLOW source physical fields are
// independently attested; full original 612/612 bytes zero-difference replay.
// Its enclosing original 5993B SprtInf Draw Boss remains NONEXACT.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "Graphics.hpp"
#include "GraphicsApi.hpp"
#include "SpriteVertices.hpp"
#include <cstdint>

namespace th20 {
std::uint32_t __fastcall animation_draw_enabled(SprtInf*);

std::int32_t SprtCtrlInf::draw_strip_mode9(SprtInf* animation,
        void* stream, std::int32_t vertex_count) {
    if (vertex_count<3) return -1;
    if (!animation_draw_enabled(animation)) return -1;
    if ((animation->base.flags.state_flags&1u)==0) return -1;
    if (*reinterpret_cast<const std::uint8_t*>(reinterpret_cast<const std::uint8_t*>(animation)+0x493)==0) return -1;
    if (quad_count)
        flush_draws();
    if (((animation->base.flags.state_flags>>21)&1u)==0) {
        animation->base.flags.state_flags |= 0x200000u;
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
        process_graphics.get_device()->SetFVF(0x144);
        process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(6),0);
        process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(3),0);
        vertex_stream_cache=3;
    }

    std::uint8_t render_mode;
    // Native original calls the real texture-state method immediately
    // before evaluating the true SprtInf+0x4A0 2-bit mode field. A
    // sequenced C++ expression preserves this required order and avoids
    // a non-native /Od NOP between two separate statements.
    if ((this->prepare_texture_states(animation), animation->base.flags.render_bits.texture_combine_mode) !=3)
        render_mode=0;
    else
        render_mode=3;
    this->select_render_color_mode(render_mode);
    process_graphics.get_device()->DrawPrimitiveUP(
        D3DPT_TRIANGLESTRIP,vertex_count-2,stream,sizeof(sprtVERTEXC));
    return 0;
}
}

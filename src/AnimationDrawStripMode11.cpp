// Complete original 534B/159-native-x86 SprtInf strip renderer strict exact.
// Native 28B vertex updates, D3D FVF/texture stage and real ten E8/six
// HIGHLOW fields are independently attested and 534/534 bytes replay exact.
// The original enclosing 5993B Draw dispatcher remains independently NONEXACT.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "Graphics.hpp"
#include "GraphicsApi.hpp"
#include "SpriteVertices.hpp"
#include <cstdint>

namespace th20 {
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

std::int32_t SprtCtrlInf::draw_strip_mode11(SprtInf* animation,
        void* stream, std::int32_t vertex_count) {
    if (vertex_count<3) return -1;
    if (quad_count)
        flush_draws();
    if (((animation->base.flags.state_flags>>21)&1u)==0) {
        animation->base.flags.state_flags |= 0x200000u;
        auto* current=reinterpret_cast<sprtVERTEXC*>(stream);
        for (std::int32_t i=0; i<vertex_count; ++i) {
            current->position.x+=viewport_offset_x;
            current->position.y+=viewport_offset_y;
            ++current;
        }
    }
    if (vertex_stream_cache!=3) {
        process_graphics.get_device()->SetFVF(0x144);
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
        process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(6),0);
        process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(3),0);
        vertex_stream_cache=1;
    }
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,vertex_count-2,stream,sizeof(sprtVERTEXC));
    return 0;
}
} // namespace th20

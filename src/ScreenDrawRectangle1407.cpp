// Original 1407B Graphics rectangle submission routine at 0x00423650.
// Four genuine ColoredVertex records are built and submitted as a D3D9
// triangle strip. The Graphics and SprtCtrlInf objects are the real
// process globals; no replacement device/cache storage is introduced.
#include "SprtCtrlInf.hpp"
#include "NativeScreenEffect.hpp"
#include "ColoredVertex.hpp"
#include "Graphics.hpp"
#include "Vector3.hpp"
#include <cstdint>
namespace th20 {
void __cdecl screen_draw_rect(const FloatRect* rectangle,std::uint32_t color) {
    current_animation_pool->flush_draws();
    ColoredVertex vertices[4];

    vertices[0].position=FVector(rectangle->left,rectangle->top,0.0f);
    vertices[1].position=FVector(rectangle->right,rectangle->top,0.0f);
    vertices[2].position=FVector(rectangle->left,rectangle->bottom,0.0f);
    vertices[3].position=FVector(rectangle->right,rectangle->bottom,0.0f);

    vertices[0].position.x+=current_animation_pool->viewport_offset_x;
    vertices[0].position.y+=current_animation_pool->viewport_offset_y;
    vertices[1].position.x+=current_animation_pool->viewport_offset_x;
    vertices[1].position.y+=current_animation_pool->viewport_offset_y;
    vertices[2].position.x+=current_animation_pool->viewport_offset_x;
    vertices[2].position.y+=current_animation_pool->viewport_offset_y;
    vertices[3].position.x+=current_animation_pool->viewport_offset_x;
    vertices[3].position.y+=current_animation_pool->viewport_offset_y;

    vertices[3].reciprocal_w=1.0f;
    vertices[2].reciprocal_w=1.0f;
    vertices[1].reciprocal_w=1.0f;
    vertices[0].reciprocal_w=1.0f;
    vertices[3].color=color;
    vertices[2].color=color;
    vertices[1].color=color;
    vertices[0].color=color;

    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(4),2);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(1),2);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(5),0);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(2),0);
    process_graphics.get_device()->SetRenderState(static_cast<D3DRENDERSTATETYPE>(0x14),6);
    process_graphics.get_device()->SetFVF(0x44);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,vertices,sizeof(ColoredVertex));

    current_animation_pool->invalidate_vertex_stream_cache();
    current_animation_pool->reset_sprite_cache();
    current_animation_pool->invalidate_texture_cache();
    current_animation_pool->invalidate_state_cache();
    current_animation_pool->invalidate_blend_mode_cache();
    current_animation_pool->reset_color_cache();

    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(4),4);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(1),4);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(5),2);
    process_graphics.get_device()->SetTextureStageState(0,static_cast<D3DTEXTURESTAGESTATETYPE>(2),2);
}
}

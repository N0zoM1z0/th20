// Whole original 375B/100-i386 POINTLIST game renderer strict exact.
// Authentic typed vertex[0], 5 native E8/4 HIGHLOW and original 375/375
// relocated bytes match without unused locals or assembly.
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationRendererStorage.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);
extern const float native_one;

std::int32_t AnimationDrawDetailedOwner::draw_shape_43d830(
        float x,float y,std::uint32_t color) {
    if (reinterpret_cast<std::uintptr_t>(
            &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current[0])
            >= reinterpret_cast<std::uintptr_t>(
                &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_vertices[0x10000])) return 0;
    SpriteColoredVertex* const vertex=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current;
    flush_draws();
    vertex[0].position.x=x+static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d0;
    vertex[0].position.y=y+static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d4;
    vertex[0].position.z=0.0f;
    vertex[0].reciprocal_w=native_one;
    vertex[0].color=color;
    graphics_disable_depth_writes(&process_graphics);
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_6000e0e=1;
    reinterpret_cast<AnimationQuadSubmitOwner*>(this)->select_render_color_mode(2);
    process_graphics.get_device()->SetFVF(0x44);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_POINTLIST,1,
        static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current,sizeof(SpriteColoredVertex));
    ++static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current;
    ++static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_c4;
    return 0;
}
}

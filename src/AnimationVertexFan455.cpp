// Whole original 455B/129-i386 colored TRIANGLEFAN strict native exact.
// Original count>=3, type6 and 4 E8/3 HIGHLOW roles, all 455/455 bytes.
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationRendererStorage.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include "Vector2.hpp"
#include <cstdint>
namespace th20 {
extern const float native_one;

std::int32_t AnimationDrawDetailedOwner::draw_vertex_fan_43cb70(
    std::int32_t count, const Vector2* origin, const Vector2* points,
    const std::uint32_t* colors) {
    if (reinterpret_cast<std::uintptr_t>(
            &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current[count+1])
            >= reinterpret_cast<std::uintptr_t>(
                &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_vertices[0x10000])) return 0;
    if (count<3) return 0;
    SpriteColoredVertex* current=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current;
    flush_draws();
    for (int i=0;i<count;++i) {
        current->position.x=points->x+origin->x;
        current->position.y=points->y+origin->y;
        current->position.z=0.0f;
        current->reciprocal_w=native_one;
        current->color=*colors;
        current->position.x+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d0;
        current->position.y+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d4;
        ++points;
        ++colors;
        ++current;
    }
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_6000e0e=1;
    reinterpret_cast<AnimationQuadSubmitOwner*>(this)->select_render_color_mode(2);
    process_graphics.get_device()->SetFVF(0x44);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,count-2,
        static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current,sizeof(SpriteColoredVertex));
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current+=count;
    ++static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_c4;
    return 0;
}
}

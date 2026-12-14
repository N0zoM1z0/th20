// Complete original 1980B/486-x86 game rectangle draw whole strict exact.
// Two native 4-float stack coordinate arrays, used branch-local signed
// anchors, original 65536x20B typed sprite pool and 12 real E8/16 HIGHLOW
// roles replay identical; main 5993B Draw dispatcher remains NONEXACT.
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationRendererStorage.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include "ScalarMath.hpp"
#include "Vector2.hpp"
#include <cstdint>

namespace th20 {
void __cdecl animation_shape_xy(Vector2&,float,float,float,float,float,float);
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);
extern const float native_one, native_half;

std::int32_t AnimationDrawDetailedOwner::draw_rect_439a00(
        float x,float y,float width,float height,float angle,
        std::uint32_t first_color,std::uint32_t second_color,
        std::int32_t horizontal_anchor,std::int32_t vertical_anchor) {
    // Original capacity is the end of a fixed 65536 x20B vertex pool;
    // receiver +0x7D40E80 holds the mutable vertex write cursor.
    // The original 4-vertex emission checks the fixed 65,536 x20B pool.
    if (reinterpret_cast<std::uintptr_t>(
            &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current[4])
            >= reinterpret_cast<std::uintptr_t>(
            &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_vertices[0x10000])) return 0;
    SpriteColoredVertex* vertices=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current;
    flush_draws();
    const float sine=scalar_math::sine(angle);
    const float cosine=scalar_math::cosine(angle);
    // The native stores eight real separately indexed float anchor lanes.
    float anchors_x[4]{};
    float anchors_y[4]{};
    switch (horizontal_anchor) {
    case 1:
        anchors_x[2]=0.0f; anchors_x[0]=0.0f;
        anchors_x[3]=width; anchors_x[1]=width;
        break;
    case 0: {
        const float left_offset=-width*native_half;
        anchors_x[2]=left_offset; anchors_x[0]=left_offset;
        const float right_offset=width*native_half;
        anchors_x[3]=right_offset; anchors_x[1]=right_offset;
        break;
    }
    case 2: {
        const float left_offset=-width;
        anchors_x[2]=left_offset; anchors_x[0]=left_offset;
        anchors_x[3]=0.0f; anchors_x[1]=0.0f;
        break;
    }
    default:break;
    }
    switch (vertical_anchor) {
    case 1:
        anchors_y[1]=0.0f; anchors_y[0]=0.0f;
        anchors_y[3]=height; anchors_y[2]=height;
        break;
    case 0: {
        const float top_offset=-height*native_half;
        anchors_y[1]=top_offset; anchors_y[0]=top_offset;
        const float bottom_offset=height*native_half;
        anchors_y[3]=bottom_offset; anchors_y[2]=bottom_offset;
        break;
    }
    case 2: {
        const float top_offset=-height;
        anchors_y[1]=top_offset; anchors_y[0]=top_offset;
        anchors_y[3]=0.0f; anchors_y[2]=0.0f;
        break;
    }
    default:break;
    }
    animation_shape_xy(*reinterpret_cast<Vector2*>(&vertices[0].position),anchors_x[0],anchors_y[0],sine,cosine,x,y);
    animation_shape_xy(*reinterpret_cast<Vector2*>(&vertices[1].position),anchors_x[1],anchors_y[1],sine,cosine,x,y);
    animation_shape_xy(*reinterpret_cast<Vector2*>(&vertices[2].position),anchors_x[2],anchors_y[2],sine,cosine,x,y);
    animation_shape_xy(*reinterpret_cast<Vector2*>(&vertices[3].position),anchors_x[3],anchors_y[3],sine,cosine,x,y);
    vertices[3].position.z=0.0f;
    vertices[2].position.z=0.0f;
    vertices[1].position.z=0.0f;
    vertices[0].position.z=0.0f;
    // Native emits eight separate 20B indexed vertex XY offset updates.
    vertices[0].position.x+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d0;
    vertices[0].position.y+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d4;
    vertices[1].position.x+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d0;
    vertices[1].position.y+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d4;
    vertices[2].position.x+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d0;
    vertices[2].position.y+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d4;
    vertices[3].position.x+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d0;
    vertices[3].position.y+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d4;
    vertices[3].reciprocal_w=native_one;
    vertices[2].reciprocal_w=native_one;
    vertices[1].reciprocal_w=native_one;
    vertices[0].reciprocal_w=native_one;
    vertices[2].color=first_color;
    vertices[0].color=first_color;
    vertices[3].color=second_color;
    vertices[1].color=second_color;
    graphics_disable_depth_writes(&process_graphics);
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_6000e0e=1;
    reinterpret_cast<AnimationQuadSubmitOwner*>(this)->select_render_color_mode(2);
    process_graphics.get_device()->SetFVF(0x44);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current,sizeof(SpriteColoredVertex));
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current+=4;
    ++static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_c4;
    return 0;
}
}

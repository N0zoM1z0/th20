// Whole native original 971B/255-x86 rounded LINESTRIP strict exact.
// Real signed-quarter XY perimeter (no center vertex) and D3D9 type3;
// immutable original 9 E8/18 PE HIGHLOW roles and full 971/971 bytes
// reproduce the original game without extra state or native padding.
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationRendererStorage.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include "MotionMath.hpp"
#include "Angle.hpp"
#include "Vector2.hpp"
#include <cstdint>

namespace th20 {
void polar2(Vector2&, float, float);
extern const float native_two, native_one;
extern const float native_pi, native_negative_pi;
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

std::int32_t AnimationDrawDetailedOwner::draw_shape_43a750(
        float x,float y,float width,float height,float radius,float rotation,
        std::int32_t segment_count,std::uint32_t outer_color) {
    if (reinterpret_cast<std::uintptr_t>(
            &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current[segment_count+2])
            >= reinterpret_cast<std::uintptr_t>(
                &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_vertices[0x10000])) return 0;
    if (segment_count<2) return 0;
    SpriteColoredVertex* current=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current;
    float current_angle=native_negative_pi;
    const float step=(native_pi*native_two)/static_cast<float>(segment_count);
    flush_draws();
    width -= radius*native_two;
    height -= radius*native_two;
    for (std::int32_t i=0;i<segment_count+1;++i) {
        polar2(*reinterpret_cast<Vector2*>(&current->position),current_angle,radius);
        current->position.z=0.0f;
        current->reciprocal_w=native_one;
        if (i<segment_count/4 || i==segment_count) {
            current->position.x-=width/native_two;
            current->position.y-=height/native_two;
        } else if (i<(segment_count*2)/4) {
            current->position.x+=width/native_two;
            current->position.y-=height/native_two;
        } else if (i<(segment_count*3)/4) {
            current->position.x+=width/native_two;
            current->position.y+=height/native_two;
        } else if (i<segment_count) {
            current->position.x-=width/native_two;
            current->position.y+=height/native_two;
        }
        current->color=outer_color;
        rotate_xy(*reinterpret_cast<Vector2*>(&current->position),
                  *reinterpret_cast<const Vector2*>(&current->position),rotation);
        current->position.x+=x;
        current->position.y+=y;
        current->position.x+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d0;
        current->position.y+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d4;
        ++current;
        current_angle=add_angles(current_angle,step);
    }
    graphics_disable_depth_writes(&process_graphics);
    process_graphics.set_render_state_4d9db0(0x17,8);
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_6000e0e=1;
    reinterpret_cast<AnimationQuadSubmitOwner*>(this)->select_render_color_mode(2);
    process_graphics.get_device()->SetFVF(0x44);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_LINESTRIP,segment_count,
        static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current,
        sizeof(SpriteColoredVertex));
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current+=segment_count+1;
    ++static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_c4;
    return 0;
}
}

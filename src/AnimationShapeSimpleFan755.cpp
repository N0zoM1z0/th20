// Whole original 755B/197 native-i386 simple TRIANGLEFAN strict exact.
// Actual typed center[0], original input-angle param reused for step,
// real perimeter and game D3D9 type6; 8 E8 and 8 PE HIGHLOW physical
// roles, entire strict canonical game code 755/755 bytes reproduced.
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
void polar2(Vector2&,float,float);
extern const float native_one, native_pi, native_two;
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

std::int32_t AnimationDrawDetailedOwner::draw_shape_43b960(
       float x, float y, float radius, float start_angle,
       std::int32_t segment_count, std::uint32_t center_color,
       std::uint32_t perimeter_color) {
    if (reinterpret_cast<std::uintptr_t>(
            &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current[segment_count+2])
            >= reinterpret_cast<std::uintptr_t>(
                &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_vertices[0x10000])) return 0;
    SpriteColoredVertex* current=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current;
    float current_angle=start_angle;
    flush_draws();
    current[0].position.x=x;
    current[0].position.y=y;
    current[0].position.z=0.0f;
    current[0].reciprocal_w=native_one;
    current[0].color=center_color;
    current[0].position.x+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d0;
    current[0].position.y+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d4;
    ++current;
    start_angle=(native_pi*native_two)/static_cast<float>(segment_count);
    for (std::int32_t i=0;i<segment_count+1;++i) {
        polar2(*reinterpret_cast<Vector2*>(&current->position),current_angle,radius);
        current->position.x+=x;
        current->position.y+=y;
        current->position.z=0.0f;
        current->reciprocal_w=native_one;
        current->color=perimeter_color;
        current->position.x+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d0;
        current->position.y+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d4;
        ++current;
        current_angle=add_angles(current_angle,start_angle);
    }
    graphics_disable_depth_writes(&process_graphics);
    process_graphics.set_render_state_4d9db0(0x17,8);
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_6000e0e=1;
    reinterpret_cast<AnimationQuadSubmitOwner*>(this)->select_render_color_mode(2);
    process_graphics.get_device()->SetFVF(0x44);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,segment_count,
        static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current,sizeof(SpriteColoredVertex));
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current+=segment_count+2;
    ++static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_c4;
    return 0;
}
}

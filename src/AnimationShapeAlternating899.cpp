// Whole original 899B/236 native-i386 alternating-radius TRIANGLESTRIP.
// Four genuine precomputed source radii + two signed i%2 tests; entire
// 899/899 original native bytes and 7 E8/10 PE HIGHLOW roles strict exact.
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
extern const float native_one,native_pi,native_two;

std::int32_t AnimationDrawDetailedOwner::draw_shape_43df30(
        float x,float y,float radius_a,float radius_b,float thickness,
        float start_angle,std::int32_t segment_count,
        std::uint32_t inner_color,std::uint32_t outer_color) {
    if (reinterpret_cast<std::uintptr_t>(
            &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current[segment_count*2+2])
            >= reinterpret_cast<std::uintptr_t>(
              &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_vertices[0x10000])) return 0;
    if (segment_count<2) return 0;
    flush_draws();
    SpriteColoredVertex* current=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current;
    float current_angle=start_angle;
    const float inner_a=radius_a-thickness/native_two;
    const float outer_a=radius_a+thickness/native_two;
    const float inner_b=radius_b-thickness/native_two;
    const float outer_b=radius_b+thickness/native_two;
    start_angle=(native_pi*native_two)/static_cast<float>(segment_count);
    for (std::int32_t i=0;i<segment_count+1;++i) {
        float inner_radius;
        if (i%2==0) inner_radius=inner_a;
        else inner_radius=inner_b;
        polar2(*reinterpret_cast<Vector2*>(&current->position),current_angle,inner_radius);
        current->position.x+=x;
        current->position.y+=y;
        current->position.z=0.0f;
        current->reciprocal_w=native_one;
        current->color=inner_color;
        current->position.x+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d0;
        current->position.y+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d4;
        ++current;
        float outer_radius;
        if (i%2==0) outer_radius=outer_a;
        else outer_radius=outer_b;
        polar2(*reinterpret_cast<Vector2*>(&current->position),current_angle,outer_radius);
        current->position.x+=x;
        current->position.y+=y;
        current->position.z=0.0f;
        current->reciprocal_w=native_one;
        current->color=outer_color;
        current->position.x+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d0;
        current->position.y+=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_d4;
        ++current;
        current_angle=add_angles(current_angle,start_angle);
    }
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_6000e0e=1;
    reinterpret_cast<AnimationQuadSubmitOwner*>(this)->select_render_color_mode(2);
    process_graphics.get_device()->SetFVF(0x44);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,segment_count*2,
        static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current,sizeof(SpriteColoredVertex));
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current+=segment_count*2+2;
    ++static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_c4;
    return 0;
}
}

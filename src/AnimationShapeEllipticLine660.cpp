// Whole original 660B/178-native-i386 elliptic LINESTRIP strict exact.
// Independent original 12 E8/8 PE HIGHLOW roles and the complete
// pinned original 660/660 relocated bytes are identical.
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationRendererStorage.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
#include "Angle.hpp"
#include "Vector2.hpp"
#include <cstdint>

namespace th20 {
extern const float native_one,native_two,native_pi;
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

std::int32_t AnimationDrawDetailedOwner::draw_shape_43c4e0(
        float x,float y,float radius_x,float radius_y,float rotation,
        std::int32_t segment_count,std::uint32_t perimeter_color,
        std::uint32_t /*reserved*/) {
    if (reinterpret_cast<std::uintptr_t>(
            &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current[segment_count+2])
            >= reinterpret_cast<std::uintptr_t>(
                &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_vertices[0x10000])) return 0;
    if (segment_count<2) return 0;
    SpriteColoredVertex* current=static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current;
    float current_angle=rotation;
    flush_draws();
    FVector offset;
    const float step=(native_pi*native_two)/static_cast<float>(segment_count);
    for (std::int32_t i=0;i<segment_count+1;++i) {
        offset.x=radius_x*scalar_math::cosine(current_angle);
        offset.y=radius_y*scalar_math::sine(current_angle);
        rotate_xy(*reinterpret_cast<Vector2*>(&current->position),
                  *reinterpret_cast<const Vector2*>(&offset),rotation);
        current->position.x+=x;
        current->position.y+=y;
        current->position.z=0.0f;
        current->reciprocal_w=native_one;
        current->color=perimeter_color;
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
        static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current,sizeof(SpriteColoredVertex));
    static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->colored_current+=segment_count+1;
    ++static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->field_c4;
    return 0;
}
}

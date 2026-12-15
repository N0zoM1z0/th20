// Whole original 863B/226-native-i386 elliptic TRIANGLEFAN strict exact.
// Genuine FVector ctor before perimeter cursor increment; the original
// 12 E8/9 HIGHLOW physical roles and all 863/863 native bytes agree.
#include "FloatConstants.hpp"
#include "SprtCtrlInf.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
#include "Angle.hpp"
#include "Vector2.hpp"
#include <cstdint>

namespace th20 {
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

std::int32_t SprtCtrlInf::draw_elliptic_fan(
        float x,float y,float radius_x,float radius_y,float rotation,
        std::int32_t segment_count,std::uint32_t center_color,
        std::uint32_t perimeter_color) {
    if (reinterpret_cast<std::uintptr_t>(
            &this->colored_current[segment_count+2])
            >= reinterpret_cast<std::uintptr_t>(
                &this->colored_vertices[0x10000])) return 0;
    if (segment_count<2) return 0;
    SpriteColoredVertex* current=this->colored_current;
    float current_angle=rotation;
    flush_draws();
    current[0].position.x=x;
    current[0].position.y=y;
    current[0].position.z=0.0f;
    current[0].reciprocal_w=constants::one;
    current[0].color=center_color;
    current[0].position.x+=this->viewport_offset_x;
    current[0].position.y+=this->viewport_offset_y;
    FVector offset;
    ++current;
    const float step=(constants::pi*constants::two)/static_cast<float>(segment_count);
    for (std::int32_t i=0;i<segment_count+1;++i) {
        offset.x=radius_x*scalar_math::cosine(current_angle);
        offset.y=radius_y*scalar_math::sine(current_angle);
        rotate_xy(*reinterpret_cast<Vector2*>(&current->position),
                  *reinterpret_cast<const Vector2*>(&offset),rotation);
        current->position.x+=x;
        current->position.y+=y;
        current->position.z=0.0f;
        current->reciprocal_w=constants::one;
        current->color=perimeter_color;
        current->position.x+=this->viewport_offset_x;
        current->position.y+=this->viewport_offset_y;
        ++current;
        current_angle=add_angles(current_angle,step);
    }
    graphics_disable_depth_writes(&process_graphics);
    process_graphics.set_render_state(0x17,8);
    this->vertex_stream_cache=1;
    this->select_render_color_mode(2);
    process_graphics.get_device()->SetFVF(0x44);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,segment_count,
        this->colored_current,sizeof(SpriteColoredVertex));
    this->colored_current+=segment_count+2;
    ++this->draw_call_count;
    return 0;
}
}

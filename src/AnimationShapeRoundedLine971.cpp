// Whole native original 971B/255-x86 rounded LINESTRIP strict exact.
// Real signed-quarter XY perimeter (no center vertex) and D3D9 type3;
// immutable original 9 E8/18 PE HIGHLOW roles and full 971/971 bytes
// reproduce the original game without extra state or native padding.
#include "FloatConstants.hpp"
#include "SprtCtrlInf.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include "MotionMath.hpp"
#include "Angle.hpp"
#include "Vector2.hpp"
#include <cstdint>

namespace th20 {
void polar2(Vector2&, float, float);
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

std::int32_t SprtCtrlInf::draw_rounded_line(
        float x,float y,float width,float height,float radius,float rotation,
        std::int32_t segment_count,std::uint32_t outer_color) {
    if (reinterpret_cast<std::uintptr_t>(
            &this->colored_current[segment_count+2])
            >= reinterpret_cast<std::uintptr_t>(
                &this->colored_vertices[0x10000])) return 0;
    if (segment_count<2) return 0;
    SpriteColoredVertex* current=this->colored_current;
    float current_angle=constants::negative_pi;
    const float step=(constants::pi*constants::two)/static_cast<float>(segment_count);
    flush_draws();
    width -= radius*constants::two;
    height -= radius*constants::two;
    for (std::int32_t i=0;i<segment_count+1;++i) {
        polar2(*reinterpret_cast<Vector2*>(&current->position),current_angle,radius);
        current->position.z=0.0f;
        current->reciprocal_w=constants::one;
        if (i<segment_count/4 || i==segment_count) {
            current->position.x-=width/constants::two;
            current->position.y-=height/constants::two;
        } else if (i<(segment_count*2)/4) {
            current->position.x+=width/constants::two;
            current->position.y-=height/constants::two;
        } else if (i<(segment_count*3)/4) {
            current->position.x+=width/constants::two;
            current->position.y+=height/constants::two;
        } else if (i<segment_count) {
            current->position.x-=width/constants::two;
            current->position.y+=height/constants::two;
        }
        current->color=outer_color;
        rotate_xy(*reinterpret_cast<Vector2*>(&current->position),
                  *reinterpret_cast<const Vector2*>(&current->position),rotation);
        current->position.x+=x;
        current->position.y+=y;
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
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_LINESTRIP,segment_count,
        this->colored_current,
        sizeof(SpriteColoredVertex));
    this->colored_current+=segment_count+1;
    ++this->draw_call_count;
    return 0;
}
}

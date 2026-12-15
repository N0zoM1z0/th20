// Whole original 899B/236 native-i386 alternating-radius TRIANGLESTRIP.
// Four genuine precomputed source radii + two signed i%2 tests; entire
// 899/899 original native bytes and 7 E8/10 PE HIGHLOW roles strict exact.
#include "FloatConstants.hpp"
#include "SprtCtrlInf.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include "MotionMath.hpp"
#include "Angle.hpp"
#include "Vector2.hpp"
#include <cstdint>

namespace th20 {
void polar2(Vector2&,float,float);

std::int32_t SprtCtrlInf::draw_alternate_strip(
        float x,float y,float radius_a,float radius_b,float thickness,
        float start_angle,std::int32_t segment_count,
        std::uint32_t inner_color,std::uint32_t outer_color) {
    if (reinterpret_cast<std::uintptr_t>(
            &this->colored_current[segment_count*2+2])
            >= reinterpret_cast<std::uintptr_t>(
              &this->colored_vertices[0x10000])) return 0;
    if (segment_count<2) return 0;
    flush_draws();
    SpriteColoredVertex* current=this->colored_current;
    float current_angle=start_angle;
    const float inner_a=radius_a-thickness/constants::two;
    const float outer_a=radius_a+thickness/constants::two;
    const float inner_b=radius_b-thickness/constants::two;
    const float outer_b=radius_b+thickness/constants::two;
    start_angle=(constants::pi*constants::two)/static_cast<float>(segment_count);
    for (std::int32_t i=0;i<segment_count+1;++i) {
        float inner_radius;
        if (i%2==0) inner_radius=inner_a;
        else inner_radius=inner_b;
        polar2(*reinterpret_cast<Vector2*>(&current->position),current_angle,inner_radius);
        current->position.x+=x;
        current->position.y+=y;
        current->position.z=0.0f;
        current->reciprocal_w=constants::one;
        current->color=inner_color;
        current->position.x+=this->viewport_offset_x;
        current->position.y+=this->viewport_offset_y;
        ++current;
        float outer_radius;
        if (i%2==0) outer_radius=outer_a;
        else outer_radius=outer_b;
        polar2(*reinterpret_cast<Vector2*>(&current->position),current_angle,outer_radius);
        current->position.x+=x;
        current->position.y+=y;
        current->position.z=0.0f;
        current->reciprocal_w=constants::one;
        current->color=outer_color;
        current->position.x+=this->viewport_offset_x;
        current->position.y+=this->viewport_offset_y;
        ++current;
        current_angle=add_angles(current_angle,start_angle);
    }
    this->vertex_stream_cache=1;
    this->select_render_color_mode(2);
    process_graphics.get_device()->SetFVF(0x44);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,segment_count*2,
        this->colored_current,sizeof(SpriteColoredVertex));
    this->colored_current+=segment_count*2+2;
    ++this->draw_call_count;
    return 0;
}
}

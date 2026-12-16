// Triangle fan around a center vertex whose perimeter alternates between
// two radii (selected by the signed parity of the vertex index).
#include "AnimationProtocol.hpp"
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
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

std::int32_t SprtCtrlInf::draw_alternate_fan(
       float x, float y, float radius_a, float radius_b, float start_angle,
       std::int32_t segment_count, std::uint32_t center_color,
       std::uint32_t perimeter_color) {
    if (reinterpret_cast<std::uintptr_t>(
            &this->colored_current[segment_count+2])
            >= reinterpret_cast<std::uintptr_t>(
                &this->colored_vertices[0x10000])) return 0;
    if (segment_count<2) return 0;
    SpriteColoredVertex* current=this->colored_current;
    float current_angle=start_angle;
    flush_draws();
    current[0].position.x=x;
    current[0].position.y=y;
    current[0].position.z=0.0f;
    current[0].reciprocal_w=constants::one;
    current[0].color=center_color;
    current[0].position.x+=this->viewport_offset_x;
    current[0].position.y+=this->viewport_offset_y;
    ++current;
    start_angle=(constants::pi*constants::two)/static_cast<float>(segment_count);
    for (std::int32_t i=0;i<segment_count+1;++i) {
        float chosen_radius;
        if (i%2==0) chosen_radius=radius_a;
        else chosen_radius=radius_b;
        polar2(*reinterpret_cast<Vector2*>(&current->position),current_angle,chosen_radius);
        current->position.x+=x;
        current->position.y+=y;
        current->position.z=0.0f;
        current->reciprocal_w=constants::one;
        current->color=perimeter_color;
        current->position.x+=this->viewport_offset_x;
        current->position.y+=this->viewport_offset_y;
        ++current;
        current_angle=add_angles(current_angle,start_angle);
    }
    graphics_disable_depth_writes(&process_graphics);
    process_graphics.set_render_state(0x17,8);
    this->vertex_stream_cache=1;
    this->select_render_color_mode(anm_texture_combine_mode::diffuse_only);
    process_graphics.get_device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,segment_count,
        this->colored_current,sizeof(SpriteColoredVertex));
    this->colored_current+=segment_count+2;
    ++this->draw_call_count;
    return 0;
}
}

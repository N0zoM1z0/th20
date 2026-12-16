// Anchored, rotated two-point line. The function writes the W component of
// five vertices even though only two are submitted.
#include "AnimationProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include "ScalarMath.hpp"
#include "Vector2.hpp"
#include <cstdint>

namespace th20 {
void __cdecl animation_shape_xy(FVector&,float,float,float,float,float,float);
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

std::int32_t SprtCtrlInf::draw_two_point_line(
       float x,float y,float width,float angle,
       std::uint32_t color_first,std::uint32_t color_second,
       std::int32_t horizontal_anchor,std::int32_t /*reserved*/) {
    if (reinterpret_cast<std::uintptr_t>(
          &this->colored_current[2])
          >= reinterpret_cast<std::uintptr_t>(
              &this->colored_vertices[0x10000])) return 0;
    auto* vertices=this->colored_current;
    flush_draws();
    const float sine=scalar_math::sine(angle);
    const float cosine=scalar_math::cosine(angle);
    float anchors_x[2]{};
    float anchors_y[2]{};
    switch(horizontal_anchor) {
    case anm_horizontal_anchor::left:
        anchors_x[0]=0.0f;
        anchors_x[1]=width;
        break;
    case anm_horizontal_anchor::center:
        anchors_x[0]=-width*0.5f;
        anchors_x[1]=width*0.5f;
        break;
    case anm_horizontal_anchor::right:
        anchors_x[0]=-width;
        anchors_x[1]=0.0f;
        break;
    default:break;
    }
    anchors_y[1]=0.0f;
    anchors_y[0]=0.0f;
    animation_shape_xy(vertices[0].position,
                       anchors_x[0],anchors_y[0],sine,cosine,x,y);
    animation_shape_xy(vertices[1].position,
                       anchors_x[1],anchors_y[1],sine,cosine,x,y);
    vertices[1].position.z=0.0f;
    vertices[0].position.z=0.0f;
    vertices[0].position.x+=this->viewport_offset_x;
    vertices[0].position.y+=this->viewport_offset_y;
    vertices[1].position.x+=this->viewport_offset_x;
    vertices[1].position.y+=this->viewport_offset_y;
    vertices[4].reciprocal_w=1.0f;
    vertices[3].reciprocal_w=1.0f;
    vertices[2].reciprocal_w=1.0f;
    vertices[1].reciprocal_w=1.0f;
    vertices[0].reciprocal_w=1.0f;
    vertices[0].color=color_first;
    vertices[1].color=color_second;
    graphics_disable_depth_writes(&process_graphics);
    this->vertex_stream_cache=1;
    this->select_render_color_mode(anm_texture_combine_mode::diffuse_only);
    process_graphics.get_device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_LINESTRIP,1,
           this->colored_current,sizeof(SpriteColoredVertex));
    this->colored_current+=2;
    ++this->draw_call_count;
    return 0;
}
}

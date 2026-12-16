// Anchored, rotated rectangle outline drawn as a closed five-vertex
// line strip (D3DPT_LINESTRIP).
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

std::int32_t SprtCtrlInf::draw_closed_line_strip(
        float x,float y,float width,float height,float angle,
        std::uint32_t first_color,std::uint32_t second_color,
        std::int32_t horizontal_anchor,std::int32_t vertical_anchor) {
    // The vertex pool holds 65536 colored vertices; colored_current
    // (+0x7D40E80) is the write cursor. Five vertices must fit.
    if (reinterpret_cast<std::uintptr_t>(
            &this->colored_current[5])
            >= reinterpret_cast<std::uintptr_t>(
            &this->colored_vertices[0x10000])) return 0;
    SpriteColoredVertex* vertices=this->colored_current;
    flush_draws();
    const float sine=scalar_math::sine(angle);
    const float cosine=scalar_math::cosine(angle);
    // Corner offsets before rotation, one X/Y pair per corner.
    float anchors_x[4]{};
    float anchors_y[4]{};
    switch (horizontal_anchor) {
    case anm_horizontal_anchor::left:
        anchors_x[2]=0.0f; anchors_x[0]=0.0f;
        anchors_x[3]=width; anchors_x[1]=width;
        break;
    case anm_horizontal_anchor::center: {
        const float left_offset=-width*0.5f;
        anchors_x[2]=left_offset; anchors_x[0]=left_offset;
        const float right_offset=width*0.5f;
        anchors_x[3]=right_offset; anchors_x[1]=right_offset;
        break;
    }
    case anm_horizontal_anchor::right: {
        const float left_offset=-width;
        anchors_x[2]=left_offset; anchors_x[0]=left_offset;
        anchors_x[3]=0.0f; anchors_x[1]=0.0f;
        break;
    }
    default:break;
    }
    switch (vertical_anchor) {
    case anm_vertical_anchor::top:
        anchors_y[1]=0.0f; anchors_y[0]=0.0f;
        anchors_y[3]=height; anchors_y[2]=height;
        break;
    case anm_vertical_anchor::center: {
        const float top_offset=-height*0.5f;
        anchors_y[1]=top_offset; anchors_y[0]=top_offset;
        const float bottom_offset=height*0.5f;
        anchors_y[3]=bottom_offset; anchors_y[2]=bottom_offset;
        break;
    }
    case anm_vertical_anchor::bottom: {
        const float top_offset=-height;
        anchors_y[1]=top_offset; anchors_y[0]=top_offset;
        anchors_y[3]=0.0f; anchors_y[2]=0.0f;
        break;
    }
    default:break;
    }
    animation_shape_xy(vertices[0].position,anchors_x[0],anchors_y[0],sine,cosine,x,y);
    animation_shape_xy(vertices[1].position,anchors_x[1],anchors_y[1],sine,cosine,x,y);
    // For a closed line strip vertex3 is lower-left; vertex2 is lower-right.
    animation_shape_xy(vertices[3].position,anchors_x[2],anchors_y[2],sine,cosine,x,y);
    animation_shape_xy(vertices[2].position,anchors_x[3],anchors_y[3],sine,cosine,x,y);
    // The fifth vertex closes the strip by repeating vertex 0.
    vertices[4].position=vertices[0].position;
    vertices[4].position.z=0.0f;
    vertices[3].position.z=0.0f;
    vertices[2].position.z=0.0f;
    vertices[1].position.z=0.0f;
    vertices[0].position.z=0.0f;
    // Apply the viewport offset to each vertex.
    vertices[0].position.x+=this->viewport_offset_x;
    vertices[0].position.y+=this->viewport_offset_y;
    vertices[1].position.x+=this->viewport_offset_x;
    vertices[1].position.y+=this->viewport_offset_y;
    vertices[2].position.x+=this->viewport_offset_x;
    vertices[2].position.y+=this->viewport_offset_y;
    vertices[3].position.x+=this->viewport_offset_x;
    vertices[3].position.y+=this->viewport_offset_y;
    vertices[4].position.x+=this->viewport_offset_x;
    vertices[4].position.y+=this->viewport_offset_y;
    vertices[4].reciprocal_w=1.0f;
    vertices[3].reciprocal_w=1.0f;
    vertices[2].reciprocal_w=1.0f;
    vertices[1].reciprocal_w=1.0f;
    vertices[0].reciprocal_w=1.0f;
    vertices[4].color=first_color;
    vertices[3].color=first_color;
    vertices[0].color=first_color;
    vertices[2].color=second_color;
    vertices[1].color=second_color;
    graphics_disable_depth_writes(&process_graphics);
    this->vertex_stream_cache=1;
    this->select_render_color_mode(anm_texture_combine_mode::diffuse_only);
    process_graphics.get_device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_LINESTRIP,4,this->colored_current,sizeof(SpriteColoredVertex));
    this->colored_current+=5;
    ++this->draw_call_count;
    return 0;
}
}

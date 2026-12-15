// Whole original 375B/100-i386 POINTLIST game renderer strict exact.
// Authentic typed vertex[0], 5 native E8/4 HIGHLOW and original 375/375
// relocated bytes match without unused locals or assembly.
#include "SprtCtrlInf.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

std::int32_t SprtCtrlInf::draw_point(
        float x,float y,std::uint32_t color) {
    if (reinterpret_cast<std::uintptr_t>(
            &this->colored_current[0])
            >= reinterpret_cast<std::uintptr_t>(
                &this->colored_vertices[0x10000])) return 0;
    SpriteColoredVertex* const vertex=this->colored_current;
    flush_draws();
    vertex[0].position.x=x+this->viewport_offset_x;
    vertex[0].position.y=y+this->viewport_offset_y;
    vertex[0].position.z=0.0f;
    vertex[0].reciprocal_w=1.0f;
    vertex[0].color=color;
    graphics_disable_depth_writes(&process_graphics);
    this->vertex_stream_cache=1;
    this->select_render_color_mode(2);
    process_graphics.get_device()->SetFVF(0x44);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_POINTLIST,1,
        this->colored_current,sizeof(SpriteColoredVertex));
    ++this->colored_current;
    ++this->draw_call_count;
    return 0;
}
}

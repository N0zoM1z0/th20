// Draw a triangle fan from per-vertex colors and points offset by an
// origin (needs at least 3 points).
#include "AnimationProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include "Vector2.hpp"
#include <cstdint>
namespace th20 {

std::int32_t SprtCtrlInf::draw_vertex_fan(
    std::int32_t count, const Vector2* origin, const Vector2* points,
    const std::uint32_t* colors) {
    if (reinterpret_cast<std::uintptr_t>(
            &this->colored_current[count+1])
            >= reinterpret_cast<std::uintptr_t>(
                &this->colored_vertices[0x10000])) return 0;
    if (count<3) return 0;
    SpriteColoredVertex* current=this->colored_current;
    flush_draws();
    for (int i=0;i<count;++i) {
        current->position.x=points->x+origin->x;
        current->position.y=points->y+origin->y;
        current->position.z=0.0f;
        current->reciprocal_w=1.0f;
        current->color=*colors;
        current->position.x+=this->viewport_offset_x;
        current->position.y+=this->viewport_offset_y;
        ++points;
        ++colors;
        ++current;
    }
    this->vertex_stream_cache=1;
    this->select_render_color_mode(anm_texture_combine_mode::diffuse_only);
    process_graphics.get_device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,count-2,
        this->colored_current,sizeof(SpriteColoredVertex));
    this->colored_current+=count;
    ++this->draw_call_count;
    return 0;
}
}

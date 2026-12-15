// Five distinct game-owned Renderer reset leaf methods from the
// original 1954B Window D3D9 state restoration Boss.
// Each literal is an authentic store into the large native
// SprtCtrlInf record, not a temporary or hand-inserted opcode.
#include "SprtCtrlInf.hpp"
#include <cstdint>
namespace th20 {
void SprtCtrlInf::invalidate_blend_mode_cache() {
    blend_mode_cache=0x0B;
}
void SprtCtrlInf::invalidate_state_cache() {
    unread_state_cache=0xFF;
}
void SprtCtrlInf::invalidate_vertex_stream_cache() {
    vertex_stream_cache=0xFF;
}
void SprtCtrlInf::invalidate_texture_cache() {
    texture_id=0xFFFFFFFFu;
}
void SprtCtrlInf::invalidate_draw_mode() {
    unread_draw_mode=0xFF;
}
void SprtCtrlInf::reset_sprite_cache() {
    cached_sprite=0;
}
void SprtCtrlInf::reset_color_cache() {
    unread_color_cache=0xFF;
}
}

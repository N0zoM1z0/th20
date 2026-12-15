#include "SprtCtrlInf.hpp"

#include <cstdint>

namespace th20 {

void SprtCtrlInf::common_init() {
    unread_frame_counter = 0;
    texture_state_bind_count = 0;
    script_load_count = 0;
    draw_call_count = 0;
}

void SprtCtrlInf::reset_draw_cache() {
    color_override = 0;
    draw_color.value = 0x80808080u;
}

void SprtCtrlInf::invalidate_draw_owner() {
    texture_combine_cache = 0xFF;
}

void SprtCtrlInf::set_draw_mode(std::uint8_t mode) {
    unread_draw_mode = mode;
}

void SprtCtrlInf::reset_after_stage_draw() {
    invalidate_vertex_stream_cache();
    reset_sprite_cache();
    invalidate_texture_cache();
    invalidate_state_cache();
    invalidate_blend_mode_cache();
    reset_color_cache();
    common_init();
    invalidate_draw_mode();
    reset_draw_cache();
    invalidate_draw_owner();
    viewport_origin_y = 0.0f;
    viewport_origin_x = 0.0f;
}

} // namespace th20

#include "Graphics.hpp"
#include <cstring>
namespace th20 {
const graphics_api::TextureFormat texture_api_formats[9] = {
    graphics_api::format_unknown, graphics_api::format_argb8,
    graphics_api::format_argb8, graphics_api::format_argb8,
    graphics_api::format_argb8, graphics_api::format_argb8,
    graphics_api::format_argb8, graphics_api::format_argb8,
    graphics_api::format_argb8
};
TransformMatrix::TransformMatrix() {}
ViewportState::ViewportState()
    : field_of_view(0), unread_target_width(0), unread_target_height(0), viewport{}, unread_kind(0),
      offset_x(0), offset_y(0), adjusted_viewport{} {}
GraphicsFlags::GraphicsFlags()
    : hardware_vertex_processing(0), device_initialized(0), argb_textures(0),
      device_recreated(0), unused_after_device_recreated(0), shutdown_request(0), unused_after_shutdown_request(1), unused_before_redirect(0),
      redirect_scene_requests(0), unused_after_redirect(0), unused_before_joystick(1), legacy_joystick_present(0), unused_after_joystick(0) {}
Graphics::Graphics() noexcept
    : instance_handle(nullptr), direct3d(nullptr), device(nullptr), window_rectangle{},
      input_device_caps{}, window_handle(nullptr), viewport{},
      presentation{}, saved_presentation{}, alternate_presentation{}, adapter_mode{},
      scene_target(nullptr), overlay_target(nullptr), back_buffer(nullptr), unused_after_back_buffer(0),
      scene_surface_sprite(nullptr), overlay_surface_sprite(nullptr), front_surface_sprite(nullptr),
      game_frame_sprite(nullptr), menu_frame_sprite(nullptr), unused_after_surface_sprites(0),
      current_viewport(nullptr), unread_viewport_word(0), current_scene(-2), next_scene(-2), previous_scene(-2),
      unread_chain_word(0), new_game(0), unread_new_game_mode(0), unused_scene_word(0), unused_scene_word_next(0), unused_scene_word_last(0),
      device_reset_status(0), unused_before_vsync_word(0), disable_vsync(0), graphics_ready(0), render_counter(0),
      text_anm(nullptr), unused_after_text_anm(0), startup_seed(0), unused_after_startup_seed(0),
      snapshot_pixels(nullptr), snapshot_pitch(0), snapshot_path{},
      loading_transition_state(0), fog_enable_state(0), depth_write_state(0), dynamic_buffer(nullptr),
      startup_scene(nullptr), unused_tail_word(0), unused_tail_word_next(0), unused_tail_word_last(0),
      update_duration(0), clear_color(0) {}
graphics_api::Device* Graphics::get_device() { return device; }
std::int32_t Graphics::next_scene_value() const { return next_scene; }
std::int32_t Graphics::texture_format_mode() { return 0; }
std::uint32_t select_texture_format(std::uint32_t format) {
    if (process_graphics.texture_format_mode()) {
        if (texture_api_formats[format] == graphics_api::format_argb8 ||
            texture_api_formats[format] == graphics_api::format_unknown)
            format = 5;
        else if (texture_api_formats[format] == graphics_api::format_rgb8)
            format = 3;
    }
    return format;
}
}

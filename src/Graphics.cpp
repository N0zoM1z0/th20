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
    : field_of_view(0), field_58(0), field_5c(0), viewport{}, field_f8(0),
      offset_x(0), offset_y(0), adjusted_viewport{} {}
GraphicsFlags::GraphicsFlags()
    : hardware_vertex_processing(0), device_initialized(0), argb_textures(0),
      device_recreated(0), bit4(0), shutdown_request(0), bit7(1), bit8(0),
      redirect_scene_requests(0), bit10(0), bit11(1), legacy_joystick_present(0), bit13(0) {}
Graphics::Graphics() noexcept
    : object_00(nullptr), direct3d(nullptr), device(nullptr), window_rectangle{},
      input_device_caps{}, window_handle(nullptr), viewport{},
      presentation{}, saved_presentation{}, alternate_presentation{}, adapter_mode{},
      scene_target(nullptr), overlay_target(nullptr), back_buffer(nullptr), field_1a8(0),
      surface_sprite_0(nullptr), surface_sprite_1(nullptr), surface_sprite_2(nullptr),
      surface_sprite_3(nullptr), surface_sprite_4(nullptr), field_1c0(0),
      current_viewport(nullptr), field_b04(0), field_b08(-2), field_b0c(-2), field_b10(-2),
      field_b14(0), new_game(0), field_b1c(0), field_b20(0), field_b24(0), field_b28(0),
      device_reset_status(0), field_b30(0), disable_vsync(0), graphics_ready(0), render_counter(0),
      text_anm(nullptr), field_b44(0), startup_seed(0), field_b50(0),
      snapshot_pixels(nullptr), snapshot_pitch(0), snapshot_path{},
      field_db4(0), fog_enable_state(0), field_dbc(0), dynamic_buffer(nullptr),
      startup_scene(nullptr), field_dcc(0), field_dd0(0), field_dd4(0),
      update_duration(0), clear_color(0) {}
graphics_api::Device* Graphics::get_device() { return device; }
std::int32_t Graphics::field_b0c_value() const { return field_b0c; }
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

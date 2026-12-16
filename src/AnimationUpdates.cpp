#include "AnimationProtocol.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "ClockScalar.hpp"
namespace th20 {
void SprtGroupInf::bind_animation(SprtInf* animation, std::int32_t script, SprtInf* parent) {
    apply_template(animation, script);
    if (parent) {
        animation->base.flags.state_bits.inherit_parent_color = parent->base.flags.state_bits.inherit_parent_color;
        animation->update_layer();
        animation->parent = parent;
        if (parent->root) parent = parent->root;
        animation->renderer_group = parent->renderer_group;
        animation->root = parent;
    } else {
        animation->parent = nullptr;
        animation->root = nullptr;
    }
    animation->update();
}
float SprtInf::slowdown() {
    if (root && !((base.flags.state_flags >> anm_state_flag::detached_from_root_bit) & 1u)) return root->slowdown();
    else return local_slowdown;
}
void SprtInf::update_motion() {
    if (base.rotation_speed.x != 0.0f) {
        base.rotation.x = add_angles(base.rotation.x, base.rotation_speed.x * float(default_timer_clock));
        base.flags.state_flags |= anm_state_flag::rotation_dirty;
    }
    if (base.rotation_speed.y != 0.0f) {
        base.rotation.y = add_angles(base.rotation.y, base.rotation_speed.y * float(default_timer_clock));
        base.flags.state_flags |= anm_state_flag::rotation_dirty;
    }
    if (base.rotation_speed.z != 0.0f) {
        base.rotation.z = add_angles(base.rotation.z, base.rotation_speed.z * float(default_timer_clock));
        base.flags.state_flags |= anm_state_flag::rotation_dirty;
    }
    if (base.scale_speed.y != 0.0f) {
        base.scale.y += base.scale_speed.y * float(default_timer_clock);
        base.flags.state_flags |= anm_state_flag::scale_dirty;
    }
    if (base.scale_speed.x != 0.0f) {
        base.scale.x += base.scale_speed.x * float(default_timer_clock);
        base.flags.state_flags |= anm_state_flag::scale_dirty;
    }
    if (base.u_scroll_speed != 0.0f) {
        base.texture_offset_u += base.u_scroll_speed * float(default_timer_clock);
        if (base.texture_offset_u >= 2.0f) base.texture_offset_u -= 2.0f;
        else if (base.texture_offset_u < 0.0f) base.texture_offset_u += 2.0f;
    }
    if (base.v_scroll_speed != 0.0f) {
        base.texture_offset_v += base.v_scroll_speed * float(default_timer_clock);
        if (base.texture_offset_v >= 2.0f) base.texture_offset_v -= 2.0f;
        else if (base.texture_offset_v < 0.0f) base.texture_offset_v += 2.0f;
    }
}
void SprtInf::update_interpolations() {
    if (base.position_interpolation.duration_value()) {
        if (!((base.flags.state_flags >> anm_state_flag::position_writes_offset_bit) & 1u)) base.position = base.position_interpolation.sample();
        else base.position_offset = base.position_interpolation.sample();
    }
    if (base.color_interpolation.duration_value()) {
        base.color_interpolation.sample();
        base.color_channels.red = static_cast<std::uint8_t>(base.color_interpolation.current_value().third);
        base.color_channels.green = static_cast<std::uint8_t>(base.color_interpolation.current_value().second);
        base.color_channels.blue = static_cast<std::uint8_t>(base.color_interpolation.current_value().first);
    }
    if (base.alpha_interpolation.duration_value()) base.color_channels.alpha = static_cast<std::uint8_t>(base.alpha_interpolation.sample());
    if (base.scale_interpolation.duration_value()) {
        base.scale = base.scale_interpolation.sample(); base.flags.state_flags |= anm_state_flag::scale_dirty;
    }
    if (base.secondary_scale_interpolation.duration_value()) {
        base.secondary_scale = base.secondary_scale_interpolation.sample(); base.flags.state_flags |= anm_state_flag::scale_dirty;
    }
    if (base.uv_scale_interpolation.duration_value()) {
        base.uv_scale = base.uv_scale_interpolation.sample(); base.flags.state_flags |= anm_state_flag::uv_scale_dirty;
    }
    if (base.rotation_interpolation.duration_value()) {
        base.rotation = base.rotation_interpolation.sample(); base.flags.state_flags |= anm_state_flag::rotation_dirty;
    }
    if (base.rotation_z_interpolation.duration_value()) {
        base.rotation.z = float(base.rotation_z_interpolation.sample()); base.flags.state_flags |= anm_state_flag::rotation_dirty;
    }
    if (base.secondary_color_interpolation.duration_value()) {
        base.secondary_color_interpolation.sample();
        base.secondary_color_channels.red = static_cast<std::uint8_t>(base.secondary_color_interpolation.current_value().third);
        base.secondary_color_channels.green = static_cast<std::uint8_t>(base.secondary_color_interpolation.current_value().second);
        base.secondary_color_channels.blue = static_cast<std::uint8_t>(base.secondary_color_interpolation.current_value().first);
    }
    if (base.secondary_alpha_interpolation.duration_value()) base.secondary_color_channels.alpha = static_cast<std::uint8_t>(base.secondary_alpha_interpolation.sample());
    if (base.u_scroll_speed_interpolation.duration_value()) base.u_scroll_speed = base.u_scroll_speed_interpolation.sample();
    if (base.v_scroll_speed_interpolation.duration_value()) base.v_scroll_speed = base.v_scroll_speed_interpolation.sample();
}
}

#include "AnimationProtocol.hpp"
#include "Animation.hpp"
namespace th20 {
void SprtInf::set_rotation(float angle) { set_rotation_z(angle); }
void SprtInf::set_rotation_z(float angle) {
    base.rotation.z = angle;
    base.flags.state_flags |= anm_state_flag::rotation_dirty;
}
void SprtInf::set_rotation_speed(float x,float y,float z) {
    base.rotation_speed.x=x;
    base.rotation_speed.y=y;
    base.rotation_speed.z=z;
    base.flags.state_flags|=anm_state_flag::motion_enabled;
}
void SprtInf::set_scale_speed(float x,float y) {
    base.scale_speed.x=x;
    base.scale_speed.y=y;
    base.flags.state_flags|=anm_state_flag::motion_enabled;
}
void SprtInf::set_scale(float x, float y) {
    base.scale.x = x;
    base.scale.y = y;
    base.flags.state_flags |= anm_state_flag::scale_dirty;
}
void SprtInf::set_secondary_scale(float x, float y) {
    base.secondary_scale.x = x;
    base.secondary_scale.y = y;
    base.flags.state_flags |= anm_state_flag::scale_dirty;
}
void SprtInf::interpolate_scale(std::int32_t duration, std::int32_t mode, float x, float y) {
    Vector2 target;
    target.x = x;
    target.y = y;
    auto& interpolation = base.scale_interpolation;
    interpolation.begin(duration, mode, scale_ref(), target);
}
Vector2& SprtInf::scale_ref() { return base.scale; }
FVector& SprtInf::entity_position_ref() { return entity_position; }
void SprtInf::interpolate_position(std::int32_t duration, std::int32_t mode,
                                     const FVector& from, const FVector& to) {
    auto& interpolation = base.position_interpolation;
    interpolation.begin(duration, mode, from, to);
}
void SprtInf::set_color(std::uint8_t red, std::uint8_t green, std::uint8_t blue) {
    base.color_channels.red = red;
    base.color_channels.green = green;
    base.color_channels.blue = blue;
}
void SprtInf::interpolate_color(std::int32_t duration, std::int32_t mode, const Color3& color) {
    IntegerTriple from(static_cast<std::uint8_t>((base.color >> 16) & 255u),
                       static_cast<std::uint8_t>((base.color >> 8) & 255u),
                       static_cast<std::uint8_t>(base.color & 255u));
    IntegerTriple to(color);
    auto& interpolation = base.color_interpolation;
    interpolation.begin(duration, mode, from, to);
}
void SprtInf::set_alpha(std::uint8_t alpha) {
    base.color_channels.alpha = alpha;
}
void SprtInf::set_secondary_alpha(std::uint8_t alpha) {
    base.secondary_color_channels.alpha = alpha;
}
void SprtInf::interpolate_alpha(std::int32_t duration, std::int32_t mode, std::uint8_t alpha) {
    const std::int32_t from = base.color_channels.alpha;
    const std::int32_t to = alpha;
    auto& interpolation = base.alpha_interpolation;
    interpolation.begin(duration, mode, from, to);
}
void SprtInf::interpolate_secondary_alpha_to(std::int32_t duration, std::int32_t mode, std::uint8_t alpha) {
    const std::int32_t from = base.secondary_color_channels.alpha;
    const std::int32_t to = alpha;
    auto& interpolation = base.secondary_alpha_interpolation;
    interpolation.begin(duration, mode, from, to);
    if (!base.flags.script_bits.color_mode) base.flags.script_bits.color_mode = anm_color_mode::secondary;
}
void SprtInf::set_blend_mode(std::uint32_t value) {
    base.flags.modes.blend_mode = value;
}
}
namespace th20 {
void SprtInf::update_layer() {}
void SprtInf::set_scale_mode(std::uint8_t mode) { base.flags.scale_mode = mode; }
void SprtInf::set_layer(std::int32_t layer) {
    base.layer = layer;
    update_layer();
    if (base.layer >= 3 && base.layer <= 19) base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::centered_playfield;
    else if (base.layer >= 20 && base.layer <= 23) base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::scaled_playfield;
    else base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::window;
    if (((base.layer >= 20 && base.layer <= 36) ||
         (base.layer >= 45 && base.layer <= 53)) &&
        !((base.flags.state_flags >> anm_state_flag::scale_mode_explicit_bit) & 1u)) base.flags.scale_mode = anm_scale_mode::window;
}
}

namespace th20 {
void SprtInf::set_slowdown(float value) { local_slowdown = value; }
}

#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "Context.hpp"
#include "LaserLineInf.hpp"
#include "AnimationFile.hpp"
#include "BulletStyle.hpp"
#include "LaserRuntimeState.hpp"
#include "DiagnosticAllocator.hpp"
#include "MotionMath.hpp"
#include "SoundInf.hpp"

namespace th20 {


std::int32_t laser_infinite_animation_script_callback(SprtInf*, std::int32_t);
void __fastcall set_animation_blend_additive(SprtInf*);

std::int32_t LaserLineInf::initialize_laser(const void* input) {
    parameters = *static_cast<const LineLaserParameters*>(input);
    state = laser_state::active;
    kind = laser_kind::line;
    bullet_type = static_cast<std::int32_t>(parameters.type);
    color_index = parameters.color;
    select_context(parameters.view_index);

    graze_color = 0xffd08080u;
    switch (bullet_style(bullet_type)->cancel_type) {
    case BulletCancelBehavior::color_entry_script: {
        BulletColorStyle* colors = bullet_style(bullet_type)->colors;
        const std::uint32_t color_offset = color_index * sizeof(BulletColorStyle);
        graze_color = reinterpret_cast<const BulletColorStyle*>(
            reinterpret_cast<const unsigned char*>(colors) + color_offset)->words[BulletColorStyle::graze_color_index];
        break;
    }
    }

    body_animation.reset();
    body_animation.set_sprite_remap_callback(&laser_infinite_animation_script_callback);
    body_animation.user_data = this;
    context->laser_controller()->file->load_script(&body_animation, type_to_script(bullet_type));
    body_animation.interrupt(2);
    body_animation.update();
    set_animation_blend_additive(&body_animation);
    body_animation.base.flags.modes.animation_mode = anm_draw_mode::quad_rotated;
    body_animation.base.flags.horizontal_anchor = anm_horizontal_anchor::center;
    body_animation.base.flags.vertical_anchor = anm_vertical_anchor::bottom;
    body_animation.base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::centered_playfield;

    context->laser_controller()->file->bind_animation(&origin_animation, parameters.color + 0x3a);
    origin_animation.interrupt(2);
    origin_animation.update();
    set_animation_blend_additive(&origin_animation);
    origin_animation.base.flags.modes.animation_mode = anm_draw_mode::quad_rotated;
    origin_animation.base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::centered_playfield;

    if (bullet_type <= 0x11 || bullet_type == 0x26) {
        context->laser_controller()->file->bind_animation(&endpoint_animation, parameters.color+0x5d);
        set_animation_blend_additive(&endpoint_animation);
    } else {
        context->laser_controller()->file->bind_animation(&endpoint_animation, parameters.color+0x55);
    }
    endpoint_animation.base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::centered_playfield;

    offscreen_grace_timer = 30;
    offscreen_hold_timer = 3;
    if (parameters.initial_sound >= 0)
        process_sound.request_effect_at(parameters.initial_sound, 0.0f);

    graze_timer = 0;
    path_time = 0;
    position = parameters.position;
    if (parameters.radial_offset != 0.0f) {
        FVector offset;
        polar(offset, parameters.angle, parameters.radial_offset);
        position.x += offset.x;
        position.y += offset.y;
    }
    length = parameters.initial_length;
    width = parameters.width;
    speed = parameters.speed;
    angle = parameters.angle;
    if (length > parameters.length)
        start_offset = 0.01f;
    else
        start_offset = 0.0f;
    polar(velocity, angle, speed);
    command_index = parameters.command_index;
    time_scale = 1.0f;
    frame_time_scale = 1.0f;
    hit_data = process_allocator->allocate_object<LaserHitDataInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:551 LaserHitDataInf");
    hit_capacity = 1;
    return 0;
}

} // namespace th20

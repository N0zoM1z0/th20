#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "Context.hpp"
#include "LaserInfiniteInf.hpp"
#include "AnimationFile.hpp"
#include "BulletStyle.hpp"
#include "LaserRuntimeState.hpp"
#include "DiagnosticAllocator.hpp"
#include "MotionMath.hpp"
#include "SoundInf.hpp"

namespace th20 {


std::int32_t laser_infinite_animation_script_callback(SprtInf*, std::int32_t);
void __fastcall set_animation_blend_additive(SprtInf*);

std::int32_t LaserInfiniteInf::initialize_laser(const void* input) {
    parameters = *static_cast<const InfiniteLaserParameters*>(input);
    state = laser_state::warning;
    kind = laser_kind::infinite;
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

    if (parameters.sound >= 0) process_sound.request_effect_at(parameters.sound, 0.0f);

    position = parameters.position;
    if (parameters.radial_offset != 0.0f) {
        FVector offset;
        polar(offset, parameters.angle, parameters.radial_offset);
        position.x += offset.x;
        position.y += offset.y;
    }
    length = parameters.length;
    width = 2.0f;
    speed = parameters.growth_speed;
    angle = parameters.angle;
    command_index = parameters.command_index;
    handle = parameters.handle;
    graze_timer = 0;
    unread_reset_word = 0;
    hit_data = process_allocator->allocate_object<LaserHitDataInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:1730 LaserHitDataInf");
    hit_capacity = 1;
    if (bullet_type == 0x26) flags |= laser_flag::wide_hitbox;
    return 0;
}

} // namespace th20

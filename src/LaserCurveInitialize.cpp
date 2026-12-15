#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "LaserCurveInf.hpp"
#include "AnimationFile.hpp"
#include "BulletStyle.hpp"
#include "Context.hpp"
#include "DiagnosticAllocator.hpp"
#include "EnemyController.hpp"
#include "MotionMath.hpp"
#include "SoundInf.hpp"
#include "SpriteVertices.hpp"
#include <cstring>

namespace th20 {

extern const FVector curve_laser_zero_velocity;
void __fastcall set_animation_blend_additive(SprtInf* animation);

std::int32_t LaserCurveInf::initialize_laser(const void* input) {
    parameters = *static_cast<const LaserType2Parameters*>(input);
    unread_split_marker = parameters.split_marker;
    state = laser_state::active;
    kind = laser_kind::curve;
    bullet_type = parameters.type;
    color_index = parameters.color;
    select_context(parameters.view_index);
    animation_0.reset();
    switch (bullet_type) {
    default:
        animation_0.set_sprite_remap_callback(animation_script_callback);
        animation_0.user_data = this;
        context->laser_controller()->file->load_script(&animation_0, bullet_type + 0x91);
        hit_width_scale = 1.1f;
        break;
    case 1:
        context->laser_controller()->file->load_script(&animation_0, 0x147);
        hit_width_scale = 1.1f;
        break;
    case 2:
        context->enemy_controller()->animation_file(3)->load_script(&animation_0, 0xb);
        hit_width_scale = 0.55f;
        break;
    }
    graze_color = 0xffd08080;
    switch (bullet_style(bullet_type)->cancel_type) {
    case BulletCancelBehavior::color_entry_script: {
        BulletColorStyle* colors = bullet_style(bullet_type)->colors;
        const std::uint32_t color_offset = color_index * sizeof(BulletColorStyle);
        graze_color = reinterpret_cast<const BulletColorStyle*>(
            reinterpret_cast<const unsigned char*>(colors) + color_offset)->words[BulletColorStyle::graze_color_index];
        break;
    }
    }
    animation_0.interrupt(2);
    animation_0.update();
    set_animation_blend_additive(&animation_0);
    animation_0.base.flags.modes.animation_mode = anm_draw_mode::quad_rotated;
    animation_0.base.flags.horizontal_anchor = anm_horizontal_anchor::center;
    animation_0.base.flags.vertical_anchor = anm_vertical_anchor::bottom;
    animation_0.base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::centered_playfield;
    trail_mode = parameters.trail_mode;
    context->laser_controller()->file->bind_animation(&animation_1, parameters.color + 0x3a);
    animation_1.interrupt(2);
    animation_1.update();
    set_animation_blend_additive(&animation_1);
    animation_1.base.flags.modes.animation_mode = anm_draw_mode::quad_rotated;
    animation_1.base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::centered_playfield;
    vertices = static_cast<sprtVERTEXC*>(process_allocator->allocate_bytes(
        parameters.count * sizeof(sprtVERTEXC) * 2,
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:2597 sprtVERTEXC"));
    if (vertices == nullptr)
        return -1;
    point_data = static_cast<LaserCurveVtxInf*>(process_allocator->allocate_bytes(
        parameters.count * sizeof(LaserCurveVtxInf),
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:2599 LaserCurveVtxInf"));
    if (point_data == nullptr)
        return -1;
    std::memset(vertices, 0, parameters.count * sizeof(sprtVERTEXC) * 2);
    std::memset(point_data, 0, parameters.count * sizeof(LaserCurveVtxInf));
    position = parameters.position;
    if (parameters.radial_offset != 0.0f) {
        FVector offset;
        polar(offset, parameters.angle, parameters.radial_offset);
        position.x += offset.x;
        position.y += offset.y;
        parameters.position = position;
        parameters.radial_offset = 0.0f;
    }
    width = parameters.width;
    angle = parameters.angle;
    speed = parameters.speed;
    polar(velocity, angle, speed);
    velocity.z = 0.0f;
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(parameters.count); ++index) {
        point_data[index].position = position;
        point_data[index].velocity = curve_laser_zero_velocity;
        point_data[index].direction = parameters.angle;
        point_data[index].speed = parameters.speed;
    }
    path_time = parameters.time;
    if (parameters.path != nullptr) {
        path_state = *parameters.path;
        CurveEquationInf* tail = &path_state;
        CurveNode* node = parameters.path;
        while (node != nullptr) {
            if (node->next != nullptr) {
                tail->next = process_allocator->allocate_object<CurveEquationInf>(
                    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:2638 CurveEquationInf");
                if (tail->next == nullptr)
                    return -1;
                *tail->next = *node->next;
                tail = tail->next;
            }
            node = node->next;
        }
        parameters.path = nullptr;
        command_index = 99;
    } else {
        path_state.next = nullptr;
        path_state.initial_speed = speed;
        path_state.start_angle = angle;
        polar(path_state.unit_direction, angle, 1.0f);
        path_state.unit_direction.z = 0.0f;
        path_state.equation = 0;
        path_state.start_time = 0.0f;
        path_state.origin = position;
        path_state.end_time = 999999.0f;
        command_index = parameters.command_index;
    }
    point_data[0].velocity = velocity;
    std::int32_t step = 0;
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(parameters.count); ++index) {
        if (path_time.fraction() - static_cast<float>(index) >= 0.0f) {
            path_state.evaluate_at(point_data[index].position, point_data[index].speed,
                point_data[index].direction, point_data[index - 1].position,
                point_data[index - 1].speed, point_data[index - 1].direction,
                path_time.fraction() - static_cast<float>(index), step);
            step = 1;
        } else {
            point_data[index].position = parameters.position;
            point_data[index].velocity = curve_laser_zero_velocity;
            point_data[index].direction = parameters.angle;
            point_data[index].speed = parameters.speed;
        }
    }
    offscreen_grace_timer = 30;
    if (parameters.sound >= 0)
        process_sound.request_effect_at(parameters.sound, 0.0f);
    graze_timer = 0;
    time_scale = 1.0f;
    frame_time_scale = 1.0f;
    hit_capacity = parameters.count - 1;
    hit_data = static_cast<LaserHitDataInf*>(process_allocator->allocate_bytes(
        hit_capacity * 0x3c,
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:2719 LaserHitDataInf"));
    if (hit_data == nullptr)
        return -1;
    return 0;
}

} // namespace th20

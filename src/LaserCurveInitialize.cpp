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

extern const Vector3 native_curve_zero_velocity_571068;
extern const float native_zero_56e0e8;
extern const float native_one;
extern const float native_curve_path_end_time_571790;
void __fastcall set_animation_flag_byte_01_one(Animation* animation);

std::int32_t LaserCurveInf::initialize_laser(const void* input) {
    parameters = *static_cast<const LaserType2Parameters*>(input);
    field_1320 = parameters.field_50;
    state = 2;
    field_24 = 2;
    field_6e4 = parameters.type;
    field_6e8 = parameters.color;
    select_context(parameters.view_index);
    animation_0.reset();
    switch (field_6e4) {
    default:
        animation_0.set_field_5e0(animation_script_callback);
        animation_0.user_data = this;
        context->laser_controller()->file->load_script(&animation_0, field_6e4 + 0x91);
        field_131c = 1.1f;
        break;
    case 1:
        context->laser_controller()->file->load_script(&animation_0, 0x147);
        field_131c = 1.1f;
        break;
    case 2:
        context->enemy_controller()->animation_file(3)->load_script(&animation_0, 0xb);
        field_131c = 0.55f;
        break;
    }
    field_6d0 = 0xffd08080;
    switch (bullet_style(field_6e4)->cancel_type) {
    case BulletCancelBehavior::color_entry_script: {
        BulletColorStyle* colors = bullet_style(field_6e4)->colors;
        const std::uint32_t color_offset = field_6e8 * sizeof(BulletColorStyle);
        field_6d0 = reinterpret_cast<const BulletColorStyle*>(
            reinterpret_cast<const unsigned char*>(colors) + color_offset)->words[BulletColorStyle::graze_color_index];
        break;
    }
    }
    animation_0.interrupt(2);
    animation_0.update();
    set_animation_flag_byte_01_one(&animation_0);
    animation_0.base.flags.bytes_00.animation_mode = 1;
    animation_0.base.flags.horizontal_anchor = 0;
    animation_0.base.flags.vertical_anchor = 2;
    animation_0.base.flags.bits_0b.viewport_placement_mode = 1;
    field_1324 = parameters.field_54;
    context->laser_controller()->file->bind_animation(&animation_1, parameters.color + 0x3a);
    animation_1.interrupt(2);
    animation_1.update();
    set_animation_flag_byte_01_one(&animation_1);
    animation_1.base.flags.bytes_00.animation_mode = 1;
    animation_1.base.flags.bits_0b.viewport_placement_mode = 1;
    field_132c = static_cast<SpriteTexturedVertex*>(process_allocator->allocate_bytes(
        parameters.count * sizeof(SpriteTexturedVertex) * 2,
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:2597 sprtVERTEXC"));
    if (field_132c == nullptr)
        return -1;
    point_data = static_cast<LaserCurvePathPoint*>(process_allocator->allocate_bytes(
        parameters.count * sizeof(LaserCurvePathPoint),
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:2599 LaserCurveVtxInf"));
    if (point_data == nullptr)
        return -1;
    std::memset(field_132c, 0, parameters.count * sizeof(SpriteTexturedVertex) * 2);
    std::memset(point_data, 0, parameters.count * sizeof(LaserCurvePathPoint));
    position = parameters.position;
    if (parameters.radial_offset != native_zero_56e0e8) {
        Vector3 offset;
        polar(offset, parameters.angle, parameters.radial_offset);
        position.x += offset.x;
        position.y += offset.y;
        parameters.position = position;
        parameters.radial_offset = 0.0f;
    }
    speed = parameters.width;
    angle = parameters.angle;
    field_7c = parameters.speed;
    polar(velocity, angle, field_7c);
    velocity.z = 0.0f;
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(parameters.count); ++index) {
        point_data[index].position = position;
        point_data[index].velocity = native_curve_zero_velocity_571068;
        point_data[index].direction = parameters.angle;
        point_data[index].speed = parameters.speed;
    }
    timer_48 = parameters.time;
    if (parameters.path != nullptr) {
        path_state = *parameters.path;
        LaserCurvePathState* tail = &path_state;
        CurveNode* node = parameters.path;
        while (node != nullptr) {
            if (node->next != nullptr) {
                tail->next = process_allocator->allocate_object<LaserCurvePathState>(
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
        path_state.field_30 = field_7c;
        path_state.angle_2c = angle;
        polar(path_state.vector_14, angle, native_one);
        path_state.vector_14.z = 0.0f;
        path_state.field_10 = 0;
        path_state.field_08 = 0.0f;
        path_state.vector_20 = position;
        path_state.field_0c = native_curve_path_end_time_571790;
        command_index = parameters.command_index;
    }
    point_data[0].velocity = velocity;
    std::int32_t step = 0;
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(parameters.count); ++index) {
        if (timer_48.fraction() - static_cast<float>(index) >= native_zero_56e0e8) {
            path_state.evaluate_at(point_data[index].position, point_data[index].speed,
                point_data[index].direction, point_data[index - 1].position,
                point_data[index - 1].speed, point_data[index - 1].direction,
                timer_48.fraction() - static_cast<float>(index), step);
            step = 1;
        } else {
            point_data[index].position = parameters.position;
            point_data[index].velocity = native_curve_zero_velocity_571068;
            point_data[index].direction = parameters.angle;
            point_data[index].speed = parameters.speed;
        }
    }
    timer_6ac = 30;
    if (parameters.sound >= 0)
        process_sound.request_effect_at(parameters.sound, 0.0f);
    timer_38 = 0;
    field_88_real = native_one;
    field_84_real = native_one;
    field_6dc = parameters.count - 1;
    runtime_state_6d8 = static_cast<LaserRuntimeState*>(process_allocator->allocate_bytes(
        field_6dc * 0x3c,
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:2719 LaserHitDataInf"));
    if (runtime_state_6d8 == nullptr)
        return -1;
    return 0;
}

} // namespace th20

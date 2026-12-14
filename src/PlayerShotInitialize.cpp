#include "Player.hpp"
#include "PlayerShotRecord.hpp"
#include "AnimationFile.hpp"
#include "DamageRegion.hpp"
#include "GameRandom.hpp"
#include "HitCtrlInf.hpp"
#include "ScalarMath.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"

namespace th20 {
using ShotInitCallback = std::int32_t (PlayerShot::*)(std::int32_t);
using ShotUpdateCallback = std::int32_t (PlayerShot::*)();
using ShotHitCallback = std::int32_t (PlayerShot::*)(const Vector3&, const Vector2*, float, float);
extern const ShotInitCallback shot_init_callbacks[];
extern const ShotUpdateCallback shot_update_callbacks[];
extern const std::uint32_t shot_auxiliary_callbacks[];
extern const ShotHitCallback shot_hit_callbacks[];
extern const Vector3 shot_origin;
extern const float native_pi, native_negative_pi;
extern GameRandom script_random;

std::int32_t PlayerShot::initialize(std::int32_t packed_record, std::int32_t frame,
                                    const Vector3& position, PlayerOption* option, std::int32_t index) {
    select_player(index);
    auto* record = context->player()->shot_record(packed_record);
    field_9c = 1;
    record_index = packed_record;
    timer_1c = 0;
    field_ac = record->damage;
    extent.x = record->width;
    extent.y = record->height;
    field_110 = option;
    byte_114 = 0;
    const auto focused = context->player()->focused_mode();
    flags_3c.focus_view.focused = focused;
    if ((record->anchor & 15) != 0) {
        if (flags_3c.focus_view.focused) {
            field_ac += player_record(0)->clamped_field_9c() * field_ac / 100;
        } else {
            field_ac += player_record(0)->clamped_field_a0() * field_ac / 100;
        }
    }
    field_40 = shot_init_callbacks[record->initialize_callback];
    field_44 = shot_update_callbacks[record->update_callback];
    field_48 = shot_auxiliary_callbacks[record->callback_50];
    field_4c = shot_hit_callbacks[record->hit_callback];
    motion.clear();
    if ((record->anchor & 15) == 0) {
        motion.set_position(position);
    } else if ((record->anchor & 15) == 6) {
        motion.set_position(shot_origin);
    } else {
        Vector3 from_option;
        context->player()->option_previous_fixed((record->anchor & 15) - 1).to_vector3(from_option);
        motion.set_position(from_option);
    }
    if (record->kind == 2) {
        angle_98 = record->angle;
        owner->set_group_count(record->group, 1, 0);
        owner->set_group_shot(record->group, this);
    }
    motion.set_speed(record->speed);
    if (record->angle >= 1000.0f) {
        if ((record->anchor & 15) == 0) {
            motion.set_angle(record->angle);
        } else {
            motion.set_angle(context->player()->option_angle((record->anchor & 15) - 1) +
                script_random.signed_unit() * native_pi / 12.0f);
            motion.set_speed(record->speed + script_random.signed_unit() * 2.0f);
        }
    } else if (record->angle >= 995.0f) {
        if ((record->anchor & 15) == 0) {
            motion.set_angle(record->angle);
        } else {
            motion.set_angle(context->player()->option_angle((record->anchor & 15) - 1));
        }
    } else {
        motion.set_angle(record->angle);
    }
    motion.update_velocity();
    if (record->kind != 4 && record->kind != 5 && record->kind != 6) {
        motion.position_ref().x += record->offset_x - motion.motion_vector().x;
        motion.position_ref().y += record->offset_y - motion.motion_vector().y;
    } else {
        motion.position_ref().x += record->offset_x;
        motion.position_ref().y += record->offset_y;
    }
    field_10c = context->player()->shot_animation_file();
    handle_18 = field_10c->spawn(nullptr, record->animation_script, -1, nullptr);
    auto* animation = handle_18.resolve();
    switch (animation->base.flags.bits_0a.upper_3) {
    case 1:
        animation->set_rotation(record->angle);
        break;
    case 2: {
        Angle angle(record->angle);
        if (static_cast<float>(angle) >= native_negative_pi / 2.0f &&
            static_cast<float>(angle) <= native_pi / 2.0f) {
            animation->set_rotation(static_cast<float>(angle));
            animation->set_scale_x(scalar_math::absolute(animation->scale_x_value()));
        } else {
            animation->set_rotation(static_cast<float>(angle + native_pi));
            animation->set_scale_x(-scalar_math::absolute(animation->scale_x_value()));
        }
        break;
    }
    case 3:
        animation->set_rotation(normalize_angle(record->angle + native_pi));
        break;
    case 4:
        animation->set_rotation(normalize_angle(record->angle + native_pi / 2.0f));
        break;
    case 5:
        animation->set_rotation(normalize_angle(record->angle - native_pi / 2.0f));
        break;
    }
    if (owner->reduced_shot_scale()) {
        extent.x *= 0.8f;
        extent.y *= 0.8f;
        if (record->kind != 2) {
            animation->set_scale_58(0.8f, 0.8f);
        } else {
            animation->set_scale_58(1.0f, 1.0f);
        }
    } else if (record->kind != 2) {
        animation->set_scale_58(1.1f, 1.1f);
    } else {
        animation->set_scale_58(1.0f, 1.0f);
    }
    damage = context->hit_controller()->create_rectangle(motion.position_ref(), extent.x,
        extent.y, static_cast<float>(motion.angle_ref()), 9999999, field_ac);
    if (auto* region = damage.resolve()) {
        region->set_value_b4(1);
        region->set_value_90(state_14);
        region->set_bit6(1);
    }
    flags_3c.bit0_view.bit0 = 1;
    if (field_40 && (this->*field_40)(frame) != 0) {
        retire();
        return -1;
    }
    if (record->sound >= 0) {
        process_sound.request_effect_at(record->sound, motion.position_ref().x);
    }
    animation->vector_5bc = motion.position_ref();
    return 0;
}
} // namespace th20

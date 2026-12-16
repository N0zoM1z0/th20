#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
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
using ShotInitCallback = std::int32_t (ShotInf::*)(std::int32_t);
using ShotUpdateCallback = std::int32_t (ShotInf::*)();
using ShotHitCallback = std::int32_t (ShotInf::*)(const FVector&, const Vector2*, float, float);
extern const ShotInitCallback shot_init_callbacks[];
extern const ShotUpdateCallback shot_update_callbacks[];
extern const std::uint32_t shot_auxiliary_callbacks[];
extern const ShotHitCallback shot_hit_callbacks[];
extern const FVector shot_origin;
extern GameRandom script_random;

std::int32_t ShotInf::initialize(std::int32_t packed_record, std::int32_t frame,
                                    const FVector& position, PlayerOption* option, std::int32_t index) {
    select_player(index);
    auto* record = context->player()->shot_record(packed_record);
    state = player_shot_state::active;
    record_index = packed_record;
    age = 0;
    damage_amount = record->damage;
    extent.x = record->width;
    extent.y = record->height;
    source_option = option;
    piercing = 0;
    const auto focused = context->player()->focused_mode();
    flags.focus_view.focused = focused;
    if ((record->anchor & shot_anchor::option_slot) != 0) {
        if (flags.focus_view.focused) {
            damage_amount += player_record(0)->clamped_focused_shot_damage_bonus() * damage_amount / 100;
        } else {
            damage_amount += player_record(0)->clamped_unfocused_shot_damage_bonus() * damage_amount / 100;
        }
    }
    initialize_callback = shot_init_callbacks[record->initialize_callback];
    update_callback = shot_update_callbacks[record->update_callback];
    auxiliary_callback = shot_auxiliary_callbacks[record->auxiliary_callback];
    hit_callback = shot_hit_callbacks[record->hit_callback];
    motion.clear();
    if ((record->anchor & shot_anchor::option_slot) == 0) {
        motion.set_position(position);
    } else if ((record->anchor & shot_anchor::option_slot) == 6) {
        motion.set_position(shot_origin);
    } else {
        FVector from_option;
        context->player()->option_previous_fixed((record->anchor & shot_anchor::option_slot) - 1).to_vector3(from_option);
        motion.set_position(from_option);
    }
    if (record->kind == 2) {
        beam_record_angle = record->angle;
        owner->set_group_count(record->group, 1, 0);
        owner->set_group_shot(record->group, this);
    }
    motion.set_speed(record->speed);
    if (record->angle >= 1000.0f) {
        if ((record->anchor & shot_anchor::option_slot) == 0) {
            motion.set_angle(record->angle);
        } else {
            motion.set_angle(context->player()->option_angle((record->anchor & shot_anchor::option_slot) - 1) +
                script_random.signed_unit() * constants::pi / 12.0f);
            motion.set_speed(record->speed + script_random.signed_unit() * 2.0f);
        }
    } else if (record->angle >= 995.0f) {
        if ((record->anchor & shot_anchor::option_slot) == 0) {
            motion.set_angle(record->angle);
        } else {
            motion.set_angle(context->player()->option_angle((record->anchor & shot_anchor::option_slot) - 1));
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
    animation_file = context->player()->shot_animation_file();
    animation = animation_file->spawn(nullptr, record->animation_script, -1, nullptr);
    auto* animation = this->animation.resolve();
    switch (animation->base.flags.orientation_bits.auto_rotate_mode) {
    case anm_auto_rotate::face_heading:
        animation->set_rotation(record->angle);
        break;
    case anm_auto_rotate::face_heading_upright: {
        Angle angle(record->angle);
        if (static_cast<float>(angle) >= constants::negative_pi / 2.0f &&
            static_cast<float>(angle) <= constants::pi / 2.0f) {
            animation->set_rotation(static_cast<float>(angle));
            animation->set_scale_x(scalar_math::absolute(animation->scale_x_value()));
        } else {
            animation->set_rotation(static_cast<float>(angle + constants::pi));
            animation->set_scale_x(-scalar_math::absolute(animation->scale_x_value()));
        }
        break;
    }
    case anm_auto_rotate::face_away:
        animation->set_rotation(normalize_angle(record->angle + constants::pi));
        break;
    case anm_auto_rotate::heading_plus_quarter_turn:
        animation->set_rotation(normalize_angle(record->angle + constants::pi / 2.0f));
        break;
    case anm_auto_rotate::heading_minus_quarter_turn:
        animation->set_rotation(normalize_angle(record->angle - constants::pi / 2.0f));
        break;
    }
    if (owner->reduced_shot_scale()) {
        extent.x *= 0.8f;
        extent.y *= 0.8f;
        if (record->kind != 2) {
            animation->set_secondary_scale(0.8f, 0.8f);
        } else {
            animation->set_secondary_scale(1.0f, 1.0f);
        }
    } else if (record->kind != 2) {
        animation->set_secondary_scale(1.1f, 1.1f);
    } else {
        animation->set_secondary_scale(1.0f, 1.0f);
    }
    damage = context->hit_controller()->create_rectangle(motion.position_ref(), extent.x,
        extent.y, static_cast<float>(motion.angle_ref()), 9999999, damage_amount);
    if (auto* region = damage.resolve()) {
        region->set_callback_index(1);
        region->set_shot_id(identifier);
        region->set_marks_enemy(1);
    }
    flags.marker_view.marker = 1;
    if (initialize_callback && (this->*initialize_callback)(frame) != 0) {
        retire();
        return -1;
    }
    if (record->sound >= 0) {
        process_sound.request_effect_at(record->sound, motion.position_ref().x);
    }
    animation->entity_position = motion.position_ref();
    return 0;
}
} // namespace th20

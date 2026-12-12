#include "Enemy.hpp"
#include "Animation.hpp"
#include "Bomb.hpp"
#include "Card.hpp"
#include "EnemyController.hpp"
#include "HitCtrlInf.hpp"
#include "HudGauge.hpp"
#include "MotionMath.hpp"
#include "NativeAnimationHandleRefreshView.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "SoundInf.hpp"
#include "Weapon.hpp"
#include "WeaponStoneInfo.hpp"

namespace th20 {
extern const float native_one, native_two, native_pi_56e0f0;

// The transition and defeat paths both call this original empty hook.
void EnemyPattern::on_secondary_damage() {}

int EnemyState::update_damage() {
    if (!animations[0].handle.resolve()) return 0;
    flags.word_08 &= ~0x10u;
    if (flags.fields_04.bit_12) {
        if (context->bomb_controller()->active() && !((flags.word_04 >> 13) & 1u)) {
            if (field_54 >= 0) {
                field_28 = field_54;
                reinterpret_cast<NativeAnimationHandleRefreshView&>(animations[0].handle)
                    .rebind_animation_44bcd0(field_28);
            }
            flags.word_04 |= 0x2000u;
            flags.fields_00.bit_0 = 1;
        } else if (!context->bomb_controller()->active() && ((flags.word_04 >> 13) & 1u)) {
            if (field_54 >= 0) {
                field_28 = field_58;
                reinterpret_cast<NativeAnimationHandleRefreshView&>(animations[0].handle)
                    .rebind_animation_44bcd0(field_28);
            }
            flags.word_04 &= ~0x2000u;
            flags.fields_00.bit_0 = 0;
        }
    } else if (!context->bomb_controller()->active() && ((flags.word_04 >> 13) & 1u)) {
        if (field_54 >= 0) {
            field_28 = field_58;
            reinterpret_cast<NativeAnimationHandleRefreshView&>(animations[0].handle)
                .rebind_animation_44bcd0(field_28);
        }
        flags.word_04 &= ~0x2000u;
        flags.fields_00.bit_0 = 0;
    }
    if (flags.fields_00.bit_11) {
        int preview_damage = 0;
        int preview_secondary = 0;
        flags.word_04 &= ~0x02000000u;
        if (!flags.fields_00.bit_12) {
            preview_damage = context->hit_controller()->query_damage(
                motion_110.position_ref(), nullptr, 0.0f, bounds_5c.x / native_two,
                &preview_secondary, &vector_6c, 1, entity->identifier_value());
        } else {
            preview_damage = context->hit_controller()->query_damage(
                motion_110.position_ref(), &bounds_5c, field_38, 0.0f,
                &preview_secondary, &vector_6c, 1, entity->identifier_value());
        }
        if (preview_damage && preview_secondary && entity->defeat()) return 1;
    }
    const char* timeout_script = entity->check_timed_phase();
    if (timeout_script) {
        timer_a8 = 0;
        entity->terminate_async();
        entity->reset();
        entity->select(timeout_script);
        if (entity->EclManager::tick(timer_a8.step())) return -1;
    }
    int secondary_damage = 0;
    flags.word_04 &= ~0x20u;
    if (!flags.fields_00.bit_0 && !flags.fields_00.bit_5) {
        int damage = 0;
        if (bounds_5c.x > 0.0f) {
            if (!flags.fields_00.bit_12) {
                damage = context->hit_controller()->query_damage(
                    motion_110.position_ref(), nullptr, 0.0f, bounds_5c.x / native_two,
                    &secondary_damage, &vector_6c, 0, entity->identifier_value());
            } else {
                damage = context->hit_controller()->query_damage(
                    motion_110.position_ref(), &bounds_5c, field_38, 0.0f,
                    &secondary_damage, &vector_6c, 0, entity->identifier_value());
            }
            damage = static_cast<int>(static_cast<float>(damage) * context->player()->clock_scale_value());
            if (flag_04_bit_30()) {
                if (player_record(0)->enemy_damage_bonus() > 0 && damage > 0) {
                    damage = player_record(0)->enemy_damage_bonus() * damage / 100 + damage;
                    weapon_stone_info(0)->passive_weapon()->set_passive(true);
                }
            }
        }
        if (damage_callback) damage += (this->*damage_callback)(damage);
        if (field_48 > 0) {
            damage += field_48;
            field_48 = 0;
        }
        if (context->player()->state_value() == 2 || context->player()->state_value() == 0) damage /= 5;
        if (current_front->has_dialogue()) damage = 0;
        if (damage > 0) {
            if (secondary_damage) {
                int credit = damage >= static_cast<int>(health_ref().get_health())
                    ? static_cast<int>(health_ref().get_health()) +
                      (damage - static_cast<int>(health_ref().get_health())) / 4 : damage;
                context->enemy_controller()->data.field_9c += credit;
            } else {
                context->enemy_controller()->data.field_a0 += damage;
            }
        }
        if (context->bomb_controller()->active() && field_4c < native_one) {
            if (damage != 0 && field_4c <= 0.0f)
                process_sound.request_effect_at(0x24, motion_110.position_ref().x);
            damage = static_cast<int>(static_cast<float>(damage) * field_4c);
        }
        if (damage != 0) {
            player(0)->feedback_value()->extend_enemy_hit_feedback(field_268, 5);
            if (context->card()->reduces_enemy_damage()) damage /= 30;
            {
                if (!flags.fields_00.bit_4 && timer_288.at_most(0)) {
                    health -= damage;
                } else {
                    health.record(damage);
                }
                timer_2a8 = 30;
            }
            const char* life_script = entity->check_life_phase();
            if (life_script) {
                if (secondary_damage) pattern.on_secondary_damage();
                timer_a8 = 0;
                entity->terminate_async();
                entity->reset();
                entity->select(life_script);
                if (entity->EclManager::tick(timer_a8.step())) return -1;
            }
            if (!flags.fields_00.bit_7 && !health.positive()) {
                if (secondary_damage) pattern.on_secondary_damage();
                if (entity->defeat()) return 1;
            }
            flags.word_04 |= 0x20u;
        }
    }
    if (health.forced_end() && entity->defeat()) return 1;
    if (!flags.fields_00.bit_1 && !flags.fields_00.bit_5 && timer_298.at_most(0) &&
        !flags.fields_04.viewport_relative &&
        (context->enemy_controller()->field_c8 == 0 || ((flags.word_04 >> 7) & 1u))) {
        if (collision_callback) {
            (this->*collision_callback)();
        } else {
            int collision;
            if (!flags.fields_00.bit_12) {
                collision = context->player()->collision_circle(motion_110.position_ref(), bounds_64.x / native_two, 0);
            } else {
                Vector3 center;
                Animation* base = animations[0].handle.resolve();
                center.x = 0.0f;
                center.y = 0.0f;
                center.z = 0.0f;
                if (base) rotate_xy(center, center, normalize_angle(base->rotation_z_value() + native_pi_56e0f0 / native_two));
                center += motion_110.position_ref();
                collision = context->player()->collision_rectangle_circle(center, field_38, bounds_64.y, bounds_64.x, 0);
            }
            if (flags.fields_00.bit_9 && collision == 2 && timer_a8 % 6 == 0)
                context->player()->record_bullet_graze(context->player()->position_ref(), 0);
        }
    }
    Animation* animation = animations[0].handle.resolve();
    if (animation) {
        if (field_25c == 0) {
            if (flags.fields_04.bit_15) {
                if (timer_a8 % 4 == 0) {
                    animation->set_secondary_color(0xffff00ffu);
                    animation->base.flags.bits_09.color_mode = 1;
                } else {
                    animation->base.flags.bits_09.color_mode = 0;
                }
            }
            if (((flags.word_04 >> 5) & 1u) && !flags.fields_00.bit_13) {
                animation->set_secondary_color(0xff0000ffu);
                animation->base.flags.bits_09.color_mode = 1;
                field_25c = 4;
                if (field_264 < 0) {
                    if ((((flags.word_04 >> 14) & 1u) || ((flags.word_04 >> 7) & 1u)) &&
                        (!context->card()->active() || !context->card()->flag_3_value()) &&
                        ((context->card()->active() && entity->health_value()->phase_health_value() < 200) ||
                         (!context->card()->active() && entity->health_value()->phase_health_value() < 900))) {
                        process_sound.request_effect_at(0x23, position_ref().x);
                    } else {
                        process_sound.request_effect_at(0x22, position_ref().x);
                    }
                } else {
                    process_sound.request_effect_at(field_264, position_ref().x);
                }
            } else {
                if (timer_a8 % 4 == 0) {
                    if ((((flags.word_04 >> 14) & 1u) || ((flags.word_04 >> 7) & 1u)) &&
                        (!context->card()->active() || !context->card()->flag_3_value()) &&
                        ((context->card()->active() && entity->health_value()->phase_health_value() < 100) ||
                         (!context->card()->active() && entity->health_value()->phase_health_value() < 500))) {
                        animation->set_secondary_color(0xff0000ffu);
                        animation->base.flags.bits_09.color_mode = 1;
                    }
                } else {
                    animation->base.flags.bits_09.color_mode = 0;
                }
            }
        } else {
            animation->base.flags.bits_09.color_mode = 0;
            --field_25c;
        }
    }
    if (timer_2a8.greater_than(0)) timer_2a8--;
    return 0;
}
}

#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "Enemy.hpp"
#include "Animation.hpp"
#include "Bomb.hpp"
#include "Card.hpp"
#include "EnemyController.hpp"
#include "HitCtrlInf.hpp"
#include "HudGauge.hpp"
#include "MotionMath.hpp"
#include "SprtID.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "SoundInf.hpp"
#include "Weapon.hpp"
#include "WeaponStoneInfo.hpp"

namespace th20 {

// The transition and defeat paths both call this original empty hook.
void EnemyPattern::on_secondary_damage() {}

int EnemyState::update_damage() {
    if (!animations[0].handle.resolve()) return 0;
    flags.extra_state_word &= ~enemy_extra_flag::damage_marked;
    if (flags.state_bits.bomb_shield) {
        if (context->bomb_controller()->active() && !((flags.state_word >> enemy_state_flag::bomb_shield_active_bit) & 1u)) {
            if (bomb_animation_script >= 0) {
                base_animation_script = bomb_animation_script;
                animations[0].handle
                    .rebind_animation(base_animation_script);
            }
            flags.state_word |= enemy_state_flag::bomb_shield_active;
            flags.script_bits.hurtbox_disabled = 1;
        } else if (!context->bomb_controller()->active() && ((flags.state_word >> enemy_state_flag::bomb_shield_active_bit) & 1u)) {
            if (bomb_animation_script >= 0) {
                base_animation_script = saved_animation_script;
                animations[0].handle
                    .rebind_animation(base_animation_script);
            }
            flags.state_word &= ~enemy_state_flag::bomb_shield_active;
            flags.script_bits.hurtbox_disabled = 0;
        }
    } else if (!context->bomb_controller()->active() && ((flags.state_word >> enemy_state_flag::bomb_shield_active_bit) & 1u)) {
        if (bomb_animation_script >= 0) {
            base_animation_script = saved_animation_script;
            animations[0].handle
                .rebind_animation(base_animation_script);
        }
        flags.state_word &= ~enemy_state_flag::bomb_shield_active;
        flags.script_bits.hurtbox_disabled = 0;
    }
    if (flags.script_bits.bomb_defeats) {
        int preview_damage = 0;
        int preview_secondary = 0;
        flags.state_word &= ~enemy_state_flag::cleared_on_bomb_check;
        if (!flags.script_bits.rectangular_hitbox) {
            preview_damage = context->hit_controller()->query_damage(
                combined_motion.position_ref(), nullptr, 0.0f, hurtbox_size.x / constants::two,
                &preview_secondary, &damage_source, 1, entity->identifier_value());
        } else {
            preview_damage = context->hit_controller()->query_damage(
                combined_motion.position_ref(), &hurtbox_size, collision_rotation, 0.0f,
                &preview_secondary, &damage_source, 1, entity->identifier_value());
        }
        if (preview_damage && preview_secondary && entity->defeat()) return 1;
    }
    const char* timeout_script = entity->check_timed_phase();
    if (timeout_script) {
        phase_timer = 0;
        entity->terminate_async();
        entity->reset();
        entity->select(timeout_script);
        if (entity->SptInf::tick(phase_timer.step())) return -1;
    }
    int secondary_damage = 0;
    flags.state_word &= ~enemy_state_flag::damaged_this_frame;
    if (!flags.script_bits.hurtbox_disabled && !flags.script_bits.intangible) {
        int damage = 0;
        if (hurtbox_size.x > 0.0f) {
            if (!flags.script_bits.rectangular_hitbox) {
                damage = context->hit_controller()->query_damage(
                    combined_motion.position_ref(), nullptr, 0.0f, hurtbox_size.x / constants::two,
                    &secondary_damage, &damage_source, 0, entity->identifier_value());
            } else {
                damage = context->hit_controller()->query_damage(
                    combined_motion.position_ref(), &hurtbox_size, collision_rotation, 0.0f,
                    &secondary_damage, &damage_source, 0, entity->identifier_value());
            }
            damage = static_cast<int>(static_cast<float>(damage) * context->player()->clock_scale_value());
            if (is_stone_enemy()) {
                if (player_record(0)->enemy_damage_bonus() > 0 && damage > 0) {
                    damage = player_record(0)->enemy_damage_bonus() * damage / 100 + damage;
                    weapon_stone_info(0)->passive_weapon()->set_passive(true);
                }
            }
        }
        if (damage_callback) damage += (this->*damage_callback)(damage);
        if (pending_damage > 0) {
            damage += pending_damage;
            pending_damage = 0;
        }
        if (context->player()->state_value() == player_state::dying || context->player()->state_value() == player_state::respawning) damage /= 5;
        if (current_front->has_dialogue()) damage = 0;
        if (damage > 0) {
            if (secondary_damage) {
                int credit = damage >= static_cast<int>(health_ref().get_health())
                    ? static_cast<int>(health_ref().get_health()) +
                      (damage - static_cast<int>(health_ref().get_health())) / 4 : damage;
                context->enemy_controller()->data.frame_secondary_damage += credit;
            } else {
                context->enemy_controller()->data.frame_damage += damage;
            }
        }
        if (context->bomb_controller()->active() && bomb_damage_scale < constants::one) {
            if (damage != 0 && bomb_damage_scale <= 0.0f)
                process_sound.request_effect_at(sound_effect::enemy_damage_blocked, combined_motion.position_ref().x);
            damage = static_cast<int>(static_cast<float>(damage) * bomb_damage_scale);
        }
        if (damage != 0) {
            player(0)->feedback_value()->extend_enemy_hit_feedback(hit_feedback_amount, 5);
            if (context->card()->reduces_enemy_damage()) damage /= 30;
            {
                if (!flags.script_bits.invincible && invulnerable_timer.at_most(0)) {
                    health -= damage;
                } else {
                    health.record(damage);
                }
                recent_damage_timer = 30;
            }
            const char* life_script = entity->check_life_phase();
            if (life_script) {
                if (secondary_damage) pattern.on_secondary_damage();
                phase_timer = 0;
                entity->terminate_async();
                entity->reset();
                entity->select(life_script);
                if (entity->SptInf::tick(phase_timer.step())) return -1;
            }
            if (!flags.script_bits.immortal && !health.positive()) {
                if (secondary_damage) pattern.on_secondary_damage();
                if (entity->defeat()) return 1;
            }
            flags.state_word |= enemy_state_flag::damaged_this_frame;
        }
    }
    if (health.forced_end() && entity->defeat()) return 1;
    if (!flags.script_bits.hitbox_disabled && !flags.script_bits.intangible && hitbox_disabled_timer.at_most(0) &&
        !flags.state_bits.viewport_relative &&
        (context->enemy_controller()->nonboss_collision_disabled == 0 || ((flags.state_word >> enemy_state_flag::boss_bit) & 1u))) {
        if (collision_callback) {
            (this->*collision_callback)();
        } else {
            int collision;
            if (!flags.script_bits.rectangular_hitbox) {
                collision = context->player()->collision_circle(combined_motion.position_ref(), hitbox_size.x / constants::two, 0);
            } else {
                FVector center;
                SprtInf* base = animations[0].handle.resolve();
                center.x = 0.0f;
                center.y = 0.0f;
                center.z = 0.0f;
                if (base) rotate_xy(center, center, normalize_angle(base->rotation_z_value() + constants::pi / constants::two));
                center += combined_motion.position_ref();
                collision = context->player()->collision_rectangle_circle(center, collision_rotation, hitbox_size.y, hitbox_size.x, 0);
            }
            if (flags.script_bits.grazeable && collision == 2 && phase_timer % 6 == 0)
                context->player()->record_bullet_graze(context->player()->position_ref(), 0);
        }
    }
    SprtInf* animation = animations[0].handle.resolve();
    if (animation) {
        if (damage_flash_timer == 0) {
            if (flags.state_bits.periodic_flash) {
                if (phase_timer % 4 == 0) {
                    animation->set_secondary_color(0xffff00ffu);
                    animation->base.flags.script_bits.color_mode = anm_color_mode::secondary;
                } else {
                    animation->base.flags.script_bits.color_mode = anm_color_mode::primary;
                }
            }
            if (((flags.state_word >> enemy_state_flag::damaged_this_frame_bit) & 1u) && !flags.script_bits.no_damage_flash) {
                animation->set_secondary_color(0xff0000ffu);
                animation->base.flags.script_bits.color_mode = anm_color_mode::secondary;
                damage_flash_timer = 4;
                if (damage_sound < 0) {
                    if ((((flags.state_word >> enemy_state_flag::low_health_warning_bit) & 1u) || ((flags.state_word >> enemy_state_flag::boss_bit) & 1u)) &&
                        (!context->card()->active() || !context->card()->bonus_frozen()) &&
                        ((context->card()->active() && entity->health_value()->phase_health_value() < 200) ||
                         (!context->card()->active() && entity->health_value()->phase_health_value() < 900))) {
                        process_sound.request_effect_at(sound_effect::enemy_damage_low_health, position_ref().x);
                    } else {
                        process_sound.request_effect_at(sound_effect::enemy_damage, position_ref().x);
                    }
                } else {
                    process_sound.request_effect_at(damage_sound, position_ref().x);
                }
            } else {
                if (phase_timer % 4 == 0) {
                    if ((((flags.state_word >> enemy_state_flag::low_health_warning_bit) & 1u) || ((flags.state_word >> enemy_state_flag::boss_bit) & 1u)) &&
                        (!context->card()->active() || !context->card()->bonus_frozen()) &&
                        ((context->card()->active() && entity->health_value()->phase_health_value() < 100) ||
                         (!context->card()->active() && entity->health_value()->phase_health_value() < 500))) {
                        animation->set_secondary_color(0xff0000ffu);
                        animation->base.flags.script_bits.color_mode = anm_color_mode::secondary;
                    }
                } else {
                    animation->base.flags.script_bits.color_mode = anm_color_mode::primary;
                }
            }
        } else {
            animation->base.flags.script_bits.color_mode = anm_color_mode::primary;
            --damage_flash_timer;
        }
    }
    if (recent_damage_timer.greater_than(0)) recent_damage_timer--;
    return 0;
}
}

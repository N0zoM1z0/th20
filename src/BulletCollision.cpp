// Complete original 2,018-byte Bullet collision/graze lifecycle, using
// true typed Player circle/rectangle collisions, real animation handle
// hidden results, time-gated graze rewards, player hit effects and fade.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "ItemResourceOwners.hpp"
#include "BulletCollisionHandle.hpp"
#include "ClockScalar.hpp"
#include "GameRandom.hpp"
#include "WeaponStoneInfo.hpp"
#include "Weapon.hpp"
#include "SoundInf.hpp"

namespace th20 {
extern const FVector bullet_zero_vector;
extern GameRandom script_random, progress_random;
PlayerRecord* player_record(std::int32_t index);
void __fastcall interrupt_handle_label2(const SprtID& handle);
void __fastcall interrupt_handle_label3(const SprtID& handle);
void __fastcall interrupt_sprite_label3(SprtInf* animation);

std::int32_t Bullet::process_collision(std::int32_t mode) {
    std::int32_t result = 0;
    std::int32_t converted_graze = 0;
    animation->set_collision_color_mode(0);
    animation->set_base_position(bullet_zero_vector);
    if (((flags.bits >> bullet_flag::collision_enabled_bit) & 1u) != 0) {
      if (size.x > 0.0f) {
    time_scale = 1.0f;
    if (((flags.bits >> bullet_flag::scaled_collision_bit) & 1u) == 0) {
        if (((flags.bits >> bullet_flag::circular_collision_bit) & 1u) == 0) {
            Player* target = context->player();
            result = target->collision_rectangle(position,size,mode);
        } else {
            Player* target = context->player();
            float unscaled_radius = size.x;
            result = target->collision_circle(position,unscaled_radius,mode);
        }
    } else if (((flags.bits >> bullet_flag::circular_collision_bit) & 1u) == 0) {
        Vector2 extent = size * scale;
        Player* target = context->player();
        result = target->collision_rectangle(position,extent,mode);
    } else {
        Player* target = context->player();
        float radius = size.x * scale;
        result = target->collision_circle(position,radius,mode);
    }
    if (converted_graze != 0 && result == 0) result = 2;
    if (result == 0) {
        graze_absence_timer++;
        if (graze_absence_timer.at_least(60) && graze_charges == 0) {
            graze_charges = 3;
            graze_timer = 0;
        }
    }
    if (result == 1 && collision_cooldown == 0) {
    hit_effect:
        state = bullet_state::hit;
        animation->interrupt(1);
        if (bullet_animation_handle_valid(animation_handle) != 0) {
            animation_handle.interrupt(1);
        }
        if (cancel_script >= 0) {
            SprtGroupInf* file = context->bullet_controller()->animation_file();
            const std::int32_t script = cancel_script;
            SprtInf* effect_animation = file->spawn(nullptr,script,position,0.0f,-1,nullptr).resolve();
            if (((flags.bits >> bullet_flag::effect_mode_bit) & 3u) == 1) {
                interrupt_sprite_label3(effect_animation);
            }
            FVector animation_offset = (velocity * static_cast<float>(default_timer_clock)) * 10.0f;
            effect_animation->interpolate_position(30,6,bullet_zero_vector,animation_offset);
            if (((flags.bits >> bullet_flag::effect_mode_bit) & 3u) == 2) {
                EffectParameters effect;
                effect.position = position;
                effect.color.value = color.value;
                context->effect_info()->spawn_effect(4,effect,0);
            }
        }
    } else {
        if (result == 2) {
        if (graze_charges != 0) {
            if (graze_timer.every(static_cast<std::int32_t>(graze_interval))) {
                Player* target = context->player();
                std::uint32_t graze_color = color.get();
                target->record_bullet_graze(position,graze_color);
                graze_timer = 0;
                --graze_charges;
                if (player_record(0)->graze_enabled()) {
                    player_record(0)->add_bullet_graze(1);
                    if (player_record(0)->bullet_graze_count() > 22 && collision_cooldown == 0) {
                        weapon_stone_info(0)->passive_weapon()->set_passive(1);
                        if (player_record(0)->passive_uses_main_stone_value() != 0) {
                            PlayerRecord* r=player_record(0);
                            std::uint32_t choice=script_random.next() % 10 + 7;
                            r->set_bullet_graze(choice);
                        } else {
                            PlayerRecord* r=player_record(0);
                            std::uint32_t choice=script_random.next() % 10;
                            r->set_bullet_graze(choice);
                        }
                        goto hit_effect;
                    }
                }
            }
        }
        graze_timer++;
        graze_contact_timer++;
        graze_absence_timer = 0;
        if (((command_flags.words.high >> bullet_command_flag_high::graze_visuals_suppressed_bit) & 1u) == 0) {
            if (graze_contact_timer.at_most(1)) interrupt_handle_label2(animation_handle);
            std::int32_t alpha = 208 - (graze_contact_timer * 2);
            if (alpha > 255) alpha = 255;
            if (alpha < 96) alpha = 96;
            animation->set_collision_color_mode(1);
            animation->set_tint_channels(0xff,static_cast<std::uint8_t>(alpha),0x80,0xff);
            const float y = progress_random.signed_range(1.0f);
            const float x = progress_random.signed_range(1.0f);
            FVector random_offset(x,y,0.0f);
            animation->set_base_position(random_offset);
        }
        } else {
            if (graze_contact_timer != 0) interrupt_handle_label3(animation_handle);
            graze_contact_timer = 0;
        }
    }
      }
    }
    return result;
}
} // namespace th20

#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "Player.hpp"
#include "PlayerShotRecord.hpp"
#include "HitCtrlInf.hpp"
#include "SoundInf.hpp"
namespace th20 {
void __fastcall cancel_animation_handle(const SprtID&);
void shot_hit_notification(std::int32_t);
std::int32_t ShotInf::hit_explosion(const FVector&, const Vector2*, float, float) {
    auto* record=context->player()->shot_record(record_index);
    auto* region=context->hit_controller()->find(context->hit_controller()->create_circle(
        motion.position_ref(),24.0f,1.0f,16,record->damage));
    if (!region) return 0;
    region->set_hit_interval(2);
    region->set_speed(0.3f);
    region->set_beam_angle(constants::negative_pi/constants::two);
    region->set_marks_enemy(1);
    cancel_animation_handle(animation_handle());
    state=player_shot_state::expiring;
    region=damage.resolve();
    if (!region) return 0;
    region->retire();
    damage=0;
    auto& movement=motion; movement.set_speed(0.3f);
    region->set_motion(motion);
    process_sound.request_effect_at(sound_effect::missile_explosion,motion.position_ref().x);
    shot_hit_notification(200);
    return damage_amount;
}
std::int32_t ShotInf::hit_expanding_explosion(const FVector&, const Vector2*, float, float) {
    auto* record=context->player()->shot_record(record_index);
    auto* region=context->hit_controller()->find(context->hit_controller()->create_circle(
        motion.position_ref(),24.0f,record->hit_radius_growth,20,record->damage));
    if (!region) return 0;
    region->set_hit_interval(4);
    region->set_marks_enemy(1);
    cancel_animation_handle(animation_handle());
    state=player_shot_state::expiring;
    auto& movement=motion; movement.set_speed(2.0f);
    region->set_motion(motion);
    region=damage.resolve();
    if (!region) return 0;
    region->retire();
    damage=0;
    process_sound.request_effect_at(sound_effect::missile_explosion,motion.position_ref().x);
    return damage_amount;
}
}

#include "Player.hpp"
#include "PlayerShotRecord.hpp"
#include "HitCtrlInf.hpp"
#include "SoundInf.hpp"
namespace th20 {
extern const float native_negative_pi, native_two;
void __fastcall cancel_animation_handle(const AnimationHandle&);
void shot_hit_notification(std::int32_t);
std::int32_t PlayerShot::hit_explosion(const Vector3&, const Vector2*, float, float) {
    auto* record=context->player()->shot_record(record_index);
    auto* region=context->hit_controller()->find(context->hit_controller()->create_circle(
        motion.position_ref(),24.0f,1.0f,16,record->damage));
    if (!region) return 0;
    region->set_value_a0(2);
    region->set_speed(0.3f);
    region->set_beam_angle(native_negative_pi/native_two);
    region->set_bit6(1);
    cancel_animation_handle(animation_handle());
    field_9c=2;
    region=damage.resolve();
    if (!region) return 0;
    region->retire();
    damage=0;
    auto& movement=motion; movement.set_speed(0.3f);
    region->set_motion(motion);
    process_sound.request_effect_at(65,motion.position_ref().x);
    shot_hit_notification(200);
    return field_ac;
}
std::int32_t PlayerShot::hit_expanding_explosion(const Vector3&, const Vector2*, float, float) {
    auto* record=context->player()->shot_record(record_index);
    auto* region=context->hit_controller()->find(context->hit_controller()->create_circle(
        motion.position_ref(),24.0f,record->hit_radius_growth,20,record->damage));
    if (!region) return 0;
    region->set_value_a0(4);
    region->set_bit6(1);
    cancel_animation_handle(animation_handle());
    field_9c=2;
    auto& movement=motion; movement.set_speed(2.0f);
    region->set_motion(motion);
    region=damage.resolve();
    if (!region) return 0;
    region->retire();
    damage=0;
    process_sound.request_effect_at(65,motion.position_ref().x);
    return field_ac;
}
}

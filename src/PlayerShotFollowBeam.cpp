#include "Player.hpp"
#include "PlayerShotBeam.hpp"
#include "PlayerShotRecord.hpp"
#include "DamageRegion.hpp"
#include "WeaponStoneInfo.hpp"
#include "SoundInf.hpp"
#include "ShotData.hpp"
#include "HudGauge.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
namespace th20 {
extern const float beam_growth;
void __fastcall cancel_animation_handle(const AnimationHandle&);
void __fastcall cancel_animation_handle_mode3(const AnimationHandle&);
std::int32_t PlayerShot::update_follow_beam() {
    auto* record=context->player()->shot_record(record_index);
    Vector3 position,offset;
    if (field_110) field_110->previous_fixed_ref().to_vector3(position);
    else position=context->player()->position_ref();
    { auto& movement=motion; movement.set_position(position); }
    { auto& movement=motion; movement.add_position({record->offset_x,record->offset_y,0.0f}); }
    Angle current=motion.angle_ref();
    Angle desired(record->angle);
    if (scalar_math::absolute(static_cast<float>(current-desired))>0.001f) {
        auto& movement=motion;
        movement.set_angle(static_cast<float>((desired-current)*0.4f+current));
    } else {
        auto& movement=motion; movement.set_angle(static_cast<float>(desired));
    }
    if (field_9c==2) return 0;
    process_sound.set_effect_pan_at(20,context->player()->position_ref().x);
    if (extent.x<512.0f) {
        extent.x+=beam_growth;
        auto* region=damage.resolve();
        if (region) region->set_length(extent.x);
    }
    polar(offset,static_cast<float>(motion.angle_ref()),extent.x/2.0f);
    position+=offset;
    position.z=0.0f;
    auto* animation=animation_handle().resolve();
    if (animation) {
        animation->set_width(extent.x);
        animation->set_beam_fraction(extent.x/512.0f);
    }
    auto* region=damage.resolve();
    if (region) {
        region->set_position(position);
        region->set_damage(record->damage);
        region->set_beam_angle(static_cast<float>(motion.angle_ref()));
    }
    if (field_a4==0 && field_9c==1 && field_a8==1) {
        cancel_animation_handle_mode3(animation_handle());
        field_a8=0;
    }
    if (field_9c==1) {
        if (record->beam_lifetime==0 && owner->shot_frame()<0) goto retire_beam;
        if (context->player()->state_value()==2) goto retire_beam;
        if (context->player()->state_value()==4) goto retire_beam;
        if (owner->flag0_value()) goto retire_beam;
        if (current_front && current_front->has_dialogue()) goto retire_beam;
        if (!context->enemy_controller()) goto retire_beam;
        if (record->beam_lifetime>0) {
            auto& timer=timer_1c;
            if (timer.at_least(record->beam_lifetime)) goto retire_beam;
        }
        if (field_110) {
            if (!beam_record_available(player(0)->shot_data_value(),field_110->slot_index()+1,
                                       weapon_stone_info(0)->shot_script_index())) goto retire_beam;
        }
        if (weapon_stone_info(0)->beam_suppressed()) goto retire_beam;
        goto complete_frame;
retire_beam:
        auto* region=damage.resolve();
        if (region) region->retire();
        field_9c=2;
        cancel_animation_handle(animation_handle());
        auto* controller=owner; controller->set_group_count(record->group,0,0);
        process_sound.cancel_effect(20);
    }
complete_frame:
    field_a4=0;
    return 0;
}
}

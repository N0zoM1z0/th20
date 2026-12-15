#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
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
void __fastcall cancel_animation_handle(const SprtID&);
void __fastcall cancel_animation_handle_mode3(const SprtID&);
std::int32_t ShotInf::update_follow_beam() {
    auto* record=context->player()->shot_record(record_index);
    FVector position,offset;
    if (source_option) source_option->previous_fixed_ref().to_vector3(position);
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
    if (state==player_shot_state::expiring) return 0;
    process_sound.set_effect_pan_at(sound_effect::player_beam_loop,context->player()->position_ref().x);
    if (extent.x<512.0f) {
        extent.x+=18.0f;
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
    if (hit_this_frame==0 && state==player_shot_state::active && contact_active==1) {
        cancel_animation_handle_mode3(animation_handle());
        contact_active=0;
    }
    if (state==player_shot_state::active) {
        if (record->beam_lifetime==0 && owner->shot_frame()<0) goto retire_beam;
        if (context->player()->state_value()==player_state::dying) goto retire_beam;
        if (context->player()->state_value()==player_state::deathbomb_window) goto retire_beam;
        if (owner->options_rebuilt()) goto retire_beam;
        if (current_front && current_front->has_dialogue()) goto retire_beam;
        if (!context->enemy_controller()) goto retire_beam;
        if (record->beam_lifetime>0) {
            auto& timer=age;
            if (timer.at_least(record->beam_lifetime)) goto retire_beam;
        }
        if (source_option) {
            if (!beam_record_available(player(0)->shot_data_value(),source_option->slot_index()+1,
                                       weapon_stone_info(0)->shot_script_index())) goto retire_beam;
        }
        if (weapon_stone_info(0)->beam_suppressed()) goto retire_beam;
        goto complete_frame;
retire_beam:
        auto* region=damage.resolve();
        if (region) region->retire();
        state=player_shot_state::expiring;
        cancel_animation_handle(animation_handle());
        auto* controller=owner; controller->set_group_count(record->group,0,0);
        process_sound.cancel_effect(sound_effect::player_beam_loop);
    }
complete_frame:
    hit_this_frame=0;
    return 0;
}
}

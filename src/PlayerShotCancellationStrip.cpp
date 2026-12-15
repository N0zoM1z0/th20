#include "SystemProtocol.hpp"
#include "Player.hpp"
#include "PlayerShotRecord.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "SoundInf.hpp"
#include "MotionMath.hpp"
namespace th20 {
void __fastcall cancel_animation_handle_mode2(const SprtID&);
std::int32_t ShotInf::update_cancellation_strip() {
    auto* record=context->player()->shot_record(record_index);
    if (auto& clock=age; clock.equals(record->cancellation_frame)) {
        auto& stopped=motion; stopped.set_speed(0.0f);
        auto& frozen=motion; frozen.set_frozen(1);
        cancel_animation_handle_mode2(animation);
        process_sound.request_effect_at(sound_effect::shot_burst,player_index==0?-100.0f:100.0f);
    } else if (auto& clock=age; clock.greater_than(record->cancellation_frame)) {
        if (auto& clock=age; clock.at_most(record->cancellation_frame+10)) {
            FVector displacement;
            rotate_xy(displacement,{4.0f,0.0f,0.0f},static_cast<float>(motion.angle_ref()));
            { auto& movement=motion; movement.add_position(displacement); }
        }
    }
    if (auto& clock=age; clock.at_least(record->cancellation_frame+10)) {
        if (auto& clock=age; clock.less_than(record->cancellation_frame+20)) {
            FVector dimensions{24.0f,56.0f,0.0f};
            auto* bullets=context->bullet_controller();
            bullets->cancel_in_rectangle(motion.position_ref(),dimensions,static_cast<float>(motion.angle_ref()),0,0);
            auto* lasers=context->laser_controller();
            lasers->cancel_in_rectangle(motion.position_ref(),dimensions,static_cast<float>(motion.angle_ref()),0,1);
        }
    }
    return 0;
}
}

#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
#include "Player.hpp"
#include "PlayerShotRecord.hpp"
#include "PlayerShotFrame.hpp"
#include "SprtCtrlInf.hpp"
#include "DamageRegion.hpp"
#include "ScalarMath.hpp"
namespace th20 {
void __fastcall cancel_animation_handle(const SprtID& handle);
std::int32_t ShotInf::update() {
    auto* record=context->player()->shot_record(record_index);
    if (record->animation_end_frame>0) {
        if (age.at_least(record->animation_end_frame)) {
            cancel_animation_handle(animation);
            age=-999;
        }
    }
    if (update_callback && (this->*update_callback)()!=0) {
        retire();
        return -1;
    }
    if (state!=player_shot_state::expiring) {
        motion.advance_angle(record->angular_velocity);
        motion.accelerate(record->acceleration);
    }
    motion.update();
    auto* animation=current_animation_pool->getSprt(this->animation.value);
    if (!animation) {
        retire();
        return -1;
    }
    if (record->kind!=2 && record->kind!=8) {
        FVector corners[4];
        animation->project_corners(corners);
        if (age.at_least(15) && shot_corners_outside_view(corners,player_index)) {
            retire();
            return -1;
        }
    }
    if (damage.get()!=0 && (flags.bits&player_shot_flag::syncs_damage_region)!=0) {
        auto* region=damage.resolve();
        if (region) {
            region->set_position(motion.position_ref());
            region->set_angle(static_cast<float>(motion.angle_ref()));
            region->set_dimensions(extent);
            region->set_damage(damage_amount);
        }
    }
    animation->entity_position=motion.position_ref();
    switch (animation->base.flags.orientation_bits.auto_rotate_mode) {
    case anm_auto_rotate::face_heading:
        animation->set_rotation(static_cast<float>(motion.angle_ref()));
        break;
    case anm_auto_rotate::face_heading_upright: {
        Angle angle=motion.angle_ref();
        if (static_cast<float>(angle)>=constants::negative_pi/2.0f &&
            static_cast<float>(angle)<=constants::pi/2.0f) {
            animation->set_rotation(static_cast<float>(angle));
            animation->set_scale_x(scalar_math::absolute(animation->scale_x_value()));
        } else {
            animation->set_rotation(static_cast<float>(angle+constants::pi));
            animation->set_scale_x(-scalar_math::absolute(animation->scale_x_value()));
        }
        break;
    }
    case anm_auto_rotate::face_away: {
        auto& direction=motion.angle_ref();
        animation->set_rotation(normalize_angle(static_cast<float>(direction+constants::pi)));
        break;
    }
    case anm_auto_rotate::heading_plus_quarter_turn: {
        auto& direction=motion.angle_ref();
        animation->set_rotation(normalize_angle(static_cast<float>(direction+constants::pi/2.0f)));
        break;
    }
    case anm_auto_rotate::heading_minus_quarter_turn: {
        auto& direction=motion.angle_ref();
        animation->set_rotation(normalize_angle(static_cast<float>(direction-constants::pi/2.0f)));
        break;
    }
    }
    age++;
    return 0;
}
}

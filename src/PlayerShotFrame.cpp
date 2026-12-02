#include "Player.hpp"
#include "PlayerShotRecord.hpp"
#include "PlayerShotFrame.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DamageRegion.hpp"
#include "ScalarMath.hpp"
namespace th20 {
extern const float native_pi, native_negative_pi;
void __fastcall cancel_animation_handle(const AnimationHandle& handle);
std::int32_t PlayerShot::update() {
    auto* record=context->player()->shot_record(record_index);
    if (record->animation_end_frame>0) {
        if (timer_1c.at_least(record->animation_end_frame)) {
            cancel_animation_handle(handle_18);
            timer_1c=-999;
        }
    }
    if (field_44 && (this->*field_44)()!=0) {
        retire();
        return -1;
    }
    if (field_9c!=2) {
        motion.advance_angle(record->angular_velocity);
        motion.accelerate(record->acceleration);
    }
    motion.update();
    auto* animation=current_animation_pool->resolve_handle(handle_18.value);
    if (!animation) {
        retire();
        return -1;
    }
    if (record->kind!=2 && record->kind!=8) {
        Vector3 corners[4];
        animation->project_corners(corners);
        if (timer_1c.at_least(15) && shot_corners_outside_view(corners,player_index)) {
            retire();
            return -1;
        }
    }
    if (damage.get()!=0 && (flags_3c.bits&1)!=0) {
        auto* region=damage.resolve();
        if (region) {
            region->set_position(motion.position_ref());
            region->set_angle(static_cast<float>(motion.angle_ref()));
            region->set_dimensions(extent);
            region->set_damage(field_ac);
        }
    }
    animation->vector_5bc=motion.position_ref();
    switch (animation->base.flags.bits_0a.upper_3) {
    case 1:
        animation->set_rotation(static_cast<float>(motion.angle_ref()));
        break;
    case 2: {
        Angle angle=motion.angle_ref();
        if (static_cast<float>(angle)>=native_negative_pi/2.0f &&
            static_cast<float>(angle)<=native_pi/2.0f) {
            animation->set_rotation(static_cast<float>(angle));
            animation->set_scale_x(scalar_math::absolute(animation->scale_x_value()));
        } else {
            animation->set_rotation(static_cast<float>(angle+native_pi));
            animation->set_scale_x(-scalar_math::absolute(animation->scale_x_value()));
        }
        break;
    }
    case 3: {
        auto& direction=motion.angle_ref();
        animation->set_rotation(normalize_angle(static_cast<float>(direction+native_pi)));
        break;
    }
    case 4: {
        auto& direction=motion.angle_ref();
        animation->set_rotation(normalize_angle(static_cast<float>(direction+native_pi/2.0f)));
        break;
    }
    case 5: {
        auto& direction=motion.angle_ref();
        animation->set_rotation(normalize_angle(static_cast<float>(direction-native_pi/2.0f)));
        break;
    }
    }
    timer_1c++;
    return 0;
}
}

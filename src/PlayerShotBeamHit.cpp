#include "FloatConstants.hpp"
#include "Player.hpp"
#include "PlayerShotRecord.hpp"
#include "AnimationFile.hpp"
#include "Animation.hpp"
#include "DamageRegion.hpp"
#include "ItemResourceOwners.hpp"
#include "CollisionGeometry.hpp"
#include "MotionMath.hpp"
#include "BulletVelocityMagnitude.hpp"
#include "ScalarMath.hpp"
namespace th20 {
extern const FVector shot_origin;
void __fastcall cancel_animation_handle_mode2(const SprtID&);
void shot_hit_notification(std::int32_t value);
namespace geometry {
void beam_circle_intersections(float&,float&,const FVector&,float,const FVector&,float);
}
std::int32_t ShotInf::hit_beam(const FVector& position,const Vector2* size,float direction,float radius) {
    auto* record=context->player()->shot_record(record_index);
    hit_this_frame=1;
    if (contact_active==0) {
        cancel_animation_handle_mode2(animation_handle());
        contact_active=1;
    }
    if (size==nullptr) {
        auto* region=damage.resolve();
        if (region==nullptr) return 0;
        float entry,exit;
        geometry::beam_circle_intersections(entry,exit,motion.position_ref(),
            static_cast<float>(motion.angle_ref()),position,region->width_value()/constants::two+radius);
        extent.x=entry+8.0f;
        if (extent.x<0.0f) extent.x=0.0f;
        region->set_length(extent.x);
    } else {
        FVector entry,exit;
        auto* region=damage.resolve();
        if (region==nullptr) return 0;
        if (geometry::line_rectangle_intersections(entry,exit,motion.position_ref(),
            static_cast<float>(motion.angle_ref()),position.x,position.y,
            size->x+region->width_value(),size->y+region->width_value(),direction)) {
            if (scalar_math::absolute(angle_difference(
                geometry::direction_xy(motion.position_ref(),entry),
                static_cast<float>(motion.angle_ref()))) < constants::pi/constants::two) {
                entry-=motion.position_ref();
                extent.x=bullet_velocity_magnitude(entry)+8.0f;
            } else {
                extent.x=0.0f+constants::eight;
            }
            if (extent.x<0.0f) extent.x=0.0f;
            region->set_length(extent.x);
        } else {
            FVector offset=position;
            offset-=motion.position_ref();
            extent.x=bullet_velocity_magnitude(offset)-24.0f;
            if (extent.x<0.0f) extent.x=0.0f;
            region->set_length(extent.x+16.0f);
        }
    }

    if (timer_ref().every(2)) {
        FVector effect_position,effect_motion;
        polar(effect_position,static_cast<float>(motion.angle_ref()),extent.x);
        effect_position+=motion;
        polar(effect_motion,static_cast<float>(motion.angle_ref()),64.0f);
        effect_position.z=0.0f;
        effect_motion.z=0.0f;
        SprtID effect;
        {
            effect=animation_file->spawn(nullptr,record->hit_effect_script,effect_position,0.0f,-1,nullptr);
            context->effect_info()->publish_handle(effect.value);
        }
        effect.set_rotation(static_cast<float>(motion.angle_ref()));
        effect.resolve()->interpolate_position(20,4,shot_origin,effect_motion);
    }
    if (timer_ref().every(4)) {
        shot_hit_notification(100);
        auto* region=damage.resolve();
        return region ? region->damage_value() : 0;
    }
    return 0;
}
}

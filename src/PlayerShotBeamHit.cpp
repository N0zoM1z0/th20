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
extern const float native_two, native_pi;
extern const float native_eight_56d7bc;
extern const Vector3 shot_origin;
void __fastcall cancel_animation_handle_mode2(const AnimationHandle&);
void shot_hit_notification(std::int32_t value);
namespace geometry {
void beam_circle_intersections(float&,float&,const Vector3&,float,const Vector3&,float);
}
std::int32_t PlayerShot::hit_beam(const Vector3& position,const Vector2* size,float direction,float radius) {
    auto* record=context->player()->shot_record(record_index);
    field_a4=1;
    if (field_a8==0) {
        cancel_animation_handle_mode2(animation_handle());
        field_a8=1;
    }
    if (size==nullptr) {
        auto* region=damage.resolve();
        if (region==nullptr) return 0;
        float entry,exit;
        geometry::beam_circle_intersections(entry,exit,motion.position_ref(),
            static_cast<float>(motion.angle_ref()),position,region->width_value()/native_two+radius);
        extent.x=entry+8.0f;
        if (extent.x<0.0f) extent.x=0.0f;
        region->set_length(extent.x);
    } else {
        Vector3 entry,exit;
        auto* region=damage.resolve();
        if (region==nullptr) return 0;
        if (geometry::line_rectangle_intersections(entry,exit,motion.position_ref(),
            static_cast<float>(motion.angle_ref()),position.x,position.y,
            size->x+region->width_value(),size->y+region->width_value(),direction)) {
            if (scalar_math::absolute(angle_difference(
                geometry::direction_xy(motion.position_ref(),entry),
                static_cast<float>(motion.angle_ref()))) < native_pi/native_two) {
                entry-=motion.position_ref();
                extent.x=bullet_velocity_magnitude(entry)+8.0f;
            } else {
                extent.x=0.0f+native_eight_56d7bc;
            }
            if (extent.x<0.0f) extent.x=0.0f;
            region->set_length(extent.x);
        } else {
            Vector3 offset=position;
            offset-=motion.position_ref();
            extent.x=bullet_velocity_magnitude(offset)-24.0f;
            if (extent.x<0.0f) extent.x=0.0f;
            region->set_length(extent.x+16.0f);
        }
    }

    if (timer_ref().every(2)) {
        Vector3 effect_position,effect_motion;
        polar(effect_position,static_cast<float>(motion.angle_ref()),extent.x);
        effect_position+=motion;
        polar(effect_motion,static_cast<float>(motion.angle_ref()),64.0f);
        effect_position.z=0.0f;
        effect_motion.z=0.0f;
        AnimationHandle effect;
        {
            effect=field_10c->spawn(nullptr,record->word_2e,effect_position,0.0f,-1,nullptr);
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

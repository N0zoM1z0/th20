#include "Animation.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DamageRegion.hpp"
#include "CollisionGeometry.hpp"
namespace th20 {
float DamageRegion::width_value() const { return dimensions.y; }
void AnimationPoolOwner::set_handle_rotation(std::uint32_t index,float value) {
    auto* animation=resolve_handle(index);
    if (!animation) return;
    animation->set_rotation_z(value);
}
void AnimationHandle::set_rotation(float value) { current_animation_pool->set_handle_rotation(this->value,value); }
namespace geometry {
int line_circle_intersections(float&,float&,const Vector3&,float,const Vector3&,float);
void beam_circle_intersections(float& entry,float& exit,const Vector3& origin,float direction,
                               const Vector3& center,float radius) {
    line_circle_intersections(entry,exit,origin,direction,center,radius);
}
}
}

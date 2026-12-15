#include "Animation.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DamageRegion.hpp"
#include "CollisionGeometry.hpp"
namespace th20 {
float HitInf::width_value() const { return dimensions.y; }
void AnimationPoolOwner::set_handle_rotation(std::uint32_t index,float value) {
    auto* animation=resolve_handle(index);
    if (!animation) return;
    animation->set_rotation_z(value);
}
void AnimationHandle::set_rotation(float value) { current_animation_pool->set_handle_rotation(this->value,value); }
namespace geometry {
int line_circle_intersections(float&,float&,const FVector&,float,const FVector&,float);
void beam_circle_intersections(float& entry,float& exit,const FVector& origin,float direction,
                               const FVector& center,float radius) {
    line_circle_intersections(entry,exit,origin,direction,center,radius);
}
}
}

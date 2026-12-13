#include "AnimationHandle.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Animation.hpp"

namespace th20 {

// The handle operation updates the scale lanes without setting the
// dirty-state bit used by the separate direct Animation setter.
void AnimationPoolOwner::set_handle_scale(std::uint32_t index, float x, float y) {
    Animation* animation = resolve_handle(index);
    if (animation == nullptr) return;
    animation->base.vector_50.x = x;
    animation->base.vector_50.y = y;
}

void AnimationHandle::set_scale(float x, float y) {
    current_animation_pool->set_handle_scale(value, x, y);
}

void AnimationPoolOwner::set_handle_scale_58(std::uint32_t index, float x, float y) {
    Animation* animation = resolve_handle(index);
    if (animation == nullptr) return;
    animation->base.vector_58.x = x;
    animation->base.vector_58.y = y;
}

void AnimationHandle::set_scale_58(float x, float y) {
    current_animation_pool->set_handle_scale_58(value, x, y);
}

float AnimationHandle::scale_x() {
    return resolve_or_resident_44cf10()->scale_x_value();
}

float AnimationHandle::scale_y() {
    return resolve_or_resident_44cf10()->scale_y_value();
}

} // namespace th20

#include "AnimationHandle.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"

namespace th20 {

// The handle operation updates the scale lanes without setting the
// dirty-state bit used by the separate direct SprtInf setter.
void SprtCtrlInf::set_handle_scale(std::uint32_t index, float x, float y) {
    SprtInf* animation = getSprt(index);
    if (animation == nullptr) return;
    animation->base.scale.x = x;
    animation->base.scale.y = y;
}

void SprtID::set_scale(float x, float y) {
    current_animation_pool->set_handle_scale(value, x, y);
}

void SprtCtrlInf::set_handle_secondary_scale(std::uint32_t index, float x, float y) {
    SprtInf* animation = getSprt(index);
    if (animation == nullptr) return;
    animation->base.secondary_scale.x = x;
    animation->base.secondary_scale.y = y;
}

void SprtID::set_secondary_scale(float x, float y) {
    current_animation_pool->set_handle_secondary_scale(value, x, y);
}

float SprtID::scale_x() {
    return resolve_or_resident()->scale_x_value();
}

float SprtID::scale_y() {
    return resolve_or_resident()->scale_y_value();
}

} // namespace th20

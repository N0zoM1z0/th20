#include "AnimationHandle.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Animation.hpp"

namespace th20 {

void SprtID::clear_flag0_recursively() {
    SprtInf* animation = current_animation_pool->resolve_handle(value);
    if (!animation)
        return;
    animation->clear_flag0_recursively();
}


} // namespace th20

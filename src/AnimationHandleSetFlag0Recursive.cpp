#include "AnimationHandle.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Animation.hpp"

namespace th20 {

void AnimationHandle::set_flag0_recursively() {
    SprtInf* animation = current_animation_pool->resolve_handle(value);
    if (!animation)
        return;
    animation->set_flag0_recursively();
}

} // namespace th20

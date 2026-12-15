#include "AnimationHandle.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"

namespace th20 {

void SprtID::set_flag0_recursively() {
    SprtInf* animation = current_animation_pool->getSprt(value);
    if (!animation)
        return;
    animation->set_flag0_recursively();
}

} // namespace th20

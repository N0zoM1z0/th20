#include "AnimationHandle.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"

namespace th20 {

void SprtID::enable_drawing_recursively() {
    SprtInf* animation = current_animation_pool->getSprt(value);
    if (!animation)
        return;
    animation->enable_drawing_recursively();
}

} // namespace th20

#include "StageResource.hpp"

namespace th20 {

void StageResourceOwner::interrupt_animations(std::int32_t event) {
    if (primitive_animations != nullptr) {
        Animation* animation = primitive_animations;
        for (std::int32_t index = 0; index < file->animation_count; ++index) {
            animation->activate_display(event);
            ++animation;
        }
    }
    for (std::int32_t index = 0; index < 8; ++index) {
        script_state.animations[index].activate_display(event);
    }
}

} // namespace th20

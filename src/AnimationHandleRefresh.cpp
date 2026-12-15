// SprtID animation rebind. previous_file() reads the file slot at
// AnimationBase+0x18, unlike SprtInf::animation_file(), which reads +0x1C.
#include "Animation.hpp"
#include "SprtID.hpp"
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include <cstdint>
namespace th20 {
SprtGroupInf* SprtInf::previous_file() {
    return current_animation_pool->file_by_index(base.script_file_id);
}
void SprtID::rebind_animation(std::int32_t script) {
    SprtInf* previous=current_animation_pool->getSprt(value);
    if (previous!=nullptr) {
        SprtGroupInf* file=previous->previous_file();
        previous->stop();
        *this=file->spawn(nullptr,script,-1,nullptr);
        previous->base.script_file_id=file->file_index();
        previous->base.sprite_file_id=file->file_index();
    }
}
void SprtID::apply_previous_file_sprite(std::int32_t script) {
    SprtInf* animation = current_animation_pool->getSprt(value);
    if (animation != nullptr) {
        SprtGroupInf* file = animation->previous_file();
        file->apply_sprite_forward(animation, script);
    }
}
}

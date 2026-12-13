// Original 118B Animation handle rebind; native 29B alternate file-slot owner.
// The original reads AnimationBase+0x18, distinct from already exact 29B
// Animation::animation_file() which reads the OTHER original slot +0x1C.
// Local derived views add NO storage or synthetic member fields.
#include "Animation.hpp"
#include "NativeAnimationLegacyFileView.hpp"
#include "NativeAnimationHandleRefreshView.hpp"
#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Identifier32.hpp"
#include <cstdint>
namespace th20 {
AnimationFile* NativeAnimationLegacyFileView::previous_file_437470() {
    return current_animation_pool->file_by_index(base.field_18);
}
void NativeAnimationHandleRefreshView::rebind_animation_44bcd0(std::int32_t script) {
    Animation* previous=current_animation_pool->resolve_handle(handle.value);
    if (previous!=nullptr) {
        AnimationFile* file=static_cast<NativeAnimationLegacyFileView*>(previous)->previous_file_437470();
        previous->stop();
        handle=file->spawn(nullptr,script,-1,nullptr);
        previous->base.field_18=reinterpret_cast<const Identifier32*>(file)->get();
        previous->base.field_1c=reinterpret_cast<const Identifier32*>(file)->get();
    }
}
void AnimationHandle::apply_previous_file_sprite(std::int32_t script) {
    Animation* animation = current_animation_pool->resolve_handle(value);
    if (animation != nullptr) {
        AnimationFile* file = static_cast<NativeAnimationLegacyFileView*>(animation)->previous_file_437470();
        file->apply_sprite_forward(animation, script);
    }
}
}

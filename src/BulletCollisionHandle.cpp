// Animation-handle resolution and validity test used by bullet collision.
#include "BulletCollisionHandle.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"

namespace th20 {
SprtInf* SprtID::resolve() {
    SprtInf* animation = current_animation_pool->getSprt(value);
    if (animation == nullptr) value = 0;
    return animation;
}
std::int32_t __fastcall bullet_animation_handle_valid(SprtID& handle) {
    return handle.resolve() != nullptr;
}
} // namespace th20

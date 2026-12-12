#include "NativeAnimationReadView.hpp"

namespace th20 {

std::uint8_t NativeAnimationReadView::color_alpha_44c650() const {
    return base.channels_490.alpha;
}

Vector3& NativeAnimationReadView::vector_484_44cb00() {
    return base.vector_484;
}

const Vector3& AnimationHandle::render_position() {
    return reinterpret_cast<NativeAnimationReadView*>(resolve_or_resident_44cf10())->vector_484_44cb00();
}

const Vector3& AnimationHandle::script_position() {
    return resolve_or_resident_44cf10()->position_ref();
}

Vector3& AnimationHandle::world_position(Vector3& output) {
    Animation* animation = resolve_or_resident_44cf10();
    return animation->position(output);
}
}

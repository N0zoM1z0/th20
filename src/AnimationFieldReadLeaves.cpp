#include "NativeAnimationReadView.hpp"

namespace th20 {

std::uint8_t NativeAnimationReadView::color_alpha_44c650() const {
    return base.channels_490.alpha;
}

FVector& NativeAnimationReadView::vector_484_44cb00() {
    return base.vector_484;
}

const FVector& AnimationHandle::render_position() {
    return reinterpret_cast<NativeAnimationReadView*>(resolve_or_resident_44cf10())->vector_484_44cb00();
}

const FVector& AnimationHandle::script_position() {
    return resolve_or_resident_44cf10()->position_ref();
}

FVector& AnimationHandle::world_position(FVector& output) {
    SprtInf* animation = resolve_or_resident_44cf10();
    return animation->position(output);
}
}

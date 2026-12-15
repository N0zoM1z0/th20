#include "Animation.hpp"

namespace th20 {

std::uint8_t SprtInf::color_alpha() const {
    return base.channels_490.alpha;
}

FVector& SprtInf::vector_484_44cb00() {
    return base.vector_484;
}

const FVector& SprtID::render_position() {
    return resolve_or_resident()->vector_484_44cb00();
}

const FVector& SprtID::script_position() {
    return resolve_or_resident()->position_ref();
}

FVector& SprtID::world_position(FVector& output) {
    SprtInf* animation = resolve_or_resident();
    return animation->position(output);
}
}

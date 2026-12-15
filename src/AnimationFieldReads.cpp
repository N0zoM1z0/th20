#include "Animation.hpp"

namespace th20 {

std::uint8_t SprtInf::color_alpha() const {
    return base.color_channels.alpha;
}

FVector& SprtInf::position_offset_ref() {
    return base.position_offset;
}

const FVector& SprtID::render_position() {
    return resolve_or_resident()->position_offset_ref();
}

const FVector& SprtID::script_position() {
    return resolve_or_resident()->position_ref();
}

FVector& SprtID::world_position(FVector& output) {
    SprtInf* animation = resolve_or_resident();
    return animation->position(output);
}
}

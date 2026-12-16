// SprtInf field accessors used by the draw dispatcher, and the recursive
// parent scale.
#include "AnimationProtocol.hpp"
#include "Animation.hpp"

namespace th20 {

std::uint32_t __fastcall animation_draw_color(SprtInf* animation) {
    return animation->base.color;
}

std::uint32_t __fastcall animation_draw_secondary_color(SprtInf* animation) {
    return animation->base.secondary_color;
}

std::uint32_t __fastcall animation_draw_enabled(SprtInf* animation) {
    return animation->base.flags.visibility_bits.visible;
}

float __fastcall animation_inherited_aux_scale_x(SprtInf* animation) {
    float parent_scale = 1.0f;
    if (animation->root && !((animation->base.flags.state_flags >> anm_state_flag::detached_from_root_bit) & 1u)) {
        parent_scale = animation_inherited_aux_scale_x(animation->root);
    }
    return animation->base.secondary_scale.x * parent_scale;
}

} // namespace th20

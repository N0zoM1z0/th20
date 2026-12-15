// Animation helpers used by bullet commands. __fastcall passes the
// animation in ECX.
#include "Animation.hpp"

namespace th20 {

void __fastcall set_animation_blend_normal(SprtInf* animation) {
    animation->base.flags.modes.blend_mode = 0;
}

void __fastcall set_animation_blend_additive(SprtInf* animation) {
    animation->base.flags.modes.blend_mode = 1;
}

void __fastcall set_animation_blend_mode_two(SprtInf* animation) {
    animation->base.flags.modes.blend_mode = 2;
}

void __fastcall interrupt_animation_mode2(SprtInf* animation) {
    animation->interrupt(2);
}

} // namespace th20

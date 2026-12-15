// Original Bullet command helper operations, independently confirmed from the
// locked native callers. Source-level member/free-function spelling is open;
// one-argument __fastcall preserves the original ECX receiver ABI.
#include "Animation.hpp"

namespace th20 {

void __fastcall set_animation_flag_byte_01_zero(SprtInf* animation) {
    animation->base.flags.bytes_00.flag_byte_01 = 0;
}

void __fastcall set_animation_flag_byte_01_one(SprtInf* animation) {
    animation->base.flags.bytes_00.flag_byte_01 = 1;
}

void __fastcall set_animation_flag_byte_01_two(SprtInf* animation) {
    animation->base.flags.bytes_00.flag_byte_01 = 2;
}

void __fastcall interrupt_animation_mode2(SprtInf* animation) {
    animation->interrupt(2);
}

} // namespace th20

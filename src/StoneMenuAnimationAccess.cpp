#include "Animation.hpp"
#include "AnimationHandle.hpp"

namespace th20 {

void AnimationHandle::interrupt_event4() {
    interrupt(4);
}

void SprtInf::set_rgb(std::uint32_t color) {
    base.color_490 = (base.color_490 & 0xff000000u) | (color & 0x00ffffffu);
}

} // namespace th20

// Original 0x004502F0 native pool path stores into SprtInf+0x5BC.
#include "NativeBombPulseAnimationCallbacks.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
namespace th20 {
void SprtCtrlInf::set_animation_position(SprtInf* animation,
                                                                     const FVector& position) {
    animation->entity_position=position;
}
}

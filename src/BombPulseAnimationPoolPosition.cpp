// 0x004502F0: set an animation's entity position (SprtInf+0x5BC).
#include "SpawnPositionFollower.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
namespace th20 {
void SprtCtrlInf::set_animation_position(SprtInf* animation,
                                                                     const FVector& position) {
    animation->entity_position=position;
}
}

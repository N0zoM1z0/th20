// 0x00450320: set this animation's position through the animation pool.
#include "SpawnPositionFollower.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
namespace th20 {
void SprtInf::set_position_through_pool(const FVector& position) {
    current_animation_pool->set_animation_position(
        reinterpret_cast<SprtInf*>(this),position);
}
}

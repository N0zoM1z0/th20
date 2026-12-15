// Original 0x00478610 callback adapter transfers BombBaseInf spawn position to ANM.
#include "NativeBombPulseAnimationCallbacks.hpp"
#include "NativeBombPulseViews.hpp"
#include "Animation.hpp"
namespace th20 {
std::int32_t NativeBombPulseAnimationDelegate::follow_spawn_position(SprtInf* animation) {
    animation->set_position_through_pool(
        reinterpret_cast<BombMarisaAInf*>(animation->user_data)->spawn_position);
    return 0;
}
}

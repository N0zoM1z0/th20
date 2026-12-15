// Native 0x00478380 entry callback: delegate's empty C++ receiver is genuine.
#include "NativeBombPulseViews.hpp"
#include "NativeBombPulseAnimationCallbacks.hpp"
namespace th20 {
std::int32_t __cdecl bomb_pulse_animation_callback(SprtInf* animation) {
    NativeBombPulseAnimationDelegate delegate;
    return delegate.follow_spawn_position(animation);
}
}

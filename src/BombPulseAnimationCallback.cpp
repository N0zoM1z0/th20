// Animation callback 0x00478380: follow the spawn position through an empty
// delegate object.
#include "BombPulse.hpp"
#include "SpawnPositionFollower.hpp"
namespace th20 {
std::int32_t __cdecl bomb_pulse_animation_callback(SprtInf* animation) {
    SpawnPositionFollower delegate;
    return delegate.follow_spawn_position(animation);
}
}

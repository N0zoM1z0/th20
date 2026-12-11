#include "AnimationRuntimeOwner.hpp"
#include "GameRandom.hpp"
#include "LockRegistry.hpp"
#include "Vector3.hpp"

namespace th20 {
// Main startup publishes this pointer at 0x0041E99A and clears it on
// shutdown at 0x0041EF7A. Preserve null storage until publication.
AnimationPoolOwner* current_animation_pool = nullptr;

// Original startup initializer constructs stream zero at 0x005BA4A8.
// ECL, Bullet aiming/emission and player-shot effects share this same state.
GameRandom script_random(0);

// Animation operands, particle effects and progress share native stream one.
// The original CRT initializer at 0x00401100 constructs the adjacent owner.
GameRandom progress_random(1);

// Native startup 0x00401240 constructs the process-wide mutex registry.
// Its real constructor owns all 22 recursive mutexes and tracking state.
LockRegistry process_locks;

// Native immutable zero vector shared by Bullet and Animation consumers.
extern constinit const Vector3 native_zero_position = Vector3::zero();
} // namespace th20

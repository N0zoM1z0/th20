#include "AnimationRuntimeOwner.hpp"
#include "GameRandom.hpp"
#include "LockRegistry.hpp"
#include "Vector3.hpp"

namespace th20 {
class GameController;

// GameController creation publishes this pointer; retirement clears it.
GameController* current_game_controller = nullptr;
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
// The Animation VM tangent constant is a distinct native read-only object.
extern constinit const Vector3 native_animation_zero_tangent = Vector3::zero();
// The Player state update clears extra motion with a separate constant.
extern constinit const Vector3 player_zero_motion_572664 = Vector3::zero();
} // namespace th20

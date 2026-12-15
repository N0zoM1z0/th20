#include "AnimationRuntimeOwner.hpp"
#include "GameRandom.hpp"
#include "LockRegistry.hpp"
#include "Vector3.hpp"

namespace th20 {
class GameInf;

// GameInf creation publishes this pointer; retirement clears it.
GameInf* current_game_controller = nullptr;
// Main startup publishes this pointer at 0x0041E99A and clears it on
// shutdown at 0x0041EF7A. Preserve null storage until publication.
AnimationPoolOwner* current_animation_pool = nullptr;

// Original startup initializer constructs stream zero at 0x005BA4A8.
// ECL, Bullet aiming/emission and player-shot effects share this same state.
GameRandom script_random(0);

// SprtInf operands, particle effects and progress share native stream one.
// The original CRT initializer at 0x00401100 constructs the adjacent owner.
GameRandom progress_random(1);

// Native startup 0x00401240 constructs the process-wide mutex registry.
// Its real constructor owns all 22 recursive mutexes and tracking state.
LockRegistry process_locks;

// Native immutable zero vector shared by Bullet and SprtInf consumers.
extern constinit const FVector native_zero_position = FVector::zero();
// The SprtInf VM tangent constant is a distinct native read-only object.
extern constinit const FVector native_animation_zero_tangent = FVector::zero();
// The Player state update clears extra motion with a separate constant.
extern constinit const FVector player_zero_motion_572664 = FVector::zero();
} // namespace th20

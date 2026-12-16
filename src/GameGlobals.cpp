#include "SprtCtrlInf.hpp"
#include "GameRandom.hpp"
#include "LockRegistry.hpp"
#include "Vector3.hpp"

namespace th20 {
class GameInf;

// GameInf creation publishes this pointer; retirement clears it.
GameInf* current_game_controller = nullptr;
// Set during main startup (0x0041E99A) and cleared on shutdown (0x0041EF7A).
SprtCtrlInf* current_animation_pool = nullptr;

// Random stream zero (0x005BA4A8), shared by ECL, bullet aiming and
// emission, and player-shot effects.
GameRandom script_random(0);

// Random stream one, shared by SprtInf operands, particle effects and
// progress. Constructed by the static initializer at 0x00401100.
GameRandom progress_random(1);

// Process-wide mutex registry, constructed by the static initializer at
// 0x00401240.
LockRegistry process_locks;

// Zero vector shared by Bullet and SprtInf code.
extern constinit const FVector bullet_zero_vector = FVector::zero();
// Separate zero tangent constant used by the SprtInf VM.
extern constinit const FVector animation_zero_tangent = FVector::zero();
// The Player state update clears extra motion with a separate constant.
extern constinit const FVector player_zero_motion = FVector::zero();
} // namespace th20

#include "GameRandom.hpp"
#include "Vector3.hpp"

namespace th20 {
// Original startup initializer constructs stream zero at 0x005BA4A8.
GameRandom script_random(0);

// Native immutable zero vector shared by Bullet and Animation consumers.
extern const Vector3 native_zero_position(0.0f, 0.0f, 0.0f);
} // namespace th20

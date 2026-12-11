#include "BulletStyle.hpp"
#include "GameRandom.hpp"
#include "Vector3.hpp"

namespace th20 {
// Original 50-entry writable BSS owner at 0x005C06A8. The original
// startup routine populates these records; its initialization is still open.
BulletStyle bullet_styles[50];

// Original startup initializer constructs stream zero at 0x005BA4A8.
GameRandom script_random(0);

// Native immutable zero vector shared by Bullet and Animation consumers.
extern constinit const Vector3 native_zero_position = Vector3::zero();
} // namespace th20

#pragma once

#include "Vector3.hpp"
#include <cstdint>

namespace th20 {
// Bullet aim angle selector. Bands of direction_code distinguish fixed,
// player-aimed, random and enemy-aimed shots.
float select_bullet_aim(std::int32_t view_index, float fixed_angle,
                        const FVector& position, float direction_code,
                        float deviation);
} // namespace th20

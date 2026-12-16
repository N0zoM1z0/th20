#pragma once
#include <cstdint>

namespace th20 {
struct FVector;
// Nonzero if the XY distance between the points is within radius.
// Returns a 32-bit int, not bool.
std::int32_t bullet_distance_within(const FVector& first,
                                    const FVector& second, float radius);
} // namespace th20

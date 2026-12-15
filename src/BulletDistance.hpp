#pragma once
#include <cstdint>

namespace th20 {
struct FVector;
// Native whole three-dimensional difference, XY-squared-distance predicate.
// Return is full EAX integer, not an AL-only bool; callers use this ABI.
std::int32_t bullet_distance_within(const FVector& first,
                                    const FVector& second, float radius);
} // namespace th20

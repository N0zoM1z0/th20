#include "BulletDistance.hpp"
#include "RenderMesh.hpp"

namespace th20 {
// Builds the full 3D difference but compares only the XY squared distance.
std::int32_t bullet_distance_within(const FVector& first,
                                    const FVector& second, float radius) {
    FVector difference;
    difference = first - second;
    return squared_norm_xy(difference) <= radius * radius;
}
} // namespace th20

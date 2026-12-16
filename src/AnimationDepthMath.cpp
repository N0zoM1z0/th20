// Squared length of a three-coordinate vector and its square-root wrapper,
// used by the rotated 3D quad with fog and the world-matrix quad renderers.
#include "AnimationDepthMath.hpp"
#include "Vector3.hpp"
#include "ScalarMath.hpp"

namespace th20 {
float __cdecl animation_depth_squared(const FVector& delta) {
    return delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
}
float __cdecl animation_depth(const FVector& delta) {
    return scalar_math::square_root(animation_depth_squared(delta));
}
}

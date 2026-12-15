// Renderer math helpers: a three-component Euclidean length with a scalar
// sqrt wrapper, and a 2D rotation with translation into the caller's output.
#include "AnimationProjectionMath.hpp"
#include "SprtCtrlInf.hpp"
#include "Vector3.hpp"
#include "Vector2.hpp"
#include "ScalarMath.hpp"

namespace th20 {
float animation_vector3_length(const FVector& vector) {
    return scalar_math::square_root(vector.x*vector.x + vector.y*vector.y + vector.z*vector.z);
}

void SprtCtrlInf::transform_projected_xy(Vector2* output,
        float x, float y, float sine, float cosine, float tx, float ty) {
    output->x = x * cosine - y * sine + tx;
    output->y = x * sine + y * cosine + ty;
}
}

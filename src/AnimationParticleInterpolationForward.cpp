// Forwards a Bezier position interpolation to the VectorInterpolation at
// SprtInf+0x8C.
#include "Interpolation.hpp"
#include "Animation.hpp"
#include <cstddef>
#include <cstdint>
namespace th20 {
void SprtInf::interpolate_position_bezier(std::int32_t frames,
       const FVector& from,const FVector& tangent_first,
       const FVector& to,const FVector& tangent_last) {
    auto* interpolation=&base.position_interpolation;
    interpolation->begin_with_tangents(frames,8,from,to,tangent_first,tangent_last);
}
}

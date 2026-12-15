// Original 57B SprtInf(+0x8C) VectorInterpolation six-arg forwarding.
#include "NativeAnimationInterpolationConfig.hpp"
namespace th20 {
void SprtInf::configure_45d150(std::int32_t frames,
       const FVector& from,const FVector& tangent_first,
       const FVector& to,const FVector& tangent_last) {
    auto* interpolation=&base.interpolation_8c;
    interpolation->begin_with_tangents(frames,8,from,to,tangent_first,tangent_last);
}
}

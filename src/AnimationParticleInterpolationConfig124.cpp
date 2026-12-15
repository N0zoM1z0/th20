#include "NativeAnimationInterpolationConfig.hpp"
namespace th20 {
void NativeVectorInterpolationConfigView::configure_45d190(
        std::int32_t duration_value, std::int32_t mode_value,
        const FVector& from, const FVector& to,
        const FVector& tangent_first, const FVector& tangent_last) {
    set_duration(duration_value);
    set_mode(mode_value);
    set_start(from);
    set_end(to);
    set_tangent_start(tangent_first);
    set_tangent_end(tangent_last);
    current = from;
    timer = 0;
}
}

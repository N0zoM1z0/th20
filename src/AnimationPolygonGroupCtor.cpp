// Polygon motion group constructor: SprtFuncBaseInf base, three-segment
// std::array, Timer and FVector initialization.
#include "PolygonMotionGroup.hpp"
namespace th20 {
EffectLineSpark2Inf::EffectLineSpark2Inf(SprtInf* owner)
    : SprtFuncBaseInf(owner), length_float(0.0f), age(),
      unread_effect_token(nullptr), fixed_position(), follow_animation(1) {
    // The length union is initialized through length_float.
}
EffectLineSpark2Inf::~EffectLineSpark2Inf() = default;
} // namespace th20

// Polygon motion group constructor: SprtFuncBaseInf base, three-segment
// std::array, Timer and FVector initialization.
#include "PolygonMotionGroup.hpp"
namespace th20 {
EffectLineSpark2Inf::EffectLineSpark2Inf(SprtInf* owner)
    : SprtFuncBaseInf(owner), control_b84_float(0.0f), age(),
      unread_effect_token(nullptr), fixed_position(), follow_animation(1) {
    // +0xB84 is initialized as a float member.
}
EffectLineSpark2Inf::~EffectLineSpark2Inf() = default;
} // namespace th20

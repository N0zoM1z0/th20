// Native complete original 697B/190-i386 solo-ribbon dynamics Boss.
// Color byte +2, two 60-cell loops, limit +/-limit/4 and polar 2*pi/58.
#include "FloatConstants.hpp"
#include "NativeRibbonSoloGroup.hpp"
#include "Vector3.hpp"
#include "Angle.hpp"
#include "GameRandom.hpp"
#include "MotionMath.hpp"
#include <cstddef>
#include <cstdint>
namespace th20 {
void polar2(Vector2& destination, float direction, float length);
extern GameRandom progress_random;
void NativeRibbonSegment::update_fan(float limit) {
    auto* const colors = &vertex_colors;
    auto* color = colors->_Unchecked_begin();
    auto* color_end = colors->_Unchecked_end();
    for (; color != color_end; ++color) {
        PackedColor* const active = color;
        active->channels.red = static_cast<std::uint8_t>(
            progress_random.signed_unit() * constants::sixteen + constants::two_hundred_twenty_four);
    }
    auto* const radius = &radii;
    auto* current = radius->_Unchecked_begin();
    auto* finish = radius->_Unchecked_end();
    for (; current != finish; ++current) {
        float* const active = current;
        *active += progress_random.signed_unit() * constants::two;
        if (*active > limit / constants::four + limit) {
            *active = limit / constants::four + limit;
        } else if (*active < limit - limit / constants::four) {
            *active = limit - limit / constants::four;
        }
    }
    std::int32_t index = 0;
    Angle direction(0.0f);
    radii[0] = 0.0f;
    auto* const points = &perimeter;
    auto* point = points->_Unchecked_begin();
    auto* point_finish = points->_Unchecked_end();
    for (; point != point_finish; ++point) {
        Vector2* const active = point;
        polar2(*active, static_cast<float>(direction), radii[index]);
        direction += (constants::pi * constants::two) / constants::fifty_eight;
        ++index;
    }
    static_cast<NativeRibbonSegment&>(*this).perimeter[59] =
        static_cast<NativeRibbonSegment&>(*this).perimeter[1];
}
} // namespace th20

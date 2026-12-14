// Native complete original 697B/190-i386 solo-ribbon dynamics Boss.
// Color byte +2, two 60-cell loops, limit +/-limit/4 and polar 2*pi/58.
#include "NativeRibbonSoloGroup.hpp"
#include "Vector3.hpp"
#include "Angle.hpp"
#include "GameRandom.hpp"
#include "MotionMath.hpp"
#include <cstddef>
#include <cstdint>
namespace th20 {
extern GameRandom progress_random;
extern const float native_two, native_four, native_pi, native_fifty_eight;
extern const float native_sixteen, native_frame_origin_y;
void NativeRibbonSoloSegmentUpdateView::update_45d780(float limit) {
    auto* const colors = &color_cells_1e0;
    auto* color = colors->_Unchecked_begin();
    auto* color_end = colors->_Unchecked_end();
    for (; color != color_end; ++color) {
        AnimationHandle* const active = color;
        *(reinterpret_cast<std::uint8_t*>(active) + 2) = static_cast<std::uint8_t>(
            progress_random.signed_unit() * native_sixteen + native_frame_origin_y);
    }
    auto* const radius = &radius_2d0.values;
    auto* current = radius->_Unchecked_begin();
    auto* finish = radius->_Unchecked_end();
    for (; current != finish; ++current) {
        float* const active = current;
        *active += progress_random.signed_unit() * native_two;
        if (*active > limit / native_four + limit) {
            *active = limit / native_four + limit;
        } else if (*active < limit - limit / native_four) {
            *active = limit - limit / native_four;
        }
    }
    std::int32_t index = 0;
    Angle direction(0.0f);
    reinterpret_cast<Vector3*>(&radius_2d0)->operator[](0) = 0.0f;
    auto* const points = &perimeter_00.values;
    auto* point = points->_Unchecked_begin();
    auto* point_finish = points->_Unchecked_end();
    for (; point != point_finish; ++point) {
        Vector2* const active = point;
        polar(*reinterpret_cast<Vector3*>(active), static_cast<float>(direction), radius_2d0.values[index]);
        direction += (native_pi * native_two) / native_fifty_eight;
        ++index;
    }
    perimeter_00.values[59] = perimeter_00.values[1];
}
} // namespace th20

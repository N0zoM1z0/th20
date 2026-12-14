// Original complete 538B ribbon segment dynamics Boss at 0x0045E800.
// Two real 60-element C++ arrays: random/clamped radii, angle-driven
// polar position recomputation and one physical closure copy at vertex 59.
// Scope after Angle construction naturally reproduces the original NOP.
#include "NativeRibbonPolygonGroup.hpp"
#include "Vector3.hpp"
#include "Angle.hpp"
#include "GameRandom.hpp"
#include "MotionMath.hpp"
#include <cstdint>
namespace th20 {
void polar2(Vector2& destination, float direction, float length);
extern GameRandom progress_random;
extern const float native_two, native_four, native_pi, native_fifty_nine;
void NativeRibbonSegment::update_ribbon_45e800(float limit) {
    auto* const radius = &radius_2d0;
    auto* current = radius->_Unchecked_begin();
    auto* finish = radius->_Unchecked_end();
    for (; current != finish; ++current) {
        float* const active = current;
        *active += progress_random.signed_unit() * native_two;
        if (*active > limit + native_four) {
            *active = limit + native_four;
        } else if (*active < limit - native_four) {
            *active = limit - native_four;
        }
    }
    std::int32_t index = 0;
    Angle direction(0.0f);
    {
        auto* const points = &perimeter_00;
        auto* point = points->_Unchecked_begin();
        auto* point_finish = points->_Unchecked_end();
        for (; point != point_finish; ++point) {
            Vector2* const active = point;
            polar2(*active, static_cast<float>(direction), radius_2d0[index]);
            direction += (native_pi * native_two) / native_fifty_nine;
            ++index;
        }
    }
    perimeter_00[59] = perimeter_00[0];
}
} // namespace th20

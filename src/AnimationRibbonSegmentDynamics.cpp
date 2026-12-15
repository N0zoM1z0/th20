// Ribbon segment dynamics (0x0045E800): random clamped radii, angle-driven
// polar positions and one closure copy at vertex 59. The scope after the
// Angle construction mirrors the original code layout.
#include "FloatConstants.hpp"
#include "RibbonPolygonGroup.hpp"
#include "Vector3.hpp"
#include "Angle.hpp"
#include "GameRandom.hpp"
#include "MotionMath.hpp"
#include <cstdint>
namespace th20 {
void polar2(Vector2& destination, float direction, float length);
extern GameRandom progress_random;
void RibbonSegment::update_ribbon(float limit) {
    auto* const radius = &radii;
    auto* current = radius->_Unchecked_begin();
    auto* finish = radius->_Unchecked_end();
    for (; current != finish; ++current) {
        float* const active = current;
        *active += progress_random.signed_unit() * constants::two;
        if (*active > limit + constants::four) {
            *active = limit + constants::four;
        } else if (*active < limit - constants::four) {
            *active = limit - constants::four;
        }
    }
    std::int32_t index = 0;
    Angle direction(0.0f);
    {
        auto* const points = &perimeter;
        auto* point = points->_Unchecked_begin();
        auto* point_finish = points->_Unchecked_end();
        for (; point != point_finish; ++point) {
            Vector2* const active = point;
            polar2(*active, static_cast<float>(direction), radii[index]);
            direction += (constants::pi * constants::two) / constants::fifty_nine;
            ++index;
        }
    }
    perimeter[59] = perimeter[0];
}
} // namespace th20

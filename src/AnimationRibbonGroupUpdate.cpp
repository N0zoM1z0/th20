// Ribbon group update (0x0045E770): when the age timer (+0xB4C) changes,
// each of the three 0x3C0-byte segments is updated; then the timer advances.
#include "RibbonPolygonGroup.hpp"
#include "Animation.hpp"
namespace th20 {
std::int32_t EffectLineSparkInf::update() {
    if (age.changed()) {
        auto* const segment_array = &segments;
        auto* current = segment_array->_Unchecked_begin();
        auto* finish = segment_array->_Unchecked_end();
        for (; current != finish; ++current) {
            RibbonSegment* const active = current;
            active->update_ribbon(animation->scale_x_value());
        }
    }
    age++;
    return 0;
}
} // namespace th20

// Whole native 140B ribbon group update Boss at original 0x0045E770.
// Distinct 3x0x3C0 polygon segment array and Timer +0xB4C, genuine
// AnimationCallback base and original E8 edge to the 538B segment updater.
#include "NativeRibbonPolygonGroup.hpp"
#include "Animation.hpp"
namespace th20 {
std::int32_t NativeRibbonGroup::update() {
    if (timer_b4c.changed()) {
        auto* const segment_array = &segments_08;
        auto* current = segment_array->_Unchecked_begin();
        auto* finish = segment_array->_Unchecked_end();
        for (; current != finish; ++current) {
            NativeRibbonSegment* const active = current;
            active->update_ribbon_45e800(animation->scale_x_value());
        }
    }
    timer_b4c++;
    return 0;
}
} // namespace th20

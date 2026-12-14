#include "NativeRibbonSoloGroup.hpp"
#include "Animation.hpp"
namespace th20 {
std::int32_t NativeRibbonSoloGroup::update() {
    if (timer_3cc.changed()) {
        auto* const array = &segments_08;
        auto* current = array->_Unchecked_begin();
        auto* finish = array->_Unchecked_end();
        for (; current != finish; ++current) {
            NativeRibbonSegment* const active = current;
            reinterpret_cast<NativeRibbonSoloSegmentUpdateView*>(active)->update_45d780(animation->scale_x_value());
        }
    }
    timer_3cc++;
    return 0;
}
}

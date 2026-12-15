#include "NativeRibbonSoloGroup.hpp"
#include "Animation.hpp"
namespace th20 {
std::int32_t EffectFanSparkInf::update() {
    if (age.changed()) {
        auto* const array = &segments;
        auto* current = array->_Unchecked_begin();
        auto* finish = array->_Unchecked_end();
        for (; current != finish; ++current) {
            NativeRibbonSegment* const active = current;
            active->update_fan(animation->scale_x_value());
        }
    }
    age++;
    return 0;
}
}

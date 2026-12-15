// Ribbon group draw (0x0045EA20): binds the texture, prepares the position,
// then draws each of the three 0x3C0-byte segments in an inner scope.
#include "RibbonPolygonGroup.hpp"
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "Vector3.hpp"
namespace th20 {
std::int32_t EffectLineSparkInf::draw() {
    current_animation_pool->bind_native_texture_state(animation);
    FVector position;
    animation->position(position);
    {
        auto* const segment_array = &segments;
        auto* current = segment_array->_Unchecked_begin();
        auto* finish = segment_array->_Unchecked_end();
        for (; current != finish; ++current) {
            RibbonSegment* const active = current;
            active->draw_ribbon(&position);
        }
    }
    return 0;
}
} // namespace th20

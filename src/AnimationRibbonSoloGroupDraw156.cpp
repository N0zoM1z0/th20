// Complete original 156B polymorphic solo ribbon group draw.
// Scoped C++ traversal naturally emits the real NOP after position update.
#include "NativeRibbonSoloGroup.hpp"
#include "Animation.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Vector3.hpp"
namespace th20 {
std::int32_t NativeRibbonSoloGroup::draw() {
    reinterpret_cast<AnimationQuadSubmitOwner*>(current_animation_pool)->bind_native_texture_state(animation);
    Vector3 position;
    animation->position(position);
    {
        auto* const segment_array = &segments_08;
        auto* current = segment_array->_Unchecked_begin();
        auto* finish = segment_array->_Unchecked_end();
        for (; current != finish; ++current) {
            NativeRibbonSegment* const active = current;
            reinterpret_cast<NativeRibbonSoloSegmentDrawView*>(active)->draw_45dae0(&position);
        }
    }
    return 0;
}
} // namespace th20

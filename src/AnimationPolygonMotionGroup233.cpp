// Original polygon group draw, tick, configuration and registration.
// The actual three-segment std::array supplies its native accessors.
#include "NativePolygonSegmentSlot.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Animation.hpp"
#include "Vector3.hpp"
#include "Vector2.hpp"
#include "Timer.hpp"
#include "NativePolygonMotionGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include <cstddef>
#include <cstdint>
#include "NativeAnimationFadeConfig86.hpp"
namespace th20 {

// Complete original game 140B/46-x86 polygon dynamic dispatch Boss.
// The following 4 PE INT3 bytes are alignment, not game function code.
// The unaccepted 827B per-segment update and the timer gate keep
// provisional ABI names, separate from the accepted group state.

std::int32_t NativePolygonMotionGroup::update() {
    if (timer_b88.changed()) {
        auto* const segment_array = &segments_08;
        auto* current = segment_array->_Unchecked_begin();
        auto* finish = segment_array->_Unchecked_end();
        for (; current != finish; ++current) {
            NativePolygonSegmentSlot* const active=current;
            active->update_polygon_dynamics_45f670(animation->scale_x_value());
        }
    }
    timer_b88++;
    return 0;
}

std::int32_t NativePolygonMotionGroup::draw() {
    reinterpret_cast<AnimationQuadSubmitOwner*>(current_animation_pool)->bind_native_texture_state(animation);
    Vector3 position;
    if (use_animation_position_ba8 != 0) {
        animation->position(position);
    } else {
        position = saved_position_b9c;
    }
    {
        auto* const segment_array = &segments_08;
        auto* current = segment_array->_Unchecked_begin();
        auto* finish = segment_array->_Unchecked_end();
        for (; current!=finish; ++current) {
            NativePolygonSegmentSlot* const active_segment = current;
            active_segment->draw_polygon_outline_45faa0(
                reinterpret_cast<const Vector2*>(&position));
        }
    }
    auto* const first_segment_array = &segments_08;
    (*first_segment_array)[0].draw_polygon_fan_45fb10(
        reinterpret_cast<const Vector2*>(&position));
    return 0;
}

// Whole original 296B/90-x86 group configuration Boss strictly exact.
// Correct single function scope for seven meaningful receiver locals removes
// eight extra MSVC /Od NOPs that nested source braces had caused. Native
// eleven E8/zero HIGHLOW roles and complete 296/296 bytes match the PE.
std::int32_t NativePolygonMotionGroup::configure_group_45fb60(
        const NativePolygonGroupOptions& config, std::int32_t value) {
    value_b98 = reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
    control_b84 = config.control_24;
    saved_position_b9c = config.position;
    use_animation_position_ba8 = config.choose_animation_28;
    timer_b88 = 0;
    auto* const array0 = &segments_08;
    NativePolygonSegmentSlot* const slot0 = &(*array0)[0];
    slot0->initialize_palette_45fc90(0x8040F010u);
    auto* const array1 = &segments_08;
    NativePolygonSegmentSlot* const slot1 = &(*array1)[1];
    slot1->initialize_palette_45fc90(0xFF20F000u);
    auto* const array2 = &segments_08;
    NativePolygonSegmentSlot* const slot2 = &(*array2)[2];
    slot2->initialize_palette_45fc90(0x80FF1010u);
    Animation* const animation0 = animation;
    animation0->set_position(config.position);
    Animation* const animation1 = animation;
    animation1->set_layer(11);
    Animation* const animation2 = animation;
    reinterpret_cast<NativeAnimationFadeConfig86*>(animation2)->interpolate_channel_438c60(30,0,255,0);
    Animation* const animation3 = animation;
    animation3->set_flag_byte_01(1);
    return 0;
}

// Genuine original 47B/18-i386 allocation-to-polygon configuration.
// The global at 0x005B8894 is the actual DiagnosticAllocator instance,
// not a registry. The 156B C++17 scalar factory has one separate owner.
extern const std::uint8_t native_polygon_type_marker_56ee68[];
extern template NativePolygonMotionGroup* DiagnosticAllocator::allocate_object<
    NativePolygonMotionGroup, Animation*>(const char*, Animation*);

std::int32_t __cdecl configure_polygon_group_45fd10(
        Animation* animation, const EffectParameters* parameters,
        std::int32_t value) {
    NativePolygonMotionGroup* group = process_allocator->allocate_object<
        NativePolygonMotionGroup, Animation*>(
            reinterpret_cast<const char*>(native_polygon_type_marker_56ee68),
            animation);
    return group->configure_group_45fb60(*reinterpret_cast<const NativePolygonGroupOptions*>(parameters),value);
}
} // namespace th20

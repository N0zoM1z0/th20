// Polygon group draw, tick, configuration and registration. The
// three-segment std::array supplies the segment accessors.
#include "PolygonSegment.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "Vector3.hpp"
#include "Vector2.hpp"
#include "Timer.hpp"
#include "PolygonMotionGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include <cstddef>
#include <cstdint>
namespace th20 {

// Polygon group update: when the age timer changes, update every segment.
// The per-segment update and the timer gate keep provisional names.

std::int32_t EffectLineSpark2Inf::update() {
    if (age.changed()) {
        auto* const segment_array = &segments;
        auto* current = segment_array->_Unchecked_begin();
        auto* finish = segment_array->_Unchecked_end();
        for (; current != finish; ++current) {
            PolygonSegment* const active=current;
            active->update_polygon_dynamics(animation->scale_x_value());
        }
    }
    age++;
    return 0;
}

std::int32_t EffectLineSpark2Inf::draw() {
    current_animation_pool->bind_native_texture_state(animation);
    FVector position;
    if (follow_animation != 0) {
        animation->position(position);
    } else {
        position = fixed_position;
    }
    {
        auto* const segment_array = &segments;
        auto* current = segment_array->_Unchecked_begin();
        auto* finish = segment_array->_Unchecked_end();
        for (; current!=finish; ++current) {
            PolygonSegment* const active_segment = current;
            active_segment->draw_polygon_outline(
                reinterpret_cast<const Vector2*>(&position));
        }
    }
    auto* const first_segment_array = &segments;
    (*first_segment_array)[0].draw_polygon_fan(
        reinterpret_cast<const Vector2*>(&position));
    return 0;
}

// Group configuration. All receiver locals live in the single function scope;
// nested braces would add extra NOPs under /Od.
std::int32_t EffectLineSpark2Inf::configure(
        const PolygonGroupOptions& config, std::int32_t value) {
    unread_effect_token = reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
    unread_length_bits = config.length_bits;
    fixed_position = config.position;
    follow_animation = config.follow_animation;
    age = 0;
    auto* const array0 = &segments;
    PolygonSegment* const slot0 = &(*array0)[0];
    slot0->initialize_palette(0x8040F010u);
    auto* const array1 = &segments;
    PolygonSegment* const slot1 = &(*array1)[1];
    slot1->initialize_palette(0xFF20F000u);
    auto* const array2 = &segments;
    PolygonSegment* const slot2 = &(*array2)[2];
    slot2->initialize_palette(0x80FF1010u);
    SprtInf* const animation0 = animation;
    animation0->set_position(config.position);
    SprtInf* const animation1 = animation;
    animation1->set_layer(11);
    SprtInf* const animation2 = animation;
    animation2->fade_alpha(30,0,255,0);
    SprtInf* const animation3 = animation;
    animation3->set_blend_mode(1);
    return 0;
}

// Allocates and configures a polygon group. The global at 0x005B8894 is the
// DiagnosticAllocator instance; the C++17 allocation factory is defined in
// its own file.
extern const std::uint8_t line_spark2_allocator_label[];
extern template EffectLineSpark2Inf* DiagnosticAllocator::allocate_object<
    EffectLineSpark2Inf, SprtInf*>(const char*, SprtInf*);

std::int32_t __cdecl configure_polygon_group(
        SprtInf* animation, const EffectParameters* parameters,
        std::int32_t value) {
    EffectLineSpark2Inf* group = process_allocator->allocate_object<
        EffectLineSpark2Inf, SprtInf*>(
            reinterpret_cast<const char*>(line_spark2_allocator_label),
            animation);
    return group->configure(*reinterpret_cast<const PolygonGroupOptions*>(parameters),value);
}
} // namespace th20

// Polygon group draw, tick, configuration and registration. The
// three-segment std::array supplies the segment accessors.
#include "AnimationProtocol.hpp"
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
// update_polygon_dynamics and Timer::changed are descriptive names; the
// original names are unknown.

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
    auto* const first_segments = &segments;
    PolygonSegment* const first_segment = &(*first_segments)[0];
    first_segment->initialize_palette(0x8040F010u);
    auto* const second_segments = &segments;
    PolygonSegment* const second_segment = &(*second_segments)[1];
    second_segment->initialize_palette(0xFF20F000u);
    auto* const third_segments = &segments;
    PolygonSegment* const third_segment = &(*third_segments)[2];
    third_segment->initialize_palette(0x80FF1010u);
    SprtInf* const positioned = animation;
    positioned->set_position(config.position);
    SprtInf* const layered = animation;
    layered->set_layer(11);
    SprtInf* const faded = animation;
    faded->fade_alpha(30,0,255,0);
    SprtInf* const blended = animation;
    blended->set_blend_mode(anm_blend_mode::additive);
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

// Ribbon group configuration (0x0045EB10): three-segment palette, animation
// position and layer, timer and token.
#include "AnimationProtocol.hpp"
#include "RibbonPolygonGroup.hpp"
#include "Animation.hpp"
#include "Vector3.hpp"
#include <cstdint>
namespace th20 {

std::int32_t EffectLineSparkInf::configure(
    const RibbonGroupOptions& config, std::int32_t token) {
    unread_effect_token = reinterpret_cast<void*>(static_cast<std::uintptr_t>(token));
    unread_length_bits = config.length_bits;
    age = 0;
    auto* const first_segments = &segments;
    RibbonSegment* const first_segment = &(*first_segments)[0];
    first_segment->initialize_ribbon_palette(0xFFFF4040u);
    auto* const second_segments = &segments;
    RibbonSegment* const second_segment = &(*second_segments)[1];
    second_segment->initialize_ribbon_palette(0xFFC040FFu);
    auto* const third_segments = &segments;
    RibbonSegment* const third_segment = &(*third_segments)[2];
    third_segment->initialize_ribbon_palette(0xFFFFFF40u);
    SprtInf* const positioned = animation;
    positioned->set_position(config.position);
    SprtInf* const layered = animation;
    layered->set_layer(11);
    SprtInf* const faded = animation;
    faded->fade_alpha(30, 0, 255, 0);
    SprtInf* const blended = animation;
    blended->set_blend_mode(anm_blend_mode::additive);
    return 0;
}
}

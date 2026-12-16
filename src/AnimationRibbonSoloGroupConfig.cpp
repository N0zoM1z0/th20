#include "AnimationProtocol.hpp"
#include "RibbonSoloGroup.hpp"
#include "Animation.hpp"
#include "Vector3.hpp"
#include <cstdint>
#include <cstddef>
namespace th20 {
struct RibbonSoloGroupOptions {
    FVector position;
    std::uint8_t unused_parameter_lanes[0x18];
    std::uint32_t length_bits;
};
static_assert(offsetof(RibbonSoloGroupOptions,length_bits)==0x24);

std::int32_t EffectFanSparkInf::configure(
        const RibbonSoloGroupOptions& config,std::int32_t token) {
    unread_effect_token = reinterpret_cast<void*>(static_cast<std::uintptr_t>(token));
    unread_length_bits = config.length_bits;
    age = 0;
    auto* const array = &segments;
    RibbonSegment* const slot = &(*array)[0];
    slot->initialize_fan_palette(0x00FF0000u);
    SprtInf* const anim0 = animation;
    anim0->set_position(config.position);
    SprtInf* const anim1 = animation;
    anim1->set_layer(11);
    SprtInf* const anim2 = animation;
    anim2->fade_alpha(30,0,255,0);
    SprtInf* const anim3 = animation;
    anim3->set_blend_mode(anm_blend_mode::additive);
    return 0;
}
}

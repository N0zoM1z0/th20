// Complete original 252B ribbon group configuration Boss at 0x0045EB10.
// Real 3-segment palette, animation positioning/layer, Timer and token ABI.
// Independent original physical 11 E8 call target roles are required.
#include "NativeRibbonPolygonGroup.hpp"
#include "Animation.hpp"
#include "Vector3.hpp"
#include <cstdint>
#include "NativeAnimationFadeConfig86.hpp"
namespace th20 {

std::int32_t EffectLineSparkInf::configure(
    const NativeRibbonGroupOptions& config, std::int32_t token) {
    resource_token_b5c = reinterpret_cast<void*>(static_cast<std::uintptr_t>(token));
    unread_length_bits = config.length_bits;
    age = 0;
    auto* const array0 = &segments;
    NativeRibbonSegment* const slot0 = &(*array0)[0];
    slot0->initialize_ribbon_palette(0xFFFF4040u);
    auto* const array1 = &segments;
    NativeRibbonSegment* const slot1 = &(*array1)[1];
    slot1->initialize_ribbon_palette(0xFFC040FFu);
    auto* const array2 = &segments;
    NativeRibbonSegment* const slot2 = &(*array2)[2];
    slot2->initialize_ribbon_palette(0xFFFFFF40u);
    SprtInf* const anim0 = animation;
    anim0->set_position(config.position);
    SprtInf* const anim1 = animation;
    anim1->set_layer(11);
    SprtInf* const anim2 = animation;
    reinterpret_cast<NativeAnimationFadeConfig86*>(anim2)->interpolate_channel(30, 0, 255, 0);
    SprtInf* const anim3 = animation;
    anim3->set_blend_mode(1);
    return 0;
}
}

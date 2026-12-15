#include "NativeRibbonTrailGroup.hpp"
#include "Animation.hpp"
#include "Vector3.hpp"
#include "GameRandom.hpp"
#include <cstdint>
#include "NativeAnimationFadeConfig86.hpp"
namespace th20 {
extern GameRandom progress_random;
void __fastcall set_animation_flag_byte_01_one(SprtInf* animation);

std::int32_t EffectLineEffectInf::configure_pink(const FVector& position, std::int32_t token) {
    unread_effect_token = reinterpret_cast<void*>(static_cast<std::uintptr_t>(token));
    points[0].x=0.0f;
    points[0].y=0.0f;
    direction=progress_random.range(3.1415927f);
    age = 1;
    std::int32_t tail_alpha=0;
    for (std::int32_t index=0;index<64;++index) {
        colors[index].value=0xff0080ffu;
        if (index < 8) {
            colors[index].channels.red = static_cast<std::uint8_t>(255-(index<<5));
        }
        if (index >= 32) {
            colors[index].channels.alpha = static_cast<std::uint8_t>(255-(tail_alpha<<4));
            ++tail_alpha;
        }
    }
    animation->set_position(position);
    animation->set_layer(15);
    set_animation_flag_byte_01_one(animation);
    reinterpret_cast<NativeAnimationFadeConfig86*>(animation)->interpolate_channel(64,0,255,0);
    return 0;
}
}

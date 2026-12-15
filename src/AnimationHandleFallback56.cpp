// Physical original 56B Handle resolution with resident pool SprtInf fallback.
#include "AnimationHandle.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include <cstdint>
namespace th20 {
SprtInf* SprtID::resolve_or_resident() {
    SprtInf* resolved=resolve();
    SprtInf* out;
    if(resolved) out=resolved;
    else out=&current_animation_pool->fallback_animation;
    return out;
}
}

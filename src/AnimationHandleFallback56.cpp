// Physical original 56B Handle resolution with resident pool SprtInf fallback.
#include "AnimationHandle.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Animation.hpp"
#include <cstdint>
namespace th20 {
SprtInf* AnimationHandle::resolve_or_resident_44cf10() {
    SprtInf* resolved=resolve();
    SprtInf* out;
    if(resolved) out=resolved;
    else out=reinterpret_cast<SprtInf*>(reinterpret_cast<std::uint8_t*>(current_animation_pool)+0xDC);
    return out;
}
}

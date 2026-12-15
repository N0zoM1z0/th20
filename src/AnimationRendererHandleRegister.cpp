// SprtID registration: advances the renderer's 16-bit generation counter,
// skipping a matching slot, and combines the generation with the pool index.
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationHandle.hpp"
#include <cstdint>
#include <cstddef>
namespace th20 {
SprtID SprtCtrlInf::assign_handle(SprtInf* anim) {
    this->generation.operator++(0);
    this->generation &= 0xFFFFu;
    if (this->generation.slot_matches(0)) {
        this->generation.operator++(0);
    }
    std::uint32_t generation=this->generation.generation_bits(16);
    std::uint32_t index=anim->index & 0xFFFFu;
    anim->handle=generation | index;
    return anim->handle;
}
}

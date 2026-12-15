// Original complete 187B game-owned SprtID registration.
// The native large pool offset, increment/mask/match/high-word generation
// and hidden SprtID return are PE-attested. The actual renderer owns the generation counter.
#include "Animation.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "AnimationRendererStorage.hpp"
#include "AnimationHandle.hpp"
#include <cstdint>
#include <cstddef>
namespace th20 {
SprtID AnimationRendererStorage::register_44c8f0(SprtInf* anim) {
    this->generation.operator++(0);
    this->generation &= 0xFFFFu;
    if (this->generation.slot_matches_449430(0)) {
        this->generation.operator++(0);
    }
    std::uint32_t generation=this->generation.generation_bits_4493e0(16);
    std::uint32_t index=anim->index & 0xFFFFu;
    anim->handle=generation | index;
    return anim->handle;
}
}

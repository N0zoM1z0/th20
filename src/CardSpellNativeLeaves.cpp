// Original CardInf finish UI update and actual ProgressSpell capture counter.
#include "NativeCardSpellViews.hpp"
#include "StageResource.hpp"
#include "ProgressProfile.hpp"
namespace th20 {
void BackGroundInf::activate() {
    state_flags.active = 1;
}
void ProgressSpell::increment_capture(std::int32_t kind) {
    if (captures[kind] < 99999)
        ++captures[kind];
}
} // namespace th20

template th20::ProgressSpell& std::array<th20::ProgressSpell,123>::operator[](std::size_t) noexcept;

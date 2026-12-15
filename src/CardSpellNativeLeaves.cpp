// Original CardInf finish UI update and actual ProgressSpell capture counter.
#include "NativeCardSpellViews.hpp"
#include "StageResource.hpp"
#include "ProgressProfile.hpp"
namespace th20 {
void BackGroundInf::mark_finished_4883a0() {
    *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this)+0x3344) |= 1u;
}
void ProgressSpell::increment_capture(std::int32_t kind) {
    if (captures[kind] < 99999)
        ++captures[kind];
}
} // namespace th20

template th20::ProgressSpell& std::array<th20::ProgressSpell,123>::operator[](std::size_t) noexcept;

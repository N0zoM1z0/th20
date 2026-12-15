#include "EnemyController.hpp"

using namespace th20;

EnemyID::EnemyID() noexcept : value(0) {}

void EnemyID::operator=(std::uint32_t input) { value = input; }

namespace th20 {
EnemyData::EnemyData() : unwritten_script_value_a(0), unwritten_script_value_b(0), miss_count(0), bomb_count(0), capture_eligible(0), hud_flags{}, spawn_limit(0), frame_secondary_damage(0), frame_damage(0) {}
} // namespace th20

using namespace th20;

void EnemyCtrlInf::set_selected(std::uint32_t index, EnemyInf* enemy) {
    data.handles.at(index) = enemy ? enemy->identifier_value().get() : 0u;
}

void EnemyCtrlInf::set_hud_disabled(std::uint32_t input) {
    data.hud_flags.bits.hud_disabled = input;
}

void EnemyCtrlInf::set_spawn_limit(std::uint32_t value) {
    data.spawn_limit = value;
}

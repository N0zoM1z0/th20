#include "EnemyController.hpp"

using namespace th20;

EnemyID::EnemyID() noexcept : value(0) {}

void EnemyID::operator=(std::uint32_t input) { value = input; }

namespace th20 {
EnemyData::EnemyData() : field_30(0), field_34(0), field_38(0), field_3c(0), field_40(0), field_84{}, field_88(0), field_9c(0), field_a0(0) {}
} // namespace th20

using namespace th20;

void EnemyCtrlInf::set_selected(std::uint32_t index, EnemyInf* enemy) {
    data.handles.at(index) = enemy ? enemy->identifier_value().get() : 0u;
}

void EnemyCtrlInf::set_field_84_bit_0(std::uint32_t input) {
    data.field_84.bits.bit_0 = input;
}

void EnemyCtrlInf::set_field_88(std::uint32_t value) {
    data.field_88 = value;
}

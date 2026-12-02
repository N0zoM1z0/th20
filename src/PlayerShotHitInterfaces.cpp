#include "DamageRegion.hpp"
namespace th20 {
std::int32_t DamageRegion::damage_value() const { return damage; }
void DamageRegion::set_value_a0(std::int32_t value) { value_a0=value; }
void DamageRegion::set_bit6(std::uint32_t value) { flags.fields.bit6=value; }
void DamageRegion::set_speed(float value) {
    auto& movement=motion;
    movement.set_speed(value);
}
void DamageRegion::set_motion(const Motion& value) { motion=value; }
}

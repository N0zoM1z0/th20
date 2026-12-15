#include "DamageRegion.hpp"
namespace th20 {
std::int32_t HitInf::damage_value() const { return damage; }
void HitInf::set_value_a0(std::int32_t value) { value_a0=value; }
void HitInf::set_bit6(std::uint32_t value) { flags.fields.bit6=value; }
void HitInf::set_speed(float value) {
    auto& movement=motion;
    movement.set_speed(value);
}
void HitInf::set_motion(const Motion& value) { motion=value; }
}

#include "DamageRegion.hpp"
namespace th20 {
std::int32_t HitInf::damage_value() const { return damage; }
void HitInf::set_hit_interval(std::int32_t value) { hit_interval=value; }
void HitInf::set_bit6(std::uint32_t value) { flags.fields.bit6=value; }
void HitInf::set_speed(float value) {
    auto& movement=motion;
    movement.set_speed(value);
}
void HitInf::set_motion(const Motion& value) { motion=value; }
}

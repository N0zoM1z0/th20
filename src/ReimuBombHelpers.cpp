#include "Motion.hpp"
#include "DamageRegion.hpp"

namespace th20 {

void Motion::add_orbit_radius(float delta) {
    radius += delta;
}

std::int32_t HitInf::accumulated_damage_value() const {
    return accumulated_damage;
}

} // namespace th20

#include "ReimuBombNativeViews.hpp"
#include "Motion.hpp"
#include "DamageRegion.hpp"

namespace th20 {

void ReimuMotionView::add_orbit_radius(float delta) {
    reinterpret_cast<Motion*>(this)->radius += delta;
}

std::int32_t ReimuDamageRegionView::accumulated_damage() const {
    return reinterpret_cast<const HitInf*>(this)->accumulated_damage;
}

void ReimuDamageHandleView::set_position(const FVector& position) {
    if (resolve()) {
        HitInf* region = resolve();
        region->set_position(position);
    }
}

} // namespace th20

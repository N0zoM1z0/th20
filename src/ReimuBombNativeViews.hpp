#pragma once
#include "DamageHandle.hpp"
#include "Vector3.hpp"

namespace th20 {

// Non-owning call views of the existing Motion and Damage owners. No
// duplicate storage or new layout is introduced by these native boundaries.
struct ReimuMotionView {
    void add_orbit_radius(float delta);
};
struct ReimuDamageRegionView {
    std::int32_t accumulated_damage() const;
};
struct ReimuDamageHandleView : DamageHandle {
    void set_position(const Vector3& position);
};

} // namespace th20

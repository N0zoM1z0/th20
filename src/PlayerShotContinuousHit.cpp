#include "PlayerStorage.hpp"
#include "DamageRegion.hpp"
namespace th20 {
void __fastcall cancel_animation_handle_mode2(const AnimationHandle&);
void shot_hit_notification(std::int32_t);
std::int32_t PlayerShot::hit_continuous(const Vector3&, const Vector2*, float, float) {
    field_a4=1;
    if (field_a8==0) {
        cancel_animation_handle_mode2(animation_handle());
        field_a8=1;
    }
    if (timer_ref().every(1)) {
        shot_hit_notification(100);
        auto* region=damage.resolve();
        return region ? region->damage_value() : 0;
    }
    return 0;
}
}

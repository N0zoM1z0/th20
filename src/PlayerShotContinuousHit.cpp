#include "PlayerStorage.hpp"
#include "DamageRegion.hpp"
namespace th20 {
void __fastcall cancel_animation_handle_mode2(const SprtID&);
void shot_hit_notification(std::int32_t);
std::int32_t ShotInf::hit_continuous(const FVector&, const Vector2*, float, float) {
    hit_this_frame=1;
    if (contact_active==0) {
        cancel_animation_handle_mode2(animation_handle());
        contact_active=1;
    }
    if (timer_ref().every(1)) {
        shot_hit_notification(100);
        auto* region=damage.resolve();
        return region ? region->damage_value() : 0;
    }
    return 0;
}
}

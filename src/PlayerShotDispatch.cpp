#include "Player.hpp"
#include "WeaponStoneInfo.hpp"
#include "Weapon.hpp"
namespace th20 {
void WeaponStoneInfo::shoot(std::int32_t frame,std::int32_t secondary_frame,std::int32_t option_count) {
    weapon_28->shoot_main(frame,secondary_frame,option_count);
    if (player(0)->focused_mode())
        weapon_2c->shoot_focused(frame,secondary_frame,option_count);
    else
        weapon_30->shoot_unfocused(frame,secondary_frame,option_count);
    player(0)->shot_controller()->set_reduced_shot_scale(0);
}
std::int32_t PlayerShotController::shot_frame() const { return timer_12400; }
void PlayerShotController::set_reduced_shot_scale(std::uint32_t value) {
    flags_1255c.shot_scale_view.reduced_scale=value;
}
}

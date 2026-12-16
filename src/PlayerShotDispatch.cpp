#include "Player.hpp"
#include "WeaponStoneInfo.hpp"
#include "Weapon.hpp"
namespace th20 {
void WeaponStoneInf::shoot(std::int32_t frame,std::int32_t secondary_frame,std::int32_t option_count) {
    main_stone->shoot_main(frame,secondary_frame,option_count);
    if (player(0)->focused_mode())
        focused_stone->shoot_focused(frame,secondary_frame,option_count);
    else
        unfocused_stone->shoot_unfocused(frame,secondary_frame,option_count);
    player(0)->shot_controller()->set_reduced_shot_scale(0);
}
std::int32_t PlayerShotController::shot_frame() const { return main_shot_timer; }
void PlayerShotController::set_reduced_shot_scale(std::uint32_t value) {
    shot_flags.shot_scale_view.reduced_scale=value;
}
}

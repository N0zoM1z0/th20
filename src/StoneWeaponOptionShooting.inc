void STONE_WEAPON_OWNER::shoot_focused(int frame, int secondary_frame, int count) {
    if (!weapon_shooting_suppressed()) {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count + 10);
    }
}
void STONE_WEAPON_OWNER::shoot_unfocused(int frame, int secondary_frame, int count) {
    if (!weapon_shooting_suppressed()) {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count + 5);
    }
}

#include "StoneWeaponOptionOffsets.inc"

void GREEN_SECOND_OWNER::shoot_main(int frame, int secondary_frame, int count) {
#if defined(GREEN_FIRST_VARIANT)
    player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count);
#else
    if (!active) {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count);
    }
#endif
}
#define STONE_WEAPON_OWNER GREEN_SECOND_OWNER
#include "StoneWeaponOptionShooting.inc"
#undef STONE_WEAPON_OWNER

void GREEN_SECOND_OWNER::initialize_passive() {
#if defined(GREEN_FIRST_VARIANT)
    if (player_record(0)->passive_uses_main_stone_value()) {
        player_record(0)->set_enemy_damage_bonus(20);
    } else {
        player_record(0)->set_enemy_damage_bonus(30);
    }
#else
    if (player_record(0)->passive_uses_main_stone_value()) {
        player_record(0)->set_weapon_phase_bonus(10);
    } else {
        player_record(0)->set_weapon_phase_bonus(15);
    }
#endif
}

int GREEN_SECOND_OWNER::script_variant() { return stone_id; }
int GREEN_SECOND_OWNER::end_phase() {
    phase_animation.retire();
    return Weapon::end_phase();
}
int GREEN_SECOND_OWNER::cancel_phase() {
    phase_animation.set_flag_4b4_recursively();
    phase_animation.clear_flag0_recursively();
    return 0;
}
#if !defined(GREEN_FIRST_VARIANT)
std::uint8_t GREEN_SECOND_OWNER::passive_active() {
    return weapon_stone_info(0)->phase_one();
}
#endif

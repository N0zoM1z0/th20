#define TIMED_STONE_OWNER BLUE_FIRST_OWNER
#include "StoneTimedShotPhase.inc"
#undef TIMED_STONE_OWNER

void BLUE_FIRST_OWNER::initialize_focused_option(PlayerOption* option, int index) {
    option->focused_motion = &PlayerOption::BLUE_OPTION_MOTION;
    if (player_record(0)->available_option_count() != 0) {
        option->set_orbit_angle(static_cast<float>(index) *
            (3.1415927410125732f * 2.0f / static_cast<float>(player_record(0)->available_option_count())));
    }
}

void BLUE_FIRST_OWNER::initialize_unfocused_option(PlayerOption* option, int index) {
    option->unfocused_motion = &PlayerOption::BLUE_OPTION_MOTION;
    if (player_record(0)->available_option_count() != 0) {
        option->set_orbit_angle(static_cast<float>(index) *
            (3.1415927410125732f * 2.0f / static_cast<float>(player_record(0)->available_option_count())));
    }
}

void BLUE_FIRST_OWNER::initialize_passive() {
    if (player_record(0)->passive_uses_main_stone_value()) {
        player_record(0)->set_unfocused_shot_damage_bonus(7);
    } else {
        player_record(0)->set_unfocused_shot_damage_bonus(12);
    }
}
int BLUE_FIRST_OWNER::script_variant() { return stone_id; }
std::uint8_t BLUE_FIRST_OWNER::passive_active() { return unfocused_shooting(); }

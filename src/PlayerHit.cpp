#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "Player.hpp"
#include "Card.hpp"
#include "EnemyController.hpp"
#include "ItemResourceOwners.hpp"
#include "WeaponStoneInfo.hpp"
#include "SoundInf.hpp"

namespace th20 {
void WeaponStoneInf::set_phase(std::int32_t value) { phase = value; }
}

using namespace th20;

void PlayerInf::set_invulnerability(std::int32_t frames) {
    invulnerability_timer = frames;
}

void PlayerInf::set_deathbomb_window(std::uint32_t value) {
    deathbomb_window = value;
}

void PlayerInf::apply_player_hit() {
    {
        enemy_controller(0)->notify_player_death();
        context->card()->refresh();
    }
    if (weapon_stone_info(0)->phase_value() == stone_phase::active) {
        auto* stone = weapon_stone_info(0);
        stone->set_phase(stone_phase::guard_broken);
        process_sound.request_effect(sound_effect::stone_guard_break, 0);
        set_invulnerability(4);
    } else {
        if (((entity_flags.bits >> player_flag::silent_death_bit) & 1u) == 0) {
            process_sound.request_effect(sound_effect::player_death, 0);
        }
        context->effect_info()->animation_file(0)->spawn(
            "effect", 22, position_ref(), 0.0f, -1, nullptr);
        context->card()->refresh();
        state_timer = 0;
        set_state_value(player_state::deathbomb_window);
        invulnerability_timer = 6;
        animation_file->bind_animation(&animation, 0, nullptr);
        set_deathbomb_window(8);
    }
}

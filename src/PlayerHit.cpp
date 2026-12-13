#include "Player.hpp"
#include "EnemyController.hpp"
#include "ItemResourceOwners.hpp"
#include "WeaponStoneInfo.hpp"
#include "SoundInf.hpp"

namespace th20 {
struct NativeCardCaptureRefreshView { void refresh_487bb0(); };
void WeaponStoneInfo::set_phase(std::int32_t value) { phase = value; }
}

using namespace th20;

void PlayerInf::set_invulnerability(std::int32_t frames) {
    timer_2050 = frames;
}

void PlayerInf::set_field_2204(std::uint32_t value) {
    field_2204 = value;
}

void PlayerInf::apply_player_hit() {
    {
        enemy_controller(0)->notify_player_death();
        reinterpret_cast<NativeCardCaptureRefreshView*>(context->card())->refresh_487bb0();
    }
    if (weapon_stone_info(0)->phase_value() == 1) {
        auto* stone = weapon_stone_info(0);
        stone->set_phase(2);
        process_sound.request_effect(45, 0);
        set_invulnerability(4);
    } else {
        if (((entity_flags.bits >> 3) & 1u) == 0) {
            process_sound.request_effect(2, 0);
        }
        context->effect_info()->animation_file(0)->spawn(
            "effect", 22, position_ref(), 0.0f, -1, nullptr);
        reinterpret_cast<NativeCardCaptureRefreshView*>(context->card())->refresh_487bb0();
        timer_644 = 0;
        set_state_value(4);
        timer_2050 = 6;
        animation_file->bind_animation(&animation, 0, nullptr);
        set_field_2204(8);
    }
}

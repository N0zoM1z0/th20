// Bomb start: second slot of the BombBaseInf vtable at 0x0056FB0C.
#include "AnimationProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "Bomb.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "Card.hpp"
#include "SoundInf.hpp"
#include "AnimationFile.hpp"
#include "Animation.hpp"
#include "Angle.hpp"
#include "AnimationHandle.hpp"
#include "BombPulse.hpp"
#include "ScreenInf.hpp"
#include <cstdint>
namespace th20 {
std::int32_t BombMarisaAInf::start(std::int32_t) {
    FVector current_position;
    spawn_position=player(0)->position_ref();
    spawn_heading=constants::negative_pi/constants::two;
    process_sound.request_effect(sound_effect::bomb_start,0);

    {
        SprtGroupInf* first_file=player(0)->animation_file_ref();
        pulse_handle=first_file->spawn("pl01",0x33,spawn_position,0.0f,-1,nullptr);
        (&pulse_handle)->bind_owner(this);
        pulse_handle.set_entry_callback_forward(bomb_pulse_animation_callback);
    }

    SprtGroupInf* second_file=player(0)->animation_file_ref();
    bomb_animation=second_file->spawn("pl01",0x41,spawn_position,0.0f,-1,nullptr);
    (&bomb_animation)->bind_owner(this);
    bomb_animation.set_entry_callback_forward(bomb_pulse_animation_callback);

    current_position=spawn_position;
    card(0)->refresh();
    player(0)->set_bomb_invulnerability(120);
    enemy_controller(0)->add_bomb_count(1);
    (void)screen_effect_default(screen_effect::envelope,3,60,240,30);
    player(0)->mark_bomb_used();
    return 0;
}
}

#include "SystemProtocol.hpp"
#include "ReimuBomb.hpp"
#include "BombPulse.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "Card.hpp"
#include "SoundInf.hpp"
#include "AnimationFile.hpp"

namespace th20 {

std::int32_t BombReimuAInf::start(std::int32_t) {
    {
        motion = player(0)->position_ref();
        process_sound.request_effect(sound_effect::bomb_start,0);
        card(0)->refresh();
        enemy_controller(0)->add_bomb_count(1);
    }
    bomb_animation = player(0)->animation_file_ref()->spawn(
        "pl00",0x3d,motion.position_ref(),0.0f,-1,nullptr);
    age = 0;
    return 0;
}

} // namespace th20

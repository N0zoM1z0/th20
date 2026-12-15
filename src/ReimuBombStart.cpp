#include "ReimuBomb.hpp"
#include "NativeBombPulseViews.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "Card.hpp"
#include "SoundInf.hpp"
#include "AnimationFile.hpp"

namespace th20 {
struct NativeCardCaptureRefreshView { void refresh_487bb0(); };

std::int32_t BombReimuAInf::start(std::int32_t) {
    {
        motion = player(0)->position_ref();
        process_sound.request_effect(0x31,0);
        reinterpret_cast<NativeCardCaptureRefreshView*>(card(0))->refresh_487bb0();
        reinterpret_cast<NativeBombEnemyCounterView*>(enemy_controller(0))->advance_477f40(1);
    }
    handle_74 = player(0)->animation_file_ref()->spawn(
        "pl00",0x3d,motion.position_ref(),0.0f,-1,nullptr);
    age = 0;
    return 0;
}

} // namespace th20

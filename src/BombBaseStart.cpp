#include "Bomb.hpp"
#include "Card.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "NativeBombPulseViews.hpp"

namespace th20 {
struct NativeCardCaptureRefreshView { void refresh_487bb0(); };

std::int32_t BombBaseInf::start(std::int32_t index) {
    select_context(index);
    age = 0;
    handle_ac = 0u;
    reinterpret_cast<NativeCardCaptureRefreshView*>(context->card())->refresh_487bb0();
    auto* enemies = reinterpret_cast<NativeBombEnemyCounterView*>(context->enemy_controller());
    enemies->advance_477f40(1);
    motion = context->player()->position_ref();
    return 0;
}

} // namespace th20

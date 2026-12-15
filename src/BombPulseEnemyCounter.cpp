// 0x00477F40: adjust the bomb counter (EnemyCtrlInf+0x4C, EnemyData+0x3C).
#include "BombPulse.hpp"
#include "EnemyController.hpp"
using namespace th20;
void EnemyCtrlInf::add_bomb_count(std::int32_t delta) {
    data.bomb_count += delta;
}

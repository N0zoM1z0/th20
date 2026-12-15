// Native 0x00477F40 EnemyCtrlInf+0x4C, a real EnemyData field_3C.
#include "NativeBombPulseViews.hpp"
#include "EnemyController.hpp"
using namespace th20;
void EnemyCtrlInf::add_bomb_count(std::int32_t delta) {
    data.bomb_count += delta;
}

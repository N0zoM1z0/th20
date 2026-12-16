#include "PlayerStorage.hpp"
#include "EnemyController.hpp"
namespace th20 {
Timer& ShotInf::secondary_timer_ref() { return secondary_timer; }
} // namespace th20

using namespace th20;

IntrusiveList<EnemyInf>& EnemyCtrlInf::enemy_list() { return enemies; }

namespace th20 {
void Timer::operator+=(std::int32_t amount) { add(amount); }
void ShotInf::set_secondary_timer(std::int32_t value) { secondary_timer=value; }
void ShotInf::advance_secondary_timer(std::int32_t amount) { secondary_timer+=amount; }
}

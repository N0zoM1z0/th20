#include "PlayerStorage.hpp"
#include "EnemyController.hpp"
namespace th20 {
Timer& PlayerShot::secondary_timer_ref() { return timer_2c; }
} // namespace th20

using namespace th20;

IntrusiveList<Enemy>& EnemyCtrlInf::enemy_list() { return enemies; }

namespace th20 {
void Timer::operator+=(std::int32_t amount) { add(amount); }
void PlayerShot::set_secondary_timer(std::int32_t value) { timer_2c=value; }
void PlayerShot::advance_secondary_timer(std::int32_t amount) { timer_2c+=amount; }
}

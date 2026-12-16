// EnemyCtrlInf graze-reward predicate: scans the 16 enemy handles with
// std::any_of. The explicit branch normalizes the result to bool.
#include "EnemyController.hpp"
#include <algorithm>
using namespace th20;

bool EnemyCtrlInf::graze_reward_active() {
    if (std::any_of(data.handles.begin(),data.handles.end(),[](EnemyHandle handle) { return handle.value != 0; })) return true; return false;
}

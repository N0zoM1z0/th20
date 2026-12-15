#include "Bullet.hpp"

// Both native entry roles use the same two-node activation protocol.
#define TH20_TASK_ENABLE_BODY \
    if (update_node) update_node->enable(); \
    if (draw_node) draw_node->enable();

namespace th20 {
void TaskInf::enable_callbacks() {
    TH20_TASK_ENABLE_BODY
}
void BulletInf::enable() {
    TH20_TASK_ENABLE_BODY
}
}
#undef TH20_TASK_ENABLE_BODY

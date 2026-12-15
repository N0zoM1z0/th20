#include "TaskInfo.hpp"

namespace th20 {

TaskInf::~TaskInf() {
}

void TaskInf::enable() {
    enable_callbacks();
}

void TaskInf::disable() {
    disable_callbacks();
}

void TaskInf::disable_callbacks() {
    if (update_node) update_node->disable();
    if (draw_node) draw_node->disable();
}

} // namespace th20

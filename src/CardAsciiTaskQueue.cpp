// Queue a task for the ASCII manager under its lock.
#include "TextLine.hpp"
#include "LockRegistry.hpp"
#include <functional>
#include <mutex>
#include <utility>
namespace th20 {
void AsciiInf::enqueue_task(std::function<void()> task) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(18));
    this->pending_tasks.push_back(std::move(task));
}
#if defined(_M_IX86)
static_assert(sizeof(std::function<void()>)==0x28);
#endif
}

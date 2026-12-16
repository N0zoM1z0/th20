// Glyph-render task queue dispatcher. Holding lock slots 0x12 and 0x13, it
// tests the queue's count, copies the first std::function, erases it and
// runs the copy.
#include "GlyphTaskQueue.hpp"
#include "LockRegistry.hpp"
#include <mutex>
// The function moves of the three-way swap stay out of line.
template __declspec(noinline) std::_Func_class<void>&&
std::move<std::_Func_class<void>&>(std::_Func_class<void>&) noexcept;
namespace th20 {
void glyph_task_pump() {
    if (glyph_task_queue.size()!=0) {
        std::lock_guard<std::recursive_mutex> lock_writer(process_locks.slot(0x12));
        std::lock_guard<std::recursive_mutex> lock_reader(process_locks.slot(0x13));
        std::function<void()> task;
        task=glyph_task_queue.front();
        glyph_task_queue.erase(glyph_task_queue.begin());
        task();
    }
}
}

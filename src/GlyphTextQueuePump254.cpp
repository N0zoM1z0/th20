// Whole original 254B/74-i386 TH20 glyph-render task queue dispatcher.
// The source deliberately preserves the native *count* test (not a bool
// std::list::_Empty call), two game-owned recursive lock slots 0x12/0x13,
// an owned 40-byte std::function copy, erase(begin()) and invocation while
// both original locks remain held. These are live game task operations.
#include "NativeGlyphTaskQueue.hpp"
#include "LockRegistry.hpp"
#include <mutex>
// Retain the observed out-of-line base-function moves during three-way swap.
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

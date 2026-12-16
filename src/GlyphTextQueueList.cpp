// Glyph-task PMR list insertion. std::forward stays out of line for the
// list insertion, node construction and allocator-traits callers.
#include "GlyphTaskAllocator.hpp"
#include <memory>
#include <utility>
template __declspec(noinline) std::function<void()>&&
std::forward<std::function<void()>>(std::function<void()>&) noexcept;

namespace th20 {
using GlyphTaskList = std::pmr::list<std::function<void()>>;

// Inserts a task before position.
GlyphTaskList::iterator glyph_task_list_insert(
    GlyphTaskList& queue,
    GlyphTaskList::const_iterator position,
    std::function<void()>& task) {
    return queue.emplace(position, std::move(*std::_Unfancy(&task)));
}

// Appends a task to the pending list.
void glyph_task_list_append(GlyphTaskList& queue,
                            std::function<void()>& task) {
    glyph_task_list_insert(queue, queue.cend(), task);
}
} // namespace th20

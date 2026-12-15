// std::pmr::list<std::function<void()>>::push_back(T&&) as the original STL
// compiled it (0x004162F0); see GlyphTaskListAccess.
#include "GlyphTaskListAccess.hpp"
#include "GlyphTaskAllocator.hpp"
#include <memory>
#include <utility>
namespace th20 {
void GlyphTaskListAccess::push_back(std::function<void()>&& task) {
    reinterpret_cast<GlyphTaskQueue*>(this)->_Emplace(
        static_cast<GlyphTaskNode*>(head), std::move(*std::_Unfancy(&task)));
}
}

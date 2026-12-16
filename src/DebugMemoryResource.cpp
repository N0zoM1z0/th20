#include "DebugMemoryResource.hpp"
#include "LockRegistry.hpp"
#include <new>

namespace th20 {

debug_memory_resource::~debug_memory_resource() = default;

bool debug_memory_resource::do_is_equal(const std::pmr::memory_resource&) const noexcept {
    return true;
}

void* debug_memory_resource::do_allocate(std::size_t bytes, std::size_t alignment) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(1));
    void* memory = ::operator new(bytes, static_cast<std::align_val_t>(alignment));
    return memory;
}
void debug_memory_resource::do_deallocate(void* memory, std::size_t, std::size_t alignment) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(1));
    ::operator delete(memory, static_cast<std::align_val_t>(alignment));
}

} // namespace th20

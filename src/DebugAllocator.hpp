#pragma once

#include "LockRegistry.hpp"
#include <cstddef>
#include <new>

// Allocator named in the EtamaArgInf control-block RTTI. Allocation and
// release both take process lock slot 1. The converting constructor is not
// noexcept.
template<class T>
struct DebugAllocator {
    using value_type = T;

    DebugAllocator() = default;
    template<class U> DebugAllocator(const DebugAllocator<U>&) {}

    T* allocate(std::size_t count) {
        std::lock_guard<std::recursive_mutex> guard(th20::process_locks.slot(1));
        T* memory = static_cast<T*>(::operator new(count * sizeof(T)));
        return memory;
    }

    void deallocate(T* memory, std::size_t) {
        std::lock_guard<std::recursive_mutex> guard(th20::process_locks.slot(1));
        ::operator delete(memory);
    }

    // All specializations share the same heap, so they compare equal.
    template<class U> bool operator==(const DebugAllocator<U>&) const noexcept {
        return true;
    }
};

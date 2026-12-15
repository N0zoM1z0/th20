#pragma once

#include <cstdint>
#include <type_traits>
#include "DebugMemoryResource.hpp"
#include "LockRegistry.hpp"

namespace th20 {

// Native startup allocates eight bytes: an observed zero word followed by the
// real four-slot PMR resource. The word's meaning and startup body remain open.
class LaserDataInf;
class SprtGroupInf;
class DiagnosticAllocator {
public:
    // Releases a loaded file slot (0x00447330).
    void release_file_entry_447330(SprtGroupInf** entry);
    // Four original 92-byte native concrete LaserDataInf factory boundaries.
    // Only the ABI/call targets are established here; their C++ bodies and
    // the four large concrete beam constructors remain open.
    LaserDataInf* allocate_laser_line(const char* source_label);
    LaserDataInf* allocate_laser_infinite(const char* source_label);
    LaserDataInf* allocate_laser_beam(const char* source_label);
    LaserDataInf* allocate_laser_curve(const char* source_label);
    DiagnosticAllocator();
    ~DiagnosticAllocator();

    void* allocate_bytes(std::int32_t size, const char* label);
    void release_bytes(void* memory);

    // Preserve the native unconditional destroy_at call, including for
    // trivially destructible template arguments. The SDK destroy_at body is
    // itself a no-op for those types, but its call is part of the original
    // out-of-line /Od allocator contribution. Destruction remains outside the
    // lock; scalar storage is released under slot 1.
    // Null is a no-op; process startup remains an external dependency.
    template<class T>
    void release_object(T* memory) {
        if (!memory) return;
        std::destroy_at(memory);
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(1));
        ::operator delete(memory);
    }

    // Native lvalue protocol reloads the pointer after destruction and keeps
    // the caller's storage unchanged. Destruction remains outside the lock.
    template<class T>
    void release_referenced_object(T* const& memory) {
        if (!memory) return;
        std::destroy_at(memory);
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(1));
        ::operator delete(memory);
    }

    // Copy constructor arguments; an empty pack value-initializes the owner.
    template<class T, class... Args>
    T* allocate_object(const char*, Args... args);

    template<class T>
    T* allocate_array(const char*, std::int32_t count) {
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(1));
        T* memory = new T[count];
        return memory;
    }

    template<class T>
    void release_array(T* memory) {
        if (!memory) return;
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(1));
        delete[] memory;
    }

private:
    std::uint32_t state_word_;
    debug_memory_resource resource_;
};

// Native pointer at 0x005B8894; production construction/startup remains pending.
extern DiagnosticAllocator* process_allocator;

static_assert(sizeof(void*) != 4 || sizeof(DiagnosticAllocator) == 8);

} // namespace th20

// Native owned-buffer cleanup releases storage and clears its owning lvalue.
// Keep this shared protocol visible to callers with more than one exit path.
#define TH20_RELEASE_ARRAY_AND_RESET(pointer) \
    (th20::process_allocator->release_array(pointer), (pointer) = nullptr)

// File and decoded buffers come from allocate_bytes(), using the C heap family.
#define TH20_RELEASE_BYTES_AND_RESET(pointer) \
    { \
        if (pointer) { \
            th20::process_allocator->release_bytes(pointer); \
            (pointer) = nullptr; \
        } \
    }

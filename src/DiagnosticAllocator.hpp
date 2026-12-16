#pragma once

#include <cstdint>
#include <type_traits>
#include "DebugMemoryResource.hpp"
#include "LockRegistry.hpp"

namespace th20 {

// Process allocator. Startup allocates eight bytes: a zero word (meaning
// unknown) followed by the four-slot pmr resource.
class LaserDataInf;
class SprtGroupInf;
class DiagnosticAllocator {
public:
    // Releases a loaded file slot (0x00447330).
    void release_file_entry(SprtGroupInf** entry);
    // Factories for the four laser kinds.
    LaserDataInf* allocate_laser_line(const char* source_label);
    LaserDataInf* allocate_laser_infinite(const char* source_label);
    LaserDataInf* allocate_laser_beam(const char* source_label);
    LaserDataInf* allocate_laser_curve(const char* source_label);
    DiagnosticAllocator();
    ~DiagnosticAllocator();

    void* allocate_bytes(std::int32_t size, const char* label);
    void release_bytes(void* memory);

    // Destroy outside the lock, then free under lock slot 1. Null is ignored.
    // destroy_at is called even for trivially destructible types.
    template<class T>
    void release_object(T* memory) {
        if (!memory) return;
        std::destroy_at(memory);
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(1));
        ::operator delete(memory);
    }

    // Takes the pointer by reference, so it is re-read after destruction;
    // the caller's pointer is left unchanged.
    template<class T>
    void release_referenced_object(T* const& memory) {
        if (!memory) return;
        std::destroy_at(memory);
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(1));
        ::operator delete(memory);
    }

    // Arguments are copied; with none, the object is value-initialized.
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

// 0x005B8894, set during startup.
extern DiagnosticAllocator* process_allocator;

static_assert(sizeof(void*) != 4 || sizeof(DiagnosticAllocator) == 8);

} // namespace th20

// Release an array and null the pointer.
#define TH20_RELEASE_ARRAY_AND_RESET(pointer) \
    (th20::process_allocator->release_array(pointer), (pointer) = nullptr)

// Release an allocate_bytes() buffer (C heap) and null the pointer.
#define TH20_RELEASE_BYTES_AND_RESET(pointer) \
    { \
        if (pointer) { \
            th20::process_allocator->release_bytes(pointer); \
            (pointer) = nullptr; \
        } \
    }

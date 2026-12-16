// File-object pointer release under lock slot 1, and its scalar-destructor
// forwarder.
#include "AnimationFile.hpp"
#include "DiagnosticAllocator.hpp"
#include <cstdint>
#include "LockRegistry.hpp"
#include <mutex>
#include <memory>
namespace th20 {
void DiagnosticAllocator::release_file_entry(SprtGroupInf** entry) {
    // The null-entry case is an explicit empty branch.
    if(*entry == nullptr) { } else {
        std::destroy_at(*entry);
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(1));
        ::operator delete(*entry);
    }
}
}

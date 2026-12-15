// Copy-on-write selectors for EnemyState's queued records: one only ensures
// a record exists, the other returns a writable one. Records live in a PMR
// forward_list and share an EtamaArgInf owner.
#include "EnemyState.hpp"
#include "DebugAllocator.hpp"
#include <iterator>
#include <memory>

// The legacy STL move assignment is explicitly specialized in
// ShotSharedPtrMoveLegacy.cpp; calls here bind to that one body.
template <>
std::shared_ptr<EtamaArgInf>&
std::shared_ptr<EtamaArgInf>::operator=(std::shared_ptr<EtamaArgInf>&& other) noexcept;
namespace th20 {
std::pair<EnemyQueuedRecord*,ShotMetadata*> EnemyState::shared_shot(std::uint32_t index) {
    DebugAllocator<ShotMetadata> allocator;
    if (std::distance(queued.begin(), queued.end()) < index + 1)
        queued.resize(index + 1);
    auto iterator = queued.begin();
    std::advance(iterator, index);
    auto* record = &*iterator;
    if (record->owner == nullptr)
        record->owner = std::allocate_shared<ShotMetadata>(allocator);
    auto* metadata = record->owner.get();
    return {record,metadata};
}
std::pair<EnemyQueuedRecord*,ShotMetadata*> EnemyState::writable_shot(std::uint32_t index) {
    DebugAllocator<ShotMetadata> allocator;
    if (std::distance(queued.begin(), queued.end()) < index + 1)
        queued.resize(index + 1);
    auto iterator = queued.begin();
    std::advance(iterator, index);
    auto* record = &*iterator;
    if (record->owner == nullptr || record->owner.use_count() > 1) {
        if (record->owner != nullptr)
            record->owner = std::allocate_shared<ShotMetadata>(allocator, *record->owner);
        else
            record->owner = std::allocate_shared<ShotMetadata>(allocator);
    }
    auto* metadata = record->owner.get();
    return {record,metadata};
}
}

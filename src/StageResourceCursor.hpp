#pragma once

#include <cstdint>

namespace th20 {

// Variable-length records share the file allocation rather than an array of
// fixed-size record objects. Keep the native signed byte step in address space.
template<class Record>
Record* __cdecl advance_stage_record(Record* record, std::int32_t size) {
    return reinterpret_cast<Record*>(
        reinterpret_cast<std::uintptr_t>(record) +
        static_cast<std::uintptr_t>(size));
}

} // namespace th20

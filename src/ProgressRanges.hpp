#pragma once
#include <cstdint>
namespace th20 {
// Four-byte integer cursor used by the range-for loops below.
struct IntegerIterator {
    std::int32_t value;
    explicit IntegerIterator(std::int32_t input) : value(input) {}
    IntegerIterator& operator++() { ++value; return *this; }
    bool operator!=(const IntegerIterator& other) const { return value!=other.value; }
    std::int32_t operator*() const { return value; }
};
// Tag types for the loop domains; each is a single 32-bit word.
enum class ProgressCharacters : std::int32_t { all=0, count=2 };
enum class ProgressProfiles : std::int32_t { all=0, count=9 };
enum class ProgressComponents : std::int32_t { all=0, count=4 };
inline IntegerIterator begin(ProgressComponents) { return IntegerIterator(0); }
inline IntegerIterator end(ProgressComponents) { return IntegerIterator(4); }
inline IntegerIterator begin(ProgressCharacters) { return IntegerIterator(0); }
inline IntegerIterator end(ProgressCharacters) { return IntegerIterator(2); }
inline IntegerIterator begin(ProgressProfiles) { return IntegerIterator(0); }
inline IntegerIterator end(ProgressProfiles) { return IntegerIterator(9); }
static_assert(sizeof(IntegerIterator)==4);
} // namespace th20

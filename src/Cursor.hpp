#pragma once

#include <cstddef>
#include <cstdint>
#include <memory_resource>
#include <stack>
#include <vector>

namespace th20 {

// Shared menu value owner. Native construction, iterator operations and
// stack adapters establish these containers independently of byte matching.
struct Cursor {
    std::int32_t current;
    std::int32_t previous;
    std::int32_t count;
    std::int32_t minimum;
    std::pmr::vector<std::int32_t> excluded;
    std::stack<std::int32_t> selection_history;
    std::stack<std::int32_t> count_history;
    std::int32_t wrapping;

    // Native constructor is noexcept, with a separate EH-enabled contribution.
    Cursor() noexcept;
    ~Cursor();
    void snapshot();
    std::int32_t operator=(std::int32_t value);
    bool is_excluded(std::int32_t value);
    std::int32_t changed() const;
    std::int32_t selected(std::int32_t index) const;
    std::int32_t operator!=(std::int32_t index) const;
    void set_count(std::int32_t value);
    void set_wrapping(std::int32_t value);
    void save();
    void restore();
    // Steps by DELTA, wrapping or clamping to [minimum, count) and skipping
    // excluded values; returns the new current value.
    std::int32_t move(std::int32_t delta);
    // Callers always pass zero; the native wrappers ignore the argument.
    void next(std::int32_t unused = 0);
    void prev(std::int32_t unused = 0);
    std::int32_t current_value() const;
    std::int32_t previous_value() const;
    std::int32_t minus(std::int32_t value);
    std::int32_t at_most(std::int32_t value);
    std::int32_t at_least(std::int32_t value);
    std::int32_t less_than(std::int32_t value) const;
    void clear_exclusions();
    // Arithmetic on the current value. Title callers narrow the sum to 16 bits.
    std::int32_t operator+(std::int32_t offset) const;
    std::int32_t operator/(std::int32_t divisor) const;
    std::int32_t operator%(std::int32_t divisor) const;
    std::int32_t operator+=(std::int32_t steps);
    std::int32_t operator-=(std::int32_t steps);
    // Adds VALUE to the exclusions unless already present, then advances
    // current past excluded values, wrapping to zero.
    void exclude(std::int32_t value);
    // Same protocol; the unsigned argument reaches push_back as a converted
    // temporary, which selects the rvalue overload.
    void exclude(std::uint32_t value);
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Cursor) == 0x4C);
static_assert(offsetof(Cursor, excluded) == 0x10);
static_assert(offsetof(Cursor, selection_history) == 0x20);
static_assert(offsetof(Cursor, count_history) == 0x34);
static_assert(offsetof(Cursor, wrapping) == 0x48);
#endif

} // namespace th20

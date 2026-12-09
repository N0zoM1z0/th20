#pragma once

#include <cstddef>
#include <cstdint>

namespace th20 {

// Typed 48-byte ECL variable block at the beginning of native EnemyData:
// four integer slots followed by eight float slots.
struct EnemyCounters {
    std::uint32_t script_integer_0, script_integer_1;
    std::uint32_t script_integer_2, script_integer_3;
    float script_float_0, script_float_1, script_float_2, script_float_3;
    float script_float_4, script_float_5, script_float_6, script_float_7;

    EnemyCounters();
    void reset();
};

static_assert(sizeof(EnemyCounters) == 48);
static_assert(offsetof(EnemyCounters, script_integer_0) == 0x00);
static_assert(offsetof(EnemyCounters, script_integer_1) == 0x04);
static_assert(offsetof(EnemyCounters, script_integer_2) == 0x08);
static_assert(offsetof(EnemyCounters, script_integer_3) == 0x0c);
static_assert(offsetof(EnemyCounters, script_float_0) == 0x10);
static_assert(offsetof(EnemyCounters, script_float_1) == 0x14);
static_assert(offsetof(EnemyCounters, script_float_2) == 0x18);
static_assert(offsetof(EnemyCounters, script_float_3) == 0x1c);
static_assert(offsetof(EnemyCounters, script_float_4) == 0x20);
static_assert(offsetof(EnemyCounters, script_float_5) == 0x24);
static_assert(offsetof(EnemyCounters, script_float_6) == 0x28);
static_assert(offsetof(EnemyCounters, script_float_7) == 0x2c);

} // namespace th20

#pragma once

#include <cstddef>
#include <cstdint>

namespace th20 {

// Bit zero selects scaled health; bit one requests forced defeat.
struct EnemyHealthFlags {
    union {
        std::uint32_t bits;
        struct { std::uint32_t scaled:1, forced_defeat:1, :30; } fields;
    };
};

// 28-byte health record (EnemyState::health). Values are stored unsigned so
// arithmetic wraps modulo 2^32; queries and division read them as signed.
struct EnemyHealth {
    std::uint32_t health, initial_health, phase_health, scaled_health, threshold, damage;
    EnemyHealthFlags flags;

    EnemyHealth();
    void force_defeat();
    void reset();
    std::int32_t initial_health_value();
    std::int32_t phase_health_value();
    void set_health(std::uint32_t value);
    std::uint32_t operator=(std::uint32_t value);
    std::uint32_t get_health() const;
    void set_scaled_health(std::uint32_t value);
    void set_scaled_enabled(std::uint32_t value);
    void set_initial(std::uint32_t value);
    void set_phase(std::uint32_t value);
    void set_threshold(std::uint32_t value);
    std::int32_t operator-=(std::int32_t amount);
    void record(std::int32_t amount);
    int positive() const;
    std::uint32_t forced_end() const;
};

static_assert(sizeof(EnemyHealthFlags) == 4);
static_assert(sizeof(EnemyHealth) == 28);
static_assert(offsetof(EnemyHealth, phase_health) == 8);
static_assert(offsetof(EnemyHealth, scaled_health) == 12);
static_assert(offsetof(EnemyHealth, threshold) == 16);
static_assert(offsetof(EnemyHealth, damage) == 20);
static_assert(offsetof(EnemyHealth, flags) == 24);

} // namespace th20

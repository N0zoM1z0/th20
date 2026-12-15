#pragma once

#include "Timer.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace th20 {

struct FVector;

// Fifteen item kinds are emitted, but each native count array has sixteen slots.
struct EnemyPattern {
    std::int32_t player, base_kind, bomb_kind;
    std::array<std::uint32_t, 16> counts, extra_counts;
    std::uint32_t duration;
    Timer timer;
    float radius_x, radius_y;

    EnemyPattern();
    void reset();
    void set_base_kind(std::int32_t value);
    void set_bomb_kind(std::int32_t value);
    void set_count(std::uint32_t kind, std::uint32_t value);
    void set_stone_count(std::uint32_t kind, std::uint32_t value);
    void set_extra_count(std::uint32_t kind, std::uint32_t value);
    void set_duration(std::uint32_t value);
    void set_radii(float x, float y);
    void drop(const FVector& origin, bool bomb_mark);
    void emit_items(const FVector& origin);
    std::int32_t base_kind_value() const;
    void clear_counts();
    void on_secondary_damage();
    void advance();
};

// The native value record has trivial construction from an existing
// record and destruction, but Timer assignment is a separate protocol.
static_assert(std::is_standard_layout_v<EnemyPattern>);
static_assert(std::is_trivially_copy_constructible_v<EnemyPattern>);
static_assert(std::is_trivially_destructible_v<EnemyPattern>);
static_assert(sizeof(EnemyPattern) == 168);
static_assert(offsetof(EnemyPattern, counts) == 0x0c);
static_assert(offsetof(EnemyPattern, extra_counts) == 0x4c);
static_assert(offsetof(EnemyPattern, duration) == 0x8c);
static_assert(offsetof(EnemyPattern, timer) == 0x90);
static_assert(offsetof(EnemyPattern, radius_x) == 0xa0);
static_assert(offsetof(EnemyPattern, radius_y) == 0xa4);

} // namespace th20

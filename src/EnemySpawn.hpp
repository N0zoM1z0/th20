#pragma once

#include "EnemyCounters.hpp"
#include "EnemyHandle.hpp"
#include "Vector3.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {

// Bit zero of the second spawn mask controls viewport-relative movement.
struct SpawnFlags { std::uint32_t bits; };

struct EnemySpawn {
    FVector position;
    std::int32_t identifier, base_pattern_kind, health;
    std::uint32_t mirrored;
    SpawnFlags flags;
    EnemyCounters script_variables;
    EnemyHandle parent_identifier;

    EnemySpawn();
};

static_assert(sizeof(EnemyHandle) == 4);
static_assert(sizeof(SpawnFlags) == 4);
static_assert(sizeof(EnemySpawn) == 84);
static_assert(offsetof(EnemySpawn, identifier) == 0x0c);
static_assert(offsetof(EnemySpawn, health) == 0x14);
static_assert(offsetof(EnemySpawn, flags) == 0x1c);
static_assert(offsetof(EnemySpawn, script_variables) == 0x20);
static_assert(offsetof(EnemySpawn, parent_identifier) == 0x50);

} // namespace th20

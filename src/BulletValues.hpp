#pragma once

#include "Timer.hpp"
#include "Vector3.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {

// Shared 64-byte state: fourteen entries in Bullet, twenty-four in LaserDataInf.
// Slots have opcode-dependent meanings; neutral names preserve that uncertainty.
struct ExtendedCommand {
    Timer timer;
    float speed;
    float angle;
    FVector bounds_or_position;
    FVector velocity_or_target;
    std::uint32_t duration_or_count;
    std::uint32_t limit_or_mode;
    std::uint32_t counter_or_edges;
    std::uint32_t mode_or_edges;

    ExtendedCommand();
};

struct ShotParameters {
    std::uint32_t type = 0;
    std::uint32_t color = 0;
    FVector position;
    float angle = 0.0f;
    float angle_step = 0.0f;
    float speed = 0.0f;
    float speed_step = 0.0f;
    std::int16_t count = 0;
    std::int16_t rows = 0;

    ShotParameters() = default;
};

// ECL command operands. The eight payload words are opcode-dependent bit
// fields; their float/integer aliases share the native 32-bit storage. The
// final slot is consumed as a script-name pointer by opcode24.
struct BulletCommand {
    union { float float_r; std::int32_t float_r_integer; std::uint32_t float_r_word; };
    union { float float_s; std::int32_t float_s_integer; std::uint32_t float_s_word; };
    union { float float_m; std::int32_t float_m_integer; std::uint32_t float_m_word; };
    union { float float_n; std::int32_t float_n_integer; std::uint32_t float_n_word; };
    union { std::int32_t int_a; float int_a_real; std::uint32_t int_a_word; };
    union { std::int32_t int_b; float int_b_real; std::uint32_t int_b_word; };
    union { std::int32_t int_c; float int_c_real; std::uint32_t int_c_word; };
    union { std::int32_t int_d; float int_d_real; std::uint32_t int_d_word; };
    std::uint32_t opcode;
    std::uint32_t flags;
    const char* script;

    BulletCommand();
};

static_assert(sizeof(ExtendedCommand) == 64);
static_assert(offsetof(ExtendedCommand, speed) == 0x10);
static_assert(offsetof(ExtendedCommand, bounds_or_position) == 0x18);
static_assert(offsetof(ExtendedCommand, velocity_or_target) == 0x24);
static_assert(offsetof(ExtendedCommand, duration_or_count) == 0x30);
static_assert(sizeof(ShotParameters) == 40);
static_assert(offsetof(ShotParameters, position) == 8);
static_assert(offsetof(ShotParameters, angle_step) == 0x18);
static_assert(offsetof(ShotParameters, speed) == 0x1c);
static_assert(offsetof(ShotParameters, count) == 0x24);
static_assert(offsetof(ShotParameters, rows) == 0x26);
static_assert(offsetof(BulletCommand, float_r) == 0x00);
static_assert(offsetof(BulletCommand, float_s) == 0x04);
static_assert(offsetof(BulletCommand, float_m) == 0x08);
static_assert(offsetof(BulletCommand, float_n) == 0x0c);
static_assert(offsetof(BulletCommand, int_a) == 0x10);
static_assert(offsetof(BulletCommand, int_b) == 0x14);
static_assert(offsetof(BulletCommand, int_c) == 0x18);
static_assert(offsetof(BulletCommand, int_d) == 0x1c);
static_assert(offsetof(BulletCommand, opcode) == 0x20);
static_assert(offsetof(BulletCommand, flags) == 0x24);
static_assert(offsetof(BulletCommand, script) == 0x28);
#if defined(_M_IX86)
static_assert(sizeof(BulletCommand) == 44);
#endif

} // namespace th20

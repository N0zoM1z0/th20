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
    float scalar_10;
    float scalar_14;
    FVector vector_18;
    FVector vector_24;
    std::uint32_t word_30;
    std::uint32_t word_34;
    std::uint32_t word_38;
    std::uint32_t word_3c;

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
    union { float operand_00; std::int32_t operand_00_integer; std::uint32_t operand_00_word; };
    union { float operand_04; std::int32_t operand_04_integer; std::uint32_t operand_04_word; };
    union { float operand_08; std::int32_t operand_08_integer; std::uint32_t operand_08_word; };
    union { float operand_0c; std::int32_t operand_0c_integer; std::uint32_t operand_0c_word; };
    union { std::int32_t operand_10; float operand_10_real; std::uint32_t operand_10_word; };
    union { std::int32_t operand_14; float operand_14_real; std::uint32_t operand_14_word; };
    union { std::int32_t operand_18; float operand_18_real; std::uint32_t operand_18_word; };
    union { std::int32_t operand_1c; float operand_1c_real; std::uint32_t operand_1c_word; };
    std::uint32_t opcode;
    std::uint32_t flags;
    const char* script;

    BulletCommand();
};

static_assert(sizeof(ExtendedCommand) == 64);
static_assert(offsetof(ExtendedCommand, scalar_10) == 0x10);
static_assert(offsetof(ExtendedCommand, vector_18) == 0x18);
static_assert(offsetof(ExtendedCommand, vector_24) == 0x24);
static_assert(offsetof(ExtendedCommand, word_30) == 0x30);
static_assert(sizeof(ShotParameters) == 40);
static_assert(offsetof(ShotParameters, position) == 8);
static_assert(offsetof(ShotParameters, angle_step) == 0x18);
static_assert(offsetof(ShotParameters, speed) == 0x1c);
static_assert(offsetof(ShotParameters, count) == 0x24);
static_assert(offsetof(ShotParameters, rows) == 0x26);
static_assert(offsetof(BulletCommand, operand_00) == 0x00);
static_assert(offsetof(BulletCommand, operand_04) == 0x04);
static_assert(offsetof(BulletCommand, operand_08) == 0x08);
static_assert(offsetof(BulletCommand, operand_0c) == 0x0c);
static_assert(offsetof(BulletCommand, operand_10) == 0x10);
static_assert(offsetof(BulletCommand, operand_14) == 0x14);
static_assert(offsetof(BulletCommand, operand_18) == 0x18);
static_assert(offsetof(BulletCommand, operand_1c) == 0x1c);
static_assert(offsetof(BulletCommand, opcode) == 0x20);
static_assert(offsetof(BulletCommand, flags) == 0x24);
static_assert(offsetof(BulletCommand, script) == 0x28);
#if defined(_M_IX86)
static_assert(sizeof(BulletCommand) == 44);
#endif

} // namespace th20

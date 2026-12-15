#pragma once

#include "BulletValues.hpp"
#include <cstddef>
#include <memory_resource>
#include <vector>

// Native shared-control RTTI establishes this original global struct name.
// Unknown operand roles stay neutral; commands are the real 44-byte values.
struct EtamaArgInf {
    float radial_spawn_offset;
    std::pmr::vector<th20::BulletCommand> commands;
    float laser_width, unread_laser_float_a, unread_laser_float_b, unread_laser_float_c;
    std::uint32_t laser_delay, laser_grow_time, laser_sustain_time, laser_shrink_time, laser_flags;
    std::int16_t spread_pattern, unread_after_spread_pattern;
    std::int32_t sound, alternate_sound;
    std::uint32_t initial_command_index;
    char unread_byte_after_command_index;
    bool unread_bool;
    EtamaArgInf() noexcept;
    EtamaArgInf(const EtamaArgInf&) = default;
    EtamaArgInf& operator=(const EtamaArgInf&) = default;
    EtamaArgInf& operator=(EtamaArgInf&&);
    ~EtamaArgInf();
};

namespace th20 {

// Preserve the semantic spelling without changing the RTTI-visible type.
using ShotMetadata = ::EtamaArgInf;

#if defined(_M_IX86)
static_assert(sizeof(ShotMetadata) == 0x4c);
static_assert(offsetof(ShotMetadata, commands) == 4);
static_assert(offsetof(ShotMetadata, radial_spawn_offset) == 0x00);
static_assert(offsetof(ShotMetadata, laser_width) == 0x14);
static_assert(offsetof(ShotMetadata, spread_pattern) == 0x38);
static_assert(offsetof(ShotMetadata, sound) == 0x3c);
static_assert(offsetof(ShotMetadata, initial_command_index) == 0x44);
static_assert(offsetof(ShotMetadata, unread_byte_after_command_index) == 0x48);
static_assert(offsetof(ShotMetadata, unread_bool) == 0x49);
#endif

} // namespace th20

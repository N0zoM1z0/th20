#pragma once
#include "StoneOptionPositions.hpp"
#include "GameResourceIo.hpp"
#include <cstddef>
namespace th20 {
// Player shot file header (.sht): movement speeds, per-stone damage caps,
// option scripts and option offsets, then entry_count relocatable offsets
// to the shot records.
struct PlayerShotData {
    std::uint16_t unread_header_half,entry_count;
    // Observed native Player reset reads these four original file scalars as
    // IEEE-754 float, at +0x10 through +0x1C, without conversion.
    std::uint32_t unread_header_words[3];
    float normal_speed;
    float focused_speed;
    float lateral_speed;
    float diagonal_speed;
    std::uint32_t power_level_count, power_per_level;
    // Damage caps per stone: unfocused, focused, and during stone phase one.
    std::int32_t damage_caps[8][3];
    // Option animation scripts per option layout variant.
    std::int32_t option_scripts[8];
    std::int32_t full_power_option_scripts[8];
    std::int32_t unread_option_words[3];
    // Option offsets per stone, unfocused and focused, for one to four options.
    StoneOptionPositions stone_option_positions[8];
    // Native variable-sized resource tail; supported by MSVC/GCC as a flexible
    // array extension, with actual allocation extent supplied by resource I/O.
    std::uint32_t entry_offsets[];
};
static_assert(sizeof(PlayerShotData)==0x5d4);
static_assert(offsetof(PlayerShotData,damage_caps)==0x28);
static_assert(offsetof(PlayerShotData,option_scripts)==0x88);
static_assert(offsetof(PlayerShotData,full_power_option_scripts)==0xa8);
static_assert(offsetof(PlayerShotData,stone_option_positions)==0xd4);
static_assert(offsetof(PlayerShotData,normal_speed)==0x10);
static_assert(offsetof(PlayerShotData,diagonal_speed)==0x1c);
std::int32_t signed_resource_offset(std::uint32_t input);
std::uint32_t relocated_resource_address(std::uint32_t offset,const void* base);
}

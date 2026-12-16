#pragma once
#include <cstdint>

namespace th20 {
// Game file handle (0x005AE060).
extern void* game_file_handle;
std::int32_t open_game_output(const char* filename);
std::int32_t write_game_output(const void* bytes, std::uint32_t size);
std::int32_t close_game_output();
} // namespace th20

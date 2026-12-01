#pragma once
#include <cstdint>

namespace th20 {
extern std::uint8_t* prefetched_front_message;
// Native shared-buffer builder; the returned storage is not caller-owned.
char* build_front_message_path(const char* filename);
}

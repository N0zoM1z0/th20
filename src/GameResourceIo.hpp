#pragma once
#include <cstdint>
namespace th20 {
// Archive mode zero has no loose-file fallback; other modes use local HANDLEs.
// Original ownership/failure contracts are retained and documented separately.
std::uint8_t* read_game_resource(const char*, std::int32_t*, std::int32_t);
// Builds a game resource path in a shared static buffer (0x004BD4A0).
const char* resource_path(const char* filename);
}

#pragma once
#include <cstdint>
namespace th20 {
struct PlayerShotData;
bool beam_record_available(PlayerShotData* data,std::uint32_t anchor,std::int32_t script);
}

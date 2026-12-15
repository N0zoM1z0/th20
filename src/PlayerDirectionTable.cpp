// Signed (dx,dy) movement steps for the nine input directions (0x00572C48).
#include <cstdint>

namespace th20 {
extern const std::int32_t player_direction_steps[9][2] = {
    { 0,  0}, { 0, -1}, { 0,  1},
    {-1,  0}, { 1,  0}, {-1, -1},
    { 1, -1}, {-1,  1}, { 1,  1},
};
static_assert(sizeof(player_direction_steps) == 72);
} // namespace th20

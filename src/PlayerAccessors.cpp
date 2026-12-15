// Player fixed-position, scalar and position-history accessors.
#include "Player.hpp"
using namespace th20;

IntPoint& PlayerInf::fixed_position_ref() { return fixed_position; }

void PlayerInf::set_clock_scale(float value) { clock_scale = value; }

void PlayerInf::set_movement_scale(float value) { movement_scale = value; }

namespace th20 {
} // namespace th20

using namespace th20;

float PlayerInf::clock_scale_value() const { return clock_scale; }

namespace th20 {
template<class T, unsigned Count>
T* PlayerValues<T,Count>::end() { return values + Count; }
template IntPoint* PlayerValues<IntPoint,33>::end();

// Capacity of the 33-frame fixed-position history (0x004FFFE0).
template<class T, unsigned Count>
std::uint32_t PlayerValues<T,Count>::size() const { return Count; }
template std::uint32_t PlayerValues<IntPoint,33>::size() const;

// Indexed access to the fixed-position history.
template<class T, unsigned Count>
T& PlayerValues<T,Count>::at(std::int32_t index) { return values[index]; }
template IntPoint& PlayerValues<IntPoint,33>::at(std::int32_t index);
} // namespace th20

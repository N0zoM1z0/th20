#include "FloatConstants.hpp"
#include "PlayerStorage.hpp"
#include "GameRandom.hpp"
namespace th20 {
extern GameRandom script_random;
std::int32_t ShotInf::initialize_random_ten_degree_advance(std::int32_t) {
    auto& movement = motion;
    movement.advance_angle(script_random.signed_unit() * (constants::pi / 18.0f));
    return 0;
}
std::int32_t ShotInf::initialize_quarter_scaled_random_angle(std::int32_t) {
    auto& movement = motion;
    movement.set_angle(script_random.centered_radians() * 0.25f + constants::negative_pi / constants::two);
    return 0;
}
} // namespace th20

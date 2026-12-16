#include "FloatConstants.hpp"
#include "Player.hpp"
#include "GameRandom.hpp"
namespace th20 {
extern GameRandom script_random;
float GameRandom::centered_radians() {
    return static_cast<float>(next()) / (static_cast<float>(modulus) / (constants::pi * constants::two) - constants::pi) - constants::pi;
}
std::int32_t ShotInf::initialize_half_scaled_random_angle(std::int32_t) {
    auto& movement = motion;
    movement.set_angle(script_random.centered_radians() * constants::half + constants::negative_pi / constants::two);
    return 0;
}
std::int32_t ShotInf::initialize_fifth_scaled_random_angle(std::int32_t) {
    auto& movement = motion;
    movement.set_angle(script_random.centered_radians() * 0.2f + constants::negative_pi / constants::two);
    return 0;
}
std::int32_t ShotInf::initialize_player_aim_spread(std::int32_t) {
    auto& movement = motion;
    movement.set_angle(context->player()->direction_from(motion.position_ref()) + script_random.signed_unit() * (constants::pi / 180.0f) * constants::two);
    auto& speed_movement = motion;
    speed_movement.set_speed(16.0f);
    return 0;
}
} // namespace th20

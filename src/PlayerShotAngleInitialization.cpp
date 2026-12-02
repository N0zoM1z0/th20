#include "Player.hpp"
#include "GameRandom.hpp"
namespace th20 {
extern GameRandom process_bullet_random;
extern const float native_pi, native_negative_pi, native_two, native_half;
float GameRandom::centered_radians() {
    return static_cast<float>(next()) / (static_cast<float>(modulus) / (native_pi * native_two) - native_pi) - native_pi;
}
std::int32_t PlayerShot::initialize_half_scaled_random_angle(std::int32_t) {
    auto& movement = motion;
    movement.set_angle(process_bullet_random.centered_radians() * native_half + native_negative_pi / native_two);
    return 0;
}
std::int32_t PlayerShot::initialize_fifth_scaled_random_angle(std::int32_t) {
    auto& movement = motion;
    movement.set_angle(process_bullet_random.centered_radians() * 0.2f + native_negative_pi / native_two);
    return 0;
}
std::int32_t PlayerShot::initialize_player_aim_spread(std::int32_t) {
    auto& movement = motion;
    movement.set_angle(context->player()->direction_from(motion.position_ref()) + process_bullet_random.signed_unit() * (native_pi / 180.0f) * native_two);
    auto& speed_movement = motion;
    speed_movement.set_speed(16.0f);
    return 0;
}
} // namespace th20

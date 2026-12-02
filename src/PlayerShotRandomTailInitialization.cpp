#include "PlayerStorage.hpp"
#include "GameRandom.hpp"
namespace th20 {
extern GameRandom process_bullet_random;
extern const float native_pi, native_negative_pi, native_two;
std::int32_t PlayerShot::initialize_random_ten_degree_advance(std::int32_t) {
    auto& movement = motion;
    movement.advance_angle(process_bullet_random.signed_unit() * (native_pi / 18.0f));
    return 0;
}
std::int32_t PlayerShot::initialize_quarter_scaled_random_angle(std::int32_t) {
    auto& movement = motion;
    movement.set_angle(process_bullet_random.centered_radians() * 0.25f + native_negative_pi / native_two);
    return 0;
}
} // namespace th20

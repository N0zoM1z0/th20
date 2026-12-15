// Native Player movement and playfield clamp at 0x004FFA10.
// The C++14 unit profile preserves integer conversion across the getter call;
// world-coordinate locals retain each float result until its destination lookup.
#include "FloatConstants.hpp"
#include "Player.hpp"
#include "ClockScalar.hpp"
#include <cstdint>

namespace th20 {
} // namespace th20

using namespace th20;

void PlayerInf::apply_move_delta(std::int32_t x, std::int32_t y) {
    frame_velocity.x = static_cast<float>(x) * static_cast<float>(default_timer_clock);
    frame_velocity.y = static_cast<float>(y) * static_cast<float>(default_timer_clock);
    if (input_direction != 0) {
        last_input_velocity = frame_velocity;
    }
    fixed_frame_delta.x = static_cast<std::int32_t>(frame_velocity.x);
    fixed_frame_delta.y = static_cast<std::int32_t>(frame_velocity.y);
    {
        const std::int32_t delta = fixed_frame_delta.x;
        std::int32_t& current = fixed_position_ref().x;
        const std::int32_t before = current;
        current = static_cast<std::int32_t>(static_cast<std::uint32_t>(before) + static_cast<std::uint32_t>(delta));
    }
    {
        const std::int32_t delta = fixed_frame_delta.y;
        std::int32_t& current = fixed_position_ref().y;
        const std::int32_t before = current;
        current = static_cast<std::int32_t>(static_cast<std::uint32_t>(before) + static_cast<std::uint32_t>(delta));
    }
    if (movement_mode() == 0) {
        if (fixed_position_ref().x < -0x5C00)
            fixed_position_ref().x = -0x5C00;
        else if (fixed_position_ref().x > 0x5C00)
            fixed_position_ref().x = 0x5C00;
        if (fixed_position_ref().y < 0x1000)
            fixed_position_ref().y = 0x1000;
        else if (fixed_position_ref().y >
                 static_cast<std::int32_t>((constants::four_hundred_forty_eight - constants::sixteen) * constants::one_hundred_twenty_eight)) {
            // The native clamp recomputes the bound after the comparison.
            fixed_position_ref().y = static_cast<std::int32_t>((constants::four_hundred_forty_eight - constants::sixteen) * constants::one_hundred_twenty_eight);
        }
    }
    const float world_x = static_cast<float>(fixed_position_ref().x) / constants::one_hundred_twenty_eight;
    position_ref().x = world_x;
    const float world_y = static_cast<float>(fixed_position_ref().y) / constants::one_hundred_twenty_eight;
    position_ref().y = world_y;
}

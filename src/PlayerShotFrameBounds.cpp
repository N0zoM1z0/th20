#include "FloatConstants.hpp"
#include "PlayerShotFrame.hpp"
#include "WindowState.hpp"
#include <cstdint>
namespace th20 {
std::int32_t shot_corners_outside_view(const FVector (&corners)[4], std::int32_t player_index) {
    return (
        (corners[0].x<=window_state.centered_playfield_origin_x_value()-constants::three_hundred_eighty_four/constants::two ||
         corners[0].x>=window_state.centered_playfield_origin_x_value()+constants::three_hundred_eighty_four/constants::two ||
         corners[0].y<=window_state.centered_playfield_origin_y_value() ||
         corners[0].y>=window_state.centered_playfield_origin_y_value()+constants::four_hundred_forty_eight) &&
        (corners[1].x<=window_state.centered_playfield_origin_x_value()-constants::three_hundred_eighty_four/constants::two ||
         corners[1].x>=window_state.centered_playfield_origin_x_value()+constants::three_hundred_eighty_four/constants::two ||
         corners[1].y<=window_state.centered_playfield_origin_y_value() ||
         corners[1].y>=window_state.centered_playfield_origin_y_value()+constants::four_hundred_forty_eight) &&
        (corners[2].x<=window_state.centered_playfield_origin_x_value()-constants::three_hundred_eighty_four/constants::two ||
         corners[2].x>=window_state.centered_playfield_origin_x_value()+constants::three_hundred_eighty_four/constants::two ||
         corners[2].y<=window_state.centered_playfield_origin_y_value() ||
         corners[2].y>=window_state.centered_playfield_origin_y_value()+constants::four_hundred_forty_eight) &&
        (corners[3].x<=window_state.centered_playfield_origin_x_value()-constants::three_hundred_eighty_four/constants::two ||
         corners[3].x>=window_state.centered_playfield_origin_x_value()+constants::three_hundred_eighty_four/constants::two ||
         corners[3].y<=window_state.centered_playfield_origin_y_value() ||
         corners[3].y>=window_state.centered_playfield_origin_y_value()+constants::four_hundred_forty_eight)) ? 1 : 0;
}
}

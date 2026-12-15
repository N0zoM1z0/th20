#include "WindowState.hpp"
namespace th20 {
float WindowState::scale_value() { return scale; }
std::int32_t WindowState::centered_playfield_origin_x_value() { return centered_playfield_origin_x; }
std::int32_t WindowState::centered_playfield_origin_y_value() { return centered_playfield_origin_y; }
std::int32_t WindowState::scaled_playfield_origin_x_value() { return scaled_playfield_origin_x; }
std::int32_t WindowState::scaled_playfield_origin_y_value() { return scaled_playfield_origin_y; }
}

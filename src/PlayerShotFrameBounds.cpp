#include "PlayerShotFrame.hpp"
#include "WindowState.hpp"
#include <cstdint>
namespace th20 {
extern const float native_screen_rect_inner_width_384_56cda4, native_two, native_screen_height_448_56d7c0;
std::int32_t shot_corners_outside_view(const Vector3 (&corners)[4], std::int32_t player_index) {
    return (
        (corners[0].x<=window_state.field_0058_value()-native_screen_rect_inner_width_384_56cda4/native_two ||
         corners[0].x>=window_state.field_0058_value()+native_screen_rect_inner_width_384_56cda4/native_two ||
         corners[0].y<=window_state.field_005c_value() ||
         corners[0].y>=window_state.field_005c_value()+native_screen_height_448_56d7c0) &&
        (corners[1].x<=window_state.field_0058_value()-native_screen_rect_inner_width_384_56cda4/native_two ||
         corners[1].x>=window_state.field_0058_value()+native_screen_rect_inner_width_384_56cda4/native_two ||
         corners[1].y<=window_state.field_005c_value() ||
         corners[1].y>=window_state.field_005c_value()+native_screen_height_448_56d7c0) &&
        (corners[2].x<=window_state.field_0058_value()-native_screen_rect_inner_width_384_56cda4/native_two ||
         corners[2].x>=window_state.field_0058_value()+native_screen_rect_inner_width_384_56cda4/native_two ||
         corners[2].y<=window_state.field_005c_value() ||
         corners[2].y>=window_state.field_005c_value()+native_screen_height_448_56d7c0) &&
        (corners[3].x<=window_state.field_0058_value()-native_screen_rect_inner_width_384_56cda4/native_two ||
         corners[3].x>=window_state.field_0058_value()+native_screen_rect_inner_width_384_56cda4/native_two ||
         corners[3].y<=window_state.field_005c_value() ||
         corners[3].y>=window_state.field_005c_value()+native_screen_height_448_56d7c0)) ? 1 : 0;
}
}

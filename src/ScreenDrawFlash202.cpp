// Original 202B ScreenInf flash draw callback at 0x00424FA0.
#include "NativeScreenEffect.hpp"
#include "WindowState.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_draw_flash(void* task) {
    FloatRect rectangle={
        static_cast<float>(window_state.offset_x_value()),
        static_cast<float>(window_state.offset_y_value()),
        static_cast<float>(window_state.offset_x_value())+
            static_cast<float>(window_state.playfield_width_value()),
        static_cast<float>(window_state.offset_y_value())+
            static_cast<float>(window_state.playfield_height_value())
    };
    screen_draw_rect(&rectangle,
        (static_cast<ScreenInf*>(task)->alpha<<24)|
        (static_cast<ScreenInf*>(task)->param3&0x00ffffffu));
    return 1;
}
}

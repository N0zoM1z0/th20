// Original 105B ScreenInf fade draw callback at 0x00424F30.
#include "NativeScreenEffect.hpp"
#include "WindowState.hpp"
#include <cstdint>
namespace th20 {
extern void __cdecl screen_draw_rect_423650(const float* rectangle,std::uint32_t color);
std::int32_t __cdecl screen_draw_fade_424f30(void* task) {
    float rectangle[4]={0.0f,0.0f,static_cast<float>(window_state.scaled_width),
        static_cast<float>(window_state.scaled_height)};
    screen_draw_rect_423650(rectangle,
        (static_cast<NativeScreenInf*>(task)->alpha_18<<24)|
        static_cast<NativeScreenInf*>(task)->field_20);
    return 1;
}
}

// ScreenInf fade draw callback (0x00424F30).
#include "SystemProtocol.hpp"
#include "ScreenInf.hpp"
#include "WindowState.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_draw_fade(void* task) {
    FloatRect rectangle={0.0f,0.0f,static_cast<float>(window_state.scaled_width),
        static_cast<float>(window_state.scaled_height)};
    screen_draw_rect(&rectangle,
        (static_cast<ScreenInf*>(task)->alpha<<24)|
        static_cast<ScreenInf*>(task)->color);
    return chain_action::continue_chain;
}
}

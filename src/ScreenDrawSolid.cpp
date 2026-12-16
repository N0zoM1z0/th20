// ScreenInf solid draw callback (0x00424E00).
#include "SystemProtocol.hpp"
#include "ScreenInf.hpp"
#include "WindowState.hpp"
#include "SprtCtrlInf.hpp"
#include "Graphics.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_draw_solid(void* task) {
    FloatRect rectangle={0.0f,0.0f,static_cast<float>(window_state.scaled_width),
        static_cast<float>(window_state.scaled_height)};
    current_animation_pool->flush_draws();
    (&process_graphics)->set_clip(2);
    screen_draw_rect(&rectangle,
        (static_cast<ScreenInf*>(task)->alpha<<24)|
        static_cast<ScreenInf*>(task)->color);
    return chain_action::continue_chain;
}
}

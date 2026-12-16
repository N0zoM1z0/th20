// ScreenInf hold draw callback (0x00424E80).
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "ScreenInf.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_draw_hold(void* task) {
    struct ScreenHoldDrawLocals {
        std::uint32_t view_slot;
        FloatRect rectangle;
    } locals;
    locals.view_slot=static_cast<ScreenInf*>(task)->point_index;
    locals.rectangle.left=(constants::screen_width-
                 constants::playfield_width)/constants::two;
    locals.rectangle.top=constants::sixteen;
    locals.rectangle.right=(constants::screen_width-
                  constants::playfield_width)/constants::two+
                  constants::playfield_width;
    locals.rectangle.bottom=constants::sixteen+constants::playfield_height;
    screen_draw_rect(&locals.rectangle,
        (static_cast<ScreenInf*>(task)->alpha<<24)|
        static_cast<ScreenInf*>(task)->color);
    return chain_action::continue_chain;
}
}

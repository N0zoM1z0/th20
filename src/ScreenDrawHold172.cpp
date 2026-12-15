// Original 172B ScreenInf hold draw callback at 0x00424E80.
#include "FloatConstants.hpp"
#include "NativeScreenEffect.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_draw_hold(void* task) {
    struct ScreenHoldDrawLocals {
        std::uint32_t view_slot;
        FloatRect rectangle;
    } locals;
    locals.view_slot=static_cast<ScreenInf*>(task)->point_index;
    locals.rectangle.left=(constants::six_hundred_forty-
                 constants::three_hundred_eighty_four)/constants::two;
    locals.rectangle.top=constants::sixteen;
    locals.rectangle.right=(constants::six_hundred_forty-
                  constants::three_hundred_eighty_four)/constants::two+
                  constants::three_hundred_eighty_four;
    locals.rectangle.bottom=constants::sixteen+constants::four_hundred_forty_eight;
    screen_draw_rect(&locals.rectangle,
        (static_cast<ScreenInf*>(task)->alpha<<24)|
        static_cast<ScreenInf*>(task)->param2);
    return 1;
}
}

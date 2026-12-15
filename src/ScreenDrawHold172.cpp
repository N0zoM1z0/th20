// Original 172B ScreenInf hold draw callback at 0x00424E80.
#include "FloatConstants.hpp"
#include "NativeScreenEffect.hpp"
#include <cstdint>
namespace th20 {
extern void __cdecl screen_draw_rect(const float* rectangle,std::uint32_t color);
std::int32_t __cdecl screen_draw_hold(void* task) {
    struct ScreenHoldDrawLocals {
        std::uint32_t view_slot;
        float left;
        float top;
        float right;
        float bottom;
    } locals;
    locals.view_slot=static_cast<ScreenInf*>(task)->point_index;
    locals.left=(constants::six_hundred_forty-
                 constants::three_hundred_eighty_four)/constants::two;
    locals.top=constants::sixteen;
    locals.right=(constants::six_hundred_forty-
                  constants::three_hundred_eighty_four)/constants::two+
                  constants::three_hundred_eighty_four;
    locals.bottom=constants::sixteen+constants::four_hundred_forty_eight;
    screen_draw_rect(&locals.left,
        (static_cast<ScreenInf*>(task)->alpha<<24)|
        static_cast<ScreenInf*>(task)->param2);
    return 1;
}
}

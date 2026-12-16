// Creates a screen effect on update/draw layer 0x6D with view 0 (0x00425090).
#include "SystemProtocol.hpp"
#include "ScreenInf.hpp"
namespace th20 {
ScreenInf* __cdecl screen_effect_default(std::int32_t mode,
    std::uint32_t p1,std::uint32_t p2,std::uint32_t p3,std::uint32_t p4) {
    return screen_factory(mode,p1,p2,p3,p4,draw_priority::screen_effect,0);
}
}

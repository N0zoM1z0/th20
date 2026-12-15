// Original 637-byte ScreenInf initializer at 0x00423BF0, 10 real modes.
// Canonical full strict exact: 637B body and complete 680B jump-table contribution.
#include "NativeScreenEffect.hpp"
#include "FunctionChainController.hpp"
#include "FunctionChain.hpp"
namespace th20 {
std::int32_t __cdecl screen_update_fade_out(void*);
std::int32_t __cdecl screen_update_shake(void*);
std::int32_t __cdecl screen_update_fade_in(void*);
std::int32_t __cdecl screen_update_flash(void*);
std::int32_t __cdecl screen_update_hold(void*);
std::int32_t __cdecl screen_update_envelope(void*);
std::int32_t __cdecl screen_update_solid(void*);
std::int32_t __cdecl screen_draw_solid(void*);
std::int32_t __cdecl screen_draw_fade(void*);
std::int32_t __cdecl screen_draw_flash(void*);
std::int32_t __cdecl screen_draw_hold(void*);
std::int32_t __cdecl screen_shutdown(void*);

} // namespace th20

using namespace th20;

void ScreenInf::initialize(
    std::int32_t mode, std::uint32_t p1, std::uint32_t p2,
    std::uint32_t p3, std::uint32_t p4, std::int32_t draw_priority) {
    switch (mode) {
    default:
        break;
    case 0:
        update_node=register_update(24,screen_update_fade_out,this);
        draw_node=register_draw(draw_priority,screen_draw_solid,this);
        break;
    case 1:
        update_node=register_update(24,screen_update_shake,this);
        break;
    case 2:
        update_node=register_update(24,screen_update_fade_in,this);
        draw_node=register_draw(draw_priority,screen_draw_fade,this);
        break;
    case 3:
        alpha=255;
        update_node=register_update(24,screen_update_fade_out,this);
        draw_node=register_draw(draw_priority,screen_draw_fade,this);
        break;
    case 5:
        update_node=register_update(24,screen_update_fade_in,this);
        draw_node=register_draw(draw_priority,screen_draw_solid,this);
        break;
    case 4:
        update_node=register_update(24,screen_update_flash,this);
        draw_node=register_draw(draw_priority,screen_draw_flash,this);
        break;
    case 6:
        update_node=register_update(24,screen_update_hold,this);
        draw_node=register_draw(draw_priority,screen_draw_fade,this);
        break;
    case 7:
        update_node=register_update(24,screen_update_hold,this);
        draw_node=register_draw(draw_priority,screen_draw_hold,this);
        break;
    case 8:
        update_node=register_update(24,screen_update_envelope,this);
        break;
    case 9:
        update_node=register_update(24,screen_update_solid,this);
        draw_node=register_draw(draw_priority,screen_draw_fade,this);
        break;
    }
    update_node->set_shutdown_callback(screen_shutdown);
    timer=0;
    effect_mode=mode;
    param1=p1;
    param2=p2;
    param3=p3;
    param4=p4;
}

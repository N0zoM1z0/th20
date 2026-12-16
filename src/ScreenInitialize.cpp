// ScreenInf initializer (0x00423BF0): sets up one of ten effect modes.
#include "AnimationProtocol.hpp"
#include "SystemProtocol.hpp"
#include "ScreenInf.hpp"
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
    case screen_effect::fade_out_clipped:
        update_node=register_update(update_priority::screen_effect,screen_update_fade_out,this);
        draw_node=register_draw(draw_priority,screen_draw_solid,this);
        break;
    case screen_effect::shake:
        update_node=register_update(update_priority::screen_effect,screen_update_shake,this);
        break;
    case screen_effect::fade_in:
        update_node=register_update(update_priority::screen_effect,screen_update_fade_in,this);
        draw_node=register_draw(draw_priority,screen_draw_fade,this);
        break;
    case screen_effect::fade_out:
        alpha=255;
        update_node=register_update(update_priority::screen_effect,screen_update_fade_out,this);
        draw_node=register_draw(draw_priority,screen_draw_fade,this);
        break;
    case screen_effect::fade_in_clipped:
        update_node=register_update(update_priority::screen_effect,screen_update_fade_in,this);
        draw_node=register_draw(draw_priority,screen_draw_solid,this);
        break;
    case screen_effect::flash:
        update_node=register_update(update_priority::screen_effect,screen_update_flash,this);
        draw_node=register_draw(draw_priority,screen_draw_flash,this);
        break;
    case screen_effect::dim_screen:
        update_node=register_update(update_priority::screen_effect,screen_update_hold,this);
        draw_node=register_draw(draw_priority,screen_draw_fade,this);
        break;
    case screen_effect::dim_playfield:
        update_node=register_update(update_priority::screen_effect,screen_update_hold,this);
        draw_node=register_draw(draw_priority,screen_draw_hold,this);
        break;
    case screen_effect::envelope:
        update_node=register_update(update_priority::screen_effect,screen_update_envelope,this);
        break;
    case screen_effect::blackout:
        update_node=register_update(update_priority::screen_effect,screen_update_solid,this);
        draw_node=register_draw(draw_priority,screen_draw_fade,this);
        break;
    }
    update_node->set_shutdown_callback(screen_shutdown);
    timer=0;
    effect_mode=mode;
    duration=p1;
    color=p2;
    flash_color=p3;
    envelope_fall=p4;
}

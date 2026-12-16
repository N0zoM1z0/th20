// Card initialization: bind the Context, register the card with it, add the
// update/draw callbacks (priorities 0x28/0x0C) and reset the timer.
#include "SystemProtocol.hpp"
#include "Card.hpp"
#include "Session.hpp"
#include "FunctionChainController.hpp"
#include "CardTick.hpp"
#include <cstdint>
namespace th20 {
std::int32_t CardInf::initialize(std::int32_t index) {
    bind_context(index);
    session.context(index).set_card(this);
    update_node = register_update_disabled(update_priority::card,card_tick_callback,this);
    draw_node = register_draw_disabled(draw_priority::card,card_draw_callback,this);
    age = 0;
    return 0;
}
}

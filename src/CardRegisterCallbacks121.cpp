// Original CardInf process registration, whole native 121B/41-i386 exact:
// bind player Context, publish the CardInf owner, register update/draw
// callbacks as genuine native 0x28/0x0C priorities, reset Timer to zero.
#include "Card.hpp"
#include "Session.hpp"
#include "FunctionChainController.hpp"
#include "NativeCardTickViews.hpp"
#include <cstdint>
namespace th20 {
std::int32_t CardInf::initialize(std::int32_t index) {
    bind_context(index);
    session.context(index).set_card(this);
    update_node = register_update_disabled(0x28,card_tick_callback_4885d0,this);
    draw_node = register_draw_disabled(0x0C,card_draw_callback_488680,this);
    age = 0;
    return 0;
}
}

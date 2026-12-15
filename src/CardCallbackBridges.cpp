// C callbacks registered by CardInf::initialize; they forward to
// CardInf::update and CardInf::draw.
#include "CardTick.hpp"
#include "Card.hpp"
namespace th20 {
std::int32_t __cdecl card_tick_callback(void* card) {
    return static_cast<CardInf*>(card)->update();
}
std::int32_t __cdecl card_draw_callback(void* card) {
    return static_cast<CardInf*>(card)->draw();
}
}

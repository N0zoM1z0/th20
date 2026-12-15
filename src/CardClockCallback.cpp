// C callback: run the clock of card 0, if any. card(0) is looked up twice.
#include "Card.hpp"
#include "CardClock.hpp"
#include <cstdint>
namespace th20 {
void __cdecl card_clock_update() {
    if (card(0))
        card(0)->process_clock();
}
}

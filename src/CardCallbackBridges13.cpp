// Two original CardInf-specific C callback bridges, each complete 13B/6-i386.
// Published by the original native 121B CardInf registration function.
// The update bridge calls the newly exact 875B CardInf frame owner; the
// draw bridge calls the exact 797B draw owner.
#include "NativeCardTickViews.hpp"
namespace th20 {
std::int32_t __cdecl card_tick_callback_4885d0(void* card) {
    return static_cast<NativeCardTickView*>(card)->update_486f60();
}
std::int32_t __cdecl card_draw_callback_488680(void* card) {
    return static_cast<NativeCardDrawView*>(card)->draw_487590();
}
}

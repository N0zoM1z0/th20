// Deferred spell-name draw for CardInf. The text is the std::pmr::string
// CardTextTask::text (c_str() is 0x0044BAF0). The variadic text draw is
// __cdecl with this on the stack; the submit it calls is __thiscall.
#include "CardTextTask.hpp"
#include "TextTypes.hpp"
#include "SprtCtrlInf.hpp"
#include "Card.hpp"
#include <functional>
#include <cstdint>
namespace th20 {
// Callable holding the card. Its constructor shares code with 0x004142A0.
struct CardTickCallback {
    CardInf* owner;
    explicit CardTickCallback(CardInf* card) : owner(card) {}
    void operator()() const;
};
#if defined(_M_IX86)
static_assert(sizeof(CardTickCallback) == 4);
#endif
// The std::function constructor and _Reset call std::forward (0x0040B280)
// out of line.
template __declspec(noinline) th20::CardTickCallback&&
std::forward<th20::CardTickCallback>(th20::CardTickCallback&) noexcept;
// _Move calls std::move out of line as well.
template __declspec(noinline) th20::CardTickCallback&&
std::move<th20::CardTickCallback&>(th20::CardTickCallback&) noexcept;

// Shared by CardTickCallback and StoneMenu.
void SprtID::update_descendants_event4() {
    update_descendants_event(4);
}
void CardTickCallback::operator()() const {
    owner->info_handles[1].update_descendants_event4();
}

void CardTextTask::operator()() const {
    // The layer is 0x00FFFFFF, not -1.
    current_animation_pool->draw_right_aligned_text(
        animation, 0x00FFFFFF, 0xFF000000u, 4, 0, 0,
        std::function<void()>(CardTickCallback(card)), text.c_str());
}
}

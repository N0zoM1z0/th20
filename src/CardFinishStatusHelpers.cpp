// Replay pause test and the card's extra-sound flag.
#include "NativeCardFinishViews.hpp"
#include "ReplayRecords.hpp"
#include "Card.hpp"
std::int32_t ReplayInf::is_paused() const {
    return replay_mode==1;
}
namespace th20 {
std::uint32_t CardInf::requires_extra_sound() {
    return (this->spell_flags.bits>>7)&1u;
}
}

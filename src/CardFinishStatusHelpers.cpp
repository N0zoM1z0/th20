// Replay pause test and the card's extra-sound flag.
#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "CardFinish.hpp"
#include "ReplayRecords.hpp"
#include "Card.hpp"
std::int32_t ReplayInf::is_playing_back() const {
    return replay_mode==th20::replay_mode::playback;
}
namespace th20 {
std::uint32_t CardInf::requires_extra_sound() {
    return (this->spell_flags.bits>>spell_flag::timed_out_bit)&1u;
}
}

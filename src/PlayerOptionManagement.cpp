// Player option count, option iteration helpers and the
// PlayerShotController bit-zero setter.
#include "Player.hpp"

using namespace th20;

std::int32_t PlayerInf::active_option_count() const {
    return static_cast<std::int32_t>(option_count);
}

namespace th20 {

void PlayerShotController::set_options_rebuilt(std::uint32_t flag) {
    shot_flags.marker_view.marker = flag;
}

} // namespace th20

using namespace th20;

void PlayerInf::set_option_snap_frames(std::int32_t value) {
    for (auto& option : options) option.snap_frames = value;
    for (auto& option : secondary_options) option.snap_frames = value;
}

namespace th20 {

// Two-bit movement-mode getter (0x004FF870).
} // namespace th20

using namespace th20;

std::uint32_t PlayerInf::movement_mode() const {
    return entity_flags.movement_mode_view.mode;
}

namespace th20 {

// Returns the assigned bitfield value.
} // namespace th20

using namespace th20;

std::uint32_t PlayerInf::set_movement_mode(std::uint32_t value) {
    movement_mode_timer = 0;
    return entity_flags.movement_mode_view.mode = value;
}

namespace th20 {

// Updates only the twelve secondary options; set_option_snap_frames updates
// both arrays.
} // namespace th20

using namespace th20;

void PlayerInf::set_secondary_option_snap_frames(std::int32_t value) {
    auto& items = secondary_options;
    auto* current = items.begin();
    auto* end = items.end();
    for (; current != end; ++current) {
        PlayerOption* entry = current;
        entry->snap_frames = value;
    }
}

namespace th20 {

template<class T, unsigned Count>
T* PlayerValues<T,Count>::begin() { return values; }
template<class T, unsigned Count>
T* PlayerValues<T,Count>::end() { return values + Count; }

template PlayerOption* PlayerValues<PlayerOption,10>::begin();
template PlayerOption* PlayerValues<PlayerOption,12>::begin();
template PlayerOption* PlayerValues<PlayerOption,10>::end();
template PlayerOption* PlayerValues<PlayerOption,12>::end();
} // namespace th20

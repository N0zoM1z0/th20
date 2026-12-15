// Exact native Player option count, shared 10/12-slot iteration, and
// PlayerShotController bit-zero update. Original option index storage is typed.
#include "Player.hpp"

using namespace th20;

std::int32_t PlayerInf::active_option_count() const {
    return static_cast<std::int32_t>(option_count);
}

namespace th20 {

void PlayerShotController::set_flag0(std::uint32_t flag) {
    flags_1255c.bit0_view.bit0 = flag;
}

} // namespace th20

using namespace th20;

void PlayerInf::set_option_snap_frames(std::int32_t value) {
    for (auto& option : options) option.snap_frames = value;
    for (auto& option : secondary_options) option.snap_frames = value;
}

namespace th20 {

// Original two-bit Player movement-mode getter at 0x004FF870.
} // namespace th20

using namespace th20;

std::uint32_t PlayerInf::movement_mode() const {
    return entity_flags.mode_6_view.mode;
}

namespace th20 {

// The native 75-byte setter returns the actual *assigned bitfield value*.
// Returning the assignment expression preserves MSVC's original single
// temporary state word, rather than reloading the field or fabricating data.
} // namespace th20

using namespace th20;

std::uint32_t PlayerInf::set_movement_mode(std::uint32_t value) {
    movement_mode_timer = 0;
    return entity_flags.mode_6_view.mode = value;
}

namespace th20 {

// The original 90-byte method updates only the twelve secondary options;
// the previously exact set_option_snap_frames updates both option arrays.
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

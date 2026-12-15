#pragma once

#include <cstdint>

namespace th20 {

// Four-byte member at MsgInf +0x104. Bit meanings remain provisional.
struct DialogueFlags {
    std::uint32_t skip_allowed : 1;
    std::uint32_t alternate_font : 1;
    std::uint32_t box_style : 4;
    std::uint32_t skip_requested : 1;
    std::uint32_t unused_bits : 25;

    DialogueFlags();
};

static_assert(sizeof(DialogueFlags) == 4);

} // namespace th20

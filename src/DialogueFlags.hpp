#pragma once

#include <cstdint>

namespace th20 {

// MsgInf::flags. The bit names come from their uses in the MSG interpreter:
// skip control, the alternate font and the box style. Nothing reads the
// upper 25 bits.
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

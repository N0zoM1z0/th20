#include "SprtCtrlInf.hpp"

#include <cstdint>

namespace th20 {

void SprtCtrlInf::common_init() {
    *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0xBC) = 0;
    *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0xC0) = 0;
    *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0xB8) = 0;
    *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0xC4) = 0;
}

void SprtCtrlInf::reset_draw_cache() {
    *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0x7D40E90) = 0;
    *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0x7D40E8C) = 0x80808080u;
}

void SprtCtrlInf::invalidate_draw_owner() {
    *reinterpret_cast<std::uint8_t*>(this) = 0xFF;
}

void SprtCtrlInf::set_draw_mode(std::uint8_t mode) {
    *reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(this) +
                                     0x6000E10) = mode;
}

void SprtCtrlInf::reset_after_stage_draw() {
    restart_state_41db80();
    reset_sprite_cache();
    restart_state_41dba0();
    restart_state_41db60();
    restart_state_41db40();
    reset_color_cache();
    common_init();
    restart_state_41dbc0();
    reset_draw_cache();
    invalidate_draw_owner();
    *reinterpret_cast<float*>(reinterpret_cast<std::uint8_t*>(this) + 0xCC) = 0.0f;
    *reinterpret_cast<float*>(reinterpret_cast<std::uint8_t*>(this) + 0xC8) = 0.0f;
}

} // namespace th20

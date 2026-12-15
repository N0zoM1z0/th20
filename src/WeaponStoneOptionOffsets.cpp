// Original native forwarding of option offsets through real Weapon
// virtual slots, without inventing a mock Weapon vtable or callback owner.
#include "WeaponStoneInfo.hpp"
#include "Weapon.hpp"
#include "Player.hpp"
namespace th20 {
const Vector2* WeaponStoneInf::focused_offset(std::int32_t count,std::int32_t index) {
    return focused_stone->focused_offset(count,index);
}
const Vector2* WeaponStoneInf::unfocused_offset(std::int32_t count,std::int32_t index) {
    return unfocused_stone->unfocused_offset(count,index);
}
// The explicit else preserves both native branches and their return ABI.
std::int32_t WeaponStoneInf::option_script_variant() {
    if (player(0)->focused_mode()) {
        return focused_stone->script_variant();
    } else {
        return unfocused_stone->script_variant();
    }
}

void WeaponStoneInf::initialize_option_pair(PlayerOption* option, std::int32_t index) {
    focused_stone->initialize_focused_option(option,index);
    unfocused_stone->initialize_unfocused_option(option,index);
}
} // namespace th20

#include "WeaponStoneInfo.hpp"

namespace th20 {
std::int32_t __cdecl weapon_stone_update_callback(void* owner) {
    return static_cast<WeaponStoneInfo*>(owner)->update_main();
}
}

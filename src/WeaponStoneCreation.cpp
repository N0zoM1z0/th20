#include "WeaponStoneInfo.hpp"
#include "SceneResources.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20::scene_resources {
WeaponStoneInf* create_weapon_stone(int index) {
    auto* owner=process_allocator->allocate_object<WeaponStoneInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponstone.cpp:256 WeaponStoneInf");
    if (owner->initialize(index)) goto failed;
    return owner;
failed:
    if (owner) {
        process_allocator->release_object<TaskInf>(owner);
        owner=nullptr;
    }
    return nullptr;
}
}

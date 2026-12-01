#include "WeaponStoneInfo.hpp"
#include "SceneResources.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20::scene_resources {
WeaponStoneInfo* create_weapon_stone(int index) {
    auto* owner=process_allocator->allocate_object<WeaponStoneInfo>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponstone.cpp:256 WeaponStoneInf");
    if (owner->initialize(index)) goto failed;
    return owner;
failed:
    if (owner) {
        process_allocator->release_object<TaskInfo>(owner);
        owner=nullptr;
    }
    return nullptr;
}
}

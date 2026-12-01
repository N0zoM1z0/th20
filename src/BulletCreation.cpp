#include "Bullet.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

BulletController* create_bullet_controller(std::int32_t index) {
    auto* owner = process_allocator->allocate_object<BulletController>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\bullet.cpp:666 BulletInf");
    if (!owner) return nullptr;
    if (owner->initialize(index)) goto failed;
    return owner;
failed:
    if (owner) {
        process_allocator->release_object<TaskInfo>(owner);
        owner = nullptr;
    }
    return nullptr;
}

} // namespace th20

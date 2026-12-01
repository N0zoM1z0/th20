#include "Item.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

ItemInf* create_item_controller(std::int32_t index) {
    auto* owner = process_allocator->allocate_object<ItemInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\item.cpp:113 ItemInf");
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

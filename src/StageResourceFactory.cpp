#include "StageResource.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

template BackGroundInf* DiagnosticAllocator::allocate_object<BackGroundInf>(const char*);

BackGroundInf* create_stage_resource(const char* filename, std::int32_t index) {
    auto* owner = process_allocator->allocate_object<BackGroundInf>(
        R"(D:\cygwin\home\zun\prog\th20\src\game\background.cpp:136 BackGroundInf)");
    if (!owner) return nullptr;
    if (owner->initialize_background(filename, index)) goto failed;
    return owner;
failed:
    if (owner) {
        process_allocator->release_object<TaskInf>(owner);
        owner = nullptr;
    }
    return nullptr;
}

} // namespace th20

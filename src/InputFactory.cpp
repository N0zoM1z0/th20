#include "InputInf.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
extern InputInf* process_input_inf;

template InputInf* DiagnosticAllocator::allocate_object<InputInf>(const char*);

InputInf* create_input_422b00() {
    auto* owner = process_allocator->allocate_object<InputInf>(
        R"(D:\cygwin\home\zun\prog\th20\src\core\pad.cpp:771 InputInf)");
    if (!owner) return nullptr;
    if (owner->start()) goto failed;
    process_input_inf = owner;
    return owner;
failed:
    if (owner) {
        process_allocator->release_object<TaskInfo>(owner);
        owner = nullptr;
    }
    return nullptr;
}

} // namespace th20

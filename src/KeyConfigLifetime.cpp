#include "KeyConfigTaskInf.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "FunctionChainController.hpp"
#include "Graphics.hpp"
#include "EclDiagnostic.hpp"
namespace th20 {
KeyConfigTaskInf* current_keyconfig = nullptr;
KeyConfigTaskInf::KeyConfigTaskInf() noexcept {
    ecl_diagnostic_hint("initialize KeyConfigInf\n");
    current_keyconfig = this;
}
KeyConfigTaskInf::~KeyConfigTaskInf() {
    ecl_diagnostic_hint("shutdown KeyConfigInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    current_keyconfig = nullptr;
    process_graphics.save_configuration();
}
void KeyConfigTaskInf::enable() {
    update_node->enable();
    draw_node->enable();
}
template KeyConfigTaskInf* DiagnosticAllocator::allocate_object<KeyConfigTaskInf>(const char*);
template void DiagnosticAllocator::release_object<KeyConfigTaskInf>(KeyConfigTaskInf*);
KeyConfigTaskInf* create_keyconfig_task(const Vector3* position) {
    auto* task = process_allocator->allocate_object<KeyConfigTaskInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\keyconfig.cpp:74 KeyConfigTaskInf");
    if (!task)
        return nullptr;
    if (task->initialize(position) != 0) {
        goto failed;
    }
    return task;
failed:
    if (task) {
        process_allocator->release_object(task);
        task = nullptr;
    }
    return nullptr;
}
}

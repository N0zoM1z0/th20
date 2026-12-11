#include "OptionTaskInf.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "FunctionChainController.hpp"
#include "Graphics.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {
OptionTaskInf* current_option = nullptr;
extern const char option_shutdown_message[] = "shutdown OptionInf\n";

OptionTaskInf::OptionTaskInf() noexcept {
    ecl_diagnostic_hint("initialize OptionInf\n");
    current_option = this;
}

OptionTaskInf::~OptionTaskInf() {
    ecl_diagnostic_hint(option_shutdown_message);
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    current_option = nullptr;
    process_graphics.save_configuration();
}

void OptionTaskInf::enable() {
    update_node->enable();
    draw_node->enable();
}

template OptionTaskInf* DiagnosticAllocator::allocate_object<OptionTaskInf>(const char*);
template void DiagnosticAllocator::release_object<OptionTaskInf>(OptionTaskInf*);

OptionTaskInf* create_option_task(const Vector3* position) {
    auto* option = process_allocator->allocate_object<OptionTaskInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\option.cpp:60 OptionTaskInf");
    if (!option)
        return nullptr;
    if (option->initialize(position) != 0) {
        goto failed;
    }
    return option;
failed:
    if (option) {
        process_allocator->release_object(option);
        option = nullptr;
    }
    return nullptr;
}
}

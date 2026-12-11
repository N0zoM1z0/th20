#include "HelpInf.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"
#include "EclDiagnostic.hpp"
namespace th20 {
HelpInf* current_help = nullptr;
HelpInf::HelpInf() noexcept {
    ecl_diagnostic_hint("initialize HelpInf\n");
    current_help = this;
}
HelpInf::~HelpInf() {
    ecl_diagnostic_hint("shutdown HelpInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(14);
    current_help = nullptr;
}
void HelpInf::enable() {
    update_node->enable();
    draw_node->enable();
}
template HelpInf* DiagnosticAllocator::allocate_object<HelpInf>(const char*);
template void DiagnosticAllocator::release_object<HelpInf>(HelpInf*);
HelpInf* create_help_task() {
    auto* help = process_allocator->allocate_object<HelpInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\help.cpp:86 HelpInf");
    if (!help)
        return nullptr;
    if (help->initialize() != 0)
        goto failed;
    return help;
failed:
    if (help) {
        process_allocator->release_object(help);
        help = nullptr;
    }
    return nullptr;
}
}

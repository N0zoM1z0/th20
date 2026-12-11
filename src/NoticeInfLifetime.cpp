#include "NoticeInf.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {

NoticeInf* current_notice = nullptr;

NoticeInf::NoticeInf() noexcept {
    ecl_diagnostic_hint("initialize NoticeInf\n");
    current_notice = this;
}

NoticeInf::~NoticeInf() {
    ecl_diagnostic_hint("shutdown NoticeInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(14);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(22);
    current_notice = nullptr;
}

void NoticeInf::enable() {
    update_node->enable();
    draw_node->enable();
}

void NoticeInf::set_event(std::uint32_t value) {
    event = value;
}

std::int32_t NoticeInf::finished() {
    return finished_flag;
}

template NoticeInf* DiagnosticAllocator::allocate_object<NoticeInf>(const char*);
template void DiagnosticAllocator::release_object<NoticeInf>(NoticeInf*);

NoticeInf* create_notice(std::uint32_t event) {
    auto* notice = process_allocator->allocate_object<NoticeInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\notice.cpp:154 NoticeInf");
    if (!notice)
        return nullptr;
    if (notice->initialize() != 0) {
        goto failed;
    }
    notice->set_event(event);
    return notice;
failed:
    if (notice) {
        process_allocator->release_object(notice);
        notice = nullptr;
    }
    return nullptr;
}

} // namespace th20

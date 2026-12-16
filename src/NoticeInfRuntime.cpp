#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "NoticeInf.hpp"
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include "Graphics.hpp"
#include "DiagnosticLog.hpp"
#include "FunctionChainController.hpp"

namespace th20 {

std::int32_t notice_update_callback(void* notice) {
    return static_cast<NoticeInf*>(notice)->Calc();
}

std::int32_t NoticeInf::draw() {
    return chain_action::continue_chain;
}

std::int32_t notice_draw_callback(void* notice) {
    return static_cast<NoticeInf*>(notice)->draw();
}

void load_notice_resources(void*) {
    if (!(current_notice->notice_file = current_animation_pool->find_or_load_file(14, "notice.anm"))) {
        report_log_message(&diagnostic_log, "\x89""\xe6""\x96""\xca""\x8d""\x5c""\x90""\xac""\x83""f\x81""[\x83""^\x82""\xaa""\x8c""\xa9""\x82""\xc2""\x82""\xa9""\x82""\xe8""\x82""\xdc""\x82""\xb9""\x82""\xf1""\x81""B\x83""f\x81""[\x83""^\x82""\xaa""\x89""\xf3""\x82""\xea""\x82""\xc4""\x82""\xa2""\x82""\xdc""\x82""\xb7""\r\n");
    } else {
        process_graphics.sub_thread.close_and_detach();
        current_notice->update_node->enable();
        current_notice->draw_node->enable();
    }
}

std::int32_t NoticeInf::initialize() {
    update_node = register_update_disabled(update_priority::modal_screen, notice_update_callback, this);
    draw_node = register_draw_disabled(draw_priority::modal_screen, notice_draw_callback, this);
    process_graphics.start_background_task(load_notice_resources, nullptr);
    timer = 0;
    state = popup_state::starting;
    return 0;
}

void NoticeInf::interrupt_notice(std::int32_t index) {
    current_animation_pool->interrupt_handle(animations[index].value, 1);
}

void NoticeInf::spawn_notice(std::int32_t index) {
    auto* file = notice_file;
    animations[index].value = file->spawn_secondary("notice", index, nullptr).value;
}

} // namespace th20

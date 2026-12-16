#include "AnimationProtocol.hpp"
#include "StageScriptProtocol.hpp"
#include "SystemProtocol.hpp"
#include "EndingMessage.hpp"

#include "AnimationFile.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "SprtCtrlInf.hpp"
#include "TextLine.hpp"

namespace th20 {

EndingMsgInf::EndingMsgInf(const EndingInstruction* first_command, std::int32_t index)
    : ending_index(0), pending_filename(nullptr), command_flags(0), line_index(0),
      text_style(0xffffffu), text_color(0xffffffu), files{}, pending_file_index(0) {
    int plain_index = 0;
    for (auto& line : lines) {
        line = current_ascii->text_animation_file()->spawn("text", plain_index + 76, -1, nullptr);
        line.resolve()->unread_text_setting = 16;
        line.resolve()->unread_text_setting_pair = 16;
        line.resolve()->base.flags.state_flags &= ~anm_state_flag::text_outline_disabled;
        ++plain_index;
    }
    int ruby_index = 0;
    for (auto& line : ruby_lines) {
        line = current_ascii->text_animation_file()->spawn("text", ruby_index + 81, -1, nullptr);
        line.resolve()->unread_text_setting = 16;
        line.resolve()->unread_text_setting_pair = 16;
        line.resolve()->base.flags.state_flags &= ~anm_state_flag::text_outline_disabled;
        ++ruby_index;
    }
    ending_index = index;
    cursor = first_command;
    command_flags.bits |= ending_message_flag::music_unfaded;
}

EndingMsgInf::~EndingMsgInf() {
    worker.close_and_join();
    for (auto& line : lines) line.retire();
    for (auto& line : ruby_lines) line.retire();
}

void EndingMsgInf::allow_fast_forward() { command_flags.bits |= ending_message_flag::fast_forward_allowed; }
std::uint32_t EndingMsgInf::waiting_for_file() { return (command_flags.bits >> ending_message_flag::waiting_for_file_bit) & 1u; }
std::uint32_t EndingMsgInf::fast_forward_allowed() { return (command_flags.bits >> ending_message_flag::fast_forward_allowed_bit) & 1u; }

extern std::int32_t screen_effect_cancel_frames;
extern SprtCtrlInf* current_animation_pool;
extern InputButtonState* process_input_views[4];

} // namespace th20

using namespace th20;

std::uint32_t EndingInf::finished() { return (ending_flags.bits >> ending_flag::finished_bit) & 1u; }

std::uint32_t EndingInf::fast_forward_locked() { return (ending_flags.bits >> ending_flag::fast_forward_locked_bit) & 1u; }

EndingInf::EndingInf() noexcept
    : unread_task_word(0), script_resource(nullptr), message(nullptr), ending_index(0),
      ending_flags(), elapsed_frames(0) {
    ecl_diagnostic_hint("initialize EndingInf\n");
}

EndingInf::~EndingInf() {
    ecl_diagnostic_hint("shutdown EndingInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    (process_allocator->release_object(message), message = nullptr);
    message = nullptr;
    current_animation_pool->release_file_slot(15);
    current_animation_pool->release_file_slot(16);
    current_animation_pool->release_file_slot(17);
    current_animation_pool->release_file_slot(18);
    TH20_RELEASE_BYTES_AND_RESET(script_resource);
    script_resource = nullptr;
    current_ending = nullptr;
    screen_effect_cancel_frames = 0;
}

void EndingInf::enable() {
    update_node->enable();
    draw_node->enable();
}

namespace th20 {
EndingInf* create_ending() {
    auto* task = process_allocator->allocate_object<EndingInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\ending.cpp:170 EndingInf");
    if (!task) return nullptr;
    if (task->initialize() != 0) goto failed;
    return task;
failed:
    if (task) {
        process_allocator->release_object(static_cast<TaskInf*>(task));
        task = nullptr;
    }
    return nullptr;
}

} // namespace th20

#define ENDING_INPUT(query, index, value) \
    (!((((index) & 1) == 1) || !process_input_views[index]) \
        ? process_input_views[index]->query(value) : 0u)

std::int32_t EndingInf::update() {
    if (message->tick() != 0) {
        if (((ending_flags.bits >> ending_flag::chosen_from_menu_bit) & 1u) == 0) {
            ending_flags.bits |= ending_flag::finished;
            process_graphics.request_scene(scene::title_score_entry);
            return chain_action::continue_chain;
        } else {
            ending_flags.bits |= ending_flag::finished;
        }
    }
    ++elapsed_frames;
    if (message->waiting_for_file() == 0 && fast_forward_locked() == 0 &&
        message->fast_forward_allowed() != 0) {
        if (ENDING_INPUT(current_bits, 2, input_button::skip) ||
            ENDING_INPUT(held_frame_count, 2, input_button::shot_bit) >= 20) {
            if (elapsed_frames % 12 != 0) return chain_action::restart_chain;
        }
    }
    return chain_action::continue_chain;
}

#undef ENDING_INPUT

namespace th20 {
template EndingMsgInf* DiagnosticAllocator::allocate_object<EndingMsgInf>(
    const char*, const EndingInstruction*, std::int32_t);

std::int32_t __cdecl ending_update_callback(void* owner) {
    return static_cast<EndingInf*>(owner)->update();
}

}

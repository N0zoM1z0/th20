#include "AnimationProtocol.hpp"
#include "EclProtocol.hpp"
#include "StageScriptProtocol.hpp"
#include "SystemProtocol.hpp"
#include "TrophyInf.hpp"
#include "EndingMessage.hpp"

#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticAllocator.hpp"
#include "DialogueText.hpp"
#include "GameResourceIo.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "ScreenInf.hpp"
#include "PauseAnimationEvents.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
#include "TextLine.hpp"
#include "Timer.hpp"
#include "Worker.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <memory_resource>
#include <string>

namespace th20 {
extern InputButtonState* process_input_views[4];
extern std::int32_t screen_effect_cancel_frames;

const char* ending_message_paths[23] = {
    "e00a0.msg", "e00a1.msg", "e00a2.msg", "e00a3.msg",
    "e00a4.msg", "e00a5.msg", "e00a6.msg", "e00a7.msg",
    "e01a0.msg", "e01a1.msg", "e01a2.msg", "e01a3.msg",
    "e01a4.msg", "e01a5.msg", "e01a6.msg", "e01a7.msg",
    "e00b.msg", "e01b.msg", "staff1.msg", "staff2.msg", "staff3.msg",
    "staff4.msg", "staff5.msg",
};
void __fastcall interrupt_handle_label3(const SprtID& handle);
int __cdecl ending_load_worker(void* argument);

namespace {
template<bool Ruby>
struct EndingTextReady {
    SprtInf* animation;
    explicit EndingTextReady(SprtInf* const& target) : animation(target) {}
    void operator()() const {
        animation->start_stage();
    }
};
struct EndingText {
    EndingMsgInf* owner;
    std::pmr::string text;
    SprtInf* animation;
    EndingText(EndingMsgInf* owner, const std::pmr::string& text, SprtInf* animation);
    void operator()() const;
};
struct EndingRubyText {
    EndingMsgInf* owner;
    std::pmr::string text;
    int horizontal, spacing;
    SprtInf* animation;
    EndingRubyText(EndingMsgInf* owner, const std::pmr::string& text,
                   const int& horizontal, const int& spacing, SprtInf* animation);
    void operator()() const;
};
}

#define ENDING_ARGUMENT(type, index) reinterpret_cast<const type*>(cursor->arguments)[index]
#define ENDING_INPUT(query, index, value) \
    (!((((index) & 1) == 1) || !process_input_views[index]) \
        ? process_input_views[index]->query(value) : 0u)
#define ENDING_TASK current_ending
#define ENDING_TEXT_QUEUE current_ascii

int EndingMsgInf::execute_frame() {
    if ((command_flags.bits >> ending_message_flag::waiting_for_file_bit) & 1u) return 0;
    while (static_cast<int>(script_time) >= cursor->time) {
        switch (cursor->opcode) {
        default:
        case ending_opcode::end_script:
        case ending_opcode::end_script_1:
        case ending_opcode::end_script_2:
            return -1;
        case ending_opcode::text_line: {
            std::pmr::string text(dialogue_text::decode(reinterpret_cast<const char*>(cursor->arguments)));
            if (line_index == 0) {
                for (int i = 0; i < 5; ++i) {
                    pause_menu_event3(lines[i]);
                    pause_menu_event3(ruby_lines[i]);
                }
            }
            pause_menu_event3(lines[line_index]);
            pause_menu_event3(ruby_lines[line_index]);
            if (text[0] == '|') {
                const int horizontal = std::atoi(&text[1]);
                char* separator = std::strchr(&text[1], ',');
                const int spacing = std::atoi(&separator[1]);
                separator = std::strchr(&separator[1], ',');
                std::pmr::string ruby(&separator[1]);
                ENDING_TEXT_QUEUE->enqueue_task(std::function<void()>(
                    EndingRubyText(this, ruby, horizontal, spacing, ruby_lines[line_index].resolve())));
            } else {
                ENDING_TEXT_QUEUE->enqueue_task(std::function<void()>(
                    EndingText(this, text, lines[line_index].resolve())));
                ++line_index;
                if (line_index >= 5) line_index = 0;
            }
        }
            break;
        case ending_opcode::clear_text:
            for (int i = 0; i < 5; ++i) {
                interrupt_handle_label3(lines[i]);
                interrupt_handle_label3(ruby_lines[i]);
            }
            break;
        case ending_opcode::wait:
            if (static_cast<int>(wait) <= 0) wait = ENDING_ARGUMENT(std::int32_t, 0);
            wait--;
            if (ENDING_ARGUMENT(std::int32_t, 0) < 0) wait = 999;
            if (ENDING_INPUT(pressed_bits, 0, input_button::confirm) || static_cast<int>(wait) <= 0) {
                process_sound.request_effect(sound_effect::player_shot, 0);
                wait = 0;
                break;
            }
            if (!ENDING_TASK->skip_locked() &&
                (ENDING_INPUT(current_bits, 0, input_button::skip) || ENDING_INPUT(held_frame_count, 0, input_button::shot_bit) >= 20) &&
                wait % 6 == 0) {
                wait = 0;
                break;
            }
            goto next_frame;
        case ending_opcode::wait_new_page:
            if (static_cast<int>(wait) <= 0) wait = ENDING_ARGUMENT(std::int32_t, 0);
            wait--;
            if (ENDING_INPUT(pressed_bits, 0, input_button::confirm) || static_cast<int>(wait) <= 0) {
                process_sound.request_effect(sound_effect::player_shot, 0);
                wait = 0;
                line_index = 0;
                screen_effect_cancel_frames = 0;
                break;
            }
            if (!ENDING_TASK->skip_locked() &&
                (ENDING_INPUT(current_bits, 0, input_button::skip) || ENDING_INPUT(held_frame_count, 0, input_button::shot_bit) >= 20) &&
                wait % 6 == 0) {
                wait = 0;
                line_index = 0;
                screen_effect_cancel_frames = 0;
                break;
            }
            goto next_frame;
        case ending_opcode::load_animation_file:
            current_ascii->create_transition_animation(480.0f, 392.0f);
            current_animation_pool->release_file_slot(
                ENDING_ARGUMENT(std::int32_t, 0) + 15);
            command_flags.bits |= ending_message_flag::waiting_for_file;
            pending_filename = &reinterpret_cast<const char*>(cursor->arguments)[4];
            pending_file_index = ENDING_ARGUMENT(std::int32_t, 0);
            worker.start(ending_load_worker, static_cast<void*>(this));
            cursor = reinterpret_cast<const EndingInstruction*>(
                reinterpret_cast<const std::uint8_t*>(&cursor->arguments[0]) + cursor->payload_size);
            return 0;
        case ending_opcode::spawn_animation:
            spawned[ENDING_ARGUMENT(std::int32_t, 0)].retire();
            spawned[ENDING_ARGUMENT(std::int32_t, 0)] = files[ENDING_ARGUMENT(std::int32_t, 1)]->spawn(
                nullptr, ENDING_ARGUMENT(std::int32_t, 2), -1, nullptr);
            break;
        case ending_opcode::spawn_animation_normal:
            if (session.mode() == difficulty::normal) {
                spawned[ENDING_ARGUMENT(std::int32_t, 0)].retire();
                spawned[ENDING_ARGUMENT(std::int32_t, 0)] = files[ENDING_ARGUMENT(std::int32_t, 1)]->spawn(
                    nullptr, ENDING_ARGUMENT(std::int32_t, 2), -1, nullptr);
            }
            break;
        case ending_opcode::spawn_animation_hard:
            if (session.mode() == difficulty::hard) {
                spawned[ENDING_ARGUMENT(std::int32_t, 0)].retire();
                spawned[ENDING_ARGUMENT(std::int32_t, 0)] = files[ENDING_ARGUMENT(std::int32_t, 1)]->spawn(
                    nullptr, ENDING_ARGUMENT(std::int32_t, 2), -1, nullptr);
            }
            break;
        case ending_opcode::spawn_animation_lunatic:
            if (session.mode() == difficulty::lunatic) {
                spawned[ENDING_ARGUMENT(std::int32_t, 0)].retire();
                spawned[ENDING_ARGUMENT(std::int32_t, 0)] = files[ENDING_ARGUMENT(std::int32_t, 1)]->spawn(
                    nullptr, ENDING_ARGUMENT(std::int32_t, 2), -1, nullptr);
            }
            break;
        case ending_opcode::set_text_color:
            text_style = ENDING_ARGUMENT(std::uint32_t, 0);
            text_color = ENDING_ARGUMENT(std::uint32_t, 1);
            break;
        case ending_opcode::play_music:
            process_graphics.preload_stage_music(0, reinterpret_cast<const char*>(cursor->arguments));
            if (std::strcmp(reinterpret_cast<const char*>(cursor->arguments), "bgm/th20_15") == 0) {
                process_graphics.play_front_dialogue_voice(0, 15);
            } else if (std::strcmp(reinterpret_cast<const char*>(cursor->arguments), "bgm/th20_14") == 0) {
                process_graphics.play_front_dialogue_voice(0, 16);
            } else {
                process_graphics.play_front_dialogue_voice(0, 17);
            }
            break;
        case ending_opcode::fade_music:
            process_graphics.fade_music(3.0f);
            command_flags.bits &= ~ending_message_flag::music_unfaded;
            break;
        case ending_opcode::start_staff_roll: {
            if (!ENDING_TASK->loading()) {
                show_ending_trophy(ending_index);
                for (int i = 0; i < 5; ++i) {
                    lines[i].retire();
                    ruby_lines[i].retire();
                }
                for (auto handle : spawned) handle.retire();
                EndingResource* resource;
                if (ending_index == 16 || ending_index == 17) {
                    resource = ENDING_TASK->read_script(ending_message_paths[22]);
                    if (!resource) return -1;
                } else {
                    switch (session.mode()) {
                    default:
                    case difficulty::easy:
                        resource = ENDING_TASK->read_script(ending_message_paths[18]);
                        if (!resource) return -1;
                        break;
                    case difficulty::normal:
                        resource = ENDING_TASK->read_script(ending_message_paths[19]);
                        if (!resource) return -1;
                        break;
                    case difficulty::hard:
                        resource = ENDING_TASK->read_script(ending_message_paths[20]);
                        if (!resource) return -1;
                        break;
                    case difficulty::lunatic:
                        resource = ENDING_TASK->read_script(ending_message_paths[21]);
                        if (!resource) return -1;
                    }
                }
                cursor = reinterpret_cast<const EndingInstruction*>(
                    resource->entries[0].script_offset + reinterpret_cast<std::uintptr_t>(resource));
                age = 0;
                script_time = 0;
                wait = 0;
                text_style = 0xffffff;
                command_flags.bits |= ending_message_flag::fast_forward_allowed;
            } else {
                return -1;
            }
            continue;
        }
        case ending_opcode::fade_in:
            screen_effect_priority(screen_effect::fade_out_clipped, ENDING_ARGUMENT(std::uint32_t, 0), 0, 0, 0, draw_priority::screen_effect);
            break;
        case ending_opcode::fade_out:
            screen_effect_priority(screen_effect::fade_in_clipped, ENDING_ARGUMENT(std::uint32_t, 0), 0, 0, 0, draw_priority::screen_effect);
            break;
        }
        cursor = reinterpret_cast<const EndingInstruction*>(
            reinterpret_cast<const std::uint8_t*>(&cursor->arguments[0]) + cursor->payload_size);
    }
    { script_time++; }
next_frame:
    return 0;
}

int EndingMsgInf::tick() {
    if (execute_frame()) return 1;
    age++;
    return 0;
}

EndingText::EndingText(EndingMsgInf* m, const std::pmr::string& line, SprtInf* draw)
    : owner(m), text(line), animation(draw) {}
EndingRubyText::EndingRubyText(EndingMsgInf* m, const std::pmr::string& line,
                               const int& x, const int& width, SprtInf* draw)
    : owner(m), text(line), horizontal(x), spacing(width), animation(draw) {}
void EndingRubyText::operator()() const {
    const char* contents = text.c_str();
    const int align = spacing;
    const int x = horizontal;
    const auto style = owner->text_color;
    SprtInf* const target = animation;
    current_animation_pool->draw_formatted_text(
        target, style, 0x20ffffffu, 18, x, align, 0,
        std::function<void()>(EndingTextReady<true>(animation)), contents);
}
void EndingText::operator()() const {
    const char* contents = text.c_str();
    const auto color = owner->text_color;
    const auto style = owner->text_style;
    SprtInf* const target = animation;
    current_animation_pool->draw_formatted_text(
        target, style, color, 4, 0, 0, 0,
        std::function<void()>(EndingTextReady<false>(animation)), contents);
}

} // namespace th20

using namespace th20;

std::uint32_t EndingInf::skip_locked() {
    return ending_flags.bits & ending_flag::skip_locked;
}

std::uint32_t EndingInf::loading() {
    return (ending_flags.bits >> ending_flag::chosen_from_menu_bit) & 1u;
}

EndingResource* EndingInf::read_script(const char* path) {
    auto* loaded = reinterpret_cast<EndingResource*>(read_game_resource(resource_path(path), nullptr, 0));
    if (script_resource) {
        process_allocator->release_bytes(script_resource);
        script_resource = nullptr;
    }
    script_resource = loaded;
    return script_resource;
}

namespace th20 {
int EndingMsgInf::load_pending_file() {
    files[pending_file_index] = current_animation_pool->
        find_or_load_file(pending_file_index + 15, pending_filename);
    command_flags.bits &= ~ending_message_flag::waiting_for_file;
    current_ascii->clear_loading_animation();
    return 0;
}

} // namespace th20

int EndingInf::load_next() {
    return message->load_pending_file();
}

namespace th20 {
int __cdecl ending_load_worker(void*) {
    ENDING_TASK->load_next();
    return 0;
}

#undef ENDING_ARGUMENT
#undef ENDING_INPUT
#undef ENDING_TASK
#undef ENDING_TEXT_QUEUE
}

#include "EndingMessage.hpp"

#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DiagnosticAllocator.hpp"
#include "DialogueText.hpp"
#include "GameResourceIo.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "NativeCardAsciiTaskQueueView.hpp"
#include "NativeCardHudAnimationView.hpp"
#include "NativeFileClearPoolView.hpp"
#include "NativeRendererFormattedTextView.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "NativeScreenEffect.hpp"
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
extern void* native_scene_task_5c49e8;
extern InputButtonState* process_input_views[4];
extern std::int32_t native_screen_stopped_5ba518;

const char* ending_message_paths[23] = {
    "e00a0.msg", "e00a1.msg", "e00a2.msg", "e00a3.msg",
    "e00a4.msg", "e00a5.msg", "e00a6.msg", "e00a7.msg",
    "e01a0.msg", "e01a1.msg", "e01a2.msg", "e01a3.msg",
    "e01a4.msg", "e01a5.msg", "e01a6.msg", "e01a7.msg",
    "e00b.msg", "e01b.msg", "staff1.msg", "staff2.msg", "staff3.msg",
    "staff4.msg", "staff5.msg",
};
void __fastcall cancel_animation_handle_mode3(const AnimationHandle& handle);
int __cdecl ending_load_worker(void* argument);
struct TrophyInf;
TrophyInf* __cdecl show_ending_trophy(std::int32_t ending_index);
const char* stage_background_path(const char* name);

namespace {
template<bool Ruby>
struct EndingTextReady {
    Animation* animation;
    explicit EndingTextReady(Animation* const& target) : animation(target) {}
    void operator()() const {
        reinterpret_cast<NativeHudAnimationView*>(animation)->start_stage_4888e0();
    }
};
struct EndingText {
    EndingMsgInf* owner;
    std::pmr::string text;
    Animation* animation;
    EndingText(EndingMsgInf* owner, const std::pmr::string& text, Animation* animation);
    void operator()() const;
};
struct EndingRubyText {
    EndingMsgInf* owner;
    std::pmr::string text;
    int horizontal, spacing;
    Animation* animation;
    EndingRubyText(EndingMsgInf* owner, const std::pmr::string& text,
                   const int& horizontal, const int& spacing, Animation* animation);
    void operator()() const;
};
}

#define ENDING_ARGUMENT(type, index) reinterpret_cast<const type*>(cursor->arguments)[index]
#define ENDING_INPUT(query, index, value) \
    (!((((index) & 1) == 1) || !process_input_views[index]) \
        ? process_input_views[index]->query(value) : 0u)
#define ENDING_TASK static_cast<EndingInf*>(native_scene_task_5c49e8)
#define ENDING_TEXT_QUEUE reinterpret_cast<NativeCardAsciiTaskQueueView*>(current_ascii)

int EndingMsgInf::execute_frame() {
    if ((command_flags.bits >> 2) & 1u) return 0;
    while (static_cast<int>(script_time) >= cursor->time) {
        switch (cursor->opcode) {
        default:
        case 0:
        case 1:
        case 2:
            return -1;
        case 3: {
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
                ENDING_TEXT_QUEUE->enqueue_470180(std::function<void()>(
                    EndingRubyText(this, ruby, horizontal, spacing, ruby_lines[line_index].resolve())));
            } else {
                ENDING_TEXT_QUEUE->enqueue_470180(std::function<void()>(
                    EndingText(this, text, lines[line_index].resolve())));
                ++line_index;
                if (line_index >= 5) line_index = 0;
            }
        }
            break;
        case 4:
            for (int i = 0; i < 5; ++i) {
                cancel_animation_handle_mode3(lines[i]);
                cancel_animation_handle_mode3(ruby_lines[i]);
            }
            break;
        case 5:
            if (static_cast<int>(wait) <= 0) wait = ENDING_ARGUMENT(std::int32_t, 0);
            wait--;
            if (ENDING_ARGUMENT(std::int32_t, 0) < 0) wait = 999;
            if (ENDING_INPUT(pressed_bits, 0, 0x80001) || static_cast<int>(wait) <= 0) {
                process_sound.request_effect(0, 0);
                wait = 0;
                break;
            }
            if (!ENDING_TASK->skip_locked() &&
                (ENDING_INPUT(current_bits, 0, 0x200) || ENDING_INPUT(held_frame_count, 0, 0) >= 20) &&
                wait % 6 == 0) {
                wait = 0;
                break;
            }
            goto next_frame;
        case 6:
            if (static_cast<int>(wait) <= 0) wait = ENDING_ARGUMENT(std::int32_t, 0);
            wait--;
            if (ENDING_INPUT(pressed_bits, 0, 0x80001) || static_cast<int>(wait) <= 0) {
                process_sound.request_effect(0, 0);
                wait = 0;
                line_index = 0;
                native_screen_stopped_5ba518 = 0;
                break;
            }
            if (!ENDING_TASK->skip_locked() &&
                (ENDING_INPUT(current_bits, 0, 0x200) || ENDING_INPUT(held_frame_count, 0, 0) >= 20) &&
                wait % 6 == 0) {
                wait = 0;
                line_index = 0;
                native_screen_stopped_5ba518 = 0;
                break;
            }
            goto next_frame;
        case 7:
            current_ascii->create_transition_animation(480.0f, 392.0f);
            static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(
                ENDING_ARGUMENT(std::int32_t, 0) + 15);
            command_flags.bits |= 4u;
            pending_filename = &reinterpret_cast<const char*>(cursor->arguments)[4];
            pending_file_index = ENDING_ARGUMENT(std::int32_t, 0);
            worker.start(ending_load_worker, static_cast<void*>(this));
            cursor = reinterpret_cast<const EndingInstruction*>(
                reinterpret_cast<const std::uint8_t*>(&cursor->arguments[0]) + cursor->payload_size);
            return 0;
        case 8:
            spawned[ENDING_ARGUMENT(std::int32_t, 0)].retire();
            spawned[ENDING_ARGUMENT(std::int32_t, 0)] = files[ENDING_ARGUMENT(std::int32_t, 1)]->spawn(
                nullptr, ENDING_ARGUMENT(std::int32_t, 2), -1, nullptr);
            break;
        case 15:
            if (session.mode() == 1) {
                spawned[ENDING_ARGUMENT(std::int32_t, 0)].retire();
                spawned[ENDING_ARGUMENT(std::int32_t, 0)] = files[ENDING_ARGUMENT(std::int32_t, 1)]->spawn(
                    nullptr, ENDING_ARGUMENT(std::int32_t, 2), -1, nullptr);
            }
            break;
        case 16:
            if (session.mode() == 2) {
                spawned[ENDING_ARGUMENT(std::int32_t, 0)].retire();
                spawned[ENDING_ARGUMENT(std::int32_t, 0)] = files[ENDING_ARGUMENT(std::int32_t, 1)]->spawn(
                    nullptr, ENDING_ARGUMENT(std::int32_t, 2), -1, nullptr);
            }
            break;
        case 17:
            if (session.mode() == 3) {
                spawned[ENDING_ARGUMENT(std::int32_t, 0)].retire();
                spawned[ENDING_ARGUMENT(std::int32_t, 0)] = files[ENDING_ARGUMENT(std::int32_t, 1)]->spawn(
                    nullptr, ENDING_ARGUMENT(std::int32_t, 2), -1, nullptr);
            }
            break;
        case 9:
            text_style = ENDING_ARGUMENT(std::uint32_t, 0);
            text_color = ENDING_ARGUMENT(std::uint32_t, 1);
            break;
        case 10:
            process_graphics.preload_stage_music(0, reinterpret_cast<const char*>(cursor->arguments));
            if (std::strcmp(reinterpret_cast<const char*>(cursor->arguments), "bgm/th20_15") == 0) {
                process_graphics.play_front_dialogue_voice_4d9b50(0, 15);
            } else if (std::strcmp(reinterpret_cast<const char*>(cursor->arguments), "bgm/th20_14") == 0) {
                process_graphics.play_front_dialogue_voice_4d9b50(0, 16);
            } else {
                process_graphics.play_front_dialogue_voice_4d9b50(0, 17);
            }
            break;
        case 11:
            process_graphics.fade_music(3.0f);
            command_flags.bits &= ~1u;
            break;
        case 12: {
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
                    case 0:
                        resource = ENDING_TASK->read_script(ending_message_paths[18]);
                        if (!resource) return -1;
                        break;
                    case 1:
                        resource = ENDING_TASK->read_script(ending_message_paths[19]);
                        if (!resource) return -1;
                        break;
                    case 2:
                        resource = ENDING_TASK->read_script(ending_message_paths[20]);
                        if (!resource) return -1;
                        break;
                    case 3:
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
                command_flags.bits |= 2u;
            } else {
                return -1;
            }
            continue;
        }
        case 13:
            screen_effect_priority(0, ENDING_ARGUMENT(std::uint32_t, 0), 0, 0, 0, 109);
            break;
        case 14:
            screen_effect_priority(5, ENDING_ARGUMENT(std::uint32_t, 0), 0, 0, 0, 109);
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

EndingText::EndingText(EndingMsgInf* m, const std::pmr::string& line, Animation* draw)
    : owner(m), text(line), animation(draw) {}
EndingRubyText::EndingRubyText(EndingMsgInf* m, const std::pmr::string& line,
                               const int& x, const int& width, Animation* draw)
    : owner(m), text(line), horizontal(x), spacing(width), animation(draw) {}
void EndingRubyText::operator()() const {
    const char* contents = text.c_str();
    const int align = spacing;
    const int x = horizontal;
    const auto style = owner->text_color;
    Animation* const target = animation;
    reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_formatted_text_44ac20(
        target, style, 0x20ffffffu, 18, x, align, 0,
        std::function<void()>(EndingTextReady<true>(animation)), contents);
}
void EndingText::operator()() const {
    const char* contents = text.c_str();
    const auto color = owner->text_color;
    const auto style = owner->text_style;
    Animation* const target = animation;
    reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_formatted_text_44ac20(
        target, style, color, 4, 0, 0, 0,
        std::function<void()>(EndingTextReady<false>(animation)), contents);
}

} // namespace th20

using namespace th20;

std::uint32_t EndingInf::skip_locked() {
    return ending_flags.bits & 1u;
}

std::uint32_t EndingInf::loading() {
    return (ending_flags.bits >> 2) & 1u;
}

EndingResource* EndingInf::read_script(const char* path) {
    auto* loaded = reinterpret_cast<EndingResource*>(read_game_resource(stage_background_path(path), nullptr, 0));
    if (script_resource) {
        process_allocator->release_bytes(script_resource);
        script_resource = nullptr;
    }
    script_resource = loaded;
    return script_resource;
}

namespace th20 {
int EndingMsgInf::load_pending_file() {
    files[pending_file_index] = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->
        find_or_load_file_44eb30(pending_file_index + 15, pending_filename);
    command_flags.bits &= ~4u;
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

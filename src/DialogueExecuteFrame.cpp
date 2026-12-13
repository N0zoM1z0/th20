#include "DialogueText.hpp"

#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "DialogueFrameTasks.hpp"
#include "EnemyController.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "HudGauge.hpp"
#include "InputState.hpp"
#include "NativeAnimationReadView.hpp"
#include "NativeCardAsciiTaskQueueView.hpp"
#include "NativeCardFinishViews.hpp"
#include "PauseAnimationEvents.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
#include "StageDefinition.hpp"
#include "TextLine.hpp"

#include <cstdlib>
#include <cstring>

class StageClearInf;

namespace th20 {

extern InputButtonState* process_input_views[4];
namespace {
std::int32_t player_dialogue_scripts[2] = {66, 77};
}
extern const float native_one, native_two, native_six_56f00c;
extern float native_texture_scale_5b8818;
void __fastcall cancel_animation_handle_mode3(const AnimationHandle& handle);
StageClearInf* create_stage_clear(std::int32_t index);

namespace dialogue_frame {
extern const char text_clear_spaces[] =
    "                                                                     ";
}

// The original input view returns zero when unavailable. Keep each query
// at its call site, including the second read of the pointer.
#define DIALOGUE_INPUT(query, index, argument) \
    (!((((index) & 1) == 1) || !process_input_views[index]) \
        ? process_input_views[index]->query(argument) : 0u)
#define DIALOGUE_ARGUMENT(type, index) reinterpret_cast<const type*>(script + 4)[index]
#define DIALOGUE_TEXT_QUEUE reinterpret_cast<NativeCardAsciiTaskQueueView*>(current_ascii)

namespace {
struct DialogueCommand {
    std::uint16_t time;
    std::uint8_t opcode, argument_bytes;
    // The first payload word begins immediately after the header.
    // Later words, when present, are accessed through the opcode's view.
    std::int32_t first_argument[1];
};
}

std::int32_t Dialogue::execute_frame() {
    using namespace dialogue_frame;

    if (ready_state > 0) {
        --ready_state;
    }
    if (field_110 <= 0) {
        if (DIALOGUE_INPUT(replay_pressed_bits, 0, 0x200) || DIALOGUE_INPUT(replay_pressed_bits, 0, 1)) {
            flags.flag_6 = 1;
        }
    } else {
        --field_110;
        flags.flag_6 = 0;
    }
    if (flags.flag_0 && flags.flag_6 &&
        (DIALOGUE_INPUT(replay_held_frame_count, 0, 9) >= 20 || DIALOGUE_INPUT(replay_held_frame_count, 0, 0) >= 20)) {
        timer_14 = *reinterpret_cast<const std::uint16_t*>(script);
    }
    while (static_cast<int>(timer_14) >= *reinterpret_cast<const std::uint16_t*>(script)) {
        switch (reinterpret_cast<const DialogueCommand*>(script)->opcode) {
        case 0:
            return -1;
        case 26:
            flags.flag_1 = 1;
            break;
        case 15:
            {
                DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(WriteLiveText<&Dialogue::handle_58>(this, handle_58.resolve())));
            }
            break;
        case 16:
            {
                DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(WriteLiveText<&Dialogue::handle_5c>(this, handle_5c.resolve())));
            }
            break;
        case 28:
            text_position.x = DIALOGUE_ARGUMENT(float, 0) * native_two;
            text_position.y = DIALOGUE_ARGUMENT(float, 1) * native_two;
            break;
        case 17:
            if (field_108 == 0) {
                if (field_10c == 0) {
                    text_width = 0.0f;
                    pause_menu_event3(handle_58);
                    pause_menu_event3(handle_5c);
                    pause_menu_event3(handle_60);
                    pause_menu_event3(handle_64);
                }
                std::pmr::string line(dialogue_text::decode(reinterpret_cast<const char*>(script + 4)));
                if (line[0] == '|') {
                    const int horizontal = std::atoi(&line[1]);
                    char* separator = std::strchr(&line[1], ',');
                    const int spacing = std::atoi(&separator[1]);
                    separator = std::strchr(&separator[1], ',');
                    std::pmr::string ruby(&separator[1]);
                    DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(
                        WriteRubyText<&Dialogue::handle_60, false>(this, ruby, horizontal, spacing, handle_60.resolve())));
                } else {
                    const float width = static_cast<float>((line.size() * 8 / 16) * 16 - 24) * native_two;
                    text_width = width > text_width ? width : text_width;
                    rebuild_box(text_position.x, text_position.y, text_width, flags.bits_2_5 * 3 + field_114);
                    size_box(text_width, field_114 + flags.bits_2_5 * 2);
                    DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(
                        WriteTextCopy<&Dialogue::handle_58, false>(this, line, handle_58.resolve())));
                    switch (field_114) {
                    case 0:
                        handle_58.set_position(text_position);
                        break;
                    case 1:
                    case 2:
                        handle_58.set_position(text_position);
                        handle_60.set_position(text_position);
                        handle_5c.set_position(text_position);
                        handle_64.set_position(text_position);
                        break;
                    }
                    ++field_108;
                }
            } else {
                std::pmr::string line(dialogue_text::decode(reinterpret_cast<const char*>(script + 4)));
                if (line[0] == '|') {
                    const int horizontal = std::atoi(&line[1]);
                    char* separator = std::strchr(&line[1], ',');
                    const int spacing = std::atoi(&separator[1]);
                    separator = std::strchr(&separator[1], ',');
                    std::pmr::string ruby(&separator[1]);
                    DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(
                        WriteRubyText<&Dialogue::handle_64, true>(this, ruby, horizontal, spacing, handle_64.resolve())));
                } else {
                    const float width = static_cast<float>((line.size() * 8 / 16) * 16 - 24) * native_two;
                    text_width = width > text_width ? width : text_width;
                    rebuild_box(text_position.x, text_position.y, text_width, (field_114 + flags.bits_2_5 * 3) + 24);
                    size_box(text_width, field_114 + flags.bits_2_5 * 2 + 8);
                    DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(
                        WriteTextCopy<&Dialogue::handle_5c, true>(this, line, handle_5c.resolve())));
                    switch (field_114) {
                    case 0:
                        handle_58.set_position(text_position);
                        break;
                    case 1:
                    case 2:
                        handle_58.set_position(text_position);
                        handle_60.set_position(text_position);
                        handle_5c.set_position(text_position);
                        handle_64.set_position(text_position);
                        break;
                    }
                }
            }
            break;
        case 18: {
            retire_box();
            { DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(ClearText<&Dialogue::handle_58, 11, true>(this, handle_58.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(ClearText<&Dialogue::handle_5c, 11, true>(this, handle_5c.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(ClearText<&Dialogue::handle_60, 18, true>(this, handle_60.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(ClearText<&Dialogue::handle_64, 18, true>(this, handle_64.resolve()))); }
            {
                pause_menu_event3(handle_58);
                pause_menu_event3(handle_5c);
                pause_menu_event3(handle_60);
                pause_menu_event3(handle_64);
            }
            break;
        }
        // The original case also retains the enclosing switch terminator.
        break;
        case 1: {
            const int index = DIALOGUE_ARGUMENT(std::int32_t, 0);
            if (index == 0) {
                portraits[index] = player(0)->animation_file_ref()->spawn(nullptr, player_dialogue_scripts[session.primary_profile_kind()], -1, nullptr);
                portraits[index].interrupt_offset_7((index + (player_record(0)->field_0c_value() / 2) * 10) + 10);
            } else {
                portraits[index] = enemy_controller(0)->animation_file(current_stage_definition->animation_groups[index].scripts.animation_28.words[StageAnimationReference::File])->spawn(
                    nullptr, current_stage_definition->animation_groups[index].scripts.animation_28.words[StageAnimationReference::Script], -1, nullptr);
            }
            break;
        }
        case 2: {
            const int index = DIALOGUE_ARGUMENT(std::int32_t, 0);
            portrait_overlays[index] = enemy_controller(0)->animation_file(current_stage_definition->animation_groups[index].scripts.animation_28.words[StageAnimationReference::File])->spawn(
                nullptr, current_stage_definition->animation_groups[index].scripts.animation_28.words[StageAnimationReference::Script], -1, nullptr);
            field_138 = 0;
            break;
        }
        case 31:
            portrait_overlays[1] = enemy_controller(0)->animation_file(current_stage_definition->animation_groups[1].scripts.animation_28.words[StageAnimationReference::File])->spawn(
                nullptr, current_stage_definition->animation_groups[1].scripts.animation_28.words[StageAnimationReference::Script], -1, nullptr);
            field_138 = 0;
            break;
        case 25:
            reinterpret_cast<NativeAnimationReadView*>(handle_58.resolve())->vector_484_44cb00().y = static_cast<float>(DIALOGUE_ARGUMENT(std::int32_t, 0));
            reinterpret_cast<NativeAnimationReadView*>(handle_5c.resolve())->vector_484_44cb00().y = static_cast<float>(DIALOGUE_ARGUMENT(std::int32_t, 0));
            reinterpret_cast<NativeAnimationReadView*>(handle_60.resolve())->vector_484_44cb00().y = static_cast<float>(DIALOGUE_ARGUMENT(std::int32_t, 0));
            reinterpret_cast<NativeAnimationReadView*>(handle_64.resolve())->vector_484_44cb00().y = static_cast<float>(DIALOGUE_ARGUMENT(std::int32_t, 0));
            break;
        case 23:
            portraits[0].interrupt(7);
            portraits[1].interrupt(7);
            break;
        case 24:
            portrait_overlays[0].interrupt(7);
            portrait_overlays[1].interrupt(7);
            break;
        case 4:
            cancel_animation_handle(portraits[DIALOGUE_ARGUMENT(std::int32_t, 0)]);
            portraits[DIALOGUE_ARGUMENT(std::int32_t, 0)] = 0;
            break;
        case 5:
            cancel_animation_handle(portrait_overlays[DIALOGUE_ARGUMENT(std::int32_t, 0)]);
            portrait_overlays[DIALOGUE_ARGUMENT(std::int32_t, 0)] = 0;
            cancel_animation_handle(handle_68);
            break;
        case 6:
            { DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(ClearText<&Dialogue::handle_58, 11, false>(this, handle_58.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(ClearText<&Dialogue::handle_5c, 11, false>(this, handle_5c.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(ClearText<&Dialogue::handle_60, 18, false>(this, handle_60.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_470180(std::function<void()>(ClearText<&Dialogue::handle_64, 18, false>(this, handle_64.resolve()))); }
            {
                cancel_animation_handle(handle_58);
                cancel_animation_handle(handle_5c);
                cancel_animation_handle(handle_60);
                cancel_animation_handle(handle_64);
                retire_box();
            }
            break;
        case 33:
            if (DIALOGUE_ARGUMENT(std::int32_t, 0) == 0) {
                pause_menu_event3(portraits[DIALOGUE_ARGUMENT(std::int32_t, 1)]);
            } else {
                pause_menu_event3(portrait_overlays[DIALOGUE_ARGUMENT(std::int32_t, 1)]);
            }
            break;
        case 34:
            if (DIALOGUE_ARGUMENT(std::int32_t, 0) == 0) {
                play_text_ready_event(portraits[DIALOGUE_ARGUMENT(std::int32_t, 1)]);
            } else {
                play_text_ready_event(portrait_overlays[DIALOGUE_ARGUMENT(std::int32_t, 1)]);
            }
            break;
        case 7:
            for (int i = 0; i < 4; ++i) {
                pause_menu_event3(portrait_overlays[i]);
                if (i == DIALOGUE_ARGUMENT(std::int32_t, 0)) {
                    play_text_ready_event(portraits[DIALOGUE_ARGUMENT(std::int32_t, 0)]);
                } else {
                    pause_menu_event3(portraits[i]);
                }
            }
            cancel_animation_handle_mode2(handle_54);
            field_114 = 0;
            reinterpret_cast<NativeAnimationReadView*>(handle_58.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_5c.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_60.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_64.resolve())->vector_484_44cb00().y = 0.0f;
            field_108 = 0;
            field_10c = 0;
            flags.flag_1 = 0;
            break;
        case 8:
            for (int i = 0; i < 4; ++i) {
                pause_menu_event3(portraits[i]);
                if (i == DIALOGUE_ARGUMENT(std::int32_t, 0)) {
                    play_text_ready_event(portrait_overlays[DIALOGUE_ARGUMENT(std::int32_t, 0)]);
                } else {
                    pause_menu_event3(portrait_overlays[i]);
                }
            }
            cancel_animation_handle_mode3(handle_54);
            field_114 = 1;
            reinterpret_cast<NativeAnimationReadView*>(handle_58.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_5c.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_60.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_64.resolve())->vector_484_44cb00().y = 0.0f;
            field_108 = 0;
            field_10c = 0;
            flags.flag_1 = 0;
            break;
        case 32:
            cancel_animation_handle_mode3(handle_54);
            field_114 = DIALOGUE_ARGUMENT(std::int32_t, 0);
            reinterpret_cast<NativeAnimationReadView*>(handle_58.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_5c.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_60.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_64.resolve())->vector_484_44cb00().y = 0.0f;
            field_108 = 0;
            field_10c = 0;
            flags.flag_1 = 0;
            break;
        case 9:
            for (int i = 0; i < 4; ++i) {
                pause_menu_event3(portraits[i]);
                pause_menu_event3(portrait_overlays[i]);
            }
            cancel_animation_handle_mode3(handle_54);
            field_114 = 2;
            reinterpret_cast<NativeAnimationReadView*>(handle_58.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_5c.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_60.resolve())->vector_484_44cb00().y = 0.0f;
            reinterpret_cast<NativeAnimationReadView*>(handle_64.resolve())->vector_484_44cb00().y = 0.0f;
            field_108 = 0;
            field_10c = 0;
            flags.flag_1 = 0;
            break;
        case 10:
            flags.flag_0 = DIALOGUE_ARGUMENT(std::int8_t, 0);
            break;
        case 13:
            {
                portraits[DIALOGUE_ARGUMENT(std::int32_t, 1)].interrupt_offset_7(
                    DIALOGUE_ARGUMENT(std::int32_t, 0) + 10 + (player_record(0)->field_0c_value() / 2) * 10);
            }
            break;
        case 14:
            {
                portrait_overlays[DIALOGUE_ARGUMENT(std::int32_t, 1)].interrupt_offset_7(DIALOGUE_ARGUMENT(std::int32_t, 0) + 10);
            }
            break;
        case 11:
            if (static_cast<int>(timer_24) <= 0) {
                timer_24 = DIALOGUE_ARGUMENT(std::int32_t, 0);
            }
            { timer_24--; }
            if ((DIALOGUE_INPUT(replay_pressed_bits, 0, 0x80001) || static_cast<int>(timer_24) <= 0) && field_110 <= 0) {
                if (static_cast<int>(timer_24) <= 0) {
                    field_110 = 40;
                }
                process_sound.request_effect(0, 0);
                timer_24 = 0;
                field_108 = 0;
                field_10c = 0;
                break;
            }
            if (flags.flag_0 && flags.flag_6 &&
                (DIALOGUE_INPUT(replay_held_frame_count, 0, 9) >= 20 || DIALOGUE_INPUT(replay_held_frame_count, 0, 0) >= 20)) {
                timer_24 = 0;
                field_108 = 0;
                field_10c = 0;
                break;
            }
            goto update_text_position;
        case 12:
            ready_state = 1;
            break;
        case 19:
            process_graphics.play_front_dialogue_voice_4d9b50(1, current_stage_definition->voice_ids[1]);
            current_front->message_animation_file()->spawn(nullptr, 2, -1, nullptr);
            player_table().set_field_1f0(0);
            break;
        case 20: {
            const int index = DIALOGUE_ARGUMENT(std::int32_t, 0);
            handle_68 = enemy_controller(0)->animation_file(current_stage_definition->animation_groups[index].scripts.animation_20.words[StageAnimationReference::File])->spawn(
                nullptr, current_stage_definition->animation_groups[index].scripts.animation_20.words[StageAnimationReference::Script], -1, nullptr);
            current_front->ensure_boss_profile_marker();
            break;
        }
        case 21:
            create_stage_clear(0);
            break;
        case 22:
            if (session.clamped_field_1f4() == 6) {
                process_graphics.fade_music(2.0f);
            } else {
                process_graphics.fade_music(8.0f);
            }
            break;
        case 27:
            {
                process_graphics.fade_music(DIALOGUE_ARGUMENT(float, 0));
            }
            break;
        case 29:
            flags.bits_2_5 = DIALOGUE_ARGUMENT(std::int32_t, 0);
            break;
        case 35:
            current_front->spawn_dialogue_marker();
            break;
        case 36:
            current_game_controller->mark_dialogue_complete();
            script = reinterpret_cast<std::uint8_t*>(&reinterpret_cast<DialogueCommand*>(script)->first_argument[0]) +
                reinterpret_cast<const DialogueCommand*>(script)->argument_bytes;
            return 0;
        }
        script = reinterpret_cast<std::uint8_t*>(&reinterpret_cast<DialogueCommand*>(script)->first_argument[0]) +
            reinterpret_cast<const DialogueCommand*>(script)->argument_bytes;
    }
    { timer_14++; }
update_text_position:
    if (Animation* child = handle_6c.find_child(field_13c + 166, 0)) {
        Vector3 position;
        child->position(position);
        position.x = native_two / native_texture_scale_5b8818 * position.x;
        position.y = native_two / native_texture_scale_5b8818 * position.y;
        if (field_114 == 1) {
            if (child->scale_x_value() < native_one) {
                position.x += (child->scale_x_value() + 0.125f) * 32.0f - native_six_56f00c;
            } else {
                position.x += native_one * 32.0f - native_six_56f00c;
            }
        } else if (field_114 == 0) {
            position.x -= 36.0f;
        } else if (field_114 == 2) {
            position.x += (child->scale_x_value() + 0.125f) * 16.0f - native_six_56f00c;
        }
        handle_58.set_position(position);
        handle_60.set_position(position);
        handle_5c.set_position(position);
        handle_64.set_position(position);
    }
    return 0;
}

#undef DIALOGUE_TEXT_QUEUE
#undef DIALOGUE_ARGUMENT
#undef DIALOGUE_INPUT

} // namespace th20

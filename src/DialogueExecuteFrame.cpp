#include "FloatConstants.hpp"
#include "DialogueText.hpp"
#include "WindowState.hpp"

#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "DialogueFrameTasks.hpp"
#include "EnemyController.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "HudGauge.hpp"
#include "InputState.hpp"
#include <functional>
#include "CardFinish.hpp"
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
void __fastcall cancel_animation_handle_mode3(const SprtID& handle);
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
#define DIALOGUE_TEXT_QUEUE current_ascii

namespace {
struct DialogueCommand {
    std::uint16_t time;
    std::uint8_t opcode, argument_bytes;
    // The first payload word begins immediately after the header.
    // Later words, when present, are accessed through the opcode's view.
    std::int32_t first_argument[1];
};
}

std::int32_t MsgInf::execute_frame() {
    using namespace dialogue_frame;

    if (ready_state > 0) {
        --ready_state;
    }
    if (skip_cooldown <= 0) {
        if (DIALOGUE_INPUT(replay_pressed_bits, 0, 0x200) || DIALOGUE_INPUT(replay_pressed_bits, 0, 1)) {
            flags.skip_requested = 1;
        }
    } else {
        --skip_cooldown;
        flags.skip_requested = 0;
    }
    if (flags.skip_allowed && flags.skip_requested &&
        (DIALOGUE_INPUT(replay_held_frame_count, 0, 9) >= 20 || DIALOGUE_INPUT(replay_held_frame_count, 0, 0) >= 20)) {
        script_time = *reinterpret_cast<const std::uint16_t*>(script);
    }
    while (static_cast<int>(script_time) >= *reinterpret_cast<const std::uint16_t*>(script)) {
        switch (reinterpret_cast<const DialogueCommand*>(script)->opcode) {
        case 0:
            return -1;
        case 26:
            flags.alternate_font = 1;
            break;
        case 15:
            {
                DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(WriteLiveText<&MsgInf::first_line>(this, first_line.resolve())));
            }
            break;
        case 16:
            {
                DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(WriteLiveText<&MsgInf::second_line>(this, second_line.resolve())));
            }
            break;
        case 28:
            text_position.x = DIALOGUE_ARGUMENT(float, 0) * constants::two;
            text_position.y = DIALOGUE_ARGUMENT(float, 1) * constants::two;
            break;
        case 17:
            if (line_index == 0) {
                if (continue_box == 0) {
                    text_width = 0.0f;
                    pause_menu_event3(first_line);
                    pause_menu_event3(second_line);
                    pause_menu_event3(first_ruby);
                    pause_menu_event3(second_ruby);
                }
                std::pmr::string line(dialogue_text::decode(reinterpret_cast<const char*>(script + 4)));
                if (line[0] == '|') {
                    const int horizontal = std::atoi(&line[1]);
                    char* separator = std::strchr(&line[1], ',');
                    const int spacing = std::atoi(&separator[1]);
                    separator = std::strchr(&separator[1], ',');
                    std::pmr::string ruby(&separator[1]);
                    DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(
                        WriteRubyText<&MsgInf::first_ruby, false>(this, ruby, horizontal, spacing, first_ruby.resolve())));
                } else {
                    const float width = static_cast<float>((line.size() * 8 / 16) * 16 - 24) * constants::two;
                    text_width = width > text_width ? width : text_width;
                    rebuild_box(text_position.x, text_position.y, text_width, flags.box_style * 3 + speaker);
                    size_box(text_width, speaker + flags.box_style * 2);
                    DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(
                        WriteTextCopy<&MsgInf::first_line, false>(this, line, first_line.resolve())));
                    switch (speaker) {
                    case 0:
                        first_line.set_position(text_position);
                        break;
                    case 1:
                    case 2:
                        first_line.set_position(text_position);
                        first_ruby.set_position(text_position);
                        second_line.set_position(text_position);
                        second_ruby.set_position(text_position);
                        break;
                    }
                    ++line_index;
                }
            } else {
                std::pmr::string line(dialogue_text::decode(reinterpret_cast<const char*>(script + 4)));
                if (line[0] == '|') {
                    const int horizontal = std::atoi(&line[1]);
                    char* separator = std::strchr(&line[1], ',');
                    const int spacing = std::atoi(&separator[1]);
                    separator = std::strchr(&separator[1], ',');
                    std::pmr::string ruby(&separator[1]);
                    DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(
                        WriteRubyText<&MsgInf::second_ruby, true>(this, ruby, horizontal, spacing, second_ruby.resolve())));
                } else {
                    const float width = static_cast<float>((line.size() * 8 / 16) * 16 - 24) * constants::two;
                    text_width = width > text_width ? width : text_width;
                    rebuild_box(text_position.x, text_position.y, text_width, (speaker + flags.box_style * 3) + 24);
                    size_box(text_width, speaker + flags.box_style * 2 + 8);
                    DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(
                        WriteTextCopy<&MsgInf::second_line, true>(this, line, second_line.resolve())));
                    switch (speaker) {
                    case 0:
                        first_line.set_position(text_position);
                        break;
                    case 1:
                    case 2:
                        first_line.set_position(text_position);
                        first_ruby.set_position(text_position);
                        second_line.set_position(text_position);
                        second_ruby.set_position(text_position);
                        break;
                    }
                }
            }
            break;
        case 18: {
            retire_box();
            { DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(ClearText<&MsgInf::first_line, 11, true>(this, first_line.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(ClearText<&MsgInf::second_line, 11, true>(this, second_line.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(ClearText<&MsgInf::first_ruby, 18, true>(this, first_ruby.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(ClearText<&MsgInf::second_ruby, 18, true>(this, second_ruby.resolve()))); }
            {
                pause_menu_event3(first_line);
                pause_menu_event3(second_line);
                pause_menu_event3(first_ruby);
                pause_menu_event3(second_ruby);
            }
            break;
        }
        // The original case also retains the enclosing switch terminator.
        break;
        case 1: {
            const int index = DIALOGUE_ARGUMENT(std::int32_t, 0);
            if (index == 0) {
                portraits[index] = player(0)->animation_file_ref()->spawn(nullptr, player_dialogue_scripts[session.primary_profile_kind()], -1, nullptr);
                portraits[index].interrupt_offset_7((index + (player_record(0)->main_stone_value() / 2) * 10) + 10);
            } else {
                portraits[index] = enemy_controller(0)->animation_file(current_stage_definition->animation_groups[index].scripts.dialogue_portrait.words[StageAnimationReference::File])->spawn(
                    nullptr, current_stage_definition->animation_groups[index].scripts.dialogue_portrait.words[StageAnimationReference::Script], -1, nullptr);
            }
            break;
        }
        case 2: {
            const int index = DIALOGUE_ARGUMENT(std::int32_t, 0);
            portrait_overlays[index] = enemy_controller(0)->animation_file(current_stage_definition->animation_groups[index].scripts.dialogue_portrait.words[StageAnimationReference::File])->spawn(
                nullptr, current_stage_definition->animation_groups[index].scripts.dialogue_portrait.words[StageAnimationReference::Script], -1, nullptr);
            unread_overlay_flag = 0;
            break;
        }
        case 31:
            portrait_overlays[1] = enemy_controller(0)->animation_file(current_stage_definition->animation_groups[1].scripts.dialogue_portrait.words[StageAnimationReference::File])->spawn(
                nullptr, current_stage_definition->animation_groups[1].scripts.dialogue_portrait.words[StageAnimationReference::Script], -1, nullptr);
            unread_overlay_flag = 0;
            break;
        case 25:
            first_line.resolve()->position_offset_ref().y = static_cast<float>(DIALOGUE_ARGUMENT(std::int32_t, 0));
            second_line.resolve()->position_offset_ref().y = static_cast<float>(DIALOGUE_ARGUMENT(std::int32_t, 0));
            first_ruby.resolve()->position_offset_ref().y = static_cast<float>(DIALOGUE_ARGUMENT(std::int32_t, 0));
            second_ruby.resolve()->position_offset_ref().y = static_cast<float>(DIALOGUE_ARGUMENT(std::int32_t, 0));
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
            cancel_animation_handle(boss_name_animation);
            break;
        case 6:
            { DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(ClearText<&MsgInf::first_line, 11, false>(this, first_line.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(ClearText<&MsgInf::second_line, 11, false>(this, second_line.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(ClearText<&MsgInf::first_ruby, 18, false>(this, first_ruby.resolve()))); }
            { DIALOGUE_TEXT_QUEUE->enqueue_task(std::function<void()>(ClearText<&MsgInf::second_ruby, 18, false>(this, second_ruby.resolve()))); }
            {
                cancel_animation_handle(first_line);
                cancel_animation_handle(second_line);
                cancel_animation_handle(first_ruby);
                cancel_animation_handle(second_ruby);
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
            cancel_animation_handle_mode2(unspawned_speaker_handle);
            speaker = 0;
            first_line.resolve()->position_offset_ref().y = 0.0f;
            second_line.resolve()->position_offset_ref().y = 0.0f;
            first_ruby.resolve()->position_offset_ref().y = 0.0f;
            second_ruby.resolve()->position_offset_ref().y = 0.0f;
            line_index = 0;
            continue_box = 0;
            flags.alternate_font = 0;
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
            cancel_animation_handle_mode3(unspawned_speaker_handle);
            speaker = 1;
            first_line.resolve()->position_offset_ref().y = 0.0f;
            second_line.resolve()->position_offset_ref().y = 0.0f;
            first_ruby.resolve()->position_offset_ref().y = 0.0f;
            second_ruby.resolve()->position_offset_ref().y = 0.0f;
            line_index = 0;
            continue_box = 0;
            flags.alternate_font = 0;
            break;
        case 32:
            cancel_animation_handle_mode3(unspawned_speaker_handle);
            speaker = DIALOGUE_ARGUMENT(std::int32_t, 0);
            first_line.resolve()->position_offset_ref().y = 0.0f;
            second_line.resolve()->position_offset_ref().y = 0.0f;
            first_ruby.resolve()->position_offset_ref().y = 0.0f;
            second_ruby.resolve()->position_offset_ref().y = 0.0f;
            line_index = 0;
            continue_box = 0;
            flags.alternate_font = 0;
            break;
        case 9:
            for (int i = 0; i < 4; ++i) {
                pause_menu_event3(portraits[i]);
                pause_menu_event3(portrait_overlays[i]);
            }
            cancel_animation_handle_mode3(unspawned_speaker_handle);
            speaker = 2;
            first_line.resolve()->position_offset_ref().y = 0.0f;
            second_line.resolve()->position_offset_ref().y = 0.0f;
            first_ruby.resolve()->position_offset_ref().y = 0.0f;
            second_ruby.resolve()->position_offset_ref().y = 0.0f;
            line_index = 0;
            continue_box = 0;
            flags.alternate_font = 0;
            break;
        case 10:
            flags.skip_allowed = DIALOGUE_ARGUMENT(std::int8_t, 0);
            break;
        case 13:
            {
                portraits[DIALOGUE_ARGUMENT(std::int32_t, 1)].interrupt_offset_7(
                    DIALOGUE_ARGUMENT(std::int32_t, 0) + 10 + (player_record(0)->main_stone_value() / 2) * 10);
            }
            break;
        case 14:
            {
                portrait_overlays[DIALOGUE_ARGUMENT(std::int32_t, 1)].interrupt_offset_7(DIALOGUE_ARGUMENT(std::int32_t, 0) + 10);
            }
            break;
        case 11:
            if (static_cast<int>(wait) <= 0) {
                wait = DIALOGUE_ARGUMENT(std::int32_t, 0);
            }
            { wait--; }
            if ((DIALOGUE_INPUT(replay_pressed_bits, 0, 0x80001) || static_cast<int>(wait) <= 0) && skip_cooldown <= 0) {
                if (static_cast<int>(wait) <= 0) {
                    skip_cooldown = 40;
                }
                process_sound.request_effect(0, 0);
                wait = 0;
                line_index = 0;
                continue_box = 0;
                break;
            }
            if (flags.skip_allowed && flags.skip_requested &&
                (DIALOGUE_INPUT(replay_held_frame_count, 0, 9) >= 20 || DIALOGUE_INPUT(replay_held_frame_count, 0, 0) >= 20)) {
                wait = 0;
                line_index = 0;
                continue_box = 0;
                break;
            }
            goto update_text_position;
        case 12:
            ready_state = 1;
            break;
        case 19:
            process_graphics.play_front_dialogue_voice(1, current_stage_definition->voice_ids[1]);
            current_front->message_animation_file()->spawn(nullptr, 2, -1, nullptr);
            player_table().set_music_frames(0);
            break;
        case 20: {
            const int index = DIALOGUE_ARGUMENT(std::int32_t, 0);
            boss_name_animation = enemy_controller(0)->animation_file(current_stage_definition->animation_groups[index].scripts.boss_name.words[StageAnimationReference::File])->spawn(
                nullptr, current_stage_definition->animation_groups[index].scripts.boss_name.words[StageAnimationReference::Script], -1, nullptr);
            current_front->ensure_boss_profile_marker();
            break;
        }
        case 21:
            create_stage_clear(0);
            break;
        case 22:
            if (session.clamped_stage() == 6) {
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
            flags.box_style = DIALOGUE_ARGUMENT(std::int32_t, 0);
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
    { script_time++; }
update_text_position:
    if (SprtInf* child = box.find_child(box_style + 166, 0)) {
        FVector position;
        child->position(position);
        position.x = constants::two / window_state.scale * position.x;
        position.y = constants::two / window_state.scale * position.y;
        if (speaker == 1) {
            if (child->scale_x_value() < constants::one) {
                position.x += (child->scale_x_value() + 0.125f) * 32.0f - constants::six;
            } else {
                position.x += constants::one * 32.0f - constants::six;
            }
        } else if (speaker == 0) {
            position.x -= 36.0f;
        } else if (speaker == 2) {
            position.x += (child->scale_x_value() + 0.125f) * 16.0f - constants::six;
        }
        first_line.set_position(position);
        first_ruby.set_position(position);
        second_line.set_position(position);
        second_ruby.set_position(position);
    }
    return 0;
}

#undef DIALOGUE_TEXT_QUEUE
#undef DIALOGUE_ARGUMENT
#undef DIALOGUE_INPUT

} // namespace th20

#include "AnimationProtocol.hpp"
#include "DialogueText.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "Bullet.hpp"
#include "EnemyController.hpp"
#include "HudGauge.hpp"
#include "LaserParameters.hpp"
#include "TextLine.hpp"
#include "WindowState.hpp"

#if defined(_M_IX86)
static_assert(offsetof(th20::WindowState, scale) == 0x20C0);
#endif

namespace th20::dialogue_text {

int is_lead(std::uint8_t value) {
    if ((value >= 0x81 && value <= 0x9f) ||
        (value >= 0xe0 && value <= 0xfc)) {
        return 1;
    } else {
        return 0;
    }
}

const char* decode(const char* input) {
    unsigned offset = 0;
    std::uint8_t key = 0x77;
    std::uint8_t step = 7;
    std::uint8_t value;
    do {
        value = static_cast<std::uint8_t>(*input ^ key);
        decoded_text[offset] = static_cast<char>(value);
        ++offset;
        ++input;
        key = static_cast<std::uint8_t>(key + step);
        step = static_cast<std::uint8_t>(step + 0x10);
    } while (value);

    unsigned index = 0;
    while (static_cast<unsigned char>(decoded_text[index])) {
        if (is_lead(static_cast<unsigned char>(decoded_text[index]))) {
            ++index;
        } else if (static_cast<unsigned char>(decoded_text[index]) == '_') {
            decoded_text[index] = ' ';
        }
        ++index;
    }
    return decoded_text;
}

} // namespace th20::dialogue_text

namespace th20 {

MsgInf::MsgInf(std::uint8_t* input)
    : state(0), unread_word(0), second_unread_word(0), third_unread_word(0), script(nullptr),
      ready_state(0), line_index(0), continue_box(0), skip_cooldown(0), speaker(0),
      speaker_colors{}, text_width(0.0f), unread_overlay_flag(0), box_style(0) {
    age = 0;
    script_time = 0;
    third_unread_word = 0;
    wait = 0;
    script = input;
    first_line = current_ascii->text_animation_file()->spawn("text", 20, -1, nullptr);
    second_line = current_ascii->text_animation_file()->spawn("text", 20, -1, nullptr);
    second_line.interrupt_from_label7(0);
    first_line.resolve()->unread_text_setting = 0x15;
    first_line.resolve()->unread_text_setting_pair = 0x15;
    second_line.resolve()->unread_text_setting = 0x15;
    second_line.resolve()->unread_text_setting_pair = 0x15;
    first_ruby = current_ascii->text_animation_file()->spawn("text", 21, -1, nullptr);
    second_ruby = current_ascii->text_animation_file()->spawn("text", 21, -1, nullptr);
    second_ruby.interrupt_from_label7(0);
    first_ruby.resolve()->unread_text_setting = 0x15;
    first_ruby.resolve()->unread_text_setting_pair = 0x15;
    second_ruby.resolve()->unread_text_setting = 0x15;
    second_ruby.resolve()->unread_text_setting_pair = 0x15;
    first_line.resolve()->base.flags.state_flags &= ~anm_state_flag::text_outline_disabled;
    second_line.resolve()->base.flags.state_flags &= ~anm_state_flag::text_outline_disabled;
    first_ruby.resolve()->base.flags.state_flags &= ~anm_state_flag::text_outline_disabled;
    second_ruby.resolve()->base.flags.state_flags &= ~anm_state_flag::text_outline_disabled;
    AnimationEntryCallback follow = [](SprtInf* animation) {
        current_front->dialogue_value()->follow_box(animation);
        return 0;
    };
    first_line.resolve()->set_update_callback(follow);
    second_line.resolve()->set_update_callback(follow);
    first_ruby.resolve()->set_update_callback(follow);
    second_ruby.resolve()->set_update_callback(follow);
    line_index = 0;
    continue_box = 0;
    speaker_colors[0] = 0;
    speaker_colors[1] = 0;
    speaker_colors[2] = 0;
    speaker_colors[3] = 0;
    speaker = 0;
    positions[0] = FVector(16.0f, 0.0f, 0.0f);
    positions[1] = FVector(16.0f, 0.0f, 0.0f);
    positions[2] = FVector(16.0f, 0.0f, 0.0f);
    positions[3] = FVector(16.0f, 0.0f, 0.0f);
    bullet_controller(0)->cancel_all(0);
    laser_controller(0)->cancel_all(0, 0);
    enemy_controller(0)->clear();
    text_position.x = 384.0f;
    text_position.y = 640.0f;
    text_position.z = 0.0f;
    text_width = 320.0f;
    flags.skip_requested = 0;
    skip_cooldown = 0;
}

MsgInf::~MsgInf() {
    for (std::int32_t index = 0; index < 4; ++index) {
        portraits[index].retire();
        portrait_overlays[index].retire();
    }
    unspawned_speaker_handle.retire();
    first_line.retire();
    second_line.retire();
    first_ruby.retire();
    second_ruby.retire();
    boss_name_animation.retire();
    box.retire();
}

void MsgInf::follow_box(SprtInf* animation) {
    SprtInf* child = box.find_child(box_style + 166, 0);
    if (child) {
        FVector position;
        child->position(position);
        position.x = (2.0f / window_state.scale) * position.x;
        position.y = (2.0f / window_state.scale) * position.y;
        if (speaker == 1) {
            if (child->scale_x_value() < 1.0f) {
                position.x += (child->scale_x_value() + 0.125f) * 32.0f - 8.0f;
            } else {
                position.x += 1.0f * 32.0f - 8.0f;
            }
        } else if (speaker == 0) {
            position.x -= 36.0f;
        } else if (speaker == 2) {
            position.x += (child->scale_x_value() + 0.125f) * 16.0f - 8.0f;
        }
        animation->set_position(position);
    }
}

std::int32_t MsgInf::ready() { return ready_state; }

} // namespace th20

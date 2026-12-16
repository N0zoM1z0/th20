#include "AnimationProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "ItemRewardPopupQueue.hpp"
#include "SprtCtrlInf.hpp"
#include "ClockScalar.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "Session.hpp"
#include "AnimationFile.hpp"
#include "FunctionChainController.hpp"
#include "Graphics.hpp"
#include "Player.hpp"
#include "TextLine.hpp"

namespace th20 {
std::int32_t __fastcall graphics_disable_fog(Graphics*);


void SmallScoreInf::select_context(std::int32_t index) {
    view_index = index;
    context = &session.context(view_index);
}

std::int32_t SmallScoreInf::tick() {
    current_animation_pool->select_view(view_index);
    ScoreEntry* entry = entries;
    for (std::int32_t i = 0; i < 13; ++i, ++entry) {
        if (!entry->active) continue;
        entry->position.y -= entry->speed * float(default_timer_clock);
        entry->speed *= constants::nineteen_twentieths;
        entry->age++;
        if (entry->age.greater_than(60)) entry->active = 0;
    }
    for (std::int32_t i = 0; i < 5; ++i, ++entry) {
        if (!entry->active) continue;
        entry->age++;
        if (entry->age.greater_than(60)) {
            std::int32_t alpha = (entry->color & 0xff000000) >> 24;
            alpha -= 4;
            if (alpha <= 0) entry->active = 0;
            else entry->color = (alpha << 24) | (entry->color & 0x00ffffff);
        }
    }
    return chain_action::continue_chain;
}

std::int32_t __cdecl update_item_reward_popup_queue(void* owner) {
    return static_cast<SmallScoreInf*>(owner)->tick();
}

SmallScoreInf* create_item_reward_popup_queue(std::int32_t index) {
    auto* owner = process_allocator->allocate_object<SmallScoreInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\smallscore.cpp:57 SmallScoreInf");
    if (!owner) return nullptr;
    if (owner->initialize(index)) goto failed;
    return owner;
failed:
    if (owner) {
        process_allocator->release_object<TaskInf>(owner);
        owner = nullptr;
    }
    return nullptr;
}

extern const float popup_bonus_line_step;

std::int32_t SmallScoreInf::draw() {
    current_animation_pool->select_draw_layer(21, view_index);
    ScoreEntry* entry = entries;
    FVector position;
    if (!process_graphics.fog_disabled()) graphics_disable_fog(&process_graphics);
    std::int32_t i;
    for (i = 0; i < 13; ++i, ++entry) {
        if (!entry->active) continue;
        float spacing;
        if (entry->age.less_than(8)) spacing = constants::eight / entry->age.fraction();
        else spacing = constants::eight;
        digit_animation.set_position_x(entry->position.x - (float(entry->length) * spacing) / constants::two);
        digit_animation.set_position_y(entry->position.y);
        digit_animation.set_packed_color(entry->color);
        float dx = context->player()->position_ref().x - entry->position.x;
        float dy = context->player()->position_ref().y - entry->position.y;
        std::int32_t alpha = std::int32_t(dx * dx + dy * dy);
        if (alpha > 0x4000) alpha = 0xff;
        else if (alpha > 0x1000) alpha = ((alpha - 0x1000) * 0x80) / 0x3000 + 0x80;
        else alpha = 0x80;
        std::uint8_t* digit = &entry->digits[entry->length - 1];
        for (std::int32_t remaining = entry->length; remaining > 0; --remaining) {
            if (entry->age.less_than(52 - remaining * 2) || *digit == 10) {
                digit_animation.select_sprite(*digit + 289);
                digit_animation.set_alpha(alpha);
            } else if (entry->age.less_than(56 - remaining * 2)) {
                digit_animation.select_sprite(*digit + 300);
                digit_animation.set_alpha(alpha);
            } else if (entry->age.less_than(60 - remaining * 2)) {
                digit_animation.select_sprite(*digit + 310);
                digit_animation.set_alpha(alpha);
            } else goto next_digit;
            digit_animation.set_width(digit_animation.sprite_data()->width);
            current_animation_pool->draw_snapped_quad(&digit_animation);
        next_digit:
            digit_animation.entity_position_ref().x += spacing;
            --digit;
        }
    }
    for (i = 0; i < 5; ++i, ++entry) {
        if (!entry->active) continue;
        current_ascii->set_font(2);
        current_ascii->set_layer(2);
        current_ascii->set_color(entry->color);
        current_ascii->set_alignment(0, 0);
        position = entry->position;
        position.x = constants::one_hundred_ninety_two + constants::thirty_two + position.x;
        position.y += constants::sixteen;
        if (entry->bonus >= 0) {
            current_ascii->render_format(position, "BONUS %.1f", entry->multiplier);
            position.y += popup_bonus_line_step;
            current_ascii->render_format(position, "%d", entry->bonus);
        } else current_ascii->render_format(position, "NO BONUS");
        current_ascii->set_color(0xffffffff);
        current_ascii->set_layer(0);
        current_ascii->set_font(0);
        current_ascii->set_alignment(1, 1);
    }
    return chain_action::continue_chain;
}

std::int32_t __cdecl draw_item_reward_popup_queue(void* owner) {
    return static_cast<SmallScoreInf*>(owner)->draw();
}

std::int32_t SmallScoreInf::initialize(std::int32_t index) {
    animation_file = current_ascii->animation_file;
    update_node = register_update_disabled(update_priority::item_reward_popup, update_item_reward_popup_queue, this);
    draw_node = register_draw_disabled(draw_priority::item_reward_popup, draw_item_reward_popup_queue, this);
    animation_file->initialize_sprite(&digit_animation, 289);
    digit_animation.base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::scaled_playfield;
    digit_animation.base.flags.scale_mode = anm_scale_mode::position_window;
    select_context(index);
    session.context(index).set_item_reward_popup_queue(this);
    return 0;
}

} // namespace th20

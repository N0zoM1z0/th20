#include "ItemRewardPopupQueue.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "ClockScalar.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "Session.hpp"
#include "AnimationFile.hpp"
#include "AnimationDrawModeOwner.hpp"
#include "FunctionChainController.hpp"
#include "Graphics.hpp"
#include "Player.hpp"
#include "TextLine.hpp"

namespace th20 {
std::int32_t __fastcall graphics_disable_fog(Graphics*);

extern const float popup_speed_decay_57178c;

void ItemRewardPopupQueue::select_context(std::int32_t index) {
    view_index = index;
    context = &session.context(view_index);
}

std::int32_t ItemRewardPopupQueue::tick() {
    current_animation_pool->select_view(view_index);
    ScoreEntry* entry = entries;
    for (std::int32_t i = 0; i < 13; ++i, ++entry) {
        if (!entry->active) continue;
        entry->position.y -= entry->speed * float(default_timer_clock);
        entry->speed *= popup_speed_decay_57178c;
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
    return 1;
}

std::int32_t __cdecl update_item_reward_popup_queue(void* owner) {
    return static_cast<ItemRewardPopupQueue*>(owner)->tick();
}

ItemRewardPopupQueue* create_item_reward_popup_queue(std::int32_t index) {
    auto* owner = process_allocator->allocate_object<ItemRewardPopupQueue>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\smallscore.cpp:57 SmallScoreInf");
    if (!owner) return nullptr;
    if (owner->initialize(index)) goto failed;
    return owner;
failed:
    if (owner) {
        process_allocator->release_object<TaskInfo>(owner);
        owner = nullptr;
    }
    return nullptr;
}

extern const float native_eight_56d7bc;
extern const float popup_half_width_56e050;
extern const float popup_origin_x_56cd94;
extern const float popup_origin_y_56cd90;
extern const float popup_bonus_line_step_5739f8;
extern const float native_two_56c8d0;

std::int32_t ItemRewardPopupQueue::draw() {
    current_animation_pool->select_draw_layer(21, view_index);
    ScoreEntry* entry = entries;
    Vector3 position;
    if (!process_graphics.fog_disabled()) graphics_disable_fog(&process_graphics);
    std::int32_t i;
    for (i = 0; i < 13; ++i, ++entry) {
        if (!entry->active) continue;
        float spacing;
        if (entry->age.less_than(8)) spacing = native_eight_56d7bc / entry->age.fraction();
        else spacing = native_eight_56d7bc;
        animation_1c.set_position_x(entry->position.x - (float(entry->length) * spacing) / native_two_56c8d0);
        animation_1c.set_position_y(entry->position.y);
        animation_1c.set_packed_color(entry->color);
        float dx = context->player()->position_ref().x - entry->position.x;
        float dy = context->player()->position_ref().y - entry->position.y;
        std::int32_t alpha = std::int32_t(dx * dx + dy * dy);
        if (alpha > 0x4000) alpha = 0xff;
        else if (alpha > 0x1000) alpha = ((alpha - 0x1000) * 0x80) / 0x3000 + 0x80;
        else alpha = 0x80;
        std::uint8_t* digit = &entry->digits[entry->length - 1];
        for (std::int32_t remaining = entry->length; remaining > 0; --remaining) {
            if (entry->age.less_than(52 - remaining * 2) || *digit == 10) {
                animation_1c.select_sprite(*digit + 289);
                animation_1c.set_alpha(alpha);
            } else if (entry->age.less_than(56 - remaining * 2)) {
                animation_1c.select_sprite(*digit + 300);
                animation_1c.set_alpha(alpha);
            } else if (entry->age.less_than(60 - remaining * 2)) {
                animation_1c.select_sprite(*digit + 310);
                animation_1c.set_alpha(alpha);
            } else goto next_digit;
            animation_1c.set_width(animation_1c.sprite_data()->extent_4c);
            static_cast<AnimationDrawModeOwner*>(current_animation_pool)->draw_quad_mode0(&animation_1c);
        next_digit:
            animation_1c.vector_5bc_ref().x += spacing;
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
        position.x = popup_half_width_56e050 + popup_origin_x_56cd94 + position.x;
        position.y += popup_origin_y_56cd90;
        if (entry->bonus >= 0) {
            current_ascii->render_format(position, "BONUS %.1f", entry->multiplier);
            position.y += popup_bonus_line_step_5739f8;
            current_ascii->render_format(position, "%d", entry->bonus);
        } else current_ascii->render_format(position, "NO BONUS");
        current_ascii->set_color(0xffffffff);
        current_ascii->set_layer(0);
        current_ascii->set_font(0);
        current_ascii->set_alignment(1, 1);
    }
    return 1;
}

std::int32_t __cdecl draw_item_reward_popup_queue(void* owner) {
    return static_cast<ItemRewardPopupQueue*>(owner)->draw();
}

std::int32_t ItemRewardPopupQueue::initialize(std::int32_t index) {
    animation_file = current_ascii->animation_file;
    update_node = register_update_disabled(25, update_item_reward_popup_queue, this);
    draw_node = register_draw_disabled(51, draw_item_reward_popup_queue, this);
    animation_file->initialize_sprite(&animation_1c, 289);
    animation_1c.base.flags.bits_0b.viewport_placement_mode = 2;
    animation_1c.base.flags.scale_mode = 3;
    select_context(index);
    session.context(index).set_item_reward_popup_queue(this);
    return 0;
}

} // namespace th20

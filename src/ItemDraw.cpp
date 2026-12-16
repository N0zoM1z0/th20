#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "Item.hpp"
#include "SprtCtrlInf.hpp"
#include "GameController.hpp"

namespace th20 {
std::uint32_t __fastcall animation_draw_enabled(SprtInf* animation);

float SprtInf::base_position_y() const { return base.position.y; }

std::int32_t ItemInf::draw(std::int32_t pass) {
    current_animation_pool->select_draw_layer(pass == 1 ? 12 : 6, view_index);
    {
        auto& list = active;
        for (auto iterator = list.begin(), *end = list.end(); iterator.differs(end); iterator.advance()) {
            auto* link = iterator.get();
            if (link->node_access()->state == item_state::inactive) continue;
            if (!animation_draw_enabled(&link->node_access()->animation)) continue;
            if (link->node_access()->delay > 0) continue;
            if (!pass) continue;
            link->node_access()->animation.entity_position = link->node_access()->position;
            link->node_access()->secondary_animation.entity_position = link->node_access()->position;
            if (-8.0f > link->node_access()->animation.base_position_y()) {
                if (animation_draw_enabled(&link->node_access()->secondary_animation)) {
                    const float y = link->node_access()->secondary_animation.base_position_y() + 8.0f;
                    link->node_access()->secondary_animation.set_base_position_y(8.0f);
                    if (y >= 32.0f) {
                        link->node_access()->secondary_animation.set_alpha(255);
                    } else {
                        link->node_access()->secondary_animation.set_alpha(static_cast<std::uint8_t>((y / 32.0f) * 255.0f));
                    }
                    link->node_access()->secondary_animation.submit_draw();
                }
                link->node_access()->draw_state = 1;
            } else {
                link->node_access()->animation.submit_draw();
                link->node_access()->draw_state = 0;
            }
        }
    }
    return chain_action::continue_chain;
}

std::int32_t ItemInf::draw_callback(void* owner) {
    if (current_game_controller && current_game_controller->draw_suppressed()) return chain_action::continue_chain;
    return static_cast<ItemInf*>(owner)->draw(1);
}
std::int32_t ItemInf::second_draw_callback(void* owner) {
    if (current_game_controller && current_game_controller->draw_suppressed()) return chain_action::continue_chain;
    return static_cast<ItemInf*>(owner)->draw(0);
}
} // namespace th20

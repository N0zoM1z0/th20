#pragma once
#include <cstdint>

namespace th20 {
void destroy_bullet_controller(std::int32_t index);
void destroy_card(std::int32_t index);
void destroy_enemy_controller(std::int32_t index);
void destroy_hit_controller(std::int32_t index);
void destroy_item_controller(std::int32_t index);
void destroy_laser_controller(std::int32_t index);
void destroy_player(std::int32_t index);
void destroy_reward_popup_queue(std::int32_t index);
} // namespace th20

#include "ContextRelease.hpp"
#include "Context.hpp"
#include "Session.hpp"
#include "Bullet.hpp"
#include "Card.hpp"
#include "ItemResourceOwners.hpp"
#include "EnemyController.hpp"
#include "HitCtrlInf.hpp"
#include "Item.hpp"
#include "LaserParameters.hpp"
#include "SceneResources.hpp"
#include "DiagnosticAllocator.hpp"
#include "Player.hpp"
#include "ItemRewardPopupQueue.hpp"

namespace th20 {
// Context owns these objects through TaskInfo's virtual destruction protocol.
void Context::release_player() {
    if (object_04) {
        process_allocator->release_object<TaskInfo>(static_cast<Player*>(object_04));
        object_04 = nullptr;
    }
}
void Context::release_reward_popup_queue() {
    if (object_1c) {
        process_allocator->release_object<TaskInfo>(static_cast<ItemRewardPopupQueue*>(object_1c));
        object_1c = nullptr;
    }
}
void Context::release_bullet_controller() {
    if (primary_owner) {
        process_allocator->release_object<TaskInfo>(primary_owner);
        primary_owner = nullptr;
    }
}
void Context::release_card() {
    if (card_owner) {
        process_allocator->release_object<TaskInfo>(card_owner);
        card_owner = nullptr;
    }
}
void Context::release_effects() {
    if (object_20) {
        process_allocator->release_object<TaskInfo>(object_20);
        object_20 = nullptr;
    }
}
void Context::release_enemy_controller() {
    if (enemies) {
        process_allocator->release_object<TaskInfo>(enemies);
        enemies = nullptr;
    }
}
void Context::release_hit_controller() {
    if (hits) {
        process_allocator->release_object<TaskInfo>(hits);
        hits = nullptr;
    }
}
void Context::release_item_controller() {
    if (object_0c) {
        process_allocator->release_object<TaskInfo>(object_0c);
        object_0c = nullptr;
    }
}
void Context::release_laser_controller() {
    if (object_14) {
        process_allocator->release_object<TaskInfo>(object_14);
        object_14 = nullptr;
    }
}
void Context::release_weapon_stone_info() {
    if (overlay_owner) {
        process_allocator->release_object<TaskInfo>(overlay_owner);
        overlay_owner = nullptr;
    }
}
void destroy_bullet_controller(std::int32_t index) {
    session.context(index).release_bullet_controller();
}
void destroy_card(std::int32_t index) {
    session.context(index).release_card();
}
void scene_resources::release_effects(std::int32_t index) {
    session.context(index).release_effects();
}
void destroy_enemy_controller(std::int32_t index) {
    session.context(index).release_enemy_controller();
}
void destroy_hit_controller(std::int32_t index) {
    session.context(index).release_hit_controller();
}
void destroy_item_controller(std::int32_t index) {
    session.context(index).release_item_controller();
}
void destroy_laser_controller(std::int32_t index) {
    session.context(index).release_laser_controller();
}
void scene_resources::release_weapon_stone(std::int32_t index) {
    session.context(index).release_weapon_stone_info();
}
void destroy_player(std::int32_t index) {
    destroy_hit_controller(index);
    session.context(index).release_player();
}
void destroy_reward_popup_queue(std::int32_t index) {
    session.context(index).release_reward_popup_queue();
}
} // namespace th20

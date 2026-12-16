#include "GameplayProtocol.hpp"
#include "Player.hpp"
#include "Card.hpp"
#include "EnemyController.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "ItemResourceOwners.hpp"
#include "HudGauge.hpp"
#include <algorithm>
namespace th20 {
void __fastcall cancel_animation_handle(const SprtID& handle);
} // namespace th20

using namespace th20;

void EnemyInf::set_special_drop_forfeited(std::uint32_t value) {
    state.flags.extra_state_bits.special_drop_forfeited = value;
}

void EnemyCtrlInf::notify_player_death() {
    auto& list = enemies;
    auto iterator = list.begin();
    auto* end = list.end();
    for (; iterator.differs(end); iterator.advance()) {
        auto* link = iterator.get();
        link->node_value()->set_special_drop_forfeited(1);
    }
}

void EnemyCtrlInf::add_miss_count(std::int32_t amount) {
    data.miss_count += amount;
}

void EnemyCtrlInf::set_capture_eligible(std::uint32_t value) {
    data.capture_eligible = value;
}

namespace th20 {
void PlayerRecord::add_miss(std::int32_t amount) {
    miss_count = static_cast<std::int32_t>(static_cast<std::uint32_t>(miss_count)
        + static_cast<std::uint32_t>(amount));
    miss_count = std::clamp(miss_count, 0, 999);
}
void PlayerRecord::add_red_stone_level(std::int32_t amount) {
    red_stone_level = static_cast<std::int32_t>(static_cast<std::uint32_t>(red_stone_level)
        + static_cast<std::uint32_t>(amount));
    red_stone_level = std::clamp(red_stone_level, 0, 4);
}
void PlayerRecord::add_blue_stone_level(std::int32_t amount) {
    blue_stone_level = static_cast<std::int32_t>(static_cast<std::uint32_t>(blue_stone_level)
        + static_cast<std::uint32_t>(amount));
    blue_stone_level = std::clamp(blue_stone_level, 0, 4);
}
void PlayerRecord::add_yellow_stone_level(std::int32_t amount) {
    yellow_stone_level = static_cast<std::int32_t>(static_cast<std::uint32_t>(yellow_stone_level)
        + static_cast<std::uint32_t>(amount));
    yellow_stone_level = std::clamp(yellow_stone_level, 0, 4);
}
void PlayerRecord::add_green_stone_level(std::int32_t amount) {
    green_stone_level = static_cast<std::int32_t>(static_cast<std::uint32_t>(green_stone_level)
        + static_cast<std::uint32_t>(amount));
    green_stone_level = std::clamp(green_stone_level, 0, 4);
}
void PlayerTable::add_miss_count(std::int32_t amount) {
    miss_count = static_cast<std::int32_t>(static_cast<std::uint32_t>(miss_count)
        + static_cast<std::uint32_t>(amount));
    miss_count = std::clamp(miss_count, 0, 99999);
}
} // namespace th20

using namespace th20;

std::uint32_t EffectInf::spawn_script(std::int32_t file_index, std::int32_t script,
    const FVector& position, float rotation) {
    const std::int32_t slot = select_handle_slot();
    if (slot == -1 || slot >= 1024) return 0;
    const std::uint32_t handle = files[file_index]->spawn(
        nullptr, script, position, rotation, -1, nullptr).value;
    auto* slots = &handles;
    (*slots)[static_cast<std::uint32_t>(slot)].handle.value = handle;
    return static_cast<std::uint32_t>(slot) | 0x80000000u;
}


void PlayerInf::enter_death_state() {
    {
        if (!session.is_spell_practice() && current_front->has_dialogue()) {}
        enemy_controller(0)->notify_player_death();
        context->effect_info()->spawn_script(0, 21, position_ref(), 0.0f);
        context->player_record()->add_lives(-1);
        context->player_record()->add_miss(1);
        player_record(0)->add_red_stone_level(-3);
        player_record(0)->add_blue_stone_level(-3);
        player_record(0)->add_yellow_stone_level(-3);
        player_record(0)->add_green_stone_level(-3);
        player_record(0)->add_stone_gauge(-100);
        set_state_value(player_state::dying);
        state_timer = 0;
        invulnerability_timer = 180;
        animation_file->bind_animation(&animation, 0, nullptr);
    }
    {
        auto& values = options;
        for (auto* current = values.begin(), *end = values.end(); current != end; ++current) {
            auto* option = current;
            option->state = player_option_state::inactive;
            cancel_animation_handle(option->body_animation);
            cancel_animation_handle(option->full_power_animation);
        }
    }
    option_count = 0;
    {
        auto& values = secondary_options;
        for (auto* current = values.begin(), *end = values.end(); current != end; ++current) {
            auto* option = current;
            option->state = player_option_state::inactive;
            cancel_animation_handle(option->body_animation);
            cancel_animation_handle(option->full_power_animation);
        }
    }
    context->card()->refresh();
    context->enemy_controller()->add_miss_count(1);
    context->enemy_controller()->set_capture_eligible(0);
    player_table().add_miss_count(1);
}

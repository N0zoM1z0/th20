#include "Player.hpp"
#include "EnemyController.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "ItemResourceOwners.hpp"
#include "HudGauge.hpp"
#include <algorithm>
namespace th20 {
struct NativeCardCaptureRefreshView { void refresh_487bb0(); };
void __fastcall cancel_animation_handle(const AnimationHandle& handle);
} // namespace th20

using namespace th20;

void EnemyInf::set_flag08_bit5(std::uint32_t value) {
    state.flags.fields_08.bit_5 = value;
}

namespace th20 {
void EnemyController::notify_player_death() {
    auto& list = enemies;
    auto iterator = list.begin();
    auto* end = list.end();
    for (; iterator.differs(end); iterator.advance()) {
        auto* link = iterator.get();
        link->node_value()->set_flag08_bit5(1);
    }
}
void EnemyController::add_field_48(std::int32_t amount) {
    data.field_38 += amount;
}
void EnemyController::set_field_50(std::uint32_t value) {
    data.field_40 = value;
}
void PlayerRecord::add_field_c8_clamped(std::int32_t amount) {
    field_c8 = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_c8)
        + static_cast<std::uint32_t>(amount));
    field_c8 = std::clamp(field_c8, 0, 999);
}
void PlayerRecord::add_field_74_clamped(std::int32_t amount) {
    field_74 = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_74)
        + static_cast<std::uint32_t>(amount));
    field_74 = std::clamp(field_74, 0, 4);
}
void PlayerRecord::add_field_78_clamped(std::int32_t amount) {
    field_78 = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_78)
        + static_cast<std::uint32_t>(amount));
    field_78 = std::clamp(field_78, 0, 4);
}
void PlayerRecord::add_field_7c_clamped(std::int32_t amount) {
    field_7c = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_7c)
        + static_cast<std::uint32_t>(amount));
    field_7c = std::clamp(field_7c, 0, 4);
}
void PlayerRecord::add_field_80_clamped(std::int32_t amount) {
    field_80 = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_80)
        + static_cast<std::uint32_t>(amount));
    field_80 = std::clamp(field_80, 0, 4);
}
void PlayerTable::add_field_208_clamped(std::int32_t amount) {
    field_208 = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_208)
        + static_cast<std::uint32_t>(amount));
    field_208 = std::clamp(field_208, 0, 99999);
}
std::uint32_t EffectInfo::spawn_script(std::int32_t file_index, std::int32_t script,
    const Vector3& position, float rotation) {
    const std::int32_t slot = select_handle_slot();
    if (slot == -1 || slot >= 1024) return 0;
    const std::uint32_t handle = files[file_index]->spawn(
        nullptr, script, position, rotation, -1, nullptr).value;
    auto* slots = &handles;
    (*slots)[static_cast<std::uint32_t>(slot)].handle.value = handle;
    return static_cast<std::uint32_t>(slot) | 0x80000000u;
}
} // namespace th20

using namespace th20;

void PlayerInf::enter_death_state() {
    {
        if (!session.field_70_is_two() && current_front->has_dialogue()) {}
        enemy_controller(0)->notify_player_death();
        context->effect_info()->spawn_script(0, 21, position_ref(), 0.0f);
        context->player_record()->advance_progress_b8(-1);
        context->player_record()->add_field_c8_clamped(1);
        player_record(0)->add_field_74_clamped(-3);
        player_record(0)->add_field_78_clamped(-3);
        player_record(0)->add_field_7c_clamped(-3);
        player_record(0)->add_field_80_clamped(-3);
        player_record(0)->add_field_5c(-100);
        set_state_value(2);
        timer_644 = 0;
        timer_2050 = 180;
        animation_file->bind_animation(&animation, 0, nullptr);
    }
    {
        auto& values = options;
        for (auto* current = values.begin(), *end = values.end(); current != end; ++current) {
            auto* option = current;
            option->state = 0;
            cancel_animation_handle(option->handle_dc);
            cancel_animation_handle(option->handle_e0);
        }
    }
    field_680 = 0;
    {
        auto& values = secondary_options;
        for (auto* current = values.begin(), *end = values.end(); current != end; ++current) {
            auto* option = current;
            option->state = 0;
            cancel_animation_handle(option->handle_dc);
            cancel_animation_handle(option->handle_e0);
        }
    }
    reinterpret_cast<NativeCardCaptureRefreshView*>(context->card())->refresh_487bb0();
    context->enemy_controller()->add_field_48(1);
    context->enemy_controller()->set_field_50(0);
    player_table().add_field_208_clamped(1);
}

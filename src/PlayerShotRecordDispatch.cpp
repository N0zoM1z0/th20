#include "GameplayProtocol.hpp"
#include "Player.hpp"
#include "PlayerShotRecord.hpp"
#include "ShotData.hpp"
namespace th20 {
ShotInf* PlayerShotController::group_shot(std::int32_t group) {
    auto& entries = group_shots;
    return entries[group];
}
std::uint32_t PlayerShotController::group_count(std::int32_t group, std::uint32_t) {
    auto& entries = group_shot_counts;
    return entries[group];
}
std::int32_t PlayerShotController::emit_record(std::int32_t packed_record, std::int32_t frame,
    const FVector& position, PlayerOption* option) {
    auto* record = context->player()->shot_record(packed_record);
    if (record->kind == 2 && group_count(record->group, 0)) {
        group_shot(record->group)->record_index = packed_record;
        return 0;
    }
    auto* shot = acquire();
    if (!shot) return 0;
    if (shot->initialize(packed_record, frame, position, option, player_index)) return -1;
    return 0;
}
std::int32_t PlayerShotController::fire(std::int32_t frame, std::int32_t secondary_frame, std::int32_t script) {
    std::int32_t index = 0;
    auto group = script;
    auto* record = reinterpret_cast<PlayerShotRecord*>(shot_data->entry_offsets[group]);
    while (record->interval >= 0) {
        if (record->interval == 0 ||
            (record->secondary_interval == 0
                ? (frame % record->interval == record->phase ? 1 : 0)
                : (secondary_frame % record->secondary_interval == record->secondary_phase ? 1 : 0))) {
            emit_record((group << 8) | index, frame, context->player()->position_ref(),
                record->anchor == 0 ? nullptr : context->player()->shot_option((record->anchor & shot_anchor::option_slot) - 1));
        }
        ++index;
        ++record;
    }
    return 0;
}
std::int32_t PlayerShotController::fire_at_position(std::int32_t script, std::int32_t frame,
    std::int32_t secondary_frame, const FVector& position) {
    std::int32_t index = 0;
    auto group = script;
    auto* record = reinterpret_cast<PlayerShotRecord*>(shot_data->entry_offsets[group]);
    while (record->interval >= 0) {
        if (record->interval == 0 ||
            (record->secondary_interval == 0
                ? (frame % record->interval == record->phase ? 1 : 0)
                : (secondary_frame % record->secondary_interval == record->secondary_phase ? 1 : 0))) {
            emit_record((group << 8) | index, frame, position,
                record->anchor == 0 ? nullptr : context->player()->shot_option((record->anchor & shot_anchor::option_slot) - 1));
        }
        ++index;
        ++record;
    }
    return 0;
}
}

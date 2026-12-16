#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "Player.hpp"
#include "PlayerShotBeam.hpp"
#include "PlayerShotRecord.hpp"
#include "DamageRegion.hpp"
#include "WeaponStoneInfo.hpp"
#include "Weapon.hpp"
#include "ShotData.hpp"
namespace th20 {
IntPoint& PlayerOption::previous_fixed_ref() { return previous_fixed_position; }
std::uint32_t PlayerOption::slot_index() const { return option_index; }
SprtID ShotInf::animation_handle() { return animation; }
void Motion::add_position(const FVector& input) { position+=input; }
void HitInf::set_length(float value) { dimensions.x=value; }
void HitInf::set_beam_angle(float value) { motion.set_angle(value); angle=value; }
void SprtInf::set_beam_fraction(float value) { base.uv_scale.x=value; base.flags.state_flags|=anm_state_flag::uv_scale_dirty; }
std::uint32_t PlayerShotController::options_rebuilt() const { return shot_flags.bits&shot_controller_flag::options_rebuilt; }
void PlayerShotController::set_group_count(std::int32_t group,std::uint32_t count,std::uint32_t) {
    auto& entries=group_shot_counts;
    entries[group]=count;
}
std::int32_t WeaponStoneInf::shot_script_index() {
    if (player(0)->focused_mode()) return focused_stone->shot_script_index();
    else return unfocused_stone->shot_script_index();
}
std::uint8_t WeaponStoneInf::beam_suppressed() const { return phase_shot_active; }
bool beam_record_available(PlayerShotData* data,std::uint32_t anchor,std::int32_t script) {
    auto* record=reinterpret_cast<PlayerShotRecord*>(data->entry_offsets[script]);
    while (record->interval>=0) {
        if ((record->anchor&shot_anchor::option_slot)==anchor && record->kind==2) return true;
        ++record;
    }
    return false;
}
}

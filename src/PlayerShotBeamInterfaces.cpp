#include "Player.hpp"
#include "PlayerShotBeam.hpp"
#include "PlayerShotRecord.hpp"
#include "DamageRegion.hpp"
#include "WeaponStoneInfo.hpp"
#include "Weapon.hpp"
#include "ShotData.hpp"
namespace th20 {
IntPoint& PlayerOption::previous_fixed_ref() { return previous_fixed_position; }
std::uint32_t PlayerOption::slot_index() const { return field_f8; }
AnimationHandle ShotInf::animation_handle() { return handle_18; }
void Motion::add_position(const FVector& input) { position+=input; }
void HitInf::set_length(float value) { dimensions.x=value; }
void HitInf::set_beam_angle(float value) { motion.set_angle(value); angle=value; }
void SprtInf::set_beam_fraction(float value) { base.vector_68.x=value; base.flags.word_04|=8; }
std::uint32_t PlayerShotController::flag0_value() const { return flags_1255c.bits&1; }
void PlayerShotController::set_group_count(std::int32_t group,std::uint32_t count,std::uint32_t) {
    auto& entries=counters_12468;
    entries[group]=count;
}
std::int32_t WeaponStoneInf::shot_script_index() {
    if (player(0)->focused_mode()) return weapon_2c->shot_script_index();
    else return weapon_30->shot_script_index();
}
std::uint8_t WeaponStoneInf::beam_suppressed() const { return byte_78; }
bool beam_record_available(PlayerShotData* data,std::uint32_t anchor,std::int32_t script) {
    auto* record=reinterpret_cast<PlayerShotRecord*>(data->entry_offsets[script]);
    while (record->interval>=0) {
        if ((record->anchor&15)==anchor && record->kind==2) return true;
        ++record;
    }
    return false;
}
}

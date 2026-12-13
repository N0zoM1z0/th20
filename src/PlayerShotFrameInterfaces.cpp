#include "Player.hpp"
#include "PlayerShotRecord.hpp"
#include "ShotData.hpp"
#include "DamageRegion.hpp"
#include "MotionMath.hpp"
using namespace th20;

PlayerShotRecord* PlayerInf::shot_record(std::int32_t packed_record) {
    return reinterpret_cast<PlayerShotRecord*>(shot_data->entry_offsets[packed_record>>8])+(packed_record&255);
}

namespace th20 {
Angle& Motion::angle_ref() { return angle_1c; }
void Motion::advance_angle(float amount) noexcept { angle_1c+=amount; }
void Motion::accelerate(float amount) { value_18+=amount; }
Angle Angle::operator-(float input) const { return Angle(angle_difference(value,input)); }
void DamageRegion::set_angle(float value) { angle=value; }
void DamageRegion::set_dimensions(const Vector2& value) { dimensions=value; }
void DamageRegion::set_damage(std::int32_t value) { damage=value; }
DamageHandle::DamageHandle() :value(0) {}
std::uint32_t DamageHandle::get() const { return value; }
void DamageHandle::operator=(std::uint32_t input) { value=input; }
int DamageHandle::equals(const DamageHandle& other) const { return value==other.value?1:0; }
}

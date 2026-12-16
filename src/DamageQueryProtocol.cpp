#include "GameplayProtocol.hpp"
#include "Session.hpp"
#include "Player.hpp"
#include "DamageRegion.hpp"
#include "EnemyController.hpp"
#include "WeaponStoneInfo.hpp"
// Complete query consumers use the existing real owner storage. The whole
// HitCtrlInf query and original Item reward implementation remain open.
namespace th20 {
std::int32_t Timer::changed() const {return current!=previous?1:0;}
std::int32_t Timer::every(std::int32_t divisor) const {
    return current!=previous && current%divisor==0?1:0;
}
} // namespace th20

using namespace th20;

std::int32_t PlayerInf::frame_changed() {return state_timer.changed();}

ShotInf* PlayerInf::find_shot(std::int32_t identifier) {
    auto& controller=shots;
    return controller.find(identifier);
}

namespace th20 {
ShotInf* PlayerShotController::find(std::int32_t identifier) {
    if (!identifier) return nullptr;
    {
        auto& list=active;
        auto iterator=list.begin();
        auto* finish=list.end();
        for (;iterator.differs(finish);iterator.advance()) {
            auto* entry=iterator.get();
            if (entry->node_access()->identifier==static_cast<std::uint32_t>(identifier)) return entry->node_access();
        }
    }
    return nullptr;
}
ShotInf* HitInf::player_shot() {
    auto* owner=context_value()->player();
    auto id=shot_id;
    return owner->find_shot(id);
}
}

EnemyInf* EnemyCtrlInf::find(std::uint32_t identifier) {
    if (!identifier) return nullptr;
    {
        auto& list=enemies;
        auto iterator=list.begin();
        auto* finish=list.end();
        for (;iterator.differs(finish);iterator.advance()) {
            auto* entry=iterator.get();
            if (entry->node_value()->state.identifier.get()==identifier) return entry->node_value();
        }
    }
    return nullptr;
}

namespace th20 {
// The original bool-valued EnemyCtrlInf list query, distinct from find().
// Original x86 uses the real iterator lifetime, including unwind cleanup.
} // namespace th20

using namespace th20;

bool EnemyCtrlInf::has_identifier(std::uint32_t identifier) {
    if (!identifier) return false;
    {
        auto& list = enemies;
        auto iterator = list.begin();
        auto* finish = list.end();
        for (; iterator.differs(finish); iterator.advance()) {
            auto* entry = iterator.get();
            if (entry->node_value()->state.identifier.get() == identifier) return true;
        }
    }
    return false;
}

EnemyHealth* EnemyInf::health_value() {return &state.health;}

namespace th20 {
void EnemyHealth::force_defeat() {flags.bits|=enemy_health_flag::forced_defeat;}
} // namespace th20

using namespace th20;

bool EnemyInf::reward_multiplier_enabled() {return (state.flags.state_word>>enemy_state_flag::stone_enemy_bit)&1;}

void EnemyInf::set_damage_marker(std::uint32_t value) {state.flags.extra_state_bits.damage_marked=value;}

namespace th20 {
}

std::uint32_t EnemyID::get() const {return value;}

namespace th20 {
void WeaponStoneInf::record_damage(const FVector* position,std::int32_t amount,std::int32_t type) {
    auto& value=counter;value.add_reward(position,amount,type);
}
}

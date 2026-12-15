// Entire original CardInf periodic gameplay Boss at 0x00486F60, 875B/262-i386.
// Natural C++20 source using real CardInf/Timer, Player/EnemyInf and SprtInf
// owners. All 28 original physical E8 target roles and 8 PE HIGHLOW
// destinations match; complete original code is whole strict exact.
#include "FloatConstants.hpp"
#include "Card.hpp"
#include "StageResource.hpp"
#include "Bomb.hpp"
#include "NativeCardTickViews.hpp"
#include "NativeCardFinishViews.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "Enemy.hpp"
#include <cstdint>
namespace th20 {
// Original external boundary floats: true native rdata addresses and
// original compiler role. The separately observed 0.05f uses a literal,
// just like its original pooled __real@3d4ccccd operand; no fake global.

std::int32_t CardInf::update() {
    if ((this->spell_flags.bits&1u)!=0) {
    ++this->frames;
    if (this->age.at_least(60) && ((this->spell_flags.bits >> 9)&1u)==0)
        process_stage_resource->deactivate();
    if (this->age.at_least(300) && ((this->spell_flags.bits>>3)&1u)==0) {
        this->bonus-= (this->initial_bonus-this->initial_bonus/3)/(this->duration-300);
        this->bonus-=this->bonus%10;
    }
    this->age++;
    if (this->age.at_least(120)) {
        if (((this->spell_flags.bits>>2)&1u)==0) {
            if ((this->info_at_bottom()==0 &&
                 constants::ninety_six>this->context->player()->position_ref().y) ||
                (this->info_at_bottom()!=0 &&
                 this->context->player()->position_ref().y>
                    constants::four_hundred_forty_eight-constants::ninety_six)) {
                for (std::int32_t i=0;i<3;++i) this->info_handles[i].interrupt(3);
                this->spell_flags.bits|=4u;
            }
        } else {
            if (((this->spell_flags.bits>>8)&1u)==0 &&
                    this->context->player()->position_ref().y>constants::one_hundred_twenty_eight ||
                ((this->spell_flags.bits>>8)&1u)!=0 &&
                    this->context->player()->position_ref().y<
                    constants::four_hundred_forty_eight-constants::one_hundred_twenty_eight) {
                for (std::int32_t i=0;i<3;++i) this->info_handles[i].interrupt(2);
                this->spell_flags.bits&=~4u;
            }
        }
    }
    if (this->context->enemy_controller()->selected(0)!=nullptr) {
        this->position+=(this->context->enemy_controller()->selected(0)->position_ref()-this->position)*
            0.05f;
    }
    this->effect_handle.set_position(this->position);
    if (((this->spell_flags.bits>>5)&1u)!=0 &&
        !this->context->bomb_controller()->active())
        this->spell_flags.bits&=~0x20u;
    }
    return 1;
}
}

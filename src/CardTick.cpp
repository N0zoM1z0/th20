// Spell card per-frame update (0x00486F60): bonus decay, moving the spell
// info out of the player's way, and the effect following the enemy.
#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "Card.hpp"
#include "StageResource.hpp"
#include "Bomb.hpp"
#include "CardTick.hpp"
#include "CardFinish.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "Enemy.hpp"
#include <cstdint>
namespace th20 {
std::int32_t CardInf::update() {
    if ((this->spell_flags.bits&spell_flag::active)!=0) {
    ++this->frames;
    if (this->age.at_least(60) && ((this->spell_flags.bits >> spell_flag::keep_stage_background_bit)&1u)==0)
        process_stage_resource->deactivate();
    if (this->age.at_least(300) && ((this->spell_flags.bits>>spell_flag::bonus_frozen_bit)&1u)==0) {
        this->bonus-= (this->initial_bonus-this->initial_bonus/3)/(this->duration-300);
        this->bonus-=this->bonus%10;
    }
    this->age++;
    if (this->age.at_least(120)) {
        if (((this->spell_flags.bits>>spell_flag::info_displaced_bit)&1u)==0) {
            if ((this->info_at_bottom()==0 &&
                 constants::ninety_six>this->context->player()->position_ref().y) ||
                (this->info_at_bottom()!=0 &&
                 this->context->player()->position_ref().y>
                    constants::playfield_height-constants::ninety_six)) {
                for (std::int32_t i=0;i<3;++i) this->info_handles[i].interrupt(3);
                this->spell_flags.bits|=spell_flag::info_displaced;
            }
        } else {
            if (((this->spell_flags.bits>>spell_flag::info_at_bottom_bit)&1u)==0 &&
                    this->context->player()->position_ref().y>constants::one_hundred_twenty_eight ||
                ((this->spell_flags.bits>>spell_flag::info_at_bottom_bit)&1u)!=0 &&
                    this->context->player()->position_ref().y<
                    constants::playfield_height-constants::one_hundred_twenty_eight) {
                for (std::int32_t i=0;i<3;++i) this->info_handles[i].interrupt(2);
                this->spell_flags.bits&=~spell_flag::info_displaced;
            }
        }
    }
    if (this->context->enemy_controller()->selected(0)!=nullptr) {
        this->position+=(this->context->enemy_controller()->selected(0)->position_ref()-this->position)*
            0.05f;
    }
    this->effect_handle.set_position(this->position);
    if (((this->spell_flags.bits>>spell_flag::bomb_active_bit)&1u)!=0 &&
        !this->context->bomb_controller()->active())
        this->spell_flags.bits&=~spell_flag::bomb_active;
    }
    return chain_action::continue_chain;
}
}

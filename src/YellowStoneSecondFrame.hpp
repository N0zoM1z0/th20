#pragma once

// Shared frame protocol for the two concrete Yellow second-variant weapons.
#ifndef TH20_YELLOW_STONE_OWNER
#error Define the concrete Yellow weapon owner before inclusion.
#endif

#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "ItemResourceOwners.hpp"

using namespace th20;
void TH20_YELLOW_STONE_OWNER::CalcMain() {
    if (cancel_timer.greater_than(0)) {
        auto predicate=[this](FVector& hit_position) {
            player(0)->shot_controller()->fire_at_position(stone_id*20+15,0,0,hit_position);
            return 1;
        };
        float radius=(60.0f-cancel_timer.fraction())*10.0f;
        bullet_controller(0)->cancel_near_if(player(0)->position_ref(),radius,predicate);
        laser_controller(0)->cancel_near(player(0)->position_ref(),radius,0,1);
        cancel_timer--;
    }
}

void TH20_YELLOW_STONE_OWNER::CalcSub() {
    passive=0;
    if (shot_timer.changed()) {
        for (std::int32_t index=0;index<player_record(0)->available_option_count();++index) {
            std::int32_t interval=player_record(0)->passive_uses_main_stone_value() ? 22 : 16;
            if (static_cast<std::int32_t>(shot_timer)%interval==index<<2) {
                FVector position=player(0)->option(index)->previous_position_ref();
                auto predicate=[this](FVector& hit_position) {
                    player(0)->shot_controller()->fire_at_position(stone_id*20+15,0,0,hit_position);
                    passive=1;
                    return 1;
                };
                bullet_controller(0)->cancel_near_if(position,3.0f,predicate);
            }
        }
    }
    shot_timer++;
}

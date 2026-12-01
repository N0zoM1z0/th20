#include "WeaponStoneInfo.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Weapon.hpp"
#include "StageDefinition.hpp"
#include <algorithm>
namespace th20 {
void OverlayCounter::reset() { current=0; }
void WeaponStoneInfo::clear_field_78() { byte_78=0; }
std::int32_t PlayerRecord::clamped_field_5c() {
    field_5c=std::clamp(field_5c,0,10000);
    return field_5c;
}
std::int32_t PlayerRecord::clamped_field_60() {
    field_60=std::clamp(field_60,0,5000);
    return field_60;
}
std::int32_t WeaponStoneInfo::reset_for_stage() {
    player_record(0)->set_field_9c(0);
    player_record(0)->set_field_a0(0);
    player_record(0)->set_field_a4(0);
    player_record(0)->set_field_a5(0);
    player_record(0)->set_field_a8(0);
    player_record(0)->set_field_b0(0);
    weapon_28->reset();
    weapon_28->initialize_main();
    weapon_2c->reset();
    weapon_30->reset();
    weapon_34->reset();
    weapon_34->initialize_passive();
    timer_10=0;
    timer_44=0;
    mesh=nullptr;
    timer_64=0;
    phase=0;
    counter.reset();
    clear_field_78();
    {
        const std::int32_t first_values[8]={30,30,40,65,100,60,70,20};
        player_record(0)->set_field_54(first_values[player_record(0)->field_0c_value()]);
    }
    {
        const std::int32_t second_values[8]={130,130,150,150,180,130,130,150};
        player_record(0)->set_field_50(second_values[player_record(0)->field_0c_value()]);
    }
    {
        const std::int32_t stage_values[8]={0,1100,1200,1300,1400,1400,1400,1400};
        player_record(0)->set_field_60(stage_values[current_stage_definition->stage]);
        player_record(0)->set_field_5c(player_record(0)->clamped_field_5c()/2);
        if (player_record(0)->clamped_field_5c()>=player_record(0)->clamped_field_60()-200)
            player_record(0)->set_field_5c(player_record(0)->clamped_field_60()-200);
        return 0;
    }
}
}

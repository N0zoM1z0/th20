#include "GameplayProtocol.hpp"
#include "WeaponStoneInfo.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Weapon.hpp"
#include "StageDefinition.hpp"
#include <algorithm>
namespace th20 {
void OverlayCounter::reset() { current=0; }
void WeaponStoneInf::clear_phase_shot_active() { phase_shot_active=0; }
std::int32_t PlayerRecord::clamped_stone_gauge() {
    stone_gauge=std::clamp(stone_gauge,0,10000);
    return stone_gauge;
}
std::int32_t PlayerRecord::clamped_stone_gauge_threshold() {
    stone_gauge_threshold=std::clamp(stone_gauge_threshold,0,5000);
    return stone_gauge_threshold;
}
std::int32_t WeaponStoneInf::reset_for_stage() {
    player_record(0)->set_focused_shot_damage_bonus(0);
    player_record(0)->set_unfocused_shot_damage_bonus(0);
    player_record(0)->set_item_gauge_bonus_enabled(0);
    player_record(0)->set_item_drop_bonus_enabled(0);
    player_record(0)->set_weapon_phase_bonus(0);
    player_record(0)->set_graze_passive_enabled(0);
    main_stone->reset();
    main_stone->initialize_main();
    focused_stone->reset();
    unfocused_stone->reset();
    passive_stone->reset();
    passive_stone->initialize_passive();
    active_frames=0;
    progress_mesh_timer=0;
    mesh=nullptr;
    bullet_cancel_timer=0;
    phase=stone_phase::charging;
    counter.reset();
    clear_phase_shot_active();
    {
        const std::int32_t first_values[8]={30,30,40,65,100,60,70,20};
        player_record(0)->set_weapon_phase_length(first_values[player_record(0)->main_stone_value()]);
    }
    {
        const std::int32_t second_values[8]={130,130,150,150,180,130,130,150};
        player_record(0)->set_weapon_gauge_max(second_values[player_record(0)->main_stone_value()]);
    }
    {
        const std::int32_t stage_values[8]={0,1100,1200,1300,1400,1400,1400,1400};
        player_record(0)->set_stone_gauge_threshold(stage_values[current_stage_definition->stage]);
        player_record(0)->set_stone_gauge(player_record(0)->clamped_stone_gauge()/2);
        if (player_record(0)->clamped_stone_gauge()>=player_record(0)->clamped_stone_gauge_threshold()-200)
            player_record(0)->set_stone_gauge(player_record(0)->clamped_stone_gauge_threshold()-200);
        return 0;
    }
}
}

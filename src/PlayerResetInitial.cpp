// Original complete 966-byte Player state reset root, provisional C++.
// External Player/shot state callees retain original typed member ABIs;
// exact linker ownership of those separate game subsystems remains open.
#include "FloatConstants.hpp"
#include "Player.hpp"
#include "ShotData.hpp"
#include "Session.hpp"
namespace th20 {
template<class T,unsigned Count>
T* PlayerValues<T,Count>::begin() {return values;}
} // namespace th20

using namespace th20;

void PlayerInf::reset_initial_state() {
    state = 1;
    state_timer = 0;
    age = 0;
    entity_flags.bits &= ~1u;
    entity_flags.bits &= ~8u;
    focus_effect.retire();
    focus_effect = 0u;
    unread_handle.retire();
    unread_handle = 0u;
    shots.reset_all();
    clear_option_animations();
    rebuild_option_animations(-1);
    movement_scale = constants::one;
    clear_entity_flag2();
    interpolation.stop();
    collision_expansion = constants::one;
    // Establish the default clock before refreshing the recent position history.
    {
        set_clock_scale(constants::one);
    }
    auto* history = &position_history;
    for (IntPoint* current=history->begin(),* finish=history->end();current != finish; ++current) {
        IntPoint* slot = current;
        *slot = fixed_position_ref();
    }
    deathbomb_window=8;
    normal_speed=static_cast<std::int32_t>(shot_data->normal_speed * constants::one_hundred_twenty_eight);
    focused_speed=static_cast<std::int32_t>(shot_data->focused_speed * constants::one_hundred_twenty_eight);
    normal_diagonal_speed=static_cast<std::int32_t>(shot_data->lateral_speed * constants::one_hundred_twenty_eight);
    focused_diagonal_speed=static_cast<std::int32_t>(shot_data->diagonal_speed * constants::one_hundred_twenty_eight);
    motion_parameters.item_attract_speed=constants::five;
    motion_parameters.item_collect_radius=constants::thirty;
    motion_parameters.item_attract_radius=constants::seventy;
    motion_parameters.unread_second_attract_radius=constants::seventy;
    motion_parameters.collection_line_y=constants::one_hundred_twenty_eight;
    collision_bounds.normal_radius=constants::three;
    collision_bounds.focus_radius=constants::three;
    const float half_normal=collision_bounds.normal_radius/constants::two;
    collision_bounds.normal_extent.y=half_normal;
    collision_bounds.normal_extent.x=half_normal;
    collision_bounds.normal_extent.z=constants::ten/constants::two;
    const float half_focus=collision_bounds.focus_radius/constants::two;
    collision_bounds.focus_extent.y=half_focus;
    collision_bounds.focus_extent.x=half_focus;
    collision_bounds.focus_extent.z=constants::ten/constants::two;
    deathbomb_window=8;
    animation_scripts[0]=0;
    animation_scripts[1]=1;
    animation_scripts[2]=2;
    animation_scripts[3]=3;
    animation_scripts[4]=4;
    if (player_table().clamped_second_player_enabled() == 0 &&
        session.flag0_value() == 0 && view_index == 1)
        enter_special_state();
}


void PlayerInf::enter_special_state() {
    animation.clear_flag0_recursively();
    set_state_value(6);
    suspend_option_animations();
}

PlayerShotController* PlayerInf::shot_controller() {
    return &shots;
}

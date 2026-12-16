#include "SystemProtocol.hpp"
#include "Player.hpp"
#include "Session.hpp"
#include "ShotData.hpp"
#include "ItemResourceOwners.hpp"
#include "DiagnosticLog.hpp"
#include "FunctionChainController.hpp"
#include "SprtCtrlInf.hpp"
#include <format>

namespace th20 {
extern const char corrupt_data_message[];
extern PlayerShotData* carried_shot_data;
std::int32_t __cdecl player_state_frame_callback(void* owner);
std::int32_t __cdecl player_draw_callback(void* owner);

void Context::set_player(Player* owner) { player_task = owner; }
} // namespace th20

using namespace th20;

void PlayerInf::retain_shot_animation_file(SprtGroupInf* file) { shot_animation_file_value = file; }

void PlayerInf::select_context(std::int32_t view) {
    view_index = view;
    context = &session.context(view_index);
}

namespace th20 {

void PlayerOption::select_context(std::int32_t view) {
    player_index = view;
    context = &session.context(player_index);
}

void PlayerFeedback::select_context(std::int32_t view) {
    player_index = view;
    context = &session.context(player_index);
}

void PlayerFeedback::initialize(std::int32_t view) {
    Timer::operator=(0);
    combo_count = 0;
    latest_combo = 0;
    never_started_countdown = 0;
    combo_display_timer = 0;
    select_context(view);
    combo_gauge = stone_menu_info()->animation_file()->spawn("stone", 14, -1, nullptr);
    combo_gauge.set_scale(0.0f, 0.0f);
    enabled = false;
}

} // namespace th20

using namespace th20;

std::int32_t PlayerInf::initialize(std::int32_t view) {
    session.context(view).set_player(this);
    select_context(view);
    current_animation_pool->select_view(view);
    {
        std::pmr::string filename;
        filename.resize(std::formatted_size("pl00.sht") + 1, '\0');
        std::format_to(filename.begin(), "pl{:02}.anm", context->player_record()->character_value())[0] = '\0';
        if (!(animation_file = current_animation_pool->
            find_or_load_file(view + 9, filename.c_str()))) goto failed;
        std::format_to(filename.begin(), "pl{:02}.sht", context->player_record()->character_value())[0] = '\0';
        if (load_shot_data(&shot_data, filename.c_str()) != 0) {
        failed:
            report_log_message(&diagnostic_log, corrupt_data_message);
            return -1;
        }
    }
    retain_shot_animation_file(animation_file);
    if (carried_shot_data) {
        shot_data = carried_shot_data;
        carried_shot_data = nullptr;
    } else {
        shots.initialize(view_index);
    }
    update_node = register_update_disabled(update_priority::player, player_state_frame_callback, this);
    draw_node = register_draw_disabled(draw_priority::player, player_draw_callback, this);
    animation_scripts[0] = 0;
    animation_scripts[1] = 1;
    animation_scripts[2] = 2;
    animation_scripts[3] = 3;
    animation_scripts[4] = 4;
    animation_file->bind_animation(&animation, animation_scripts[0]);
    set_position_xy(0.0f, 400.0f);
    normal_speed = static_cast<std::int32_t>(shot_data->normal_speed * 128.0f);
    focused_speed = static_cast<std::int32_t>(shot_data->focused_speed * 128.0f);
    normal_diagonal_speed = static_cast<std::int32_t>(shot_data->lateral_speed * 128.0f);
    focused_diagonal_speed = static_cast<std::int32_t>(shot_data->diagonal_speed * 128.0f);
    shot_data->power_per_level = 100;
    context->player_record()->set_max_power(shot_data->power_level_count * shot_data->power_per_level);
    context->player_record()->set_power_per_level(shot_data->power_per_level);
    state_timer = 0;
    invulnerability_timer = 0;
    never_started_countdown = 0;
    option_follow_percent = 30;
    option_count = 0;
    movement_scale = 1.0f;
    for (auto& option : options) {
        option.previous_fixed_position.y = -400 * 128;
        option.select_context(view_index);
    }
    for (auto& option : secondary_options) {
        option.previous_fixed_position.y = -400 * 128;
        option.select_context(view_index);
    }
    clear_bomb_used();
    interpolation.stop();
    collision_expansion = 1.0f;
    feedback.initialize(view);
    return 0;
}

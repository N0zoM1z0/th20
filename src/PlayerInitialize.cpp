#include "Player.hpp"
#include "Session.hpp"
#include "ShotData.hpp"
#include "ItemResourceOwners.hpp"
#include "DiagnosticLog.hpp"
#include "FunctionChainController.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include <format>

namespace th20 {
extern const char native_front_resource_error_56f610[];
extern PlayerShotData* carried_shot_data;
std::int32_t __cdecl player_state_frame_callback(void* owner);
std::int32_t __cdecl player_draw_callback(void* owner);

void Context::set_player(Player* owner) { object_04 = owner; }
} // namespace th20

using namespace th20;

void PlayerInf::retain_shot_animation_file(AnimationFile* file) { shot_animation_file_value = file; }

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
    field_38 = 0;
    field_30 = 0;
    timer_20 = 0;
    timer_10 = 0;
    select_context(view);
    handle_4c = stone_menu_info()->animation_file()->spawn("stone", 14, -1, nullptr);
    handle_4c.set_scale(0.0f, 0.0f);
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
        std::format_to(filename.begin(), "pl{:02}.anm", context->player_record()->field_08_value())[0] = '\0';
        if (!(animation_file = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->
            find_or_load_file_44eb30(view + 9, filename.c_str()))) goto failed;
        std::format_to(filename.begin(), "pl{:02}.sht", context->player_record()->field_08_value())[0] = '\0';
        if (load_shot_data(&shot_data, filename.c_str()) != 0) {
        failed:
            report_log_message(&diagnostic_log, native_front_resource_error_56f610);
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
    update_node = register_update_disabled(29, player_state_frame_callback, this);
    draw_node = register_draw_disabled(30, player_draw_callback, this);
    animation_scripts[0] = 0;
    animation_scripts[1] = 1;
    animation_scripts[2] = 2;
    animation_scripts[3] = 3;
    animation_scripts[4] = 4;
    animation_file->bind_animation(&animation, animation_scripts[0]);
    set_position_xy(0.0f, 400.0f);
    speed_20b4 = static_cast<std::int32_t>(shot_data->normal_speed * 128.0f);
    speed_20b8 = static_cast<std::int32_t>(shot_data->focused_speed * 128.0f);
    speed_20bc = static_cast<std::int32_t>(shot_data->lateral_speed * 128.0f);
    speed_20c0 = static_cast<std::int32_t>(shot_data->diagonal_speed * 128.0f);
    shot_data->field_24 = 100;
    context->player_record()->set_field_34(shot_data->field_20 * shot_data->field_24);
    context->player_record()->set_field_38(shot_data->field_24);
    timer_644 = 0;
    timer_2050 = 0;
    timer_2060 = 0;
    field_20e4 = 30;
    field_680 = 0;
    field_20ec = 1.0f;
    for (auto& option : options) {
        option.previous_fixed_position.y = -400 * 128;
        option.select_context(view_index);
    }
    for (auto& option : secondary_options) {
        option.previous_fixed_position.y = -400 * 128;
        option.select_context(view_index);
    }
    clear_entity_flag2();
    interpolation.stop();
    collision_expansion = 1.0f;
    feedback.initialize(view);
    return 0;
}

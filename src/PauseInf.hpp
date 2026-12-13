#pragma once

#include "AnimationHandle.hpp"
#include "Cursor.hpp"
#include "PauseFlags.hpp"
#include "TaskInfo.hpp"
#include "Timer.hpp"

#include <array>

class ReplayInf;

namespace th20 {

class AnimationFile;
struct Vector3;
struct ReplayInfo;
using ReplayRecord = ::ReplayInf;

class PauseInf : public TaskInfo {
public:
    Timer substate_timer, mode_timer;
    Cursor menu_cursor, name_cursor;
    AnimationHandle menu_animation, secondary_animation;
    std::int32_t mode, previous_mode, substate;
    std::int32_t name_length, field_e0, field_e4, field_e8;
    std::uint32_t saved_loading_flag;
    std::array<ReplayRecord*, 25> replay_tasks;
    std::byte field_154[0x64];
    char replay_name[9];
    float saved_game_speed;
    double saved_music_time;
    char saved_music_name[256];
    PauseFlags pause_flags;
    AnimationFile* front_file;

    PauseInf();
    ~PauseInf() override;
    void enable() override;
    std::int32_t update();
    std::int32_t draw();
    void draw_name_entry(Vector3 position);
    void draw_replay_list();
    void draw_replay_line(std::int32_t slot, const Vector3& position, ReplayInfo* info);
    void draw_replay_name();
    void draw_score_ranking();
    void update_menu();
    void open_pause_menu();
    void open_practice_result();
    void open_stage_result();
    std::int32_t hud_hidden_value();
    void open_replay_result();
    void build_replay_result_panel();
    void prepare_name_entry();
    void finish_pause();
    void finish_result();
    void change_substate(std::int32_t value);
    void change_mode(std::int32_t value);
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(offsetof(PauseInf, substate_timer) == 0x10);
static_assert(offsetof(PauseInf, mode_timer) == 0x20);
static_assert(offsetof(PauseInf, menu_cursor) == 0x30);
static_assert(offsetof(PauseInf, name_cursor) == 0x7c);
static_assert(offsetof(PauseInf, menu_animation) == 0xc8);
static_assert(offsetof(PauseInf, secondary_animation) == 0xcc);
static_assert(offsetof(PauseInf, mode) == 0xd0);
static_assert(offsetof(PauseInf, substate) == 0xd8);
static_assert(offsetof(PauseInf, replay_tasks) == 0xf0);
static_assert(offsetof(PauseInf, replay_name) == 0x1b8);
static_assert(offsetof(PauseInf, saved_game_speed) == 0x1c4);
static_assert(offsetof(PauseInf, saved_music_time) == 0x1c8);
static_assert(offsetof(PauseInf, saved_music_name) == 0x1d0);
static_assert(offsetof(PauseInf, pause_flags) == 0x2d0);
static_assert(offsetof(PauseInf, front_file) == 0x2d4);
static_assert(sizeof(PauseInf) == 0x2d8);
#endif

} // namespace th20

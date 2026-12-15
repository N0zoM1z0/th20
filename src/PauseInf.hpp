#pragma once

#include "AnimationHandle.hpp"
#include "Cursor.hpp"
#include "PauseFlags.hpp"
#include "TaskInfo.hpp"
#include "Timer.hpp"

#include <array>

class ReplayInf;

namespace th20 {

class SprtGroupInf;
struct FVector;
struct ReplayInfo;
using ReplayRecord = ::ReplayInf;

} // namespace th20

// Native global task owner (RTTI: .?AVPauseInf@@).
class PauseInf : public th20::TaskInf {
public:
    th20::Timer substate_timer, mode_timer;
    th20::Cursor menu_cursor, name_cursor;
    th20::SprtID menu_animation, secondary_animation;
    std::int32_t mode, previous_mode, substate;
    std::int32_t name_length, stage_cleared, skip_name_entry, replay_end_menu;
    std::uint32_t saved_present_sleep_profile;
    // The constructor initializes 50 pointer slots; menu operations use the first 25.
    std::array<th20::ReplayRecord*, 50> replay_tasks;
    char replay_name[9];
    float saved_game_speed;
    double saved_music_time;
    char saved_music_name[256];
    th20::PauseFlags pause_flags;
    th20::SprtGroupInf* front_file;

    PauseInf();
    ~PauseInf() override;
    void enable() override;
    std::int32_t initialize();
    std::int32_t update();
    std::int32_t draw();
    void draw_name_entry(th20::FVector position);
    void draw_replay_list();
    void draw_replay_line(std::int32_t slot, const th20::FVector& position, th20::ReplayInfo* info);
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

namespace th20 {
using PauseInf = ::PauseInf;
extern PauseInf* current_pause;
PauseInf* create_pause();
std::int32_t __cdecl pause_draw_callback(void* owner);
std::int32_t __cdecl pause_update_callback(void* owner);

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

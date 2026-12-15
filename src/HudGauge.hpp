#pragma once

#include <cstddef>
#include <cstdint>
#include <array>
#include "AnimationHandle.hpp"
#include "TaskInfo.hpp"
#include "Timer.hpp"

namespace th20 {

// REF-032: four 8-byte markers per boss panel. Native 0x004B3BB0 reads
// fraction as a float. The second word's role and signedness are unresolved.
struct HudGauge {
    float fraction;
    std::uint32_t unread_script_value;

    HudGauge();
};

static_assert(sizeof(HudGauge) == 8);
static_assert(offsetof(HudGauge, fraction) == 0);
static_assert(offsetof(HudGauge, unread_script_value) == 4);

struct FrontBossPanel {
    float displayed_health, health_fraction;
    std::int32_t health, unread_word;
    HudGauge gauges[4];
    SprtID handles[7];
    std::int32_t handles_spawned, faded_near_player;
    FrontBossPanel() noexcept;
};

template<class T, std::size_t Count>
struct NativePointerArray {
    T* first;
    std::array<T*, Count-1> remaining;
    T** slot(std::int32_t index);
};
template<class T, std::size_t Count>
T** NativePointerArray<T,Count>::slot(std::int32_t index) {
    return reinterpret_cast<T**>(reinterpret_cast<unsigned char*>(this) + index * sizeof(T*));
}
using FrontProgressArray = NativePointerArray<SprtInf, 7>;
#if defined(_M_IX86)
static_assert(sizeof(FrontProgressArray) == 0x1c);
static_assert(offsetof(FrontProgressArray, remaining) == 4);
#endif
struct FrontFlags {
    union {
        std::uint32_t bits;
        struct {
            std::uint32_t unread_bit:1, enemy_marker_level:2, second_unread_bit:1, stage_finished:1, retired_bits:3;
            std::uint32_t tally_timer_running:1, timer_digits_state:2, tally_state:2, show_collection_hint:1, upper:18;
        } fields;
    };
    FrontFlags() noexcept;
};

class SprtGroupInf;
class MsgInf;

// Complete native FrontInf storage. Resource startup and destruction remain
// separate protocols; construction retains the as-yet-unloaded front_file.
class FrontInf : public TaskInf {
public:
    std::array<SprtID, 7> life_icon_handles, bomb_icon_handles;
    std::array<SprtID, 2> timer_digit_handles;
    NativePointerArray<SprtInf, 7> life_icons;
    NativePointerArray<SprtInf, 7> bomb_icons;
    NativePointerArray<SprtInf, 2> timer_digits;
    SprtID enemy_marker_handle;
    std::array<SprtID, 10> bonus_digit_handles;
    std::array<SprtID, 3> result_banner_handles;
    SprtID untouched_handle, boss_profile_marker;
    std::array<SprtID, 10> boss_icon_handles;
    SprtID start_difficulty_banner, difficulty_label, character_label, dialogue_marker_handle, second_untouched_handle;
    SprtID third_untouched_handle, retire_only_handle, spell_time_handle, tally_animation;
    std::int32_t unread_word;
    float tally_countdown, tally_countdown_end;
    std::int32_t tally_total_end, tally_total, tally_step, second_unread_word, spell_time_visible;
    SprtID base_panel;
    Timer stage_timer;
    funcChainInf* secondary_draw_node;
    std::uint64_t unread_wide_value, displayed_score, score_roll_step;
    SprtGroupInf* message_file;
    float unread_float, second_unread_float;
    std::int32_t third_unread_word, boss_icon_count;
    HudGauge unused_gauges[4];
    FrontFlags front_flags;
    Timer tally_timer;
    std::int32_t tally_duration;
    MsgInf* dialogue;
    std::uint8_t* message_bytes;
    std::int32_t timer_seconds, timer_hundredths, shown_timer_seconds;
    FrontBossPanel boss_panels[3];
    SprtGroupInf* front_file;
    std::int32_t trailing_unread_word;

    FrontInf();
    ~FrontInf() override;
    std::int32_t initialize();
    std::int32_t load_stage_resources();
    void advance_frame();
    void snapshot_score();
    void resume_animation();
    void reset_transition();
    SprtGroupInf* front_animation_file();
    SprtGroupInf* message_animation_file();
    void ensure_boss_profile_marker();
    void spawn_dialogue_marker();
    void report_spell_result(std::int32_t mode, std::int32_t capture_bonus);
    void clear_stage_handle();
    std::int32_t update();
    std::int32_t draw();
    std::int32_t draw_secondary();
    static std::int32_t __cdecl update_callback(void* owner);
    static std::int32_t __cdecl draw_callback(void* owner);
    static std::int32_t __cdecl secondary_draw_callback(void* owner);
    void enable() override;
    void clear_dialogue_marker();
    std::int32_t has_dialogue();
    void set_phase_time(std::int32_t seconds, std::int32_t hundredths);
    void release_stage_resources();
    void retire_for_transition();
    std::int32_t dialogue_ready();
    void set_dialogue_command(std::int32_t command);
    void show_stage_title();
    void clear_replay_front_handle();
    void clear_replay_front_panels();
    void mark_stage_finished();
    MsgInf* dialogue_value();
    void set_boss_icon_count(std::int32_t value);
    void set_boss_gauge(std::int32_t boss, std::int32_t marker, float fraction,
                        std::int32_t value);
    void update_life_icons(std::int32_t active_count,
                                    std::int32_t script_index,
                                    std::int32_t filled_count);
    void update_bomb_icons(std::int32_t active_count,
                                    std::int32_t script_index,
                                    std::int32_t filled_count);
    void start_spell_effects();
    void clear_spell_effects();
};

extern FrontInf* current_front;

static_assert(sizeof(FrontBossPanel) == 0x54);
static_assert(sizeof(FrontFlags) == 4);
#if defined(_M_IX86)
static_assert(sizeof(FrontInf) == 0x2d8);
static_assert(alignof(FrontInf) == 8);
static_assert(sizeof(FrontProgressArray) == 0x1c);
static_assert(offsetof(FrontInf, life_icons) == 0x50);
static_assert(offsetof(FrontInf, bomb_icons) == 0x6c);
static_assert(offsetof(FrontInf, timer_digits) == 0x88);
static_assert(offsetof(FrontInf, enemy_marker_handle) == 0x90);
static_assert(offsetof(FrontInf, unread_wide_value) == 0x158);
static_assert(offsetof(FrontInf, dialogue) == 0x1bc);
static_assert(offsetof(FrontInf, boss_panels) == 0x1d0);
static_assert(offsetof(FrontInf, front_file) == 0x2cc);
static_assert(offsetof(FrontInf, trailing_unread_word) == 0x2d0);
#endif

} // namespace th20

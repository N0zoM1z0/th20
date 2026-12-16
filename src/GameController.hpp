#pragma once
#include "TaskInfo.hpp"
#include "Timer.hpp"
#include "Configuration.hpp"
namespace th20 {
// GameInf: the in-game controller, allocated with size 0x110.

// Game flag word, separate from the inherited Task flag word.
union GameFlagWord {
    std::uint32_t bits;
    struct {
        std::uint32_t updates_suppressed : 1;
        std::uint32_t animation_frozen : 1;
        std::uint32_t loading : 1;
        std::uint32_t load_failed : 1;
        std::uint32_t paused : 1;
        std::uint32_t gameplay_halted : 1;
        std::uint32_t stage_clearing : 1;
        std::uint32_t stage_finish_requested : 1;
        std::uint32_t updated_while_loading : 1;
        std::uint32_t : 2;
        std::uint32_t object_updates_frozen : 1;
        std::uint32_t stage_reset_deferred : 1;
        std::uint32_t : 3;
        std::uint32_t pause_blocked : 1;
        std::uint32_t dialogue_complete : 1;
        std::uint32_t : 1;
        std::uint32_t combat_frozen : 1;
        std::uint32_t : 3;
        std::uint32_t unread_flag : 1;
        std::uint32_t : 2;
        std::uint32_t stage_in_progress : 1;
        std::uint32_t : 5;
    } fields;
};
class GameInf final : public TaskInf {
public:
    Timer frame_timer, secondary_timer;
    std::uint32_t load_stage, chapter;
    Configuration configuration;
    GameFlagWord game_flags;
    std::uint32_t unread_word,second_unread_word,unread_load_value;
    double unread_double,second_unread_double;
    std::int32_t replay_mode;
    std::uint32_t finish_frames;
    GameInf() noexcept;
    // Coordinates scene and Session shutdown.
    ~GameInf() override;
    std::int32_t load();
    std::uint32_t pause_blocked();
    std::int32_t update();
    std::int32_t draw();
    std::uint8_t stage_finish_requested() const;
    std::int32_t initialize_first_frame();
    std::int32_t prepare_stage_frame();
    void set_unread_game_flag(std::uint32_t value);
    void mark_dialogue_complete();
    // Stage clear: set the clearing flag and restart the finish countdown.
    void begin_stage_clear();
    bool hide_clear_status() const;
    std::int32_t conclude_dialogue();
    void request_stage_finish();
    int update_suppressed() const;
    int animation_frozen() const;
    std::uint32_t draw_suppressed() const;
    std::int32_t update_node_enabled() const;
    std::int32_t elapsed_frames() const;
    std::uint8_t stage_clearing() const;
    std::uint32_t combat_frozen() const;
    std::int32_t primary_enemies_empty();
    std::int32_t replay_mode_value() const;
    void clear_stage_clearing();
    void set_chapter(std::uint32_t value);
};
extern GameInf* current_game_controller;
#if defined(_M_IX86)
static_assert(sizeof(GameInf)==0x110);
static_assert(offsetof(GameInf,frame_timer)==0x10);
static_assert(offsetof(GameInf,chapter)==0x34);
static_assert(offsetof(GameInf,configuration)==0x38);
static_assert(offsetof(GameInf,game_flags)==0xe8);
static_assert(offsetof(GameInf,unread_double)==0xf8);
static_assert(offsetof(GameInf,replay_mode)==0x108);
#endif
}

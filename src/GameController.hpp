#pragma once
#include "TaskInfo.hpp"
#include "Timer.hpp"
#include "Configuration.hpp"
namespace th20 {
// EXACT-077: native GameInf storage, independently allocated at size 0x110.
// Field-offset names preserve unknown roles. No source-only Services suffix.

// Full aggregate zeroing is distinct from the inherited Task flag word.
union GameFlagWord {
    std::uint32_t bits;
    struct {
        std::uint32_t lower : 23;
        std::uint32_t bit23 : 1;
        std::uint32_t upper : 8;
    } flag23;
};
class GameInf final : public TaskInf {
public:
    Timer frame_timer, secondary_timer;
    std::uint32_t load_stage, chapter;
    Configuration configuration;
    GameFlagWord game_flags;
    std::uint32_t unread_word,second_unread_word,unread_load_value;
    double unread_double,second_unread_double;
    std::int32_t restart_mode;
    std::uint32_t finish_frames;
    GameInf() noexcept;
    // Native retirement coordinates the scene and Session ownership protocols.
    ~GameInf() override;
    std::int32_t load();
    std::uint32_t flag16_value();
    std::int32_t update();
    std::int32_t draw();
    std::uint8_t flag_7_value() const;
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
    std::uint8_t flag_6_set() const;
    std::uint32_t flag_19_set() const;
    std::int32_t primary_enemies_empty();
    std::int32_t restart() const;
    void clear_flag_6();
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
static_assert(offsetof(GameInf,restart_mode)==0x108);
#endif
}

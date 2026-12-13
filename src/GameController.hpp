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
class GameController final : public TaskInfo {
public:
    Timer frame_timer, secondary_timer;
    std::uint32_t load_stage, field_34;
    Configuration configuration;
    GameFlagWord game_flags;
    std::uint32_t field_ec,field_f0,field_f4;
    double field_f8,field_100;
    std::int32_t restart_mode;
    std::uint32_t field_10c;
    GameController() noexcept;
    // Native retirement coordinates the scene and Session ownership protocols.
    ~GameController() override;
    std::int32_t load();
    std::uint32_t flag16_value();
    std::int32_t update();
    std::int32_t draw();
    std::uint8_t flag_7_value() const;
    std::int32_t initialize_first_frame();
    std::int32_t prepare_stage_frame();
    void set_flag_23(std::uint32_t value);
    void mark_dialogue_complete();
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
    void set_field_34(std::uint32_t value);
};
extern GameController* current_game_controller;
#if defined(_M_IX86)
static_assert(sizeof(GameController)==0x110);
static_assert(offsetof(GameController,frame_timer)==0x10);
static_assert(offsetof(GameController,field_34)==0x34);
static_assert(offsetof(GameController,configuration)==0x38);
static_assert(offsetof(GameController,game_flags)==0xe8);
static_assert(offsetof(GameController,field_f8)==0xf8);
static_assert(offsetof(GameController,restart_mode)==0x108);
#endif
}

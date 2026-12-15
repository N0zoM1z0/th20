#pragma once
#include "AnimationHandle.hpp"
#include "Context.hpp"
#include "Timer.hpp"
#include "Vector3.hpp"

namespace th20 {
// Native construction clears this aggregate; bit 0 denotes an active spell.
// Other bit meanings and the complete start/finish protocol remain open.
struct CardFlags {
    union {
        std::uint32_t bits;
        struct { std::uint32_t lower:8, info_at_bottom:1, keep_stage_background:1, upper:22; } fields;
    };
};

// Actual CardInf owner: five typed handles, Timer, name, scalar state, two
// aligned double clocks and a real FVector. Alignment supplies the gaps.
class CardInf final : public TaskInf {
public:
    SprtID background_handle;
    SprtID info_handles[3];
    SprtID effect_handle;
    Timer age;
    char name[64];
    std::int32_t spell_index;
    CardFlags spell_flags;
    std::int32_t bonus, initial_bonus, duration;
    std::uint32_t capture_index, frames, last_frames;
    double start_time, elapsed;
    std::int32_t encoded_time;
    FVector position;
    std::uint32_t unread_word;
    std::int32_t player_index;
    Context* context;
    CardInf() noexcept;
    std::int32_t initialize(std::int32_t index);
    // Native cleanup is declared separately; construction is not disposal.
    ~CardInf() override;
    void encode_time(std::int32_t seconds, std::int32_t hundredths);
    std::int32_t invalid_encoded_time();
    bool active();
    std::uint32_t flag_3_value();
    bool reduces_enemy_damage();
    void request_phase_timeout();
    std::int32_t last_frames_value();
    void decode_time(std::int32_t* seconds, std::int32_t* hundredths);
    void freeze_bonus();
    void remove_spell_effect();
    void set_info_at_bottom(std::uint32_t value);
    // The full resource-owning start/finish bodies remain undefined.
    void Start(std::int32_t index, const char* spell_name,
                     std::int32_t duration, std::int32_t arg_3);
    void finish_spell();
    // Valid index is 0 or 1. Binding does not publish or register callbacks.
    void bind_context(std::int32_t index);
    void refresh();
    std::uint32_t info_at_bottom() const;
    void clear_capture_effect_flag();
    void set_keep_stage_background(std::uint32_t bit);
    std::int32_t bonus_grace_elapsed() const;
    std::uint32_t requires_extra_sound();
    std::int32_t update();
    std::int32_t draw();
    void process_clock();
};
CardInf* card(std::int32_t index);

#if defined(_M_IX86)
static_assert(sizeof(CardInf)==0xc8);
static_assert(offsetof(CardInf,background_handle)==0x10);
static_assert(offsetof(CardInf,info_handles)==0x14);
static_assert(offsetof(CardInf,effect_handle)==0x20);
static_assert(offsetof(CardInf,age)==0x24);
static_assert(offsetof(CardInf,name)==0x34);
static_assert(offsetof(CardInf,spell_flags)==0x78);
static_assert(offsetof(CardInf,start_time)==0x98);
static_assert(offsetof(CardInf,elapsed)==0xa0);
static_assert(offsetof(CardInf,encoded_time)==0xa8);
static_assert(offsetof(CardInf,position)==0xac);
static_assert(offsetof(CardInf,context)==0xc0);
#endif
}

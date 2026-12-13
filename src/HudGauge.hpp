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
    std::uint32_t value_04;

    HudGauge();
};

static_assert(sizeof(HudGauge) == 8);
static_assert(offsetof(HudGauge, fraction) == 0);
static_assert(offsetof(HudGauge, value_04) == 4);

struct FrontBossPanel {
    float field_00, field_04;
    std::int32_t field_08, field_0c;
    HudGauge gauges[4];
    AnimationHandle handles[7];
    std::int32_t field_4c, field_50;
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
using FrontProgressArray = NativePointerArray<Animation, 7>;
#if defined(_M_IX86)
static_assert(sizeof(FrontProgressArray) == 0x1c);
static_assert(offsetof(FrontProgressArray, remaining) == 4);
#endif
struct FrontFlags {
    union {
        std::uint32_t bits;
        struct {
            std::uint32_t bit_0:1, field_1:2, bit_3:1, bit_4:1, field_5:3;
            std::uint32_t bit_8:1, field_9:2, field_11:2, bit_13:1, upper:18;
        } fields;
    };
    FrontFlags() noexcept;
};

class AnimationFile;
struct Dialogue;

// Complete native FrontInf storage. Resource startup and destruction remain
// separate protocols; construction retains the as-yet-unloaded front_file.
class FrontInf : public TaskInfo {
public:
    std::array<AnimationHandle, 7> handles_10, handles_2c;
    std::array<AnimationHandle, 2> handles_48;
    NativePointerArray<Animation, 7> progress_handles_50;
    NativePointerArray<Animation, 7> progress_handles_6c;
    NativePointerArray<Animation, 2> animations_88;
    AnimationHandle handle_90;
    std::array<AnimationHandle, 10> handles_94;
    std::array<AnimationHandle, 3> handles_bc;
    AnimationHandle handle_c8, handle_cc;
    std::array<AnimationHandle, 10> handles_d0;
    AnimationHandle handle_f8, handle_fc, handle_100, handle_104, handle_108;
    AnimationHandle handle_10c, handle_110, handle_114, handle_118;
    std::int32_t field_11c;
    float field_120, field_124;
    std::int32_t field_128, field_12c, field_130, field_134, field_138;
    AnimationHandle handle_13c;
    Timer timer_140;
    FunctionChainNode* field_150;
    std::uint64_t field_158, field_160, field_168;
    AnimationFile* message_file;
    float field_174, field_178;
    std::int32_t field_17c, field_180;
    HudGauge gauges_184[4];
    FrontFlags front_flags;
    Timer timer_1a8;
    std::int32_t field_1b8;
    Dialogue* dialogue;
    std::uint8_t* message_bytes;
    std::int32_t field_1c4, field_1c8, field_1cc;
    FrontBossPanel boss_panels[3];
    AnimationFile* front_file;
    std::int32_t field_2d0;

    FrontInf();
    ~FrontInf() override;
    std::int32_t initialize();
    std::int32_t load_stage_resources();
    void advance_frame();
    void snapshot_score();
    void resume_animation();
    void reset_transition();
    AnimationFile* front_animation_file();
    AnimationFile* message_animation_file();
    void ensure_boss_profile_marker();
    void spawn_dialogue_marker();
    void report_spell_result_4b90e0(std::int32_t mode, std::int32_t capture_bonus);
    void clear_stage_handle();
    std::int32_t update();
    std::int32_t draw();
    std::int32_t draw_secondary();
    static std::int32_t __cdecl update_callback(void* owner);
    static std::int32_t __cdecl draw_callback(void* owner);
    static std::int32_t __cdecl secondary_draw_callback(void* owner);
    void enable() override;
    void clear_handle_104();
    std::int32_t has_dialogue();
    void set_phase_time(std::int32_t seconds, std::int32_t hundredths);
    void release_stage_resources();
    void retire_for_transition();
    std::int32_t dialogue_ready();
    void set_dialogue_command_4b9740(std::int32_t command);
    void show_stage_title();
    void clear_replay_front_handle();
    void clear_replay_front_panels();
    void mark_stage_finished();
    Dialogue* dialogue_value();
    void set_field_180(std::int32_t value);
    void set_boss_gauge(std::int32_t boss, std::int32_t marker, float fraction,
                        std::int32_t value);
    void update_progress_handles_50(std::int32_t active_count,
                                    std::int32_t script_index,
                                    std::int32_t filled_count);
    void update_progress_handles_6c(std::int32_t active_count,
                                    std::int32_t script_index,
                                    std::int32_t filled_count);
};

extern FrontInf* current_front;

static_assert(sizeof(FrontBossPanel) == 0x54);
static_assert(sizeof(FrontFlags) == 4);
#if defined(_M_IX86)
static_assert(sizeof(FrontInf) == 0x2d8);
static_assert(alignof(FrontInf) == 8);
static_assert(sizeof(FrontProgressArray) == 0x1c);
static_assert(offsetof(FrontInf, progress_handles_50) == 0x50);
static_assert(offsetof(FrontInf, progress_handles_6c) == 0x6c);
static_assert(offsetof(FrontInf, animations_88) == 0x88);
static_assert(offsetof(FrontInf, handle_90) == 0x90);
static_assert(offsetof(FrontInf, field_158) == 0x158);
static_assert(offsetof(FrontInf, dialogue) == 0x1bc);
static_assert(offsetof(FrontInf, boss_panels) == 0x1d0);
static_assert(offsetof(FrontInf, front_file) == 0x2cc);
static_assert(offsetof(FrontInf, field_2d0) == 0x2d0);
#endif

} // namespace th20

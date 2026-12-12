#include "AnimationHandle.hpp"
#include "AnimationHandleSetFlag0Recursive.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "FrontInfDialogueCommand626.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "NativeParticleAnimationAccess.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "NativeScreenShakeChannels.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "TaskInfo.hpp"
#include "TextLine.hpp"
#include "Timer.hpp"

#include <algorithm>
#include <cstring>

// The native RTTI names StageClearInf in the global namespace.
using namespace th20;

class StageClearInf final : public TaskInfo {
public:
    AnimationFile* file;
    AnimationHandle panel_handle, secondary_handle;
    std::int32_t field_1c, kind, state, bonus;
    Timer age, secondary_age;
    std::int32_t field_4c;
    std::int32_t counters[16];
    std::int32_t field_90, field_94;

    StageClearInf() noexcept;
    ~StageClearInf() override;
    void enable() override;
    std::int32_t initialize(std::int32_t kind);
    std::int32_t update();
    std::int32_t draw();
};

#if defined(_M_IX86)
static_assert(sizeof(StageClearInf) == 0x98);
static_assert(offsetof(StageClearInf, age) == 0x2c);
static_assert(offsetof(StageClearInf, counters) == 0x50);
#endif

namespace th20 {
void* native_scene_task_5c6114;
void release_scene_task_4217c0(void* task);
StageClearInf* create_stage_clear(std::int32_t kind);
void format_grouped_score(char* buffer, std::int32_t capacity, std::int64_t score);
extern const float native_two;
extern InputButtonState* process_input_views[4];
} // namespace th20

StageClearInf::StageClearInf() noexcept
    : file(nullptr), panel_handle(), secondary_handle(), field_1c(0), kind(0), state(0), bonus(0),
      age(), secondary_age(), field_4c(0) {
    std::memset(counters, 0, sizeof(counters));
    field_90 = 0;
    field_94 = 0;
    ecl_diagnostic_hint("initialize StageClearInf\n");
    native_scene_task_5c6114 = this;
}

StageClearInf::~StageClearInf() {
    ecl_diagnostic_hint("shutdown StageClearInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    secondary_handle.retire();
    native_scene_task_5c6114 = nullptr;
}

void StageClearInf::enable() {
    update_node->enable();
    draw_node->enable();
}

std::int32_t stage_clear_update_callback(void* task) {
    return static_cast<StageClearInf*>(task)->update();
}

std::int32_t stage_clear_draw_callback(void* task) {
    return static_cast<StageClearInf*>(task)->draw();
}

std::int32_t StageClearInf::initialize(std::int32_t selected_kind) {
    auto* loaded_file = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)
        ->find_or_load_file_44eb30(5, "fronttr.anm");
    file = loaded_file;
    if (!loaded_file) {
        return -1;
    }
    update_node = register_update(45, stage_clear_update_callback, this);
    draw_node = register_draw(86, stage_clear_draw_callback, this);
    state = 1;
    age = 0;
    kind = selected_kind;
    return 0;
}

StageClearInf* th20::create_stage_clear(std::int32_t index) {
    if (native_scene_task_5c6114) {
        release_scene_task_4217c0(native_scene_task_5c6114);
    }
    auto* task = process_allocator->allocate_object<StageClearInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\stageclear.cpp:89 StageClearInf");
    if (!task) {
        return nullptr;
    }
    if (task->initialize(index) != 0) {
        goto failed;
    }
    return task;
failed:
    if (task) {
        process_allocator->release_object(static_cast<TaskInfo*>(task));
        task = nullptr;
    }
    return nullptr;
}

namespace {
struct StageClearRecordView : PlayerRecord {
    std::int32_t level_84() { field_84 = std::clamp(field_84, 0, 999999); return field_84; }
    std::int32_t level_88() { field_88 = std::clamp(field_88, 0, 999999); return field_88; }
    std::int32_t level_8c() { field_8c = std::clamp(field_8c, 0, 999999); return field_8c; }
    std::int32_t level_90() { field_90 = std::clamp(field_90, 0, 999999); return field_90; }
    std::int32_t phase_74() { field_74 = std::clamp(field_74, 0, 4); return field_74; }
    std::int32_t phase_78() { field_78 = std::clamp(field_78, 0, 4); return field_78; }
    std::int32_t phase_7c() { field_7c = std::clamp(field_7c, 0, 4); return field_7c; }
    std::int32_t phase_80() { field_80 = std::clamp(field_80, 0, 4); return field_80; }
};

struct StageClearGameView {
    void begin_stage_clear();
    bool hide_clear_status() const;
};

void StageClearGameView::begin_stage_clear() {
    reinterpret_cast<GameController*>(this)->game_flags.bits |= 0x40u;
    reinterpret_cast<GameController*>(this)->field_10c = 0;
}

bool StageClearGameView::hide_clear_status() const {
    return (reinterpret_cast<const GameController*>(this)->game_flags.bits >> 4) & 1u;
}

// Original Shift-JIS clear-status labels, in draw order.
constexpr char clear_status[] = "\x83\x4e\x83\x8a\x83\x41\x83\x58\x83\x65\x81\x5b\x83\x5e\x83\x58";
constexpr char red_level[] = "\x90\xd4\x82\xcc\x88\xd9\x95\xcf\x83\x8c\x83\x78\x83\x8b\x81\x40\x81\x40\x81\x40%d";
constexpr char blue_level[] = "\x90\xc2\x82\xcc\x88\xd9\x95\xcf\x83\x8c\x83\x78\x83\x8b\x81\x40\x81\x40\x81\x40%d";
constexpr char yellow_level[] = "\x89\xa9\x82\xcc\x88\xd9\x95\xcf\x83\x8c\x83\x78\x83\x8b\x81\x40\x81\x40\x81\x40%d";
constexpr char green_level[] = "\x97\xce\x82\xcc\x88\xd9\x95\xcf\x83\x8c\x83\x78\x83\x8b\x81\x40\x81\x40\x81\x40%d";
constexpr char clear_bonus[] = "\x83\x4e\x83\x8a\x83\x41\x83\x7b\x81\x5b\x83\x69\x83\x58\x81\x40\x81\x40\x81\x40%s";
} // namespace

// Read the even input slot twice, as the native input-view expansion does.
#define STAGE_CLEAR_INPUT(index, mask) \
    (!((((index) & 1) == 1) || !process_input_views[index]) \
        ? process_input_views[index]->pressed_bits(mask) : 0u)
#define STAGE_CLEAR_RECORD(index) reinterpret_cast<StageClearRecordView*>(player_record(index))

std::int32_t StageClearInf::update() {
    switch (state) {
    case 1:
        reinterpret_cast<StageClearGameView*>(current_game_controller)->begin_stage_clear();
        panel_handle = file->spawn("front", 111, -1, nullptr);
        bonus = session.clamped_field_1f4() * 100000;
        bonus += player_record(0)->clamped_field_44() *
            (STAGE_CLEAR_RECORD(0)->level_84() + STAGE_CLEAR_RECORD(0)->level_88() +
             STAGE_CLEAR_RECORD(0)->level_90() + STAGE_CLEAR_RECORD(0)->level_8c());
        bonus += (STAGE_CLEAR_RECORD(0)->phase_74() + STAGE_CLEAR_RECORD(0)->phase_78() +
                  STAGE_CLEAR_RECORD(0)->phase_80() + STAGE_CLEAR_RECORD(0)->phase_7c()) * 100000;
        bonus -= bonus % 10;
        session.add_score(bonus);
        state = 2;
        field_1c = 0;
        native_screen_stopped_5ba518 = 0;
        [[fallthrough]];
    case 2:
        state = 4;
        [[fallthrough]];
    case 4:
        if (age.at_least(120) && (STAGE_CLEAR_INPUT(0, 0x80001) || age.at_least(300))) {
            if (current_game_controller) {
                current_game_controller->game_flags.bits &= ~(1u << 26);
            }
            { panel_handle.retire(); }
            state = 6;
            { age = 0; }
            process_graphics.fade_music(native_two);
            break;
        }
        break;
    case 6:
        if (age.equals(10)) {
            if (current_game_controller) {
                reinterpret_cast<NativeGameControllerDialogueTransitionView*>(
                    current_game_controller)->finish_dialogue_4bc570();
            }
            release_scene_task_4217c0(this);
            return 1;
        }
        break;
    }
    age++;
    return 1;
}

std::int32_t StageClearInf::draw() {
    if (panel_handle.is_valid() &&
        !reinterpret_cast<StageClearGameView*>(current_game_controller)->hide_clear_status()) {
        // Native constructs the heading position before resetting the text style.
        // The actual heading render below uses a separate temporary.
        [[maybe_unused]] const Vector3 header_position{224.0f, 200.0f, 0.0f};
        current_ascii->reset_style();
        const auto alpha = reinterpret_cast<const AnimationColorChannels*>(&reinterpret_cast<NativeParticleAnimationAccess*>(
            panel_handle.resolve())->color_ref_45d0e0())->alpha;
        {
            current_ascii->set_alpha(alpha);
            current_ascii->set_field_1a1e4(4);
            current_ascii->set_alignment(0, 0);
        }
        current_ascii->render_japanese_format({224.0f, 200.0f, 0.0f}, clear_status);
        const auto red = STAGE_CLEAR_RECORD(0)->level_84();
        current_ascii->render_japanese_format({224.0f, 230.0f, 0.0f}, red_level, red);
        const auto blue = STAGE_CLEAR_RECORD(0)->level_88();
        current_ascii->render_japanese_format({224.0f, 250.0f, 0.0f}, blue_level, blue);
        const auto yellow = STAGE_CLEAR_RECORD(0)->level_8c();
        current_ascii->render_japanese_format({224.0f, 270.0f, 0.0f}, yellow_level, yellow);
        const auto green = STAGE_CLEAR_RECORD(0)->level_90();
        current_ascii->render_japanese_format({224.0f, 290.0f, 0.0f}, green_level, green);
        char bonus_text[256];
        format_grouped_score(bonus_text, sizeof(bonus_text), bonus);
        current_ascii->render_japanese_format({224.0f, 320.0f, 0.0f}, clear_bonus, bonus_text);
        current_ascii->set_font(4);
        current_ascii->reset_style();
    }
    if (!current_game_controller) {
        return 1;
    }
    if (reinterpret_cast<StageClearGameView*>(current_game_controller)->hide_clear_status() || state != 4) {
        panel_handle.clear_flag0_recursively();
        return 1;
    } else {
        set_animation_handle_flag0_recursively(&panel_handle);
    }
    return 1;
}

#undef STAGE_CLEAR_RECORD
#undef STAGE_CLEAR_INPUT

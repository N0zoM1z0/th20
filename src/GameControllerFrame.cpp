#include "GameController.hpp"
#include "Session.hpp"
#include "Graphics.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "StageResource.hpp"
#include "FrontInfDialogueCommand626.hpp"
#include "NativeScreenEffect.hpp"
#include "NativeScreenShakeChannels.hpp"
#include "InputState.hpp"
#include <algorithm>

namespace th20 {

extern std::uint32_t native_renderer_async_mode_5c5888;
extern std::uint32_t native_input_latch_5b8858;
extern InputButtonState* process_input_views[4];
extern void* native_scene_task_5c06a0;
void release_scene_task_4217c0(void* task);

std::int32_t GameController::update() {
    ++load_stage;
    player_table().add_field_1f0(1);
    if ((native_renderer_async_mode_5c5888 >> 5 & 3u) != 0) return 0;
    if (flag_7_value()) {
        if (game_flags.bits >> 4 & 1u) return 3;
        ++field_10c;
        if (restart() != 0 && field_10c == 120)
            native_screen_dialogue_transition_5c60bc->request_pause();
        if (restart() == 0 && field_10c == 180)
            screen_effect_priority(5,60,0,0,0,0x67);
        if (restart() == 0 && static_cast<std::int32_t>(field_10c) >= 240) {
            if (session.mode() != 4) process_graphics.request_scene(15);
            else process_graphics.request_scene(16);
        }
    }
    if (frame_timer.equals(0)) {
        if (initialize_first_frame()) return 1;
    } else if (frame_timer.equals(30)) {
        prepare_stage_frame();
    }
    if (native_scene_task_5c06a0 && static_cast<StageResourceOwner*>(native_scene_task_5c06a0)->flag_3_value())
        release_scene_task_4217c0(native_scene_task_5c06a0);
    if (frame_timer.equals(5)) native_input_latch_5b8858 = 2;
    if (game_flags.bits >> 2 & 1u) {
        game_flags.bits |= 0x100u;
        return 1;
    }
    if (session.flags.bits >> 5 & 1u) {
        // Native channel zero retains the even/odd input-mode guard.
        std::uint32_t input;
        if (!(((0 & 1) == 1) || !process_input_views[0]))
            input = process_input_views[0]->current_bits(0x8010f);
        else input = 0;
        if (input || (game_flags.bits >> 4 & 1u) ||
            (game_flags.bits >> 5 & 1u) || (game_flags.bits >> 6 & 1u))
            process_graphics.request_scene(4);
        if (frame_timer.equals(3540))
            screen_effect_priority(5,60,0,0,0,0x6d);
        else if (frame_timer.equals(3600))
            process_graphics.request_scene(4);
    }
    current_front->advance_frame();
    if (game_flags.bits >> 4 & 1u) return 3;
    if (game_flags.bits >> 5 & 1u) return 3;
    process_graphics.surface_sprite_0->update();
    process_graphics.surface_sprite_1->update();
    process_graphics.surface_sprite_2->update();
    process_graphics.surface_sprite_3->update();
    player_record(0)->frame_hook();
    player_table().add_field_1ec(0);
    player_table().add_field_1f0(0);
    if (native_screen_stopped_5ba518 != 0) --native_screen_stopped_5ba518;
    frame_timer++;
    player_table().add_field_1ec(1);
    return 1;
}

std::int32_t GameController::draw() {
    current_animation_pool->common_init_475170();
    if (game_flags.bits >> 2 & 1u) return 1;
    return 1;
}

std::int32_t __cdecl game_update_callback(void* owner) {
    return static_cast<GameController*>(owner)->update();
}
std::int32_t __cdecl game_draw_callback(void* owner) {
    return static_cast<GameController*>(owner)->draw();
}

std::uint8_t GameController::flag_7_value() const {
    return game_flags.bits >> 7 & 1u;
}
std::uint32_t StageResourceOwner::flag_3_value() const {
    return state_flags >> 3 & 1u;
}

void PlayerTable::add_field_1ec(std::int32_t value) {
    field_1ec = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_1ec) +
        static_cast<std::uint32_t>(value));
    field_1ec = std::clamp(field_1ec,0,999999999);
}
void PlayerTable::add_field_1f0(std::int32_t value) {
    field_1f0 = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_1f0) +
        static_cast<std::uint32_t>(value));
    field_1f0 = std::clamp(field_1f0,0,999999999);
}

// The complete locked-target hook has an empty body and a saved receiver.
void PlayerRecord::frame_hook() {}

void Graphics::request_scene(std::int32_t scene) {
    if (!flags.bit9) field_b0c = scene;
    else field_b0c = 2;
}

NativeScreenInf* screen_effect_priority(std::int32_t mode, std::uint32_t p1,
    std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::int32_t priority) {
    return screen_factory_4250f0(mode,p1,p2,p3,p4,priority,0);
}

} // namespace th20

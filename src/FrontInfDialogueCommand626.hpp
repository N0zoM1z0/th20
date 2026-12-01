#pragma once

#include "FrontDialogueAllocate156.hpp"
#include "FrontDialogueFieldViews.hpp"
#include "FrontDialogueRelease97.hpp"
#include "GameController.hpp"
#include "NativeCardFinishViews.hpp"
#include "HudGauge.hpp"
#include "StageDefinition.hpp"
#include "NativeCardFinishViews.hpp"
#include <cstdint>

namespace th20 {

struct NativeGameControllerDialogueTransitionView {
    void finish_dialogue_4bc570();
};

struct NativeScreenDialogueTransitionView {
    void finish_dialogue_4e5bd0();
    void request_pause();
    std::int32_t hud_hidden_value();
};

extern NativeScreenDialogueTransitionView* native_screen_dialogue_transition_5c60bc;
extern const char front_dialogue_allocator_label_5706f8[];

} // namespace th20

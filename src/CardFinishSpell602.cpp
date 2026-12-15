// Complete original 602-byte CardInf spell-finish gameplay and record scan.
// The same meaningful local stores the binary capture kind, then is reset
// to count completed records, reproducing the native EBP-8 lifetime.
// Record counts are genuine two-element 32-bit arrays, and each original
// record access performs its own lookup. The whole body is C++20 native exact.
#include "TrophyInf.hpp"
#include "StageResource.hpp"
#include "ReplayRecords.hpp"
#include "Card.hpp"
#include "NativeCardFinishViews.hpp"
#include "HudGauge.hpp"
#include "ProgressSaveManager.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
#include "AnimationHandle.hpp"
#include <cstdint>
namespace th20 {
void CardInf::finish_spell() {
    if ((spell_flags.bits&1u)==0) return;
    process_stage_resource->mark_finished_4883a0();
    cancel_animation_handle(info_handles[0]);
    cancel_animation_handle(info_handles[1]);
    cancel_animation_handle(info_handles[2]);
    spell_flags.bits &= ~1u;
    background_handle.retire();
    spell_flags.bits &= ~0x20u;
    current_front->clear_spell_effects_488ab0();
    effect_handle.retire();
    if (((spell_flags.bits>>1)&1u)!=0) {
        session.add_score(static_cast<std::uint32_t>(bonus));
        current_front->report_spell_result_4b90e0(0,bonus);
        if (!current_replay_record->is_paused_488800()) {
            // Capture kind is consumed before the same local is recycled for
            // the 113-record completion count, as observed in original x86.
            std::int32_t capture_progress = session.field_70_is_two()?1:0;
            auto* primary = &progress_save_manager_5c6108->primary_profile()->spells;
            std::int32_t primary_spell_index = spell_index;
            (*primary)[primary_spell_index].increment_capture(capture_progress);
            auto* secondary = &progress_save_manager_5c6108->fallback_profile()->spells;
            std::int32_t secondary_spell_index = spell_index;
            (*secondary)[secondary_spell_index].increment_capture(capture_progress);
            capture_progress=0;
            for (int i=0;i<113;i++) {
                if (progress_save_manager_5c6108->fallback_profile()->spells[i].captures[0]!=0 ||
                    progress_save_manager_5c6108->fallback_profile()->spells[i].captures[1]!=0) {
                    ++capture_progress;
                }
            }
            if (capture_progress>=113) show_ending_trophy(0x28);
        }
        process_sound.request_effect(0x2E,0);
    } else {
        current_front->report_spell_result_4b90e0(1,0);
    }
    if (this->requires_extra_sound_488880()) {
        process_sound.request_effect(0x45,0);
    }
}
}

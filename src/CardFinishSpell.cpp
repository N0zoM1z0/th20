// End the active spell: award the bonus, record the capture and count
// completed records. Each record access performs its own lookup.
#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "TrophyInf.hpp"
#include "StageResource.hpp"
#include "ReplayRecords.hpp"
#include "Card.hpp"
#include "CardFinish.hpp"
#include "HudGauge.hpp"
#include "ProgressSaveManager.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
#include "AnimationHandle.hpp"
#include <cstdint>
namespace th20 {
void CardInf::finish_spell() {
    if ((spell_flags.bits&spell_flag::active)==0) return;
    process_stage_resource->activate();
    cancel_animation_handle(info_handles[0]);
    cancel_animation_handle(info_handles[1]);
    cancel_animation_handle(info_handles[2]);
    spell_flags.bits &= ~spell_flag::active;
    background_handle.retire();
    spell_flags.bits &= ~spell_flag::bomb_active;
    current_front->clear_spell_effects();
    effect_handle.retire();
    if (((spell_flags.bits>>spell_flag::bonus_available_bit)&1u)!=0) {
        session.add_score(static_cast<std::uint32_t>(bonus));
        current_front->report_spell_result(0,bonus);
        if (!current_replay_record->is_playing_back()) {
            // The capture kind local is reused below to count completed
            // records (113 entries).
            std::int32_t capture_progress = session.is_spell_practice()?1:0;
            auto* primary = &progress_save_manager->primary_profile()->spells;
            std::int32_t primary_spell_index = spell_index;
            (*primary)[primary_spell_index].increment_capture(capture_progress);
            auto* secondary = &progress_save_manager->fallback_profile()->spells;
            std::int32_t secondary_spell_index = spell_index;
            (*secondary)[secondary_spell_index].increment_capture(capture_progress);
            capture_progress=0;
            for (int i=0;i<113;i++) {
                if (progress_save_manager->fallback_profile()->spells[i].captures[0]!=0 ||
                    progress_save_manager->fallback_profile()->spells[i].captures[1]!=0) {
                    ++capture_progress;
                }
            }
            if (capture_progress>=113) show_ending_trophy(0x28);
        }
        process_sound.request_effect(sound_effect::card_get,0);
    } else {
        current_front->report_spell_result(1,0);
    }
    if (this->requires_extra_sound()) {
        process_sound.request_effect(sound_effect::spell_fault,0);
    }
}
}

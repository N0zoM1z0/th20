// Complete native CardInf start at 0x00487C30: 1,896B, 62 calls and 26
// HIGHLOW fields. Preserve the temporary capture/zero-position lifetimes,
// live script-table reads and their indexed three-word descriptors.
#include "Card.hpp"
#include "ReplayRecords.hpp"
#include "HudGauge.hpp"
#include "StageDefinition.hpp"
#include "NativeCardStartFlagsView.hpp"
#include "NativeCardFinishViews.hpp"
#include "ProgressSaveManager.hpp"
#include "NativeCardSpellViews.hpp"
#include "NativeCardTextPayload.hpp"
#include "NativeCardAsciiTaskQueueView.hpp"
#include "Bomb.hpp"
#include "EnemyController.hpp"
#include "Enemy.hpp"
#include "ItemResourceOwners.hpp"
#include "TextLine.hpp"
#include "SoundInf.hpp"
#include "Animation.hpp"
#include "AnmVariables.hpp"
#include "AnimationFile.hpp"
#include <cstdint>
#include <cstring>
#include <functional>
#include <utility>
#include <memory_resource>
#include <string>

// CORE/RECON-1188: the original 102B std::function constructor and 65B
// _Reset each make an out-of-line std::forward<T> call to the shared 8B
// identity leaf. Preserve the exact callable specialization rather than
// letting current MSVC inline this constexpr reference cast.
template __declspec(noinline) th20::CardTextTask&&
std::forward<th20::CardTextTask>(th20::CardTextTask&) noexcept;

namespace th20 {

// The original table is reached through the process-owned pointer at
// 0x005C6110; it has a 0x34-byte group stride and 0x0C-byte subrecords.
// The temporary view below does not assert ownership or a larger class ABI.

// Each native descriptor is three indexed int32 words: file id, script,
// then the group published to CardInf flag 9.
using CardScriptEntry = std::int32_t[3];
static_assert(sizeof(CardScriptEntry)==0xC);

// The original reads the stage's spell background entry (file, script,
// keep-background flag) through byte offsets from the group table, and
// re-reads the global definition pointer at each use.
#define CARD_SCRIPT_ENTRY(stage,option) (*reinterpret_cast<const CardScriptEntry*>(reinterpret_cast<const std::uint8_t*>(current_stage_definition->animation_groups)+(stage)*sizeof(StageAnimationGroup)+(option)*sizeof(StageSpellBackground)))

void CardInf::Start(std::int32_t index, const char* spell_name,
                       std::int32_t duration_frames, std::int32_t group) {
    age = 0;
    spell_index = index;
    strcpy_s(name, sizeof(name), spell_name);

    spell_flags.bits |= 1u;
    spell_flags.bits |= 2u;
    spell_flags.bits &= ~8u;
    spell_flags.bits &= ~16u;
    spell_flags.bits |= 0x200u;
    this->clear_capture_effect_flag();

    if (!current_replay_record->is_paused()) {
        const std::int32_t attempt_kind = session.is_spell_practice() ? 1 : 0;
        strcpy_s(progress_save_manager->primary_profile()->spells[index].name,
                 0xC0,spell_name);
        auto* main_records = &progress_save_manager->primary_profile()->spells;
        (*main_records)[index].increment_attempt(attempt_kind);

        strcpy_s(progress_save_manager->fallback_profile()->spells[index].name,
                 0xC0,spell_name);
        auto* alternate = &progress_save_manager->fallback_profile()->spells;
        (*alternate)[index].increment_attempt(attempt_kind);

    }

    current_front->start_spell_effects();
    spell_flags.bits &= ~0x20u;
    if (bomb_controller(0)->active())
        spell_flags.bits |= 0x20u;
    frames = 1;
    spell_flags.bits &= ~0x40u;

    // The first and third handles read the live AsciiInf/current renderer
    // resource via its original 20B member getter. The text handle instead
    // uses the 16B getter for the independent shared text-file owner.
    // All three reads and spawns are independent original E8 calls.
    info_handles[0] = current_ascii->current_animation_file()->spawn(
        nullptr,0,-1,nullptr);
    info_handles[1] = current_ascii
        ->text_animation_file()->spawn("text",player_index+0x16,-1,nullptr);
    info_handles[2] = current_ascii->current_animation_file()->spawn(
        nullptr,1,-1,nullptr);

    // The original PMR display name outlives its captured text payload,
    // the queue submission and the subsequent CardInf effect/script spawns.
    // Its destructor is the penultimate native E8 at +0x746. The capture
    // is a temporary consumed by std::function; it is destroyed immediately
    // after enqueue, before sound and effect operations.
    std::pmr::string display_name(spell_name);
    current_ascii->
        enqueue_task(std::function<void()>(CardTextTask(
            this,display_name,info_handles[1].resolve())));
    process_sound.request_effect(0x21,0);

    // The effect animation and its initial position are bound to the actual
    // CardInf context, not an invented globally-owned renderer structure.
    effect_handle=context->effect_info()->animation_file(0)->spawn("effect",6,-1,nullptr);
    if (context->enemy_controller()->selected(0)!=nullptr) position=context->enemy_controller()->selected(0)->position_ref();
    else {
        // List assignment constructs the native zero temporary, then copies
        // its three words from temporary storage into CardInf::position.
        position = {0.0f,0.0f,0.0f};
    }
    effect_handle.set_position(position);
    effect_handle.find_child(4,0)->variables().int_var2=duration_frames;
    effect_handle.find_child(5,0)->variables().int_var2=duration_frames;
    duration=duration_frames;

    // The original reads the clamped base before the player mode, then
    // applies the actual difficulty-dependent tier; not a constant reward.
    const std::int32_t reward_multipliers[5]={500000,1000000,1500000,2000000,1000000};
    const std::int32_t reward = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(session.clamped_stage()) *
        static_cast<std::uint32_t>(reward_multipliers[session.mode()]));
    bonus = reward;
    initial_bonus = reward;
    if (initial_bonus >= 1000000000)
        initial_bonus = 999999999;

    // The original issues this second named effect spawn independently.
    context->effect_info()->animation_file(0)->spawn("effect",0xD,-1,nullptr);

    // The real table at 0x005C6110 is mutable and re-read for *each*
    // original tested/spawned file id, script and flag-group word. The
    // macro expands the indexed word view seven times; caching
    // a local table entry suppresses five genuine original PE HIGHLOW roles.
    // Slots are 12B and each stage is 0x34B, with two main variants and
    // a separately optional third script. No helper E8 exists in the PE.
    const std::int32_t table_stage = group;
    const std::int32_t script_variant = (index >= 0x58 && index <= 0x5C) ? 1 : 0;
    if (CARD_SCRIPT_ENTRY(table_stage, script_variant)[0] >= 0) {
        auto* controller = enemy_controller(0);
        const std::uint32_t file_id =
            static_cast<std::uint32_t>(CARD_SCRIPT_ENTRY(table_stage, script_variant)[0]);
        auto* file = controller->animation_file(file_id);
        const std::int32_t script = CARD_SCRIPT_ENTRY(table_stage, script_variant)[1];
        background_handle = file->spawn(nullptr, script, -1, nullptr);
    }

    this->set_keep_stage_background(
        static_cast<std::uint32_t>(CARD_SCRIPT_ENTRY(table_stage, script_variant)[2]));

    if (CARD_SCRIPT_ENTRY(group, 2)[0] != -1) {
        auto* controller = enemy_controller(0);
        const std::uint32_t file_id = static_cast<std::uint32_t>(
            CARD_SCRIPT_ENTRY(group, 2)[0]);
        auto* file = controller->animation_file(file_id);
        const std::int32_t script = CARD_SCRIPT_ENTRY(group, 2)[1];
        file->spawn(nullptr, script, -1, nullptr);
    }
}
#undef CARD_SCRIPT_ENTRY
}

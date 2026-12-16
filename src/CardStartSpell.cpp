// Spell card start (0x00487C30).
#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "Card.hpp"
#include "ReplayRecords.hpp"
#include "HudGauge.hpp"
#include "StageDefinition.hpp"
#include "CardFinish.hpp"
#include "ProgressSaveManager.hpp"
#include "CardTextTask.hpp"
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

// The std::function constructor and _Reset call std::forward out of line.
template __declspec(noinline) th20::CardTextTask&&
std::forward<th20::CardTextTask>(th20::CardTextTask&) noexcept;

namespace th20 {

// The spell background table is reached through the pointer at 0x005C6110:
// 0x34 bytes per stage group, 0x0C bytes per entry. Each entry is three
// words: file id, script, and the keep-background flag (CardInf flag 9).
using CardScriptEntry = std::int32_t[3];
static_assert(sizeof(CardScriptEntry)==0xC);

// The stage definition pointer is re-read at each use.
#define CARD_SCRIPT_ENTRY(stage,option) (*reinterpret_cast<const CardScriptEntry*>(reinterpret_cast<const std::uint8_t*>(current_stage_definition->animation_groups)+(stage)*sizeof(StageAnimationGroup)+(option)*sizeof(StageSpellBackground)))

void CardInf::Start(std::int32_t index, const char* spell_name,
                       std::int32_t duration_frames, std::int32_t group) {
    age = 0;
    spell_index = index;
    strcpy_s(name, sizeof(name), spell_name);

    spell_flags.bits |= spell_flag::active;
    spell_flags.bits |= spell_flag::bonus_available;
    spell_flags.bits &= ~spell_flag::bonus_frozen;
    spell_flags.bits &= ~spell_flag::effect_removed;
    spell_flags.bits |= spell_flag::keep_stage_background;
    this->clear_capture_effect_flag();

    if (!current_replay_record->is_playing_back()) {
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
    spell_flags.bits &= ~spell_flag::bomb_active;
    if (bomb_controller(0)->active())
        spell_flags.bits |= spell_flag::bomb_active;
    frames = 1;
    spell_flags.bits &= ~spell_flag::clock_running;

    // Handles 0 and 2 use the ASCII manager's current file; handle 1 uses
    // its text file.
    info_handles[0] = current_ascii->current_animation_file()->spawn(
        nullptr,0,-1,nullptr);
    info_handles[1] = current_ascii
        ->text_animation_file()->spawn("text",player_index+0x16,-1,nullptr);
    info_handles[2] = current_ascii->current_animation_file()->spawn(
        nullptr,1,-1,nullptr);

    // display_name lives until the end of the function; the CardTextTask
    // temporary is destroyed right after it is queued.
    std::pmr::string display_name(spell_name);
    current_ascii->
        enqueue_task(std::function<void()>(CardTextTask(
            this,display_name,info_handles[1].resolve())));
    process_sound.request_effect(sound_effect::spell_card_declare,0);

    // The effect is placed on the selected enemy, or at the origin.
    effect_handle=context->effect_info()->animation_file(0)->spawn("effect",6,-1,nullptr);
    if (context->enemy_controller()->selected(0)!=nullptr) position=context->enemy_controller()->selected(0)->position_ref();
    else {
        // Assigned through a zero temporary.
        position = {0.0f,0.0f,0.0f};
    }
    effect_handle.set_position(position);
    effect_handle.find_child(4,0)->variables().int_var2=duration_frames;
    effect_handle.find_child(5,0)->variables().int_var2=duration_frames;
    duration=duration_frames;

    // Bonus = clamped stage times a per-mode multiplier.
    const std::int32_t reward_multipliers[5]={500000,1000000,1500000,2000000,1000000};
    const std::int32_t reward = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(session.clamped_stage()) *
        static_cast<std::uint32_t>(reward_multipliers[session.mode()]));
    bonus = reward;
    initial_bonus = reward;
    if (initial_bonus >= 1000000000)
        initial_bonus = 999999999;

    context->effect_info()->animation_file(0)->spawn("effect",0xD,-1,nullptr);

    // Spawn the spell background: one of two main variants, then an
    // optional third script. Each table word is re-read at its use.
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

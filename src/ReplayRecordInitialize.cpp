#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "ReplayRecords.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "GameController.hpp"
#include "GameRandom.hpp"
#include "ProgressRanges.hpp"
#include "WeaponStoneInfo.hpp"

namespace th20 {
extern GameRandom script_random;
std::int32_t starting_new_game();

std::uint32_t GameRandom::last_value() { return last; }
void GameRandom::clear_unread_counter() { unread_counter = 0; }

template<> void IntrusiveLink<ReplayRecDataInf>::reset_links() {
    previous = nullptr;
    next = nullptr;
    owner = nullptr;
    iterator = nullptr;
}

void PlayerRecord::set_component_weapon_choice(std::int32_t component, std::int32_t choice) {
    switch (component) {
    default:
    case stone_role::main: set_main_stone_choice(choice); break;
    case stone_role::unfocused: set_unfocused_stone_choice(choice); break;
    case stone_role::focused: set_focused_stone_choice(choice); break;
    case stone_role::passive: set_passive_stone_choice(choice); break;
    }
}

std::int32_t replay_play_frame(void* record) {
    return static_cast<ReplayRecord*>(record)->play_frame();
}

std::int32_t replay_record_frame(void* record) {
    return static_cast<ReplayRecord*>(record)->record_frame();
}

std::int32_t replay_update_overlay(void* record) {
    if (current_game_controller && current_game_controller->draw_suppressed()) return chain_action::continue_chain;
    return static_cast<ReplayRecord*>(record)->update_overlay();
}

std::int32_t replay_draw_overlay(void* record) {
    if (current_game_controller && current_game_controller->draw_suppressed()) return chain_action::continue_chain;
    return static_cast<ReplayRecord*>(record)->draw_overlay();
}

} // namespace th20

using namespace th20;

std::int32_t ReplayInf::initialize(std::int32_t mode, const char* filename) {
    replay_mode = mode;
    if (replay_mode == replay_mode::recording) {
        input_heads[session.clamped_stage()].reset_links();
        header = process_allocator->allocate_object<ReplayFileHeaderInf>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\replay.cpp:48 ReplayFileHeaderInf");
        header->header_size = sizeof(ReplayFileHeaderInf);
        header->summary_size = sizeof(ReplayInfo);
        header->stage_size = sizeof(ReplayStageDataHeaderInf);
        summary = process_allocator->allocate_object<ReplayInfo>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\replay.cpp:54 ReplayDataHeaderInf");
        recorded_states[session.clamped_stage()] = process_allocator->allocate_object<ReplayStageDataHeaderInf>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\replay.cpp:55 ReplayStageDataHeaderInf");
        auto* stage = recorded_states[session.clamped_stage()];
        summary->character = session.primary_profile_kind();
        for (auto component : ProgressComponents::all) {
            summary->shot[component] = player_record(0)->component_weapon_choice(component);
            summary->component_states[component] = player_record(0)->component_state(component);
        }
        summary->difficulty = session.mode();
        summary->flags.practice = session.is_practice();
        summary->flags.spell_practice = session.is_spell_practice() ? 1 : 0;
        summary->spell = session.clamped_practice_spell();
        if (current_game_controller) summary->configuration = current_game_controller->configuration;
        stage->stage_number = static_cast<std::int16_t>(session.clamped_stage());
        stage->random_seed = script_random.last_value();
        ecl_diagnostic_hint("RandomSeed %d\n", stage->random_seed);
        script_random.clear_unread_counter();
        stage->flags.new_game = starting_new_game();
        if (starting_new_game()) {
            stage->position.x = 0;
            stage->position.y = 0;
        }
        stage->table = player_table();
        for (std::int32_t i = 0; i < 20; ++i) stage->spell_times[i] = i * 0xdeaddeadu;
        summary->continues = session.clamped_continue_count();
        update_node = register_update_disabled(update_priority::replay, replay_record_frame, this);
        extra_node = register_update_disabled(update_priority::replay_overlay, replay_update_overlay, this);
        draw_node = register_draw_disabled(draw_priority::replay_overlay, replay_draw_overlay, this);
        recording_index = session.clamped_stage();
        frame_count = -1;
    } else if (replay_mode == replay_mode::playback) {
        if (read_file(filename) != 0) return -1;
        current_game_controller->configuration = summary->configuration;
        auto& playback = stages[session.clamped_stage()];
        ReplayStageDataHeaderInf* stage = playback.state;
        {
            playback.reset_cursors();
            session.set_primary_character(summary->character);
        }
        std::int32_t index = 0;
        for (auto component : ProgressComponents::all) {
            player_record(0)->set_component_weapon_choice(component, summary->shot[index++]);
        }
        weapon_stone_info(0)->configure_from_record(player_record(0)->character_value());
        session.set_mode(summary->difficulty);
        script_random.seed(stage->random_seed);
        ecl_diagnostic_hint("RandomSeed %d\n", stage->random_seed);
        { script_random.clear_unread_counter(); }
        player_table() = stage->table;
        if (session.clamped_practice_spell() >= 0) session.set_practice_mode(practice_kind::spell);
        else session.set_practice_mode(practice_kind::none);
        update_node = register_update_disabled(update_priority::replay, replay_play_frame, this);
        extra_node = register_update_disabled(update_priority::replay_overlay, replay_update_overlay, this);
        draw_node = register_draw_disabled(draw_priority::replay_overlay, replay_draw_overlay, this);
        recording_index = -1;
    } else if (replay_mode == replay_mode::summary_only && read_file(filename) != 0) {
        return -1;
    }
    return 0;
}

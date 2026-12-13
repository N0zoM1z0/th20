#pragma once

#include "ProgressStorage.hpp"
#include "Worker.hpp"

namespace th20 {

// Actual owner of current/backup records, their buffers and the file Worker.
// +0x124284 is a 16-entry value stack; +0x124280 counts its entries.
class ProgressSaveManager {
public:
    ProgressSnapshot current, backup;
    std::int32_t field_124280=0;  // signed: the metadata check uses jle
    std::array<std::uint32_t, 16> field_124284{};
    Worker worker;

    ProgressSaveManager();
    ~ProgressSaveManager();
    std::int32_t commit();
    std::int32_t copy_current_to_backup();
    std::int32_t merge_current();
    ProgressProfile* profile(std::int32_t kind, std::int32_t index);
    ProgressProfile* primary_profile();
    ProgressProfile* fallback_profile();
    ProgressMetadata& metadata();
    std::int32_t verify_metadata();
    std::int32_t ending_seen(std::uint32_t index);
    // Verifies the metadata, then reports whether any saved record exists.
    std::int32_t has_saved_metadata();
    // True when any of the eight configuration choices is available.
    bool any_configuration_available(std::int32_t player);
    // Pops the most recent value from the +0x124284 stack.
    std::uint32_t pop_metadata();
    std::uint32_t profile_statistic(std::int32_t index, std::int32_t kind, std::int32_t profile_index);
    // Nonzero when statistic INDEX is set in all eight profiles of KIND.
    std::int32_t statistic_in_all_profiles(std::int32_t index, std::int32_t kind);
    // True when statistic INDEX is set in every profile of both kinds.
    bool statistic_complete(std::int32_t index);
    // True when either player has an available configuration choice.
    bool any_player_configuration_available();
    void update_metadata();
    // Title cheat: marks every spell attempted and every practice entry available.
    void unlock_all();
    // 1 when trophy ID is unlocked (lock 20).
    std::int32_t trophy_unlocked(std::int32_t id);
    void unlock_trophy(std::int32_t id);
    std::int32_t configuration_choice(std::int32_t component, std::int32_t player);

    std::int32_t configuration_choice_forward(std::int32_t component, std::int32_t player);
    std::int32_t continue_statistic(std::int32_t shot);
    std::int32_t used_stone_count(std::int32_t shot);
    void mark_continue_flag(std::int32_t flag);
    std::int32_t continue_flag(std::uint32_t flag);
    void increment_continue_statistic(std::int32_t shot);
    bool configuration_available(std::int32_t player, std::int32_t choice);
    void set_configuration_choice(std::int32_t component, std::int32_t player, std::int32_t choice);
    void set_used_stones(std::uint32_t choice, std::uint32_t count);
    void register_used_stone(std::uint32_t choice);

    void load(void* argument);
    void save(void* argument);
    std::int32_t write(const char* filename, ProgressSnapshot* snapshot);
    std::int32_t parse(ProgressSnapshot* snapshot);
};

extern ProgressSaveManager* progress_save_manager_5c6108;

// The member-task specialization belongs to the Worker TU and its own profile.
extern template void Worker::start<ProgressSaveManager,
    void (ProgressSaveManager::*)(void*), void*>(
    ProgressSaveManager*, void (ProgressSaveManager::*)(void*), void*&);

#if defined(_M_IX86)
static_assert(offsetof(ProgressSaveManager, backup)==0x92140);
static_assert(offsetof(ProgressSaveManager, field_124280)==0x124280);
static_assert(offsetof(ProgressSaveManager, field_124284)==0x124284);
static_assert(offsetof(ProgressSaveManager, worker)==0x1242c4);
static_assert(sizeof(ProgressSaveManager)==0x1242d8);
static_assert(sizeof(void (ProgressSaveManager::*)(void*))==4);
static_assert(sizeof(Worker::MemberTask<ProgressSaveManager,
    void (ProgressSaveManager::*)(void*), void*>)==12);
#endif

} // namespace th20

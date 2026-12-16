#pragma once

#include <cstddef>
#include <cstdint>

namespace th20 {

struct StageSpellBackground {
    std::int32_t file, script, keep_stage_background;
};
struct StageAnimationReference {
    enum Word { File, Script };
    std::int32_t words[2];
};
struct StageScriptSet {
    StageSpellBackground spell[2];
    StageAnimationReference optional, boss_name, dialogue_portrait;
};

// CardInf and Front independently index 0x34-byte groups. The profile marker
// follows the 0x30-byte script set in each group.
struct StageAnimationGroup {
    StageScriptSet scripts;
    std::int32_t profile_marker;
};
struct StageDefinition {
    std::int32_t stage;
    const char* background_file;
    const char* ecl_file;
    const char* music_paths[2];
    const char* message_files[16];
    const char* logo_file;
    std::int32_t voice_ids[2];
    std::int32_t unread_word;
    StageAnimationGroup animation_groups[4];
};

extern StageDefinition stage_definitions[8];
extern StageDefinition* current_stage_definition;

static_assert(sizeof(StageSpellBackground) == 12);
static_assert(sizeof(StageAnimationReference) == 8);
static_assert(sizeof(StageScriptSet) == 48);
static_assert(sizeof(StageAnimationGroup) == 0x34);
static_assert(offsetof(StageAnimationGroup, profile_marker) == 0x30);
static_assert(offsetof(StageScriptSet, optional) == 0x18);
static_assert(offsetof(StageScriptSet, boss_name) == 0x20);
static_assert(offsetof(StageScriptSet, dialogue_portrait) == 0x28);
#if defined(_M_IX86)
static_assert(sizeof(StageDefinition) == 0x134);
static_assert(offsetof(StageDefinition, message_files) == 0x14);
static_assert(offsetof(StageDefinition, logo_file) == 0x54);
static_assert(offsetof(StageDefinition, voice_ids) == 0x58);
static_assert(offsetof(StageDefinition, unread_word) == 0x60);
static_assert(offsetof(StageDefinition, animation_groups) == 0x64);
#endif

} // namespace th20

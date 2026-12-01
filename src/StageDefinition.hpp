#pragma once

#include <cstddef>
#include <cstdint>

namespace th20 {

struct StageSpellBackground {
    std::int32_t file, script, flag9;
};
struct StageAnimationReference {
    std::int32_t file, script;
};
struct StageScriptSet {
    StageSpellBackground spell[2];
    StageAnimationReference optional, animation_20, animation_28;
};

// Marker words remain separate from the observed script sets. Their original
// association with the preceding or following set is not established.
struct StageDefinition {
    std::int32_t stage;
    const char* background_file;
    const char* ecl_file;
    const char* music_paths[2];
    const char* message_files[16];
    const char* logo_file;
    std::int32_t voice_ids[2];
    std::int32_t field_60;
    StageScriptSet scripts_64;
    std::int32_t field_94;
    StageScriptSet scripts_98;
    std::int32_t field_c8;
    StageScriptSet scripts_cc;
    std::int32_t field_fc;
    StageScriptSet scripts_100;
    std::int32_t field_130;
};

extern StageDefinition stage_definitions[8];
extern StageDefinition* current_stage_definition;

static_assert(sizeof(StageSpellBackground) == 12);
static_assert(sizeof(StageAnimationReference) == 8);
static_assert(sizeof(StageScriptSet) == 48);
static_assert(offsetof(StageScriptSet, optional) == 0x18);
static_assert(offsetof(StageScriptSet, animation_20) == 0x20);
static_assert(offsetof(StageScriptSet, animation_28) == 0x28);
#if defined(_M_IX86)
static_assert(sizeof(StageDefinition) == 0x134);
static_assert(offsetof(StageDefinition, message_files) == 0x14);
static_assert(offsetof(StageDefinition, logo_file) == 0x54);
static_assert(offsetof(StageDefinition, voice_ids) == 0x58);
static_assert(offsetof(StageDefinition, field_60) == 0x60);
static_assert(offsetof(StageDefinition, scripts_64) == 0x64);
static_assert(offsetof(StageDefinition, field_94) == 0x94);
static_assert(offsetof(StageDefinition, scripts_98) == 0x98);
static_assert(offsetof(StageDefinition, field_c8) == 0xc8);
static_assert(offsetof(StageDefinition, scripts_cc) == 0xcc);
static_assert(offsetof(StageDefinition, field_fc) == 0xfc);
static_assert(offsetof(StageDefinition, scripts_100) == 0x100);
static_assert(offsetof(StageDefinition, field_130) == 0x130);
#endif

} // namespace th20

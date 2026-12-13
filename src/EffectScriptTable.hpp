#pragma once
#include "EffectParameters.hpp"
#include <array>

namespace th20 {
using EffectInitCallback = std::int32_t (__cdecl *)(Animation*, const EffectParameters*, std::int32_t);

struct EffectScriptSetup {
    std::int16_t file_index;
    std::int16_t script_index;
    EffectInitCallback callback;
};

struct EffectScriptSpec {
    // The six leading words are zero in every native record.
    std::array<std::uint32_t, 6> reserved;
    EffectScriptSetup setup;
};
#if defined(_M_IX86)
static_assert(sizeof(EffectScriptSpec) == 0x20);
static_assert(offsetof(EffectScriptSpec, setup) == 0x18);
#endif
extern EffectScriptSpec native_effect_scripts[16];
}

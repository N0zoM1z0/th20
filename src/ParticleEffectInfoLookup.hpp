#pragma once
#include <cstdint>

class EffectInf;
namespace th20 {
// Returns the effect owner for a Session context index.
EffectInf* __cdecl particle_effect_info_for_session(std::int32_t index);
}

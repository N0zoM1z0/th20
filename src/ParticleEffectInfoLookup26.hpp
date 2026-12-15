#pragma once
#include <cstdint>

class EffectInf;
namespace th20 {
// Borrowed effect owner for a native Session context index.
EffectInf* __cdecl particle_effect_info_for_session(std::int32_t index);
}

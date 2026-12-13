#pragma once
#include <cstdint>

class EffectInf;
namespace th20 {
using EffectInfo = ::EffectInf;
// Borrowed effect owner for a native Session context index.
EffectInfo* __cdecl particle_effect_info_for_session_437520(std::int32_t index);
}

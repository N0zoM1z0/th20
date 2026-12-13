#pragma once

#if defined(_MSC_VER)
#define TH20_FASTCALL __fastcall
#else
#define TH20_FASTCALL
#endif

namespace th20 {

struct AnimationHandle;

} // namespace th20

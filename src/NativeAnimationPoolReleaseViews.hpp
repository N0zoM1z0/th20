#pragma once
// Zero-extra-storage original SprtInf/Pool views for native 308B pool
// retirement and its 82B geometry /90B membership/23B array-index helpers.
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include <array>
#include <cstdint>
namespace th20 {
static_assert(sizeof(SprtInf)==sizeof(SprtInf));
#if defined(_M_IX86)
static_assert(sizeof(PooledAnimation)==0x600);
#endif
}

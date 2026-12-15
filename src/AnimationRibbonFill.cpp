// std::fill_n instantiations for color and float arrays. The count is
// uint32_t, so the loop conditions are unsigned comparisons.
#include "EffectParameters.hpp"
#include <algorithm>
#include <cstdint>

template th20::PackedColor* std::fill_n<th20::PackedColor*, std::uint32_t, th20::PackedColor>(
    th20::PackedColor*, std::uint32_t, const th20::PackedColor&);
template float* std::fill_n<float*, std::uint32_t, float>(
    float*, std::uint32_t, const float&);

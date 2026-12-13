#pragma once

#include "Vector3.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {

// Native four-byte BGRA word. The channel view exposes the actual byte
// order used by the glyph compositor without changing the packed ABI.
struct PackedColorChannels {
    std::uint8_t blue, green, red, alpha;
};
static_assert(sizeof(PackedColorChannels) == 4);
static_assert(offsetof(PackedColorChannels, alpha) == 3);

struct PackedColor {
    union {
        std::uint32_t value;
        PackedColorChannels channels;
    };
    PackedColor() noexcept;
    explicit PackedColor(std::uint32_t value) noexcept;
    std::uint32_t operator=(std::uint32_t input);
    // Native 16B word read; folds with the other four-byte value getters.
    std::uint32_t get() const;
    // Average only the color channels; alpha is a separate operation.
    void average_rgb(const PackedColor& other);
};

struct SelectionPulse {
    std::uint8_t enabled;
    float radius;
    SelectionPulse() noexcept;
};

// Named neutral scalar lanes are interpreted differently by individual effects.
struct EffectParameters {
    Vector3 vector_00, vector_0c;
    float scalar_18 = 0, scalar_1c = 0;
    PackedColor color{0};
    float scalar_24 = 0;
    std::uint8_t enabled = 1;
    Vector3 vector_2c;
};

class Animation;
struct EffectRequest {
    std::int32_t type = -1;
    const EffectParameters* original_parameters = nullptr;
    // Native EffectRequest+8 is an optional existing Animation* passed to
    // the actual spawn frame; the +0xc word is the independent delay timer.
    Animation* animation = nullptr;
    std::int32_t delay = 0;
    EffectParameters parameters;
};

static_assert(sizeof(PackedColor) == 4);
static_assert(offsetof(PackedColor, value) == 0);
static_assert(offsetof(PackedColor, channels) == 0);
static_assert(sizeof(SelectionPulse) == 8);
static_assert(offsetof(SelectionPulse, radius) == 4);
static_assert(sizeof(EffectParameters) == 56);
static_assert(offsetof(EffectParameters, color) == 32);
static_assert(offsetof(EffectParameters, enabled) == 40);
static_assert(offsetof(EffectParameters, vector_2c) == 44);
static_assert(sizeof(void*) != 4 || sizeof(EffectRequest) == 72);
static_assert(sizeof(void*) != 4 || offsetof(EffectRequest, parameters) == 16);

} // namespace th20

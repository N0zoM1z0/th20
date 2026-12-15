#pragma once

#include "Vector3.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {

// Vertex with position, diffuse color and one texture coordinate
// (FVF 0x142, stride 24).
struct SpriteWorldTexturedVertex {
    FVector position;
    std::uint32_t color;
    float u, v;
};
static_assert(sizeof(SpriteWorldTexturedVertex) == 24);
static_assert(offsetof(SpriteWorldTexturedVertex, color) == 12);
static_assert(offsetof(SpriteWorldTexturedVertex, u) == 16);

struct SpriteCorner {
    FVector position;
    float u, v;
    SpriteCorner();
};

struct SpriteColoredVertex {
    FVector position;
    float reciprocal_w;
    std::uint32_t color;
    SpriteColoredVertex();
};

struct sprtVERTEXC {
    FVector position;
    float reciprocal_w;
    union {
        std::uint32_t color;
        struct { std::uint8_t blue, green, red, alpha; } channels;
    };
    float u, v;
    sprtVERTEXC();
};

static_assert(sizeof(SpriteCorner) == 20);
static_assert(offsetof(SpriteCorner, u) == 12);
static_assert(sizeof(SpriteColoredVertex) == 20);
static_assert(offsetof(SpriteColoredVertex, color) == 16);
static_assert(sizeof(sprtVERTEXC) == 28);
static_assert(offsetof(sprtVERTEXC, u) == 20);

} // namespace th20

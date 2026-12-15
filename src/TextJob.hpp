#pragma once

#include "Animation.hpp"
#include "Rectangle.hpp"
#include <atomic>
#include <memory_resource>
#include <string>

namespace th20 {

// Native JapaneseStrInf owner. The list link belongs to the job itself;
// cached copies observe the original job's completion byte.
class JapaneseStrInf {
public:
    IntrusiveLink<JapaneseStrInf> link;
    SprtInf animation;
    std::pmr::string text;
    FVector position;
    std::int32_t frames = 0;
    std::int32_t layer = 0;
    std::int32_t unread_word = 0;
    std::int32_t font = 0;
    std::int32_t spacing = 0;
    struct Extent { std::int32_t x, y; } measured{};
    IntRectangle atlas;
    std::uint32_t color = 0;
    std::uint32_t text_color = 0;
    std::uint32_t shadow_color = 0;
    float scale_x = 0.0f;
    float scale_y = 0.0f;
    std::uint32_t align_x = 1;
    std::uint32_t align_y = 1;
    std::uint32_t second_unread_word = 0;
    Angle rotation;
    std::uint32_t shadow = 0;
    std::int32_t requested_frames = 0;
    bool ready = false;
    bool* shared_ready = nullptr;
    std::atomic<bool> cancelled{false};

    JapaneseStrInf() noexcept;
    ~JapaneseStrInf() noexcept;
};

JapaneseStrInf::Extent measure_glyph_text(const char* encoded, std::int32_t font);

#if defined(_M_IX86)
static_assert(sizeof(JapaneseStrInf::Extent) == 8);
static_assert(sizeof(JapaneseStrInf) == 0x684);
static_assert(offsetof(JapaneseStrInf, animation) == 0x14);
static_assert(offsetof(JapaneseStrInf, text) == 0x5f8);
static_assert(offsetof(JapaneseStrInf, position) == 0x614);
static_assert(offsetof(JapaneseStrInf, atlas) == 0x63c);
static_assert(offsetof(JapaneseStrInf, ready) == 0x678);
static_assert(offsetof(JapaneseStrInf, shared_ready) == 0x67c);
static_assert(offsetof(JapaneseStrInf, cancelled) == 0x680);
#endif
} // namespace th20

#pragma once

#include "Animation.hpp"
#include "Rectangle.hpp"
#include <atomic>
#include <memory_resource>
#include <string>

namespace th20 {

// Native JapaneseStrInf owner. The list link belongs to the job itself;
// cached copies observe the original job's completion byte.
class TextJob {
public:
    IntrusiveLink<TextJob> link;
    Animation animation;
    std::pmr::string text;
    Vector3 position;
    std::int32_t frames = 0;
    std::int32_t layer = 0;
    std::int32_t field_628 = 0;
    std::int32_t font = 0;
    std::int32_t spacing = 0;
    struct Extent { std::int32_t x, y; } measured{};
    IntRectangle atlas;
    std::uint32_t color = 0;
    std::uint32_t field_650 = 0;
    std::uint32_t shadow_color = 0;
    float scale_x = 0.0f;
    float scale_y = 0.0f;
    std::uint32_t align_x = 1;
    std::uint32_t align_y = 1;
    std::uint32_t field_668 = 0;
    Angle rotation;
    std::uint32_t shadow = 0;
    std::int32_t requested_frames = 0;
    bool ready = false;
    bool* shared_ready = nullptr;
    std::atomic<bool> cancelled{false};

    TextJob() noexcept;
    ~TextJob() noexcept;
};

TextJob::Extent measure_glyph_text_4156e0(const char* encoded, std::int32_t font);

#if defined(_M_IX86)
static_assert(sizeof(TextJob::Extent) == 8);
static_assert(sizeof(TextJob) == 0x684);
static_assert(offsetof(TextJob, animation) == 0x14);
static_assert(offsetof(TextJob, text) == 0x5f8);
static_assert(offsetof(TextJob, position) == 0x614);
static_assert(offsetof(TextJob, atlas) == 0x63c);
static_assert(offsetof(TextJob, ready) == 0x678);
static_assert(offsetof(TextJob, shared_ready) == 0x67c);
static_assert(offsetof(TextJob, cancelled) == 0x680);
#endif
} // namespace th20

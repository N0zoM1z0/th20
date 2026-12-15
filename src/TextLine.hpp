#pragma once

#include "Vector3.hpp"
#include "Angle.hpp"
#include "Animation.hpp"
#include "AnimationHandle.hpp"
#include "Rectangle.hpp"
#include "TaskInfo.hpp"
#include "Worker.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <list>
#include <string_view>
#include <type_traits>

namespace th20 {

// REF-022: native ASCII queue records have a 0x140-byte stride.
struct TextLine {
    char text[256];
    FVector position;
    std::uint32_t color;
    std::uint32_t blend;
    float scale_x;
    float scale_y;
    float rotation;
    std::uint32_t unread_word;
    std::uint32_t unread_queue_word;
    std::int32_t font;
    std::uint32_t shadow;
    std::int32_t layer;
    std::int32_t frames;
    std::uint32_t align_x;
    std::uint32_t align_y;

    TextLine() noexcept;
};

static_assert(sizeof(TextLine) == 0x140);
static_assert(offsetof(TextLine, position) == 0x100);
static_assert(offsetof(TextLine, color) == 0x10C);
static_assert(offsetof(TextLine, blend) == 0x110);
static_assert(offsetof(TextLine, scale_x) == 0x114);
static_assert(offsetof(TextLine, scale_y) == 0x118);
static_assert(offsetof(TextLine, rotation) == 0x11C);
static_assert(offsetof(TextLine, unread_word) == 0x120);
static_assert(offsetof(TextLine, unread_queue_word) == 0x124);
static_assert(offsetof(TextLine, font) == 0x128);
static_assert(offsetof(TextLine, shadow) == 0x12C);
static_assert(offsetof(TextLine, layer) == 0x130);
static_assert(offsetof(TextLine, frames) == 0x134);
static_assert(offsetof(TextLine, align_x) == 0x138);
static_assert(offsetof(TextLine, align_y) == 0x13C);
static_assert(std::is_trivially_copyable_v<TextLine>);

class SprtGroupInf;
class JapaneseStrInf;

// The text queue and resource receiver at process slot 0x005c0698.
// The three Animations are separate members in the native constructor.
class AsciiInf : public TaskInf {
public:
    SprtInf glyph_sprite;
    SprtInf unused_script_sprite;
    SprtInf unused_sprite;
    std::array<TextLine, 320> lines;
    std::int32_t line_count;
    union { std::uint32_t color; AnimationColorChannels color_channels; };
    union { std::uint32_t shadow_color; AnimationColorChannels shadow_channels; };
    std::uint32_t text_color;
    float scale_x;
    float scale_y;
    std::uint32_t field_1a1d4;
    std::uint32_t unread_style_word;
    std::uint32_t shadow;
    std::int32_t font;
    std::int32_t japanese_font;
    std::uint32_t field_1a1e8;
    std::int32_t layer;
    std::int32_t frames;
    std::uint32_t align_x;
    std::uint32_t align_y;
    std::uint32_t blend;
    IntPoint texture_size;
    Angle rotation;
    IntrusiveList<JapaneseStrInf> jobs;
    Worker worker;
    std::list<std::function<void()>> pending_tasks;
    std::int32_t font_width;
    std::int32_t field_1a240;
    SprtGroupInf* animation_file;
    SprtID animation_handle;
    SprtID loading_handle;
    funcChainInf* transition_draw_node;
    funcChainInf* layer2_draw_node;
    funcChainInf* layer3_draw_node;
    funcChainInf* layer4_draw_node;
    char text_buffer[256];

    AsciiInf() noexcept;
    ~AsciiInf() override;
    void enable() override;
    std::int32_t initialize();
    std::int32_t update_text_queue();
    void compact_text_queue();
    void frame_hook();
    void clear_text_queue();
    std::int32_t draw_transition_layer();
    std::int32_t draw_text_layer(std::int32_t layer);
    std::int32_t draw_text_jobs(std::int32_t layer);
    void prepare_text_job(const FVector& position, JapaneseStrInf* job);
    IntPoint reserve_text_atlas(std::int32_t width, std::int32_t height);
    void draw_text_line(TextLine* line);
    void create_transition_animation(float width, float height);
    void clear_loading_animation();
    SprtGroupInf* current_animation_file();
    SprtGroupInf* text_animation_file();
    void set_font(std::int32_t value);
    void set_layer(std::int32_t value);
    void set_alpha(std::uint8_t value);
    void set_color(std::uint32_t value);
    void set_alignment(std::uint32_t x, std::uint32_t y);
    void set_scale(float x, float y);
    void set_shadow_color(std::uint32_t value);
    void set_shadow_alpha(std::uint8_t value);
    void set_shadow(std::uint32_t value);
    void set_japanese_font(std::int32_t value);
    void set_text_color(std::uint32_t value);
    void set_unread_style_word(std::uint32_t value);
    void set_font_width(std::int32_t value);
    void set_frames(std::int32_t value);
    void set_blend(std::uint32_t value);
    void set_rotation(float value);
    // Restores the default color, scale, font, alignment and blend.
    void reset_style();
    char* next_text_buffer();
    void enqueue_text(const FVector& position);
    void enqueue_shadow(const FVector& position, std::int32_t shadow_font);
    void render_character(const FVector& position, std::uint8_t value);
    void render_score(const FVector& position, std::int64_t score, std::int32_t continues);
    // The native charconv path preserves a signed decimal value.
    void render_number(const FVector& position, std::int32_t value);
    void render_number(const FVector& position, float value, std::string_view suffix, int precision);
    void render_number(const FVector& position, std::int32_t value, std::string_view suffix);
    void render_number(const FVector& position, std::string_view prefix, std::int32_t value);
    void render_number(const FVector& position, std::string_view prefix, std::int32_t value, std::string_view suffix);
    void render_number(const FVector& position, std::int32_t value,
                       std::int32_t width, char pad);
    void render_text(const FVector& position, std::string_view text);
    void __cdecl render_format(const FVector& position, const char* format, ...);
    // Formats Shift-JIS text and draws it through a cached JapaneseStrInf (0x0046C210).
    void __cdecl JPrintf(const FVector& position, std::string_view format, ...);
    void enqueue_task(std::function<void()> task);
};

extern AsciiInf* current_ascii;
// This is the shared resource slot, separate from AsciiInf::animation_file.

#if defined(_M_IX86)
static_assert(sizeof(AsciiInf) == 0x1A360);
static_assert(offsetof(AsciiInf, glyph_sprite) == 0x10);
static_assert(offsetof(AsciiInf, unused_script_sprite) == 0x5F4);
static_assert(offsetof(AsciiInf, unused_sprite) == 0xBD8);
static_assert(offsetof(AsciiInf, lines) == 0x11BC);
static_assert(offsetof(AsciiInf, line_count) == 0x1A1BC);
static_assert(offsetof(AsciiInf, scale_x) == 0x1A1CC);
static_assert(offsetof(AsciiInf, texture_size) == 0x1A200);
static_assert(offsetof(AsciiInf, rotation) == 0x1A208);
static_assert(offsetof(AsciiInf, blend) == 0x1A1FC);
static_assert(offsetof(AsciiInf, font_width) == 0x1A23C);
static_assert(offsetof(AsciiInf, jobs) == 0x1A20C);
static_assert(offsetof(AsciiInf, worker) == 0x1A224);
static_assert(offsetof(AsciiInf, pending_tasks) == 0x1A234);
static_assert(offsetof(AsciiInf, animation_file) == 0x1A244);
static_assert(offsetof(AsciiInf, text_buffer) == 0x1A260);
#endif

} // namespace th20

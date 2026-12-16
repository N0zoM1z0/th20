#include "AnimationProtocol.hpp"
#include "SystemProtocol.hpp"
#include "TextLine.hpp"
#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"
#include "GlyphTaskQueue.hpp"
#include <ranges>
#include <cstring>

using TextLineIterator = std::array<th20::TextLine, 320>::iterator;
using CountedTextLineIterator = std::counted_iterator<TextLineIterator>;
template __declspec(noinline) TextLineIterator&& std::move<TextLineIterator&>(TextLineIterator&) noexcept;
template __declspec(noinline) CountedTextLineIterator&& std::move<CountedTextLineIterator&>(CountedTextLineIterator&) noexcept;
template __declspec(noinline) std::default_sentinel_t&& std::move<std::default_sentinel_t&>(std::default_sentinel_t&) noexcept;

namespace th20 {
void glyph_task_pump();

void AsciiInf::compact_text_queue() {
    std::int32_t retained = 0;
    std::int32_t index = -1;
    for (auto& line : std::ranges::subrange{
             std::counted_iterator{std::ranges::begin(lines),
                 line_count > static_cast<int>(lines.size()) ? static_cast<int>(lines.size()) : line_count},
             std::default_sentinel}) {
        ++index;
        --line.frames;
        if (line.frames >= 0) {
            if (retained != index) {
                auto& destination = lines;
                std::memcpy(&destination[retained], &line, sizeof(TextLine));
            }
            ++retained;
        }
    }
    line_count = retained;
}

void AsciiInf::clear_text_queue() {
    line_count = 0;
}

// The original frame calls this folded empty member before draining tasks.
void AsciiInf::frame_hook() {}

std::int32_t AsciiInf::update_text_queue() {
    compact_text_queue();
    frame_hook();
    while (pending_tasks.size()) {
        std::function<void()> task;
        task = pending_tasks.front();
        pending_tasks.erase(pending_tasks.begin());
        task();
    }
    glyph_task_pump();
    ++frame_count;
    return chain_action::continue_chain;
}

std::int32_t AsciiInf::draw_text_layer(std::int32_t selected_layer) {
    for (auto& line : std::ranges::subrange{
             std::counted_iterator{std::ranges::begin(lines),
                 line_count > static_cast<int>(lines.size()) ? static_cast<int>(lines.size()) : line_count},
             std::default_sentinel}) {
        if (line.layer != selected_layer)
            continue;
        draw_text_line(&line);
    }
    draw_text_jobs(selected_layer);
    current_animation_pool->flush_draws();
    process_graphics.set_clip(2);
    return chain_action::continue_chain;
}

std::int32_t AsciiInf::draw_transition_layer() {
    process_graphics.set_clip(0);
    current_animation_pool->flush_draws();
    glyph_sprite.base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::scaled_playfield;
    draw_text_layer(1);
    glyph_sprite.base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::window;
    current_animation_pool->flush_draws();
    process_graphics.set_clip(2);
    return chain_action::continue_chain;
}

std::int32_t ascii_update_callback(void* ascii) {
    return static_cast<AsciiInf*>(ascii)->update_text_queue();
}

std::int32_t ascii_draw_main_callback(void* ascii) {
    return static_cast<AsciiInf*>(ascii)->draw_text_layer(0);
}

std::int32_t ascii_draw_transition_callback(void* ascii) {
    return static_cast<AsciiInf*>(ascii)->draw_transition_layer();
}

std::int32_t ascii_draw_layer2_callback(void* ascii) {
    process_graphics.select_screen_viewport(2, 0);
    std::int32_t result = static_cast<AsciiInf*>(ascii)->draw_text_layer(2);
    process_graphics.set_clip(2);
    return result;
}

std::int32_t ascii_draw_layer3_callback(void* ascii) {
    process_graphics.set_clip(2);
    return static_cast<AsciiInf*>(ascii)->draw_text_layer(3);
}

std::int32_t ascii_draw_layer4_callback(void* ascii) {
    process_graphics.set_clip(2);
    return static_cast<AsciiInf*>(ascii)->draw_text_layer(4);
}

} // namespace th20

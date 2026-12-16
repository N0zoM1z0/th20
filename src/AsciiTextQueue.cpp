#include "TextProtocol.hpp"
#include "TextLine.hpp"
#include "WindowState.hpp"
#include <cstring>

namespace th20 {

void AsciiInf::enqueue_text(const FVector& position) {
    if (line_count >= 320) return;
    switch (font) {
    case ascii_font::hud_digits: enqueue_shadow(position, 11); break;
    case ascii_font::proportional_medium: enqueue_shadow(position, 8); break;
    case ascii_font::heading: enqueue_shadow(position, 9); break;
    case ascii_font::announcement: enqueue_shadow(position, 13); break;
    }
    TextLine& line = lines[line_count];
    ++line_count;
    line.position = position;
    line.position *= window_state.scale;
    line.layer = layer;
    line.color = color;
    line.scale_x = scale_x;
    line.scale_y = scale_y;
    line.unread_queue_word = line_queue_word;
    line.font = font;
    line.shadow = shadow;
    line.frames = frames;
    line.blend = blend;
    line.align_x = align_x;
    line.align_y = align_y;
    line.rotation = rotation;
}
void AsciiInf::enqueue_shadow(const FVector& position, std::int32_t shadow_font) {
    if (line_count + 1 >= 320) return;
    char* next_text = lines[line_count + 1].text;
    char* current_text = lines[line_count].text;
    strcpy_s(next_text, 256, current_text);
    const std::uint32_t saved_color = color;
    const std::int32_t saved_font = font;
    color = shadow_color;
    font = shadow_font;
    enqueue_text(position);
    color = saved_color;
    font = saved_font;
}
void AsciiInf::render_character(const FVector& position, std::uint8_t value) {
    char* buffer = next_text_buffer();
    buffer[0] = value;
    buffer[1] = '\0';
    enqueue_text(position);
}
} // namespace th20

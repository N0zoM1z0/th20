#include "TextLine.hpp"
#include <cstring>

namespace th20 {
extern float native_texture_scale_5b8818;

void AsciiInf::enqueue_text(const Vector3& position) {
    if (line_count >= 320) return;
    switch (font) {
    case 10: enqueue_shadow(position, 11); break;
    case 6: enqueue_shadow(position, 8); break;
    case 7: enqueue_shadow(position, 9); break;
    case 12: enqueue_shadow(position, 13); break;
    }
    TextLine& line = lines[line_count];
    ++line_count;
    line.position = position;
    line.position *= native_texture_scale_5b8818;
    line.layer = layer;
    line.color = color;
    line.scale_x = scale_x;
    line.scale_y = scale_y;
    line.field_124 = field_1a1d4;
    line.font = font;
    line.shadow = shadow;
    line.frames = frames;
    line.blend = blend;
    line.align_x = align_x;
    line.align_y = align_y;
    line.rotation = rotation;
}
void AsciiInf::enqueue_shadow(const Vector3& position, std::int32_t shadow_font) {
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
void AsciiInf::render_character(const Vector3& position, std::uint8_t value) {
    char* buffer = next_text_buffer();
    buffer[0] = value;
    buffer[1] = '\0';
    enqueue_text(position);
}
} // namespace th20

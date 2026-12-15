#include "TextLine.hpp"
#include "Graphics.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {

TextLine::TextLine() noexcept
    : text{}, position(), color(0), blend(0), scale_x(0.0f), scale_y(0.0f),
      rotation(0.0f), unread_word(0), unread_queue_word(0), font(0), shadow(0), layer(0),
      frames(0), align_x(1), align_y(1) {}

AsciiInf* current_ascii;

AsciiInf::AsciiInf() noexcept
    : line_count(0), color(0xFFFFFFFFu), shadow_color(0xFF000000u),
      text_color(0xFFFFFFFFu), scale_x(1.0f), scale_y(1.0f),
      field_1a1d4(0), unread_style_word(0), shadow(0), font(0), japanese_font(2),
      field_1a1e8(0), layer(0), frames(0), align_x(1), align_y(1), blend(0),
      rotation(0.0f), font_width(9), field_1a240(0), animation_file(nullptr),
      transition_draw_node(nullptr), layer2_draw_node(nullptr),
      layer3_draw_node(nullptr), layer4_draw_node(nullptr), text_buffer{} {
    ecl_diagnostic_hint("initialize AsciiInf\n");
    current_ascii = this;
    color = 0xFFFFFFFFu;
    shadow_color = 0xFF000000u;
    scale_x = 1.0f;
    scale_y = 1.0f;
    unread_style_word = 0;
}

SprtGroupInf* AsciiInf::text_animation_file() {
    return process_graphics.text_anm;
}

} // namespace th20

#include "FloatConstants.hpp"
#include "TextLine.hpp"
#include "WindowState.hpp"
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include "MotionMath.hpp"
#include "AsciiFontMetrics.hpp"
#include <cstring>

namespace th20 {


void AsciiInf::draw_text_line(TextLine* line) {
    int length = static_cast<int>(std::strlen(line->text));
    FVector offset(0.0f, 0.0f, 0.0f);
    float width, height;
    const unsigned char* ch;
    glyph_sprite.base.flags.visibility_bits.visible = 1;
    glyph_sprite.base.flags.scale_mode = 0;
    glyph_sprite.base.flags.horizontal_anchor = 1;
    glyph_sprite.base.flags.vertical_anchor = 1;
    glyph_sprite.set_base_position(line->position);
    glyph_sprite.set_blend_mode(line->blend);
    glyph_sprite.set_scale(line->scale_x, line->scale_y);
    switch (line->font) {
    default:
    case 0:
        if (line->scale_x != constants::one)
            glyph_sprite.base.flags.render_bits.filter_mode = 1;
        else
            glyph_sprite.base.flags.render_bits.filter_mode = 0;
        width = static_cast<float>(font_width) * line->scale_x;
        height = constants::fourteen * line->scale_y;
        break;
    case 1:
        glyph_sprite.base.flags.render_bits.filter_mode = 0;
        width = constants::six * line->scale_x;
        height = constants::nine * line->scale_y;
        break;
    case 6: case 8:
        if (line->scale_x != constants::one)
            glyph_sprite.base.flags.render_bits.filter_mode = 1;
        else
            glyph_sprite.base.flags.render_bits.filter_mode = 0;
        width = constants::twenty_four / constants::two * line->scale_x;
        height = constants::thirty_two / constants::two * line->scale_y;
        break;
    case 7: case 9:
        if (line->scale_x != constants::one)
            glyph_sprite.base.flags.render_bits.filter_mode = 1;
        else
            glyph_sprite.base.flags.render_bits.filter_mode = 0;
        width = constants::thirty_five / constants::two * line->scale_x;
        height = constants::forty_seven / constants::two * line->scale_y;
        break;
    case 2:
        glyph_sprite.base.flags.render_bits.filter_mode = 0;
        width = constants::seven * line->scale_x;
        height = constants::ten * line->scale_y;
        break;
    case 3:
        glyph_sprite.base.flags.render_bits.filter_mode = 1;
        width = constants::seven * line->scale_x;
        height = constants::ten * line->scale_y;
        break;
    case 4: case 10: case 11:
        glyph_sprite.base.flags.render_bits.filter_mode = 0;
        width = constants::twelve * line->scale_x;
        height = constants::sixteen * line->scale_y;
        break;
    case 5:
        glyph_sprite.base.flags.render_bits.filter_mode = 1;
        width = constants::twelve * line->scale_x;
        height = constants::sixteen * line->scale_y;
        break;
    case 12: case 13:
        if (line->scale_x != constants::one)
            glyph_sprite.base.flags.render_bits.filter_mode = 1;
        else
            glyph_sprite.base.flags.render_bits.filter_mode = 0;
        width = constants::fourteen / constants::two * line->scale_x;
        height = constants::twenty_three / constants::two * line->scale_y;
        break;
    }
    switch (line->align_x) {
    case 0:
        switch (line->font) {
        case 6: case 7: case 8: case 9: {
            int base = line->font == 6 || line->font == 8 ? 0x140 : 0x204;
            float sum = 0.0f;
            ch = reinterpret_cast<unsigned char*>(line->text);
            while (*ch) {
                glyph_sprite.select_sprite(*ch - 0x20 + base);
                sum += glyph_sprite.sprite_data()->width / (constants::three - window_state.scale);
                ++ch;
            }
            offset.x = -sum * line->scale_x / constants::two;
            break;
        }
        case 12: case 13: {
            // The native alignment pass retains this family base even
            // though the lookups below use their own direct sprite indices.
            [[maybe_unused]] int sprite_start = 0x2c8;
            float sum = 0.0f;
            ch = reinterpret_cast<unsigned char*>(line->text);
            while (*ch) {
                if (*ch >= 0x20)
                    glyph_sprite.select_sprite(*ch + 0x2a8);
                else
                    glyph_sprite.select_sprite(0x20 - *ch + 0x329);
                sum += glyph_sprite.sprite_data()->width / (constants::three - window_state.scale);
                ++ch;
            }
            offset.x = -sum * line->scale_x / constants::two;
            break;
        }
        case 2: case 3: {
            float sum = 0.0f;
            ch = reinterpret_cast<unsigned char*>(line->text);
            while (*ch) {
                if (*ch == '.')
                    sum += constants::negative_four * line->scale_x / constants::two * window_state.scale;
                else
                    sum += -width / constants::two * window_state.scale;
                ++ch;
            }
            offset.x = sum;
            break;
        }
        case 4: case 5: case 10: case 11: {
            float sum = 0.0f;
            ch = reinterpret_cast<unsigned char*>(line->text);
            while (*ch) {
                if (*ch == ',')
                    sum += constants::negative_four * line->scale_x / constants::two * window_state.scale;
                else
                    sum += -width / constants::two * window_state.scale;
                ++ch;
            }
            offset.x = sum;
            break;
        }
        default:
            offset.x = -static_cast<float>(length) * width / constants::two * window_state.scale;
            break;
        }
        break;
    case 2:
        switch (line->font) {
        case 6: case 7: case 8: case 9: {
            int base = line->font == 6 || line->font == 8 ? 0x140 : 0x204;
            float sum = 0.0f;
            ch = reinterpret_cast<unsigned char*>(line->text);
            while (*ch) {
                glyph_sprite.select_sprite(*ch - 0x20 + base);
                sum += glyph_sprite.sprite_data()->width / (constants::three - window_state.scale);
                ++ch;
            }
            offset.x = -sum * line->scale_x;
            break;
        }
        case 12: case 13: {
            // The native alignment pass retains this family base even
            // though the lookups below use their own direct sprite indices.
            [[maybe_unused]] int sprite_start = 0x2c8;
            float sum = 0.0f;
            ch = reinterpret_cast<unsigned char*>(line->text);
            while (*ch) {
                if (*ch >= 0x20)
                    glyph_sprite.select_sprite(*ch + 0x2a8);
                else
                    glyph_sprite.select_sprite(0x20 - *ch + 0x329);
                sum += glyph_sprite.sprite_data()->width / (constants::three - window_state.scale);
                ++ch;
            }
            offset.x = -sum * line->scale_x;
            break;
        }
        case 2: case 3: {
            float sum = 0.0f;
            ch = reinterpret_cast<unsigned char*>(line->text);
            while (*ch) {
                if (*ch == '.')
                    sum += constants::negative_four * line->scale_x * window_state.scale;
                else
                    sum += -width * window_state.scale;
                ++ch;
            }
            offset.x = sum;
            break;
        }
        case 4: case 5: case 10: case 11: {
            float sum = 0.0f;
            ch = reinterpret_cast<unsigned char*>(line->text);
            while (*ch) {
                if (*ch == ',')
                    sum += constants::negative_four * line->scale_x * window_state.scale;
                else
                    sum += -width * window_state.scale;
                ++ch;
            }
            offset.x = sum;
            break;
        }
        default:
            offset.x = -static_cast<float>(length) * width * window_state.scale;
            break;
        }
        break;
    }
    switch (line->align_y) {
    case 0: offset.y = -height / constants::two * window_state.scale; break;
    case 2: offset.y = -height * window_state.scale; break;
    }

    FVector start, draw_position, glyph_offset;
    start = offset;
    ch = reinterpret_cast<unsigned char*>(line->text);
    while (*ch) {
        glyph_offset.x = 0.0f;
        glyph_offset.y = 0.0f;
        if (*ch == '\n') {
            offset.x = start.x;
            offset.y += height * line->scale_y * window_state.scale;
        } else if (*ch == ' ') {
            if (line->font == 6 || line->font == 7 || line->font == 8 || line->font == 9)
                goto draw_glyph;
            offset.x += width * window_state.scale;
        } else {
        draw_glyph:
            switch (line->font) {
            case 0: glyph_sprite.select_sprite(*ch - 0x20); break;
            case 1: glyph_sprite.select_sprite(*ch + 0x42); break;
            case 6: glyph_sprite.select_sprite(*ch + 0x120); break;
            case 7: glyph_sprite.select_sprite(*ch + 0x1e4); break;
            case 8: glyph_sprite.select_sprite(*ch + 0x182); break;
            case 9: glyph_sprite.select_sprite(*ch + 0x246); break;
            case 12:
                if (*ch >= 0x20)
                    glyph_sprite.select_sprite(*ch + 0x2a8);
                else
                    glyph_sprite.select_sprite(0x20 - *ch + 0x329);
                break;
            case 13:
                if (*ch >= 0x20)
                    glyph_sprite.select_sprite(*ch + 0x30c);
                else
                    glyph_sprite.select_sprite(0x20 - *ch + 0x38d);
                break;
            case 2: case 3:
                width = constants::seven * line->scale_x;
                if (*ch >= 'a' && *ch <= 'z')
                    glyph_sprite.select_sprite(*ch + 0x74);
                else if (*ch >= 'A' && *ch <= 'Z')
                    glyph_sprite.select_sprite(*ch + 0x94);
                else if (*ch == '/')
                    glyph_sprite.select_sprite(0xce);
                else if (*ch == ':')
                    glyph_sprite.select_sprite(0xcf);
                else if (*ch == '-')
                    glyph_sprite.select_sprite(0xd0);
                else if (*ch == '*')
                    glyph_sprite.select_sprite(0xd1);
                else if (*ch == '%')
                    glyph_sprite.select_sprite(0xd2);
                else if (*ch == '$')
                    glyph_sprite.select_sprite(0x11f);
                else if (*ch == '.') {
                    glyph_sprite.select_sprite(0xd3);
                    width = constants::four * line->scale_x;
                } else if (*ch == '+')
                    glyph_sprite.select_sprite(0xd4);
                else
                    glyph_sprite.select_sprite(*ch + 0x94);
                break;
            case 4: case 5: case 10: case 11: {
                int base = line->font == 10 ? 0x10d : line->font == 11 ? 0xfe : 0xef;
                width = constants::twelve * line->scale_x;
                if (*ch == '/')
                    glyph_sprite.select_sprite(base + 10);
                else if (*ch == '.')
                    glyph_sprite.select_sprite(base + 11);
                else if (*ch == 's')
                    glyph_sprite.select_sprite(base + 12);
                else if (*ch == '*')
                    glyph_sprite.select_sprite(base + 13);
                else if (*ch == ',') {
                    glyph_sprite.select_sprite(base + 14);
                    width = constants::four * line->scale_x;
                    glyph_offset.y = constants::three * window_state.scale;
                } else
                    glyph_sprite.select_sprite(*ch - 0x30 + base);
                break;
            }
            }
            if (line->font == 6 || line->font == 7 || line->font == 8 ||
                line->font == 9 || line->font == 12 || line->font == 13) {
                width = glyph_sprite.sprite_data()->width / (constants::three - window_state.scale) /
                        window_state.scale * line->scale_x;
                glyph_sprite.set_sprite_size(glyph_sprite.sprite_data()->width / constants::two * window_state.scale,
                                             glyph_sprite.sprite_data()->height / constants::two * window_state.scale);
            } else {
                glyph_sprite.set_sprite_size(glyph_sprite.sprite_data()->width, glyph_sprite.sprite_data()->height);
            }
            glyph_offset += offset;
            rotate_xy(draw_position, glyph_offset, line->rotation);
            draw_position += line->position;
            glyph_sprite.set_rotation(line->rotation);
            if (line->shadow) {
                glyph_sprite.set_packed_color(line->color & 0xff000000u);
                glyph_sprite.set_alpha(static_cast<std::uint8_t>((line->color >> 24) / 2));
                glyph_sprite.set_base_position_x(constants::two * window_state.scale + draw_position.x);
                glyph_sprite.set_base_position_y(constants::two * window_state.scale + draw_position.y);
                if (glyph_sprite.scale_x_value() == constants::one)
                    glyph_sprite.base.flags.render_bits.filter_mode = 1;
                else
                    glyph_sprite.base.flags.render_bits.filter_mode = 0;
                if (line->rotation == 0.0f)
                    current_animation_pool->draw_quad_mode0(&glyph_sprite);
                else
                    current_animation_pool->draw_quad_mode1(&glyph_sprite);
            }
            glyph_sprite.set_base_position_x(draw_position.x);
            glyph_sprite.set_base_position_y(draw_position.y);
            glyph_sprite.set_packed_color(line->color);
            if (line->rotation == 0.0f)
                current_animation_pool->draw_quad_mode0(&glyph_sprite);
            else
                current_animation_pool->draw_quad_mode1(&glyph_sprite);
            offset.x += width * window_state.scale;
        }
        ++ch;
    }
}

} // namespace th20

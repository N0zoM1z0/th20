#include "AnimationProtocol.hpp"
#include "TextProtocol.hpp"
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
    glyph_sprite.base.flags.scale_mode = anm_scale_mode::unscaled;
    glyph_sprite.base.flags.horizontal_anchor = anm_horizontal_anchor::left;
    glyph_sprite.base.flags.vertical_anchor = anm_vertical_anchor::top;
    glyph_sprite.set_base_position(line->position);
    glyph_sprite.set_blend_mode(line->blend);
    glyph_sprite.set_scale(line->scale_x, line->scale_y);
    switch (line->font) {
    default:
    case ascii_font::ascii_regular:
        if (line->scale_x != constants::one)
            glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::point;
        else
            glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::linear;
        width = static_cast<float>(font_width) * line->scale_x;
        height = constants::fourteen * line->scale_y;
        break;
    case ascii_font::ascii_small:
        glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::linear;
        width = constants::six * line->scale_x;
        height = constants::nine * line->scale_y;
        break;
    case ascii_font::proportional_medium: case ascii_font::proportional_medium_shadow:
        if (line->scale_x != constants::one)
            glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::point;
        else
            glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::linear;
        width = constants::twenty_four / constants::two * line->scale_x;
        height = constants::thirty_two / constants::two * line->scale_y;
        break;
    case ascii_font::heading: case ascii_font::heading_shadow:
        if (line->scale_x != constants::one)
            glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::point;
        else
            glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::linear;
        width = constants::thirty_five / constants::two * line->scale_x;
        height = constants::forty_seven / constants::two * line->scale_y;
        break;
    case ascii_font::letters_small:
        glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::linear;
        width = constants::seven * line->scale_x;
        height = constants::ten * line->scale_y;
        break;
    case ascii_font::letters_small_point_sampled:
        glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::point;
        width = constants::seven * line->scale_x;
        height = constants::ten * line->scale_y;
        break;
    case ascii_font::digits: case ascii_font::hud_digits: case ascii_font::hud_digits_shadow:
        glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::linear;
        width = constants::twelve * line->scale_x;
        height = constants::sixteen * line->scale_y;
        break;
    case ascii_font::digits_point_sampled:
        glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::point;
        width = constants::twelve * line->scale_x;
        height = constants::sixteen * line->scale_y;
        break;
    case ascii_font::announcement: case ascii_font::announcement_shadow:
        if (line->scale_x != constants::one)
            glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::point;
        else
            glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::linear;
        width = constants::fourteen / constants::two * line->scale_x;
        height = constants::twenty_three / constants::two * line->scale_y;
        break;
    }
    switch (line->align_x) {
    case text_align_x::center:
        switch (line->font) {
        case ascii_font::proportional_medium: case ascii_font::heading: case ascii_font::proportional_medium_shadow: case ascii_font::heading_shadow: {
            int base = line->font == ascii_font::proportional_medium || line->font == ascii_font::proportional_medium_shadow ? 0x140 : 0x204;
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
        case ascii_font::announcement: case ascii_font::announcement_shadow: {
            // The family base is stored though the lookups below use
            // direct sprite indices.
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
        case ascii_font::letters_small: case ascii_font::letters_small_point_sampled: {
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
        case ascii_font::digits: case ascii_font::digits_point_sampled: case ascii_font::hud_digits: case ascii_font::hud_digits_shadow: {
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
    case text_align_x::right:
        switch (line->font) {
        case ascii_font::proportional_medium: case ascii_font::heading: case ascii_font::proportional_medium_shadow: case ascii_font::heading_shadow: {
            int base = line->font == ascii_font::proportional_medium || line->font == ascii_font::proportional_medium_shadow ? 0x140 : 0x204;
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
        case ascii_font::announcement: case ascii_font::announcement_shadow: {
            // The family base is stored though the lookups below use
            // direct sprite indices.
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
        case ascii_font::letters_small: case ascii_font::letters_small_point_sampled: {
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
        case ascii_font::digits: case ascii_font::digits_point_sampled: case ascii_font::hud_digits: case ascii_font::hud_digits_shadow: {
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
    case text_align_y::middle: offset.y = -height / constants::two * window_state.scale; break;
    case text_align_y::bottom: offset.y = -height * window_state.scale; break;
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
            if (line->font == ascii_font::proportional_medium || line->font == ascii_font::heading || line->font == ascii_font::proportional_medium_shadow || line->font == ascii_font::heading_shadow)
                goto draw_glyph;
            offset.x += width * window_state.scale;
        } else {
        draw_glyph:
            switch (line->font) {
            case ascii_font::ascii_regular: glyph_sprite.select_sprite(*ch - 0x20); break;
            case ascii_font::ascii_small: glyph_sprite.select_sprite(*ch + 0x42); break;
            case ascii_font::proportional_medium: glyph_sprite.select_sprite(*ch + 0x120); break;
            case ascii_font::heading: glyph_sprite.select_sprite(*ch + 0x1e4); break;
            case ascii_font::proportional_medium_shadow: glyph_sprite.select_sprite(*ch + 0x182); break;
            case ascii_font::heading_shadow: glyph_sprite.select_sprite(*ch + 0x246); break;
            case ascii_font::announcement:
                if (*ch >= 0x20)
                    glyph_sprite.select_sprite(*ch + 0x2a8);
                else
                    glyph_sprite.select_sprite(0x20 - *ch + 0x329);
                break;
            case ascii_font::announcement_shadow:
                if (*ch >= 0x20)
                    glyph_sprite.select_sprite(*ch + 0x30c);
                else
                    glyph_sprite.select_sprite(0x20 - *ch + 0x38d);
                break;
            case ascii_font::letters_small: case ascii_font::letters_small_point_sampled:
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
            case ascii_font::digits: case ascii_font::digits_point_sampled: case ascii_font::hud_digits: case ascii_font::hud_digits_shadow: {
                int base = line->font == ascii_font::hud_digits ? 0x10d : line->font == ascii_font::hud_digits_shadow ? 0xfe : 0xef;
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
            if (line->font == ascii_font::proportional_medium || line->font == ascii_font::heading || line->font == ascii_font::proportional_medium_shadow ||
                line->font == ascii_font::heading_shadow || line->font == ascii_font::announcement || line->font == ascii_font::announcement_shadow) {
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
                    glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::point;
                else
                    glyph_sprite.base.flags.render_bits.filter_mode = anm_filter_mode::linear;
                if (line->rotation == 0.0f)
                    current_animation_pool->draw_snapped_quad(&glyph_sprite);
                else
                    current_animation_pool->draw_rotated_quad(&glyph_sprite);
            }
            glyph_sprite.set_base_position_x(draw_position.x);
            glyph_sprite.set_base_position_y(draw_position.y);
            glyph_sprite.set_packed_color(line->color);
            if (line->rotation == 0.0f)
                current_animation_pool->draw_snapped_quad(&glyph_sprite);
            else
                current_animation_pool->draw_rotated_quad(&glyph_sprite);
            offset.x += width * window_state.scale;
        }
        ++ch;
    }
}

} // namespace th20

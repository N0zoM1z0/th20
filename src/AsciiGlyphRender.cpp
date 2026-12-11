#include "TextLine.hpp"
#include "AnimationFile.hpp"
#include "AnimationDrawModeOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "MotionMath.hpp"
#include "AsciiFontMetrics.hpp"
#include <cstring>

namespace th20 {

extern float native_texture_scale_5b8818;

void AsciiInf::draw_text_line(TextLine* line) {
    int length = static_cast<int>(std::strlen(line->text));
    Vector3 offset(0.0f, 0.0f, 0.0f);
    float width, height;
    const unsigned char* ch;
    animation_10.base.flags.bits_02.bit_10 = 1;
    animation_10.base.flags.scale_mode = 0;
    animation_10.base.flags.horizontal_anchor = 1;
    animation_10.base.flags.vertical_anchor = 1;
    animation_10.set_base_position(line->position);
    animation_10.set_flag_byte_01(line->blend);
    animation_10.set_scale(line->scale_x, line->scale_y);
    switch (line->font) {
    default:
    case 0:
        if (line->scale_x != native_one)
            animation_10.base.flags.bits_08.other_2_3 = 1;
        else
            animation_10.base.flags.bits_08.other_2_3 = 0;
        width = static_cast<float>(font_width) * line->scale_x;
        height = native_ascii_fourteen * line->scale_y;
        break;
    case 1:
        animation_10.base.flags.bits_08.other_2_3 = 0;
        width = native_six_56f00c * line->scale_x;
        height = native_ascii_nine * line->scale_y;
        break;
    case 6: case 8:
        if (line->scale_x != native_one)
            animation_10.base.flags.bits_08.other_2_3 = 1;
        else
            animation_10.base.flags.bits_08.other_2_3 = 0;
        width = native_mesh_amplitude_24_56f7b4 / native_two * line->scale_x;
        height = native_polygon_radius32 / native_two * line->scale_y;
        break;
    case 7: case 9:
        if (line->scale_x != native_one)
            animation_10.base.flags.bits_08.other_2_3 = 1;
        else
            animation_10.base.flags.bits_08.other_2_3 = 0;
        width = native_ascii_thirty_five / native_two * line->scale_x;
        height = native_ascii_forty_seven / native_two * line->scale_y;
        break;
    case 2:
        animation_10.base.flags.bits_08.other_2_3 = 0;
        width = native_ascii_seven * line->scale_x;
        height = native_ten_56e734 * line->scale_y;
        break;
    case 3:
        animation_10.base.flags.bits_08.other_2_3 = 1;
        width = native_ascii_seven * line->scale_x;
        height = native_ten_56e734 * line->scale_y;
        break;
    case 4: case 10: case 11:
        animation_10.base.flags.bits_08.other_2_3 = 0;
        width = native_laser_weight_speed_high_56f7a8 * line->scale_x;
        height = native_sixteen * line->scale_y;
        break;
    case 5:
        animation_10.base.flags.bits_08.other_2_3 = 1;
        width = native_laser_weight_speed_high_56f7a8 * line->scale_x;
        height = native_sixteen * line->scale_y;
        break;
    case 12: case 13:
        if (line->scale_x != native_one)
            animation_10.base.flags.bits_08.other_2_3 = 1;
        else
            animation_10.base.flags.bits_08.other_2_3 = 0;
        width = native_ascii_fourteen / native_two * line->scale_x;
        height = native_ascii_twenty_three / native_two * line->scale_y;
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
                animation_10.select_sprite(*ch - 0x20 + base);
                sum += animation_10.sprite_data()->extent_4c / (native_three - native_texture_scale_5b8818);
                ++ch;
            }
            offset.x = -sum * line->scale_x / native_two;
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
                    animation_10.select_sprite(*ch + 0x2a8);
                else
                    animation_10.select_sprite(0x20 - *ch + 0x329);
                sum += animation_10.sprite_data()->extent_4c / (native_three - native_texture_scale_5b8818);
                ++ch;
            }
            offset.x = -sum * line->scale_x / native_two;
            break;
        }
        case 2: case 3: {
            float sum = 0.0f;
            ch = reinterpret_cast<unsigned char*>(line->text);
            while (*ch) {
                if (*ch == '.')
                    sum += native_ascii_punctuation * line->scale_x / native_two * native_texture_scale_5b8818;
                else
                    sum += -width / native_two * native_texture_scale_5b8818;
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
                    sum += native_ascii_punctuation * line->scale_x / native_two * native_texture_scale_5b8818;
                else
                    sum += -width / native_two * native_texture_scale_5b8818;
                ++ch;
            }
            offset.x = sum;
            break;
        }
        default:
            offset.x = -static_cast<float>(length) * width / native_two * native_texture_scale_5b8818;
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
                animation_10.select_sprite(*ch - 0x20 + base);
                sum += animation_10.sprite_data()->extent_4c / (native_three - native_texture_scale_5b8818);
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
                    animation_10.select_sprite(*ch + 0x2a8);
                else
                    animation_10.select_sprite(0x20 - *ch + 0x329);
                sum += animation_10.sprite_data()->extent_4c / (native_three - native_texture_scale_5b8818);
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
                    sum += native_ascii_punctuation * line->scale_x * native_texture_scale_5b8818;
                else
                    sum += -width * native_texture_scale_5b8818;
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
                    sum += native_ascii_punctuation * line->scale_x * native_texture_scale_5b8818;
                else
                    sum += -width * native_texture_scale_5b8818;
                ++ch;
            }
            offset.x = sum;
            break;
        }
        default:
            offset.x = -static_cast<float>(length) * width * native_texture_scale_5b8818;
            break;
        }
        break;
    }
    switch (line->align_y) {
    case 0: offset.y = -height / native_two * native_texture_scale_5b8818; break;
    case 2: offset.y = -height * native_texture_scale_5b8818; break;
    }

    Vector3 start, draw_position, glyph_offset;
    start = offset;
    ch = reinterpret_cast<unsigned char*>(line->text);
    while (*ch) {
        glyph_offset.x = 0.0f;
        glyph_offset.y = 0.0f;
        if (*ch == '\n') {
            offset.x = start.x;
            offset.y += height * line->scale_y * native_texture_scale_5b8818;
        } else if (*ch == ' ') {
            if (line->font == 6 || line->font == 7 || line->font == 8 || line->font == 9)
                goto draw_glyph;
            offset.x += width * native_texture_scale_5b8818;
        } else {
        draw_glyph:
            switch (line->font) {
            case 0: animation_10.select_sprite(*ch - 0x20); break;
            case 1: animation_10.select_sprite(*ch + 0x42); break;
            case 6: animation_10.select_sprite(*ch + 0x120); break;
            case 7: animation_10.select_sprite(*ch + 0x1e4); break;
            case 8: animation_10.select_sprite(*ch + 0x182); break;
            case 9: animation_10.select_sprite(*ch + 0x246); break;
            case 12:
                if (*ch >= 0x20)
                    animation_10.select_sprite(*ch + 0x2a8);
                else
                    animation_10.select_sprite(0x20 - *ch + 0x329);
                break;
            case 13:
                if (*ch >= 0x20)
                    animation_10.select_sprite(*ch + 0x30c);
                else
                    animation_10.select_sprite(0x20 - *ch + 0x38d);
                break;
            case 2: case 3:
                width = native_ascii_seven * line->scale_x;
                if (*ch >= 'a' && *ch <= 'z')
                    animation_10.select_sprite(*ch + 0x74);
                else if (*ch >= 'A' && *ch <= 'Z')
                    animation_10.select_sprite(*ch + 0x94);
                else if (*ch == '/')
                    animation_10.select_sprite(0xce);
                else if (*ch == ':')
                    animation_10.select_sprite(0xcf);
                else if (*ch == '-')
                    animation_10.select_sprite(0xd0);
                else if (*ch == '*')
                    animation_10.select_sprite(0xd1);
                else if (*ch == '%')
                    animation_10.select_sprite(0xd2);
                else if (*ch == '$')
                    animation_10.select_sprite(0x11f);
                else if (*ch == '.') {
                    animation_10.select_sprite(0xd3);
                    width = native_four * line->scale_x;
                } else if (*ch == '+')
                    animation_10.select_sprite(0xd4);
                else
                    animation_10.select_sprite(*ch + 0x94);
                break;
            case 4: case 5: case 10: case 11: {
                int base = line->font == 10 ? 0x10d : line->font == 11 ? 0xfe : 0xef;
                width = native_laser_weight_speed_high_56f7a8 * line->scale_x;
                if (*ch == '/')
                    animation_10.select_sprite(base + 10);
                else if (*ch == '.')
                    animation_10.select_sprite(base + 11);
                else if (*ch == 's')
                    animation_10.select_sprite(base + 12);
                else if (*ch == '*')
                    animation_10.select_sprite(base + 13);
                else if (*ch == ',') {
                    animation_10.select_sprite(base + 14);
                    width = native_four * line->scale_x;
                    glyph_offset.y = native_three * native_texture_scale_5b8818;
                } else
                    animation_10.select_sprite(*ch - 0x30 + base);
                break;
            }
            }
            if (line->font == 6 || line->font == 7 || line->font == 8 ||
                line->font == 9 || line->font == 12 || line->font == 13) {
                width = animation_10.sprite_data()->extent_4c / (native_three - native_texture_scale_5b8818) /
                        native_texture_scale_5b8818 * line->scale_x;
                animation_10.set_sprite_size(animation_10.sprite_data()->extent_4c / native_two * native_texture_scale_5b8818,
                                             animation_10.sprite_data()->extent_48 / native_two * native_texture_scale_5b8818);
            } else {
                animation_10.set_sprite_size(animation_10.sprite_data()->extent_4c, animation_10.sprite_data()->extent_48);
            }
            glyph_offset += offset;
            rotate_xy(draw_position, glyph_offset, line->rotation);
            draw_position += line->position;
            animation_10.set_rotation(line->rotation);
            if (line->shadow) {
                animation_10.set_packed_color(line->color & 0xff000000u);
                animation_10.set_alpha(static_cast<std::uint8_t>((line->color >> 24) / 2));
                animation_10.set_base_position_x(native_two * native_texture_scale_5b8818 + draw_position.x);
                animation_10.set_base_position_y(native_two * native_texture_scale_5b8818 + draw_position.y);
                if (animation_10.scale_x_value() == native_one)
                    animation_10.base.flags.bits_08.other_2_3 = 1;
                else
                    animation_10.base.flags.bits_08.other_2_3 = 0;
                if (line->rotation == 0.0f)
                    static_cast<AnimationDrawModeOwner*>(current_animation_pool)->draw_quad_mode0(&animation_10);
                else
                    static_cast<AnimationDrawModeOwner*>(current_animation_pool)->draw_quad_mode1(&animation_10);
            }
            animation_10.set_base_position_x(draw_position.x);
            animation_10.set_base_position_y(draw_position.y);
            animation_10.set_packed_color(line->color);
            if (line->rotation == 0.0f)
                static_cast<AnimationDrawModeOwner*>(current_animation_pool)->draw_quad_mode0(&animation_10);
            else
                static_cast<AnimationDrawModeOwner*>(current_animation_pool)->draw_quad_mode1(&animation_10);
            offset.x += width * native_texture_scale_5b8818;
        }
        ++ch;
    }
}

} // namespace th20

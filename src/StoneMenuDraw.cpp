#include "ItemResourceOwners.hpp"

#include "PlayerRecord.hpp"
#include "ProgressSaveManager.hpp"
#include "Session.hpp"
#include "TextLine.hpp"
#include "WindowState.hpp"

namespace th20 {

extern const float native_two;
extern const float popup_half_width_56e050;

namespace {
struct StoneDrawStyle {
    std::uint32_t gauge_colors[9];
    std::string_view stock_digits[10];
};

constexpr StoneDrawStyle draw_style = {
    {0xffff8080, 0xffff4040, 0xffc0c0ff, 0xff8080ff, 0xffd0d040,
     0xffd0d000, 0xff80ff80, 0xff40ff40, 0xffa0a0a0},
    {"\x82\x4f", "\x82\x50", "\x82\x51", "\x82\x52", "\x82\x53",
     "\x82\x54", "\x82\x55", "\x82\x56", "\x82\x57", "\x82\x58"}
};
constexpr char stock_heading[] = "\x8f\x8a\x8e\x9d\x90\x94";
constexpr char stock_not_applicable[] = "\x81\x5b";
constexpr char stock_unlimited[] = "\x81\x87";
}

} // namespace th20

using namespace th20;

std::int32_t StoneMenuInf::draw() {
    switch (state) {
    case 3:
        if (category.current_value() == 0) {
            current_ascii->set_alignment(2, 1);
            current_ascii->set_field_1a1e4(12);
            const FVector positions[4] = {{420.0f, 100.0f}, {320.0f, 270.0f},
                                          {620.0f, 270.0f}, {470.0f, 400.0f}};
            for (int component = 0; component < 4; ++component) {
                current_ascii->set_field_1a1c8(draw_style.gauge_colors[
                    progress_save_manager_5c6108->configuration_choice_forward(component, player_record(0)->field_08_value())]);
                current_ascii->set_shadow_color(0xff000000u);
                current_ascii->set_color(0xffffffffu);
                const int row = progress_save_manager_5c6108->configuration_choice_forward(component, player_record(0)->field_08_value()) * 4
                    + (player_record(0)->field_08_value() * 9 * 4 + component);
                if (component == 3) {
                    current_ascii->set_alignment(1, 1);
                }
                current_ascii->render_japanese_format(positions[component], names[row]);
            }
            current_ascii->clear_text_queue();
        } else {
            current_ascii->set_alignment(0, 1);
            int row = (player_record(0)->field_08_value() * 9 * 4 + category.current_value())
                + progress_save_manager_5c6108->configuration_choice_forward(category.current_value() - 1, player_record(0)->field_08_value()) * 4 - 1;
            if (session.mode() == 4 && category.current_value() == 1) {
                row = player_record(0)->field_08_value() * 8
                    + progress_save_manager_5c6108->configuration_choice_forward(category.current_value() - 1, player_record(0)->field_08_value()) + 72;
            }
            current_ascii->set_field_1a1e4(16);
            current_ascii->set_color(0xffffffffu);
            current_ascii->set_field_1a1c8(0xff000000u);
            current_ascii->set_shadow_color(draw_style.gauge_colors[
                progress_save_manager_5c6108->configuration_choice_forward(category.current_value() - 1, player_record(0)->field_08_value())]);
            FVector position;
            handle_d0.world_position(position);
            position /= window_state.scale_value() * 0.5f;
            handle_d4.set_position_forward(position);
            position /= 2.0f;
            int description_length = 0;
            if (category.selected(1)) {
                int nonempty = 0;
                for (int line = 0; line < 5; ++line) {
                    if (descriptions[row][line][0]) {
                        ++nonempty;
                    }
                }
                position.y += static_cast<float>((5 - nonempty) * 20);
            }
            current_ascii->render_japanese_format(position, names[row]);
            current_ascii->set_field_1a1e4(3);
            current_ascii->set_field_1a1c8(0xffffffffu);
            current_ascii->set_shadow_color(0xff000000u);
            position.y += 40.0f;
            if (progress_save_manager_5c6108->configuration_choice(category.current_value() - 1, player_record(0)->field_08_value()) != 8) {
                for (int line = 0; line < 5; ++line) {
                    if (age.greater_than(line)) {
                        if (descriptions[row][line][0]) {
                            current_ascii->render_japanese_format(position, descriptions[row][line]);
                            ++description_length;
                        }
                        position.y += 20.0f;
                    }
                }
            } else {
                const int primary_row = (player_record(0)->field_08_value() * 9 * 4 + category.current_value())
                    + progress_save_manager_5c6108->configuration_choice_forward(0, player_record(0)->field_08_value()) * 4 - 1;
                if (descriptions[primary_row][0][0]) {
                    current_ascii->render_japanese_format(position, descriptions[primary_row][0]);
                }
                position.y += 20.0f;
                if (descriptions[primary_row][2][0]) {
                    current_ascii->render_japanese_format(position, descriptions[primary_row][2]);
                }
                position.y += 40.0f;
                { current_ascii->set_field_1a1c8(0xffc0c0c0u); }
                if (category.current_value() != 4) {
                    for (int line = 0; line < 1; ++line) {
                        if (age.greater_than(line)) {
                            if (descriptions[row][line][0]) {
                                current_ascii->render_japanese_format(position, descriptions[row][line]);
                            }
                            position.y += 20.0f;
                        }
                    }
                    description_length = 4;
                } else {
                    for (int line = 0; line < 2; ++line) {
                        if (age.greater_than(line)) {
                            if (descriptions[row][line][0]) {
                                current_ascii->render_japanese_format(position, descriptions[row][line]);
                            }
                            position.y += 20.0f;
                        }
                    }
                    description_length = 5;
                }
            }
            {
                current_ascii->set_field_1a1e4(2);
                current_ascii->set_alignment(1, 1);
                current_ascii->set_color(0xffffffffu);
                current_ascii->set_shadow_color(0xff000000u);
                handle_d4.set_scale(popup_half_width_56e050 / native_two, (description_length * 40.0f + 80.0f) / 2.0f);
            }
        }
        break;
    case 4:
        if (age.greater_than(20) && category.current_value() != 0) {
            FVector position = selection_position;
            if (category != 1) {
                {
                    current_ascii->set_alignment(2, 1);
                    current_ascii->set_field_1a1e4(0);
                    current_ascii->set_color(0xffa0a0a0u);
                    current_ascii->set_field_1a1c8(0xffffffffu);
                    position.x += 240.0f;
                    position.y -= 226.0f;
                    position /= 2.0f;
                    current_ascii->set_shadow_color(0xc0000000u);
                }
                current_ascii->render_japanese_format(position, stock_heading);
                position = selection_position;
            }
            position.x -= 240.0f;
            position.y -= static_cast<float>(210 - (category.selected(1) ? 20 : 0));
            position /= 2.0f;
            int row = player_record(0)->field_08_value() * 9 * 4;
            for (int choice = 0; choice < (category.selected(1) ? 8 : 9); ++choice) {
                int available = progress_save_manager_5c6108->continue_statistic(choice)
                    - progress_save_manager_5c6108->used_stone_count(choice);
                {
                    current_ascii->set_alignment(1, 1);
                    current_ascii->set_field_1a1e4(5);
                }
                if (available > 9) {
                    available = 9;
                }
                if (saved_selection == choice) {
                    current_ascii->set_color(0xffffffa0u);
                } else if (available != 0 || category.selected(1) || choice == 8) {
                    current_ascii->set_color(0xffffffffu);
                } else {
                    current_ascii->set_color(0xff606060u);
                }
                if (session.mode() == 4 && category.selected(1) &&
                    !progress_save_manager_5c6108->configuration_available(player_record(0)->field_08_value(), choice)) {
                    current_ascii->set_color(0xff606060u);
                }
                {
                    current_ascii->set_field_1a1c8(0xffffffffu);
                    current_ascii->set_shadow_color(0xc0000000u);
                }
                current_ascii->render_japanese_format(position, names[row]);
                position.x += 224.0f;
                if (category.selected(1)) {
                    current_ascii->render_japanese_format(position, stock_not_applicable);
                } else if (choice == 8) {
                    current_ascii->render_japanese_format(position, stock_unlimited);
                } else {
                    current_ascii->render_japanese_format(position, draw_style.stock_digits[available]);
                }
                position.x -= 224.0f;
                position.y += 24.0f;
                row += 4;
            }
            {
                current_ascii->set_field_1a1e4(2);
                current_ascii->set_alignment(1, 1);
                current_ascii->set_color(0xffffffffu);
                current_ascii->set_shadow_color(0xff000000u);
            }
        }
        break;
    }
    return 1;
}

std::int32_t __cdecl th20::stone_menu_draw_callback(void* owner) {
    return static_cast<StoneMenuInf*>(owner)->draw();
}

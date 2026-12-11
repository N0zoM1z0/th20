#include "TextLine.hpp"
#include "Cursor.hpp"
#include "Vector3.hpp"

namespace th20 {
extern const float native_two;
// Ten native pairs indexed by the remaining shake timer. The original
// style function uses the first coordinate for both X and Y.
extern const float menu_entry_shake[10][2] = {
    {2.0f, 0.0f}, {-1.0f, 2.0f}, {0.0f, 2.0f},
    {3.0f, 1.0f}, {-3.0f, -1.0f}, {2.0f, 3.0f},
    {-2.0f, 2.0f}, {0.0f, -4.0f}, {2.0f, 0.0f}, {2.0f, 0.0f}
};

void style_menu_entry(Vector3* position, std::int32_t entry, Cursor* cursor,
                      std::int32_t flash, std::int32_t shake) {
    if (cursor->is_excluded(entry)) {
        current_ascii->set_color(0xff808080);
        current_ascii->set_shadow_color(0x40ffffff);
    } else if (cursor->selected(entry)) {
        if (flash == 0) {
            current_ascii->set_color(0xff80ffff);
            current_ascii->set_shadow_color(0xff000000);
        } else if (flash % 4 < 2) {
            current_ascii->set_color(0xff000000);
            current_ascii->set_shadow_color(0xffffff80);
        } else {
            current_ascii->set_color(0xff80ffff);
            current_ascii->set_shadow_color(0xffffffff);
        }
        if (shake > 0) {
            position->x += menu_entry_shake[shake][0] / native_two;
            position->y += menu_entry_shake[shake][0] / native_two;
        }
    } else {
        current_ascii->set_color(0xff608080);
        current_ascii->set_shadow_color(0xff404040);
    }
}
}

#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "ItemResourceOwners.hpp"
#include "DiagnosticAllocator.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "GameResourceIo.hpp"
#include "SprtCtrlInf.hpp"
#include "Session.hpp"
#include <algorithm>
#include <cstring>
#include <sstream>
#include <string_view>

namespace th20 {
extern const char corrupt_data_message[];

constexpr char stone_menu_load_note[] = "initialize StoneMenuInf\n";
constexpr char stone_menu_animation_asset[] = "stone.anm";
constexpr char stone_menu_text_asset[] = "stonetext.txt";
constexpr std::string_view stone_text_keys[] = {
    "REIMU_MAIN_RED",
    "REIMU_WIDE_RED",
    "REIMU_NARROW_RED",
    "REIMU_SUB_RED",
    "REIMU_MAIN_RED2",
    "REIMU_WIDE_RED2",
    "REIMU_NARROW_RED2",
    "REIMU_SUB_RED2",
    "REIMU_MAIN_BLUE",
    "REIMU_WIDE_BLUE",
    "REIMU_NARROW_BLUE",
    "REIMU_SUB_BLUE",
    "REIMU_MAIN_BLUE2",
    "REIMU_WIDE_BLUE2",
    "REIMU_NARROW_BLUE2",
    "REIMU_SUB_BLUE2",
    "REIMU_MAIN_YELLOW",
    "REIMU_WIDE_YELLOW",
    "REIMU_NARROW_YELLOW",
    "REIMU_SUB_YELLOW",
    "REIMU_MAIN_YELLOW2",
    "REIMU_WIDE_YELLOW2",
    "REIMU_NARROW_YELLOW2",
    "REIMU_SUB_YELLOW2",
    "REIMU_MAIN_GREEN",
    "REIMU_WIDE_GREEN",
    "REIMU_NARROW_GREEN",
    "REIMU_SUB_GREEN",
    "REIMU_MAIN_GREEN2",
    "REIMU_WIDE_GREEN2",
    "REIMU_NARROW_GREEN2",
    "REIMU_SUB_GREEN2",
    "REIMU_MAIN_COMMON",
    "REIMU_WIDE_COMMON",
    "REIMU_NARROW_COMMON",
    "REIMU_SUB_COMMON",
    "MARISA_MAIN_RED",
    "MARISA_WIDE_RED",
    "MARISA_NARROW_RED",
    "MARISA_SUB_RED",
    "MARISA_MAIN_RED2",
    "MARISA_WIDE_RED2",
    "MARISA_NARROW_RED2",
    "MARISA_SUB_RED2",
    "MARISA_MAIN_BLUE",
    "MARISA_WIDE_BLUE",
    "MARISA_NARROW_BLUE",
    "MARISA_SUB_BLUE",
    "MARISA_MAIN_BLUE2",
    "MARISA_WIDE_BLUE2",
    "MARISA_NARROW_BLUE2",
    "MARISA_SUB_BLUE2",
    "MARISA_MAIN_YELLOW",
    "MARISA_WIDE_YELLOW",
    "MARISA_NARROW_YELLOW",
    "MARISA_SUB_YELLOW",
    "MARISA_MAIN_YELLOW2",
    "MARISA_WIDE_YELLOW2",
    "MARISA_NARROW_YELLOW2",
    "MARISA_SUB_YELLOW2",
    "MARISA_MAIN_GREEN",
    "MARISA_WIDE_GREEN",
    "MARISA_NARROW_GREEN",
    "MARISA_SUB_GREEN",
    "MARISA_MAIN_GREEN2",
    "MARISA_WIDE_GREEN2",
    "MARISA_NARROW_GREEN2",
    "MARISA_SUB_GREEN2",
    "MARISA_MAIN_COMMON",
    "MARISA_WIDE_COMMON",
    "MARISA_NARROW_COMMON",
    "MARISA_SUB_COMMON",
    "REIMU_MAIN_RED_EX",
    "REIMU_MAIN_RED2_EX",
    "REIMU_MAIN_BLUE_EX",
    "REIMU_MAIN_BLUE2_EX",
    "REIMU_MAIN_YELLOW_EX",
    "REIMU_MAIN_YELLOW2_EX",
    "REIMU_MAIN_GREEN_EX",
    "REIMU_MAIN_GREEN2_EX",
    "MARISA_MAIN_RED_EX",
    "MARISA_MAIN_RED2_EX",
    "MARISA_MAIN_BLUE_EX",
    "MARISA_MAIN_BLUE2_EX",
    "MARISA_MAIN_YELLOW_EX",
    "MARISA_MAIN_YELLOW2_EX",
    "MARISA_MAIN_GREEN_EX",
    "MARISA_MAIN_GREEN2_EX",
};

} // namespace th20

using namespace th20;

void StoneMenuInf::select_context(std::int32_t view) {
    view_index = view;
    context = &session.context(view_index);
}

std::int32_t StoneMenuInf::page() {
    return state == stone_menu_state::choosing_stone && category.selected(1) ? 2 :
        (state == stone_menu_state::choosing_category && category.selected(1) ? 1 : 0);
}

std::int32_t StoneMenuInf::initialize(std::int32_t view) {
    ecl_diagnostic_hint(stone_menu_load_note);
    {
        select_context(view);
        current_animation_pool->select_view(view);
    }
    if (!(file = current_animation_pool->load_file(24, stone_menu_animation_asset))) {
        report_log_message(&diagnostic_log, corrupt_data_message);
        return -1;
    }
    update_node = register_update(update_priority::weapon_stones, stone_menu_update_callback, this);
    draw_node = register_draw(draw_priority::weapon_stones, stone_menu_draw_callback, this);
    auto* bytes = read_game_resource(stone_menu_text_asset, nullptr, 0);
    {
        std::pmr::string text(reinterpret_cast<const char*>(bytes));
        text.erase(std::remove(text.begin(), text.end(), '\r'), text.end());
        text.erase(std::remove(text.begin(), text.end(), '\f'), text.end());
        std::basic_istringstream<char, std::char_traits<char>, std::pmr::polymorphic_allocator<char>> stream(text);
        std::pmr::string line;

        while (std::getline(stream, line)) {
            if (line[0] == '\\') {
                break;
            } else if (line[0] == '@') {
            next_entry:
                auto keys = std::to_array(stone_text_keys);
                const auto found = std::ranges::find(keys, line.substr(1));
                const auto index = static_cast<std::int32_t>(std::distance(keys.begin(), found));
                if (index % 4 == 0 && index < 72) {
                    std::getline(stream, line);
                    strcpy_s(names[index], 256, line.c_str());
                    strcpy_s(names[index + 1], 256, line.c_str());
                    strcpy_s(names[index + 2], 256, line.c_str());
                    strcpy_s(names[index + 3], 256, line.c_str());
                }
                if (index >= 72) {
                    std::getline(stream, line);
                    strcpy_s(names[index], 256, line.c_str());
                }
                for (auto& description : descriptions[index]) {
                    description[0] = '\0';
                }
                std::int32_t description_index = 0;
                while (std::getline(stream, line)) {
                    if (line.size() == 0 || line[0] == '#') {
                        continue;
                    } else if (line[0] == '\\') {
                        goto done;
                    } else if (line[0] == '@') {
                        goto next_entry;
                    } else {
                        strcpy_s(descriptions[index][description_index], 256, line.c_str());
                        if (++description_index >= 5) break;
                    }
                }
            }
        }
    done:
        if (bytes) {
            process_allocator->release_bytes(bytes);
            bytes = nullptr;
        }
    }
    return 0;
}
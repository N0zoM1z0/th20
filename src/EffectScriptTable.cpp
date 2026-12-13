#include "EffectScriptTable.hpp"

namespace th20 {

#define TH20_EFFECT_FACTORY(name) std::int32_t __cdecl name(Animation*, const EffectParameters*, std::int32_t)
TH20_EFFECT_FACTORY(spawn_screen_switch_effect);
TH20_EFFECT_FACTORY(create_particle_grid_45d000);
TH20_EFFECT_FACTORY(create_trail_pink_45e550);
TH20_EFFECT_FACTORY(create_trail_gray_45e520);
TH20_EFFECT_FACTORY(spawn_short_line_effect);
TH20_EFFECT_FACTORY(spawn_line_stone_effect);
TH20_EFFECT_FACTORY(spawn_line_stone2_effect);
TH20_EFFECT_FACTORY(configure_ribbon_group_45ec70);
TH20_EFFECT_FACTORY(configure_ribbon_solo_group_45dc70);
TH20_EFFECT_FACTORY(configure_polygon_group_45fd10);
TH20_EFFECT_FACTORY(spawn_short_line2_effect);
TH20_EFFECT_FACTORY(spawn_short_line3_effect);
TH20_EFFECT_FACTORY(spawn_pyramid_effect);
TH20_EFFECT_FACTORY(spawn_menu_window_effect);
TH20_EFFECT_FACTORY(spawn_stone_gauge_line_effect);
#undef TH20_EFFECT_FACTORY

EffectScriptSpec native_effect_scripts[16] = {
    {{}, {2, 0, spawn_screen_switch_effect}},
    {{}, {0, 0, create_particle_grid_45d000}},
    {{}, {0, 0, create_trail_pink_45e550}},
    {{}, {0, 0, create_trail_gray_45e520}},
    {{}, {0, 0, spawn_short_line_effect}},
    {{}, {0, 0, spawn_line_stone_effect}},
    {{}, {0, 0, spawn_line_stone2_effect}},
    {{}, {0, 0, configure_ribbon_group_45ec70}},
    {{}, {0, 0, configure_ribbon_solo_group_45dc70}},
    {{}, {0, 0, configure_polygon_group_45fd10}},
    {{}, {0, 0, spawn_short_line2_effect}},
    {{}, {0, 0, spawn_short_line3_effect}},
    {{}, {0, 0, spawn_pyramid_effect}},
    {{}, {0, 0, spawn_menu_window_effect}},
    {{}, {0, 0, spawn_stone_gauge_line_effect}},
    {{}, {-1, -1, nullptr}},
};

}

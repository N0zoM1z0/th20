#include "StoneYellowMarisa2.hpp"
#include "PlayerStorage.hpp"
using namespace th20;
void StoneYellowMarisa2Inf::initialize_focused_option(PlayerOption* option,int) {
    option->focused_motion=&PlayerOption::update_yellow_marisa2_motion;
}

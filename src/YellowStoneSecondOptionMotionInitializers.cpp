#include "StoneYellowReimu2.hpp"
#include "StoneYellowMarisa2.hpp"
#include "PlayerStorage.hpp"
using namespace th20;
void StoneYellowReimu2Inf::initialize_focused_option(PlayerOption* option,int) {
    option->field_11c=&PlayerOption::update_yellow_reimu2_motion;
}
void StoneYellowReimu2Inf::initialize_unfocused_option(PlayerOption* option,int) {
    option->field_120=&PlayerOption::update_yellow_reimu2_motion;
}
void StoneYellowMarisa2Inf::initialize_unfocused_option(PlayerOption* option,int) {
    option->field_120=&PlayerOption::update_yellow_marisa2_motion;
}

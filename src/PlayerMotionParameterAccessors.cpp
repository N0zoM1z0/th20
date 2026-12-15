#include "Player.hpp"
using namespace th20;

float PlayerInf::item_attract_speed_value() const {return motion_parameters.item_attract_speed;}

float PlayerInf::item_collect_radius_value() const {return motion_parameters.item_collect_radius;}

float PlayerInf::item_attract_radius_value() const {return motion_parameters.item_attract_radius;}

float PlayerInf::collection_line_y_value() const {return motion_parameters.collection_line_y;}

#include "LaserParameters.hpp"

namespace th20 {

CurveLaserParameters CurveLaserParameters::operator=(const CurveLaserParameters& other) {
    position = other.position;
    angle = other.angle;
    width = other.width;
    speed = other.speed;
    type = other.type;
    color = other.color;
    count = other.count;
    radial_offset = other.radial_offset;
    flags = other.flags;
    commands = other.commands;
    sound = other.sound;
    motion_sound = other.motion_sound;
    command_index = other.command_index;
    path = other.path;
    time = other.time;
    split_marker = other.split_marker;
    trail_mode = other.trail_mode;
    view_index = other.view_index;
    return *this;
}

} // namespace th20

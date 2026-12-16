#include "ShotMetadata.hpp"

EtamaArgInf::EtamaArgInf() noexcept
    : radial_spawn_offset(0), laser_width(0), unread_laser_float_a(0), unread_laser_float_b(0), unread_laser_float_c(0),
      laser_delay(0), laser_grow_time(0), laser_sustain_time(0), laser_shrink_time(0), laser_flags(0),
      spread_pattern(0), unread_after_spread_pattern(0), sound(21), alternate_sound(38), initial_command_index(0),
      unread_byte_after_command_index(0), unread_bool(false) {
    auto& values = commands;
    values.resize(2);
}
EtamaArgInf& EtamaArgInf::operator=(EtamaArgInf&&) = default;
EtamaArgInf::~EtamaArgInf() = default;

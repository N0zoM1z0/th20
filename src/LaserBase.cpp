#include "LaserParameters.hpp"
#include "DiagnosticAllocator.hpp"
#include "Session.hpp"
#include "LaserRuntimeState.hpp"
#include <cstring>

namespace th20 {

void LaserDataInf::set_position(const FVector& value) {
    position=value;
}

void LaserDataInf::point_at_distance(float, FVector&) {}

void LaserDataInf::select_context(std::int32_t index) {
    view_index=index;
    context=&session.context(view_index);
}

LaserDataInf::~LaserDataInf() {
    if (hit_data) {
        process_allocator->release_object(hit_data);
        hit_data=nullptr;
    }
}

// The native constructor initializes its subobjects and scalar lanes before
// clearing the complete 0x6F8 prefix, then assigns zero to the age timer.
LaserDataInf::LaserDataInf() noexcept
    : frame_flags{}, state(0), kind(0), age(), graze_timer(), path_time(),
      position(), velocity(), angle(0.0f), length(0.0f), width(0.0f),
      speed(0.0f), start_offset(0.0f), frame_time_scale(0.0f), time_scale(0.0f), handle(0),
      commands(), command_index(0), active_command_words{},
      unread_pair_words{}, loop_counter(0), offscreen_grace_timer(), offscreen_hold_timer(),
      cancel_protection_frames(0), graze_color(0), graze_frames(0), hit_data(nullptr),
      hit_capacity(0), hit_count(0), bullet_type(0), color_index(0xffffffffu),
      view_index(0), context(nullptr) {
    std::memset(this,0,0x6f8);
    age=0;
}

void LaserDataInf::run_commands() {}
std::int32_t LaserDataInf::build_hit_records(LaserHitDataInf*) { return 0; }
std::int32_t LaserDataInf::initialize_laser(const void*) { return 0; }
std::int32_t LaserDataInf::advance() { return 0; }
std::int32_t LaserDataInf::update() { return 0; }
std::int32_t LaserDataInf::draw() { return 0; }
std::int32_t LaserDataInf::release_resources() { link.detach(); return 0; }
std::int32_t LaserDataInf::count_rectangle_hits(const FVector&, const FVector&, float,
    std::int32_t, std::int32_t, std::int32_t*) { return 0; }
std::int32_t LaserDataInf::cancel_rectangle(const FVector&, const FVector&, float,
    std::int32_t, std::int32_t) { return 0; }
std::int32_t LaserDataInf::cancel_polygon(const FVector&, float, float,
    std::int32_t, std::int32_t, std::int32_t) { return 0; }
std::int32_t LaserDataInf::cancel_segments(std::uint8_t*, std::int32_t) { return 0; }
std::int32_t LaserDataInf::cancel_ellipse(const FVector&, float, float, float,
    std::int32_t, std::int32_t) { return 0; }
std::int32_t LaserDataInf::cancel_star(const FVector&, float, float, float,
    std::int32_t, std::int32_t, std::int32_t) { return 0; }
std::int32_t LaserDataInf::erase(std::int32_t, std::int32_t) { return 0; }
std::int32_t LaserDataInf::proximity(const FVector&, float) { return 0; }
std::int32_t LaserDataInf::check_player_collision(std::int32_t) { return 0; }
std::int32_t LaserDataInf::advance_command7() { return 0; }
std::int32_t LaserDataInf::advance_command11() { return 0; }

} // namespace th20

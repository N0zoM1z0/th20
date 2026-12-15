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
    if (runtime_state_6d8) {
        process_allocator->release_object(runtime_state_6d8);
        runtime_state_6d8=nullptr;
    }
}

// The native constructor initializes its subobjects and scalar lanes before
// clearing the complete 0x6F8 prefix, then assigns zero to the age timer.
LaserDataInf::LaserDataInf() noexcept
    : frame_flags{}, state(0), field_24(0), age(), timer_38(), timer_48(),
      position(), velocity(), angle(0.0f), field_74(0.0f), speed(0.0f),
      field_7c(0.0f), field_80(0.0f), field_84_real(0.0f), field_88_real(0.0f), handle(0),
      commands(), command_index(0), active_command_words{},
      field_6a0_words{}, field_6a8(0), timer_6ac(), timer_6bc(),
      field_6cc(0), field_6d0(0), field_6d4(0), runtime_state_6d8(nullptr),
      field_6dc(0), field_6e0(0), field_6e4(0), field_6e8(0xffffffffu),
      view_index(0), context(nullptr) {
    std::memset(this,0,0x6f8);
    age=0;
}

void LaserDataInf::slot_08() {}
std::int32_t LaserDataInf::build_hit_records(LaserHitDataInf*) { return 0; }
std::int32_t LaserDataInf::initialize_laser(const void*) { return 0; }
std::int32_t LaserDataInf::slot_18() { return 0; }
std::int32_t LaserDataInf::update() { return 0; }
std::int32_t LaserDataInf::draw() { return 0; }
std::int32_t LaserDataInf::slot_24() { link.detach(); return 0; }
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
std::int32_t LaserDataInf::slot_78() { return 0; }
std::int32_t LaserDataInf::slot_7c() { return 0; }

} // namespace th20

#include "LaserParameters.hpp"
#include "DiagnosticAllocator.hpp"
#include "MotionMath.hpp"
#include "Session.hpp"
#include "LaserRuntimeState.hpp"
#include <cstring>

namespace th20 {

void Laser::set_position(const Vector3& value) {
    position=value;
}

void Laser::point_at_distance(float distance,Vector3& output) {
    polar(output,angle,distance);
    output+=position;
}

void Laser::select_context(std::int32_t index) {
    view_index=index;
    context=&session.context(view_index);
}

Laser::~Laser() {
    if (runtime_state_6d8) {
        process_allocator->release_object(runtime_state_6d8);
        runtime_state_6d8=nullptr;
    }
}

// The native constructor initializes its subobjects and scalar lanes before
// clearing the complete 0x6F8 prefix, then assigns zero to the age timer.
Laser::Laser() noexcept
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

} // namespace th20

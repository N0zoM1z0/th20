#include "EnemyStateLaserOpcode.hpp"
#include "EnemyState.hpp"
#include "Context.hpp"
#include "LaserParameters.hpp"

namespace th20 {

// Native opcode 704 is a separate lookup/mutation fragment from the four
// queued-shot creation cases below. Keep its Context capture, handle lookup,
// Vector3 construction and VM operand order explicit in its own source helper.
bool execute_enemy_laser_lookup_opcode(EnemyState& state, std::int32_t opcode) {
    if (opcode != 704) return false;
    auto* const controller = state.context->laser_controller();
    const auto handle = state.integer_argument(0);
    auto* const laser = controller->find_laser(handle);
    Vector3 position;
    position.x = state.float_argument(1);
    position.y = state.float_argument(2);
    if (laser != nullptr) {
        position.z = 0.0f;
        laser->set_position(position);
    }
    return true;
}

// Native mutation branches 705-710 and 714 stay inline in the original
// dispatcher. This helper keeps their lookup, operand and virtual-call order.
bool execute_enemy_laser_mutation_opcode(EnemyState& state, std::int32_t opcode) {
    switch (opcode) {
    case 705: {
        auto* const controller = state.context->laser_controller();
        const auto handle = state.integer_argument(0);
        auto* const laser = controller->find_laser(handle);
        Vector3 value;
        value.x = state.float_argument(1);
        value.y = state.float_argument(2);
        if (laser != nullptr) {
            value.z = 0.0f;
            laser->set_parameter_vector_704(value);
        }
        return true;
    }
    case 706:
    case 707:
    case 708:
    case 709: {
        auto* const controller = state.context->laser_controller();
        const auto handle = state.integer_argument(0);
        auto* const laser = controller->find_laser(handle);
        if (laser == nullptr) return true;

        const float value = state.float_argument(1);
        switch (opcode) {
        case 706: laser->set_field_7c(value); break;
        case 707: laser->set_speed(value); break;
        case 708: laser->set_angle(value); break;
        case 709: laser->set_parameter_field_714(value); break;
        }
        return true;
    }
    case 710: {
        auto* const controller = state.context->laser_controller();
        const auto handle = state.integer_argument(0);
        auto* const laser = controller->find_laser(handle);
        if (laser != nullptr) {
            (void)laser->erase(0, 0);
            laser->set_handle(0);
        }
        return true;
    }
    case 714: {
        auto* const controller = state.context->laser_controller();
        const auto handle = state.integer_argument(0);
        auto* const laser = controller->find_laser(handle);
        if (laser != nullptr)
            // The virtual call designator is evaluated before its argument;
            // MSVC captures slot +0x0C before integer operand 1, as the native
            // branch does even if the operand read changes the Laser vptr.
            laser->set_parameter_flag(static_cast<std::uint32_t>(state.integer_argument(1)));
        return true;
    }
    default:
        return false;
    }
}

} // namespace th20

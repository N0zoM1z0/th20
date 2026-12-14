#include "StageResource.hpp"

namespace th20 {

// Native 0x004773C0 walks the variable-length records at owner+0x3330.
// The original type/name is unknown; only the eight-byte header, selector operand and
// the ScriptState Timer/instruction-offset members are established by the native body.
void StageResourceOwner::select_record(std::int32_t identifier) {
    const auto* current = instructions;
    while (current->time >= 0) {
        if (current->opcode == 0x10 &&
            static_cast<const StageResourceInstruction<1>*>(current)->operands[0].integer == identifier) {
            script_state.instruction_offset = static_cast<std::uint32_t>(
                reinterpret_cast<std::uintptr_t>(current) -
                reinterpret_cast<std::uintptr_t>(instructions));
            script_state.timer = reinterpret_cast<const StageResourceInstructionHeader*>(
                reinterpret_cast<std::uintptr_t>(instructions) +
                script_state.instruction_offset)->time;
            break;
        }
        current = reinterpret_cast<const StageResourceInstructionHeader*>(
            reinterpret_cast<std::uintptr_t>(current) + static_cast<std::uintptr_t>(current->size));
    }
}

} // namespace th20

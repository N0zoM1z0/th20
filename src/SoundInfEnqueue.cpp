#include "SystemProtocol.hpp"
#include "SoundInf.hpp"
#include "LockRegistry.hpp"
#include "SecureCrt.hpp"
#include "EclDiagnostic.hpp"
#include <cstdint>
#include <mutex>

namespace th20 {
void SoundInf::enqueue(std::int32_t type, std::int32_t argument, const char* name) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(11));
    for (std::int32_t index = 0; index < 31; ++index) {
        if (commands[index].type != sound_command::none)
            continue;
        commands[index].type = type;
        commands[index].argument = argument;
        strcpy_s(commands[index].name,
            0x100, name);
        commands[index].stage = 0;
        break;
    }
    ecl_diagnostic_hint("Sound Que Add %d\r\n", type);
}
} // namespace th20

// ReplayRecord accessors used by the title replay list (/sdl build: the version
// buffer write is range checked).
#include "ReplayRecords.hpp"
#include <cstring>

namespace th20 {

ReplayStageState* ReplayRecord::stage(std::int32_t index) { return stages[index].state; }

char* ReplayRecord::version_text() {
    static char text[5];
    std::memcpy(text, &field_260[7], 4);
    text[4] = '\0';
    return text;
}

} // namespace th20

// ReplayRecord accessors used by the title replay list (/sdl build: the version
// buffer write is range checked).
#include "ReplayRecords.hpp"
#include <cstring>

const char* ReplayInf::source_path() {
    return field_260;
}

char* ReplayInf::version_text() {
    static char text[5];
    std::memcpy(text, &field_260[7], 4);
    text[4] = '\0';
    return text;
}

th20::ReplayInfo* ReplayInf::info() const { return summary; }
th20::ReplayStageDataHeaderInf* ReplayInf::stage(std::int32_t index) { return stages[index].state; }

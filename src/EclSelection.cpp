#include "EclProtocol.hpp"
#include "EclRuntime.hpp"
#include <cstring>

namespace th20 {

std::int32_t SptResourceInf::subroutine_index(const char* name) {
    std::int32_t first = 0;
    std::int32_t last = static_cast<std::int32_t>(subroutine_count - 1);
    while (first <= last) {
        auto middle = (last - first) / 2 + first;
        auto& table = records;
        auto order = std::strcmp(name, table[static_cast<std::size_t>(middle)].name);
        if (order == 0) return middle;
        else if (order < 0) last = middle - 1;
        else first = middle + 1;
    }
    return -1;
}

void SptInf::reset() {
    main.time = 0.0f;
    main.position.offset = -1;
    main.position.subroutine = -1;
    main.async_id = -1;
    main.manager = this;
    main.flags.bits &= ~ecl_runtime_flag::paused;
    main.signal = 0;
    main.interpolators.clear();
    current_runtime = &main;
    main.stack.reset();
    auto& list = runtimes;
    list.initialize(&main);
}

int SptResourceInf::select(SptInf* manager, const char* name) {
    manager->set_loader(this);
    manager->select_subroutine(name);
    manager->set_offset(0);
    manager->set_time(0.0f);
    return 0;
}

void SptInf::set_loader(SptResourceInf* value) { loader = value; }
void SptInf::select_subroutine(const char* name) {
    auto& source = *loader;
    auto index = source.subroutine_index(name);
    current_runtime->position.subroutine = index;
}
void SptInf::set_offset(std::int32_t value) { current_runtime->position.offset = value; }
void SptInf::set_time(float value) { current_runtime->time = value; }
void SptInf::subtract_time(float value) { current_runtime->time -= value; }

void SptInf::set_subroutine_index(std::int32_t value) {
    current_runtime->position.subroutine = value;
}
int SptResourceInf::select_index(SptInf* manager, std::int32_t index) {
    manager->set_loader(this);
    manager->set_subroutine_index(index);
    manager->set_offset(0);
    manager->set_time(0.0f);
    return 0;
}
std::int32_t SptInf::select_subroutine_index(std::int32_t index) {
    auto* source = loader;
    return source->select_index(this, index);
}

} // namespace th20

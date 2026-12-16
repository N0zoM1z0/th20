#include "EclRuntime.hpp"
namespace th20 {
int SptResourceInf::activate(SptInf* manager, const char* name) {
    manager->set_loader(this);
    manager->select_subroutine(name);
    manager->set_offset(0);
    manager->set_time(0.0f);
    return manager->current_instruction() == nullptr ? 1 : 0;
}
SptResourceInf* SptInf::loader_value() const { return loader; }
EclInstruction* SptInf::current_instruction() { return current_runtime->current(); }
std::int32_t ScriptStack::pointer_value() const { return pointer; }
void ScriptStack::set_pointer(std::int32_t value) { pointer = value; }
std::int32_t ScriptStack::frame_value() const { return frame_base; }
}

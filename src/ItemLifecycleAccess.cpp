#include "GameplayProtocol.hpp"
#include "ItemResourceOwners.hpp"
#include "Context.hpp"
#include "PlayerRecord.hpp"
#include "Animation.hpp"

namespace th20 {
EffectAnimationHandle::EffectAnimationHandle() noexcept {}
bool EffectAnimationHandle::matches_value(std::uint32_t input) { return handle.value == input; }
bool EffectAnimationHandle::missing() { return handle.resolve() == nullptr; }
StoneMenuInfo* stone_menu_info() {return process_stone_menu;}
EffectInf* Context::effect_info() {return effects;}
} // namespace th20

using namespace th20;

SprtGroupInf* EffectInf::animation_file(std::int32_t index) {
    auto& loaded=files;
    return loaded[index];
}


std::int32_t EffectInf::select_handle_slot() {
    for (std::int32_t attempt = 0; attempt < 1024; ++attempt) {
        const auto previous = handle_cursor;
        ++handle_cursor;
        handle_cursor %= 1024;
        auto& entries = handles;
        auto& entry = entries[handle_cursor];
        if (entry.matches_value(0)) return previous;
        auto& current = handles;
        if (!current[handle_cursor].missing()) return previous;
    }
    return -1;
}


std::uint32_t EffectInf::publish_handle(std::uint32_t handle) {
    const auto slot = select_handle_slot();
    if (slot == -1 || slot >= 1024) return 0;
    auto& entries = handles;
    entries[slot].handle.value = handle;
    return static_cast<std::uint32_t>(slot) | 0x80000000u;
}

namespace th20 {
std::int32_t PlayerRecord::starting_configuration(std::int32_t index) {
    switch(index) {
    case stone_role::main:
    default:return main_stone_value();
    case stone_role::unfocused:return unfocused_stone_value();
    case stone_role::focused:return focused_stone_value();
    case stone_role::passive:return passive_stone_value();
    }
}
std::int32_t PlayerRecord::main_stone_value() {return main_stone;}
std::int32_t PlayerRecord::passive_stone_value() {return passive_stone;}
void SprtInf::set_position(const FVector& value) {entity_position=value;}
void SprtInf::stop() {
    base.instruction_offset=-1;
    base.flags.visibility_bits.visible=0;
}

} // namespace th20

void StoneMenuInf::enable() { TaskInf::enable(); }
th20::SprtGroupInf* StoneMenuInf::animation_file() { return file; }
bool StoneMenuInf::visible_nonzero() { return visible != 0; }
bool StoneMenuInf::visible_is_3() { return visible == 3; }

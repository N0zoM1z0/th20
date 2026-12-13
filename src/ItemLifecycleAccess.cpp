#include "ItemResourceOwners.hpp"
#include "Context.hpp"
#include "PlayerRecord.hpp"
#include "Animation.hpp"

namespace th20 {
EffectAnimationHandle::EffectAnimationHandle() noexcept {}
bool EffectAnimationHandle::matches_value(std::uint32_t input) { return handle.value == input; }
bool EffectAnimationHandle::missing() { return handle.resolve() == nullptr; }
StoneMenuInfo* stone_menu_info() {return process_stone_menu;}
EffectInfo* Context::effect_info() {return object_20;}
} // namespace th20

using namespace th20;

AnimationFile* EffectInf::animation_file(std::int32_t index) {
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
    case 0:
    default:return field_0c_value();
    case 1:return field_14_value();
    case 2:return field_10_value();
    case 3:return field_18_value();
    }
}
std::int32_t PlayerRecord::field_0c_value() {return field_0c;}
std::int32_t PlayerRecord::field_18_value() {return field_18;}
void Animation::set_position(const Vector3& value) {vector_5bc=value;}
void Animation::stop() {
    base.field_28=-1;
    base.flags.bits_02.bit_10=0;
}

} // namespace th20

void StoneMenuInf::enable() { TaskInfo::enable(); }
th20::AnimationFile* StoneMenuInf::animation_file() { return file; }
bool StoneMenuInf::visible_nonzero() { return visible != 0; }
bool StoneMenuInf::visible_is_3() { return visible == 3; }

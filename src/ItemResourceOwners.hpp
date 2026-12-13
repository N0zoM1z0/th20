#pragma once
#include "AnimationFile.hpp"
#include "AnimationHandle.hpp"
#include "Cursor.hpp"
#include "Context.hpp"
#include "Timer.hpp"
#include "EffectParameters.hpp"
#include "SceneResources.hpp"
#include "TaskInfo.hpp"
#include "Worker.hpp"
#include <array>

namespace th20 {
// Native storage corroborated by constructors, array strides and deleting sizes.
// Effect handle composition follows the native four-byte storage.
struct EffectAnimationHandle {
    AnimationHandle handle;
    EffectAnimationHandle() noexcept;
    bool matches_value(std::uint32_t input);
    bool missing();
};
static_assert(sizeof(EffectAnimationHandle)==4);
} // namespace th20

class EffectInf : public th20::TaskInfo {
public:
    std::array<th20::AnimationFile*,3> files;
    std::int32_t field_1c, handle_cursor, field_24;
    th20::Worker worker;
    std::uint32_t ready;
    std::array<th20::EffectAnimationHandle,1024> handles;
    std::array<th20::EffectRequest,1024> requests;
    std::int32_t view_index;
    th20::Context* context;
    EffectInf() noexcept;
    ~EffectInf() override;
    std::int32_t initialize(std::int32_t index);
    std::int32_t load_files();
    void select_context(std::int32_t index);
    std::int32_t draw();
    void reset_requests();
    void wait_until_ready();
    th20::AnimationFile* animation_file(std::int32_t index);
    std::int32_t select_handle_slot();
    std::uint32_t spawn_script(std::int32_t file_index, std::int32_t script,
                               const th20::Vector3& position, float rotation);
    std::uint32_t publish_handle(std::uint32_t handle);
    // Native 108-byte scheduled effect spawn from a position view.
    std::uint32_t spawn_effect_at_position(std::int32_t kind, const th20::Vector3& position,
                                           th20::Animation* existing_animation);
    // Native scheduler returns void. The final pointer selects an existing
    // animation for the later deferred creator (null means spawn new).
    // Process 1024 animation handles and all 1024 scheduled effect requests.
    // The native frame tick returns 1, independently from queue_effect().
    std::int32_t process_queued_effects();
    void queue_effect(std::int32_t delay_frames, std::int32_t kind,
                      const th20::EffectParameters& parameters, th20::Animation* existing_animation);
    th20::AnimationHandle spawn_effect(std::int32_t kind, const th20::EffectParameters& parameters,
                                 th20::Animation* existing_animation);
    // Alternate original effect spawn: flag-4 AnimationFile creation and
    // the same callback table, but no recursive Animation flag setting.
    th20::AnimationHandle spawn_effect_variant(std::int32_t kind,
                                         const th20::EffectParameters* parameters,
                                         th20::Animation* existing_animation);
    // Nonzero once the effect files are loaded (+0x38; folded getter 0x00438520).
    std::uint32_t ready_value();
};
namespace th20 {
using EffectInfo = ::EffectInf;
} // namespace th20

// Native RTTI names the scene owner in the global namespace.
class StoneMenuInf : public th20::TaskInfo {
public:
    th20::AnimationFile* file;
    std::int32_t visible;
    th20::Timer age;
    th20::Cursor category, selection;
    std::int32_t saved_selection;
    th20::AnimationHandle handle_c4, handle_c8, handle_cc, handle_d0, handle_d4;
    th20::AnimationHandle handle_d8, handle_dc, handle_e0, handle_e4;
    th20::Vector3 selection_position;
    char names[88][256];
    char descriptions[88][5][256];
    std::int32_t state;
    std::uint8_t field_210f8;
    std::int32_t view_index;
    th20::Context* context;
    StoneMenuInf();
    ~StoneMenuInf() override;
    std::int32_t initialize(std::int32_t view);
    void select_context(std::int32_t view);
    void enable() override;
    std::int32_t update();
    std::int32_t draw();
    void transition(std::int32_t mode);
    void set_preview_character(std::int32_t character);
    th20::AnimationFile* animation_file();
    bool visible_nonzero();
    bool visible_is_3();
    // Name of a stone; each stone owns four consecutive name rows.
    char* stone_name(std::int32_t stone);
    // Menu page derived from the +0x210F4 state (0x0051BB90).
    std::int32_t page();
    // Releases the menu handles and resets the visible and state words.
    void close();
    void retire_immediately();
};

namespace th20 {
extern StoneMenuInfo* process_stone_menu;
std::int32_t __cdecl stone_menu_update_callback(void* owner);
std::int32_t __cdecl stone_menu_draw_callback(void* owner);
StoneMenuInfo* stone_menu_info();
#if defined(_M_IX86)
static_assert(sizeof(EffectInfo)==0x13044);
static_assert(offsetof(EffectInfo,files)==0x10);
static_assert(offsetof(EffectInfo,field_1c)==0x1c);
static_assert(offsetof(EffectInfo,handle_cursor)==0x20);
static_assert(offsetof(EffectInfo,worker)==0x28);
static_assert(offsetof(EffectInfo,requests)==0x103c);
static_assert(sizeof(StoneMenuInfo)==0x21104);
static_assert(offsetof(StoneMenuInfo,category)==0x28);
static_assert(offsetof(StoneMenuInfo,handle_c4)==0xc4);
static_assert(offsetof(StoneMenuInfo,handle_dc)==0xdc);
static_assert(offsetof(StoneMenuInfo,handle_e4)==0xe4);
static_assert(offsetof(StoneMenuInfo,selection_position)==0xe8);
static_assert(offsetof(StoneMenuInfo,names)==0xf4);
static_assert(offsetof(StoneMenuInfo,descriptions)==0x58f4);
static_assert(offsetof(StoneMenuInfo,state)==0x210f4);
#endif
}

#pragma once
// Native TitleInf from game/title.cpp: the title-screen task (0x5978 bytes,
// vtable 0x574FBC). Only the members its reconstructed methods use are typed;
// the remaining storage is kept as unreviewed bytes.
#include "AnimationHandle.hpp"
#include "Cursor.hpp"
#include "TaskInfo.hpp"
#include "Timer.hpp"
#include <array>
#include <cstddef>
#include <cstdint>

namespace th20 {

class AnimationFile;

class TitleInf : public TaskInfo {
public:
    AnimationFile* animation_file;
    std::uint32_t field_14;
    std::int32_t mode;
    std::int32_t previous_mode;
    std::int32_t substate;
    // Four menu cursors, constructed in order by Cursor::Cursor (0x004AEF00).
    Cursor cursor_24, cursor_70, cursor_bc, cursor_108;
    Timer mode_timer;
    std::array<AnimationHandle, 139> handles;
    std::uint8_t unresolved_390[0x55E8];

    ~TitleInf() override;
    void enable() override;
    std::int32_t update_frame();
    std::int32_t draw_frame();

    void set_mode(std::int32_t next);
    void set_substate(std::int32_t next);
    void spawn_handle(std::int32_t slot);
    void interrupt_and_clear_handle(std::int32_t slot);
    void interrupt_handle(std::int32_t slot, std::int32_t event);
    void retire_handle(std::int32_t slot);
    void send_event_2(std::int32_t slot);
    void send_event_3(std::int32_t slot);
    void send_event(std::int32_t slot, std::int32_t event);
    std::int32_t handle_alive(std::int32_t slot);
    AnimationHandle find_child(std::int32_t slot, std::int32_t identifier);
    void release_title_file();
};

#if defined(_M_IX86)
static_assert(offsetof(TitleInf, animation_file) == 0x10);
static_assert(offsetof(TitleInf, mode) == 0x18);
static_assert(offsetof(TitleInf, previous_mode) == 0x1C);
static_assert(offsetof(TitleInf, substate) == 0x20);
static_assert(offsetof(TitleInf, cursor_24) == 0x24);
static_assert(offsetof(TitleInf, cursor_108) == 0x108);
static_assert(offsetof(TitleInf, mode_timer) == 0x154);
static_assert(offsetof(TitleInf, handles) == 0x164);
static_assert(sizeof(TitleInf) == 0x5978);
#endif

// FunctionChain callbacks registered for the title task.
std::int32_t __cdecl title_update_callback(void* title);
std::int32_t __cdecl title_draw_callback(void* title);

} // namespace th20

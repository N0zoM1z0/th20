#pragma once
#include "TaskInfo.hpp"
#include "Cursor.hpp"
#include "Timer.hpp"
#include "Vector3.hpp"

namespace th20 {
class OptionTaskInf : public TaskInf {
public:
    std::uint32_t unread_task_word = 0;
    Cursor cursor;
    Timer timer;
    FVector position;
    Timer shake_timer;
    Timer flash_timer;
    std::uint32_t opened_from_pause = 0;
    std::int32_t state = 0;

    OptionTaskInf() noexcept;
    ~OptionTaskInf() override;
    void enable() override;
    std::int32_t initialize(const FVector* position);
    std::int32_t update();
    std::int32_t draw();
    void change_state(std::int32_t value);
    void apply_volume();
    void set_opened_from_pause(std::int32_t value);
};
extern OptionTaskInf* current_option;
OptionTaskInf* create_option_task(const FVector* position);

#if defined(_M_IX86)
static_assert(sizeof(OptionTaskInf) == 0xa4);
static_assert(offsetof(OptionTaskInf, cursor) == 0x14);
static_assert(offsetof(OptionTaskInf, timer) == 0x60);
static_assert(offsetof(OptionTaskInf, position) == 0x70);
static_assert(offsetof(OptionTaskInf, shake_timer) == 0x7c);
static_assert(offsetof(OptionTaskInf, flash_timer) == 0x8c);
static_assert(offsetof(OptionTaskInf, opened_from_pause) == 0x9c);
static_assert(offsetof(OptionTaskInf, state) == 0xa0);
#endif
}

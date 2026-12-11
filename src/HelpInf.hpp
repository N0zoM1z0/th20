#pragma once
#include "TaskInfo.hpp"
#include "Cursor.hpp"
#include "Timer.hpp"
#include "AnimationHandle.hpp"
#include "Vector3.hpp"

namespace th20 {
class AnimationFile;
class HelpInf : public TaskInfo {
public:
    std::int32_t state = 0;
    Timer timer;
    Cursor cursor;
    AnimationHandle animations[14];
    std::int32_t finished_flag = 0;
    float image_x = 0.0f;
    AnimationFile* file = nullptr;
    std::uint8_t* image_bytes = nullptr;
    std::int32_t phase = 0;
    char image_name[128]{};
    std::int32_t image_size = 0;

    HelpInf() noexcept;
    ~HelpInf() override;
    void enable() override;
    std::int32_t initialize();
    std::int32_t update();
    std::int32_t draw();
    void select_entry(std::int32_t index);
    void interrupt_entry(std::int32_t index);
    void deselect_entry(std::int32_t index);
    void page_transition(std::int32_t index, std::int16_t event);
    void spawn_entry(std::int32_t index, const Vector3& position);
    void set_image_x(float value);
    std::int32_t finished();
};
extern HelpInf* current_help;
HelpInf* create_help_task();
#if defined(_M_IX86)
static_assert(sizeof(HelpInf)==0x140);
static_assert(offsetof(HelpInf,timer)==0x14);
static_assert(offsetof(HelpInf,cursor)==0x24);
static_assert(offsetof(HelpInf,animations)==0x70);
static_assert(offsetof(HelpInf,finished_flag)==0xa8);
static_assert(offsetof(HelpInf,image_x)==0xac);
static_assert(offsetof(HelpInf,file)==0xb0);
static_assert(offsetof(HelpInf,image_name)==0xbc);
static_assert(offsetof(HelpInf,image_size)==0x13c);
#endif
}

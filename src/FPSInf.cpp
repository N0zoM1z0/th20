#include "SystemProtocol.hpp"
#include "FPSInf.hpp"
#include "Session.hpp"
#include "TextLine.hpp"
#include "Graphics.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "FunctionChainController.hpp"
#include "EclDiagnostic.hpp"
#include <charconv>

namespace th20 {
FPSInf* current_fps;
bool PlayerTable::display_fps() const { return false; }

void AsciiInf::render_number(const FVector& position, float value, std::string_view suffix, int precision) {
    char* buffer = next_text_buffer();
    auto result = std::to_chars(&buffer[0], &buffer[255], value, std::chars_format::fixed, precision);
    suffix.copy(result.ptr, suffix.size());
    result.ptr[suffix.size()] = '\0';
    enqueue_text(position);
}

std::int32_t __cdecl fps_draw_callback(void* owner) {
    return static_cast<FPSInf*>(owner)->draw();
}

FPSInf* create_fps_task() {
    auto* task = process_allocator->allocate_object<FPSInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\fps.cpp:61 FPSInf");
    if (!task) return nullptr;
    if (task->initialize() != 0) goto failed;
    return task;
failed:
    if (task) {
        process_allocator->release_object(static_cast<TaskInf*>(task));
        task = nullptr;
    }
    return nullptr;
}
}

using namespace th20;

FPSInf::FPSInf() noexcept
    : unread_task_word(0), last_timestamp(0), slow_frame_count(0), sample_count(0),
      presented_frame_total(0), expected_frame_total(0), estimated_fps_value(0), unread_time(0), second_unread_time(0) {
    ecl_diagnostic_hint("initialize FPSInf\n");
    current_fps = this;
    reset_time_slot(0);
}

FPSInf::~FPSInf() {
    ecl_diagnostic_hint("shutdown FPSInf\n");
    process_chain->remove(draw_node);
    current_fps = nullptr;
}

void FPSInf::enable() {
    update_node->enable();
    draw_node->enable();
}

std::int32_t FPSInf::initialize() {
    draw_node = register_draw(draw_priority::fps, fps_draw_callback, this);
    return 0;
}

std::int32_t FPSInf::draw() {
    if ((process_graphics.next_scene_value() != scene::ending && process_graphics.next_scene_value() != scene::title) ||
        player_table().display_fps()) {
        const float fps = estimated_fps_value;
        if (current_ascii) {
            current_ascii->set_color(fps < 30.0f ? 0xff5050ffu : fps < 40.0f ? 0xffa0a0ffu : 0xffffffffu);
            FVector position(588.0f, 470.0f, 0.0f);
            current_ascii->set_font(1);
            { current_ascii->render_number(position, static_cast<float>(fps + 0.05), "fps", 1); }
            current_ascii->set_color(0xffffffffu);
            current_ascii->set_font(0);
        }
    }
    return chain_action::continue_chain;
}

double FPSInf::set_expected_frame_total(double value) {
    expected_frame_total = value;
    return value;
}
double FPSInf::set_presented_frame_total(double value) {
    presented_frame_total = value;
    return value;
}

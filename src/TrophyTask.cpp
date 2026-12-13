#include "TrophyInf.hpp"
#include "TrophyText.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "NativeRendererFormattedTextView.hpp"
#include "AnimationFile.hpp"
#include "ProgressSaveManager.hpp"
#include "DiagnosticLog.hpp"
#include "SoundInf.hpp"

namespace th20 {
TrophyInf* current_trophy;
extern const char trophy_load_failure[];
const char* trophy_unlocked_caption = "の実績を手に入れた";
void release_scene_task_4217c0(void* task);

void TrophyQueue::enqueue(std::int32_t value) { values.push_back(value); }
std::uint32_t TrophyQueue::count() const { return values.size(); }
std::uint32_t TrophyQueue::count_forward() const { return count(); }
std::int32_t TrophyQueue::take(std::uint32_t index) {
    if (values.size() <= index) return 0;
    const auto result = values[index];
    values.erase(static_cast<const std::pmr::deque<std::int32_t>::const_iterator&>(values.begin() + index));
    return result;
}

void ProgressSaveManager::unlock_trophy(std::int32_t id) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    metadata().trophies.at(id) = 1;
    update_metadata();
}

std::int32_t __cdecl trophy_update_callback(void* owner) {
    return static_cast<TrophyInf*>(owner)->update();
}

std::int32_t __cdecl trophy_draw_callback(void* owner) { return static_cast<TrophyInf*>(owner)->draw(); }

TrophyInf* show_ending_trophy(std::int32_t id) {
    if (progress_save_manager_5c6108->trophy_unlocked(id)) return nullptr;
    progress_save_manager_5c6108->unlock_trophy(id);
    if (current_trophy) {
        current_trophy->enqueue(id);
        return current_trophy;
    }
    auto* task = process_allocator->allocate_object<TrophyInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\trophy.cpp:181 TrophyInf");
    if (!task) return nullptr;
    if (task->initialize(id) != 0) goto failed;
    return task;
failed:
    if (task) {
        process_allocator->release_object(task);
        task = nullptr;
    }
    return nullptr;
}

} // namespace th20

using namespace th20;

TrophyInf::TrophyInf() noexcept : file(nullptr), previous_mode(0), mode(0), substate(0) {
    ecl_diagnostic_hint("initialize TrophyInf\n");
    current_trophy = this;
}

TrophyInf::~TrophyInf() {
    ecl_diagnostic_hint("shutdown TrophyInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    current_trophy = nullptr;
}

void TrophyInf::enable() { update_node->enable(); draw_node->enable(); }

std::int32_t TrophyInf::draw() { return 1; }

void TrophyInf::enqueue(std::int32_t id) { queue.enqueue(id); }

void TrophyInf::set_mode(std::int32_t next) {
    previous_mode = mode;
    mode = next;
    substate = 0;
    timer = 0;
}

std::int32_t TrophyInf::initialize(std::int32_t id) {
    auto* loaded = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->find_or_load_file_44eb30(20, "trophy.anm");
    file = loaded;
    if (!loaded) {
        report_log_message(&diagnostic_log, trophy_load_failure);
        return -1;
    }
    update_node = register_update(17, trophy_update_callback, this);
    draw_node = register_draw(93, trophy_draw_callback, this);
    queue.enqueue(id);
    set_mode(0);
    return 0;
}

std::int32_t TrophyInf::update() {
    switch (mode) {
    case 0:
        if (queue.count_forward()) {
            const auto id = queue.take(0);
            set_mode(1);
            panel = file->spawn_flag4("trophy", 0, nullptr);
            title = file->spawn_flag4("trophy", 7, nullptr);
            caption = file->spawn_flag4("trophy", 8, nullptr);
            reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_centered_text_44add0(
                title.resolve(), 0x80c0c0, 0, 2, 0, 0, [] {}, "『%s』",
                trophy_text::decode(trophy_text::messages[id].title));
            reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_centered_text_44add0(
                caption.resolve(), 0x80c0c0, 0, 2, 0, 0, [] {}, trophy_unlocked_caption);
            process_sound.request_effect(79, 0);
        }
        [[fallthrough]];
    case 1:
        if (timer.at_least(240)) {
            if (queue.count_forward()) set_mode(0);
            else set_mode(2);
        }
        break;
    case 2:
        panel.retire();
        title.retire();
        caption.retire();
        release_scene_task_4217c0(this);
        return 1;
    }
    timer++;
    return 1;
}

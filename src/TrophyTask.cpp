#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "TrophyInf.hpp"
#include "TrophyText.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationFile.hpp"
#include "ProgressSaveManager.hpp"
#include "DiagnosticLog.hpp"
#include "SoundInf.hpp"

namespace th20 {
TrophyInf* current_trophy;
extern const char trophy_load_failure[];
const char* trophy_unlocked_caption = "の実績を手に入れた";
void release_scene_task(void* task);

void TrophyQueue::enqueue(std::int32_t value) { values.push_back(value); }
std::uint32_t TrophyQueue::count() const { return values.size(); }
std::uint32_t TrophyQueue::count_forward() const { return count(); }
std::int32_t TrophyQueue::take(std::uint32_t index) {
    if (values.size() <= index) return 0;
    const auto result = values[index];
    values.erase(static_cast<const std::pmr::deque<std::int32_t>::const_iterator&>(values.begin() + index));
    return result;
}

void ScoreInf::unlock_trophy(std::int32_t id) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    metadata().trophies.at(id) = 1;
    update_metadata();
}

std::int32_t __cdecl trophy_update_callback(void* owner) {
    return static_cast<TrophyInf*>(owner)->Calc();
}

std::int32_t __cdecl trophy_draw_callback(void* owner) { return static_cast<TrophyInf*>(owner)->draw(); }

TrophyInf* show_ending_trophy(std::int32_t id) {
    if (progress_save_manager->trophy_unlocked(id)) return nullptr;
    progress_save_manager->unlock_trophy(id);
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

std::int32_t TrophyInf::draw() { return chain_action::continue_chain; }

void TrophyInf::enqueue(std::int32_t id) { queue.enqueue(id); }

void TrophyInf::set_mode(std::int32_t next) {
    previous_mode = mode;
    mode = next;
    substate = 0;
    timer = 0;
}

std::int32_t TrophyInf::initialize(std::int32_t id) {
    auto* loaded = current_animation_pool->find_or_load_file(20, "trophy.anm");
    file = loaded;
    if (!loaded) {
        report_log_message(&diagnostic_log, trophy_load_failure);
        return -1;
    }
    update_node = register_update(update_priority::trophy, trophy_update_callback, this);
    draw_node = register_draw(draw_priority::trophy, trophy_draw_callback, this);
    queue.enqueue(id);
    set_mode(trophy_mode::dequeue);
    return 0;
}

std::int32_t TrophyInf::Calc() {
    switch (mode) {
    case trophy_mode::dequeue:
        if (queue.count_forward()) {
            const auto id = queue.take(0);
            set_mode(trophy_mode::showing);
            panel = file->spawn_secondary("trophy", 0, nullptr);
            title = file->spawn_secondary("trophy", 7, nullptr);
            caption = file->spawn_secondary("trophy", 8, nullptr);
            current_animation_pool->draw_centered_text(
                title.resolve(), 0x80c0c0, 0, 2, 0, 0, [] {}, "『%s』",
                trophy_text::decode(trophy_text::messages[id].title));
            current_animation_pool->draw_centered_text(
                caption.resolve(), 0x80c0c0, 0, 2, 0, 0, [] {}, trophy_unlocked_caption);
            process_sound.request_effect(sound_effect::trophy_unlock, 0);
        }
        [[fallthrough]];
    case trophy_mode::showing:
        if (timer.at_least(240)) {
            if (queue.count_forward()) set_mode(trophy_mode::dequeue);
            else set_mode(trophy_mode::finished);
        }
        break;
    case trophy_mode::finished:
        panel.retire();
        title.retire();
        caption.retire();
        release_scene_task(this);
        return chain_action::continue_chain;
    }
    timer++;
    return chain_action::continue_chain;
}

#include "PauseInf.hpp"
#include "ProgressSaveManager.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
#include <cstring>

namespace th20 {
extern const char* name_entry_characters;

void PlayerTable::set_stage_unclamped(std::int32_t value) {
    field_1f4 = value;
}

void Session::set_stage_unclamped(std::int32_t value) {
    table.set_stage_unclamped(value);
}

void ProgressProfile::record_current_practice_score() {
    if (practice[session.mode()][session.clamped_field_1f4() - 1].score < session.current_score()) {
        practice[session.mode()][session.clamped_field_1f4() - 1].score = session.current_score();
    }
}

} // namespace th20

using namespace th20;

void PauseInf::prepare_name_entry() {
    if (session.field_70_is_two()) {
        field_e4 = 1;
        return;
    } else if (session.field_70_nonzero()) {
        progress_save_manager_5c6108->primary_profile()->record_current_practice_score();
        field_e4 = 1;
        return;
    }
    if (session.clamped_field_1f4() == 7 && field_e0 != 0)
        session.set_stage_unclamped(9);
    const std::int32_t rank = progress_save_manager_5c6108->primary_profile()->insert_current_score();
    if (session.clamped_field_1f4() == 9 && field_e0 != 0)
        session.set_stage_unclamped(7);
    if (rank >= 0) {
        menu_cursor.set_count(25);
        menu_cursor.set_wrapping(1);
        menu_cursor = rank;
        name_cursor = 0;
        name_cursor.set_count(std::strlen(name_entry_characters));
        name_cursor.set_wrapping(1);
        strcpy_s(replay_name, 9, progress_save_manager_5c6108->metadata().name);
        name_length = 0;
        if (std::strcmp(replay_name, "        ") != 0) name_cursor.prev();
        std::int32_t length = 8;
        for (; length > 0; --length) {
            if (replay_name[length - 1] != ' ') break;
        }
        name_length = length;
        field_e4 = 0;
    } else {
        field_e4 = 1;
    }
}

namespace th20 {

void SoundInf::queue_resume_music() {
    enqueue(7, 0, "UnPause");
}
} // namespace th20

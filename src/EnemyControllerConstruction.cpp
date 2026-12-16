#include "EnemyController.hpp"
#include "EclDiagnostic.hpp"

using namespace th20;

EnemyCtrlInf::EnemyCtrlInf() noexcept
    : unread_word_after_names(0), nonboss_collision_disabled(0), countdown_active(0), script_shared_word(0),
      animation_files{}, loader(nullptr), iteration_cursor(0), enemy_count(0),
      player_index(0), context(nullptr) {
    ecl_diagnostic_hint("initialize EnemyCtrlInf\n");
    advance_generation();
}

#include "HudGauge.hpp"
#include "StageDefinition.hpp"
#include "Session.hpp"
#include "AnimationFile.hpp"
#include "BulletCollisionHandle.hpp"

namespace th20 {
void FrontInf::ensure_boss_profile_marker() {
    if (!bullet_animation_handle_valid(boss_profile_marker)) {
        std::int32_t script = 150;
        if (session.clamped_chapter() >= 41) {
            if (current_stage_definition->animation_groups[0].profile_marker >= 0)
                script += current_stage_definition->animation_groups[0].profile_marker;
            else
                script = -1;
        } else {
            if (current_stage_definition->animation_groups[1].profile_marker >= 0)
                script += current_stage_definition->animation_groups[1].profile_marker;
            else
                script = -1;
        }
        if (script >= 0) {
            SprtGroupInf* file = front_file;
            boss_profile_marker = file->spawn(nullptr, script, -1, nullptr);
        }
    }
}
} // namespace th20

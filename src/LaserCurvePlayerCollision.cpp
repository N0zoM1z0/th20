#include "GameplayProtocol.hpp"
#include "LaserCurveInf.hpp"
#include "LaserRuntimeState.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "Player.hpp"

namespace th20 {

std::int32_t LaserCurveInf::check_player_collision(std::int32_t mode) {
    LaserHitDataInf* record = hit_data;
    struct RecordSelection {
        std::int32_t index;
        const LaserHitDataInf* grazed_record;
        std::int32_t collision;
    } selection;
    selection.grazed_record = record;
    if (((flags >> laser_flag::hit_records_built_bit) & 1u) == 0)
        build_hit_records(nullptr);
    if (hit_count == 0)
        return 0;
    FVector center;
    FVector player_position;
    FVector selected_player_position;
    std::int32_t found_graze = 0;
    for (selection.index = 0; selection.index < static_cast<std::int32_t>(hit_count); ++selection.index) {
        center = record->center;
        selection.collision = context->player()->collision_rectangle_circle(
            center, record->angle, record->size.y, record->size.x, mode);
        if (selection.collision == 2)
            player_position = context->player()->position_ref();
        if (selection.collision == 1) {
            FVector size(32.0f, 32.0f, 0.0f);
            cancel_rectangle(context->player()->position_ref(), size, 0.0f, 0, 1);
        } else if (selection.collision == 2 && found_graze == 0) {
            found_graze = 1;
            selection.grazed_record = record;
            selected_player_position = player_position;
        } else {
            graze_frames = 0;
        }
        ++record;
    }
    if (found_graze != 0 && graze_timer % 8 == 0) {
        FVector nearest;
        geometry::nearest_width_segment(selection.grazed_record->center,
            selection.grazed_record->size.x, selection.grazed_record->angle,
            selected_player_position, nearest);
        context->player()->record_bullet_graze(nearest, graze_color);
        ++graze_frames;
    }
    graze_timer++;
    return 0;
}
} // namespace th20

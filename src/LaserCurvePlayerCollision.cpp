#include "LaserCurveInf.hpp"
#include "LaserRuntimeState.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "Player.hpp"

namespace th20 {
extern const float native_32;

std::int32_t LaserCurveInf::check_player_collision(std::int32_t mode) {
    LaserRuntimeState* record = runtime_state_6d8;
    struct RecordSelection {
        std::int32_t index;
        const LaserRuntimeState* grazed_record;
        std::int32_t collision;
    } selection;
    selection.grazed_record = record;
    if (((flags >> 6) & 1u) == 0)
        build_hit_records(nullptr);
    if (field_6e0 == 0)
        return 0;
    Vector3 center;
    Vector3 player_position;
    Vector3 selected_player_position;
    std::int32_t found_graze = 0;
    for (selection.index = 0; selection.index < static_cast<std::int32_t>(field_6e0); ++selection.index) {
        center = record->vector_00;
        selection.collision = context->player()->collision_rectangle_circle(
            center, record->field_24, record->vector_18.y, record->vector_18.x, mode);
        if (selection.collision == 2)
            player_position = context->player()->position_ref();
        if (selection.collision == 1) {
            Vector3 size(native_32, native_32, 0.0f);
            cancel_rectangle(context->player()->position_ref(), size, 0.0f, 0, 1);
        } else if (selection.collision == 2 && found_graze == 0) {
            found_graze = 1;
            selection.grazed_record = record;
            selected_player_position = player_position;
        } else {
            field_6d4 = 0;
        }
        ++record;
    }
    if (found_graze != 0 && timer_38 % 8 == 0) {
        Vector3 nearest;
        geometry::nearest_width_segment(selection.grazed_record->vector_00,
            selection.grazed_record->vector_18.x, selection.grazed_record->field_24,
            selected_player_position, nearest);
        context->player()->record_bullet_graze(nearest, field_6d0);
        ++field_6d4;
    }
    timer_38++;
    return 0;
}
} // namespace th20

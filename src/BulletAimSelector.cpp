#include "BulletAimSelector.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "Enemy.hpp"
#include "Session.hpp"
#include "CollisionGeometry.hpp"
#include "GameRandom.hpp"
#include "Angle.hpp"

namespace th20 {
extern GameRandom script_random;
// Seven original native immutable float boundaries; true values are
// -999990, 999990, 1999990, 2999990, 3999990, 4999990 and pi.
// They remain external data until game startup/global ownership is resolved.

float select_bullet_aim(std::int32_t view_index, float fixed_angle,
                        const Vector3& position, float direction_code,
                        float deviation) {
    if (deviation <= (-9.9999e+05f))
        deviation = 3.1415927f;

    // The original nested conditional expression preserves its float
    // intermediate-return slots and the native NaN/threshold comparisons.
    return direction_code <= (-9.9999e+05f)
        ? fixed_angle
        : ((direction_code >= 9.9999e+05f &&
            direction_code < 1.99999e+06f)
            ? player(view_index)->direction_to(position) + deviation
            : (direction_code >= 2.99999e+06f &&
               direction_code < 3.99999e+06f)
                ? player(view_index)->direction_to(position)
                      + script_random.signed_unit() * deviation
                : (direction_code >= 3.99999e+06f &&
                   direction_code < 4.99999e+06f)
                    ? script_random.signed_unit() * deviation
                          + fixed_angle
                    : (direction_code >= 4.99999e+06f
                        ? geometry::direction_xy(
                              position,
                              enemy_controller(view_index)->selected(0)->position_ref())
                        : direction_code));
}
} // namespace th20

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
// Direction codes select the aim mode by band:
//   <= -999990            fixed angle
//   [999990, 1999990)     at the player, plus deviation
//   [2999990, 3999990)    at the player, plus random deviation
//   [3999990, 4999990)    fixed angle, plus random deviation
//   >= 4999990            at the selected enemy
//   otherwise             the code itself is the angle
// A deviation <= -999990 means pi.

float select_bullet_aim(std::int32_t view_index, float fixed_angle,
                        const FVector& position, float direction_code,
                        float deviation) {
    if (deviation <= (-9.9999e+05f))
        deviation = 3.1415927f;

    // Written as one nested conditional; the evaluation order and NaN
    // behaviour of the comparisons depend on it.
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

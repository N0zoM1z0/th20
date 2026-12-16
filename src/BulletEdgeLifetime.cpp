// Edge lifetime (command slot 11): when the bullet leaves the screen, cast a ray to find
// the edge it crossed.
#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
#include "Bullet.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "BulletWrapBounds.hpp"
#include "BulletEdgeLifetimeGeometry.hpp"
#include "BulletRayMath.hpp"

namespace th20 {

// Writes only x and y. Shares its entry point (0x00439330) with the FVector
// polar function.
void polar2(Vector2& result, float angle, float length);

std::int32_t Bullet::advance_edge_lifetime() {
    commands.at(11).timer--;
    if (commands.at(11).duration_or_count != 0) {
        const float height = animation->sprite_data()->height;
        const float width = animation->sprite_data()->width;
        if (bullet_wrap_outside(position, width, height)) {
            Vector2 corner;
            Vector2 direction;
            float crossed[4]{};
            float projected[4]{};
            polar2(direction, static_cast<float>(angle), 1.0f);
            // Half-screen extents; the original stores them but never
            // reads them back.
            const float screen_half_width = constants::three_hundred_eighty_four;
            const float screen_half_height = constants::four_hundred_forty_eight;

            corner.x = (constants::negative_three_hundred_eighty_four - animation->sprite_data()->width) / constants::two - position.x;
            corner.y = (constants::four_hundred_forty_eight / constants::two + (constants::negative_four_hundred_forty_eight - animation->sprite_data()->height) / constants::two) - position.y;
            normalize_vector2(corner,corner);
            crossed[0] = cross_components(direction,corner);
            projected[0] = dot_components(direction,corner);

            corner.x = (constants::three_hundred_eighty_four + animation->sprite_data()->width) / constants::two - position.x;
            corner.y = (constants::four_hundred_forty_eight / constants::two + (constants::negative_four_hundred_forty_eight - animation->sprite_data()->height) / constants::two) - position.y;
            normalize_vector2(corner,corner);
            crossed[1] = cross_components(direction,corner);
            projected[1] = dot_components(direction,corner);

            corner.x = (constants::negative_three_hundred_eighty_four - animation->sprite_data()->width) / constants::two - position.x;
            corner.y = (constants::four_hundred_forty_eight / constants::two + (constants::four_hundred_forty_eight + animation->sprite_data()->height) / constants::two) - position.y;
            normalize_vector2(corner,corner);
            crossed[2] = cross_components(direction,corner);
            projected[2] = dot_components(direction,corner);

            corner.x = (constants::three_hundred_eighty_four + animation->sprite_data()->width) / constants::two - position.x;
            corner.y = (constants::four_hundred_forty_eight / constants::two + (constants::four_hundred_forty_eight + animation->sprite_data()->height) / constants::two) - position.y;
            normalize_vector2(corner,corner);
            crossed[3] = cross_components(direction,corner);
            projected[3] = dot_components(direction,corner);

            float last_negative = constants::negative_nine_hundred_ninety_nine;
            for (std::int32_t i = 0; i < 4; ++i) {
                if (crossed[i] <= 0.0f &&
                    last_negative < projected[i] &&
                    constants::zero <= projected[i]) {
                    last_negative = projected[i];
                }
            }
            float last_positive = constants::negative_nine_hundred_ninety_nine;
            for (std::int32_t i = 0; i < 4; ++i) {
                if (constants::zero <= crossed[i] &&
                    last_positive < projected[i] &&
                    constants::zero <= projected[i]) {
                    last_positive = projected[i];
                }
            }
            if (last_negative < constants::negative_nine_hundred_ninety_eight || last_positive < constants::negative_nine_hundred_ninety_eight) {
                command_flags.words.low &= ~bullet_command_flag::edge_lifetime;
                return 1;
            }
        }
    }
    if (commands.at(11).timer.at_most(0)) {
        command_flags.words.low &= ~bullet_command_flag::edge_lifetime;
        return 1;
    }
    return 0;
}
}

#include "GameplayProtocol.hpp"
#include "DamageRegion.hpp"
#include "CollisionGeometry.hpp"

namespace th20 {
HitInf::HitInf() noexcept : link(this), flags{},radius_a(0),radius_b(0),radius_growth(0),
    angle(),angular_velocity(0),dimensions(),motion(),timer(),identifier(),shot_id(0),damage(0),
    accumulated_damage(0),damage_limit(0),hit_interval(0),target(),cooldown(0),group(0),animation(),callback_index(0),
    sides(0),view_index(0),context(nullptr) {}

bool HitInf::intersects(const FVector* center,const Vector2* size,float direction,float radius) {
    using namespace geometry;
    if (flags.fields.kind==hit_shape::rectangle) {
        if (size) {
            if (rectangle_rectangle(motion.position_ref().x,motion.position_ref().y,dimensions.x,dimensions.y,
                                    angle,center->x,center->y,size->x,size->y,direction)) return true;
        } else {
            if (rectangle_circle(motion.position_ref().x,motion.position_ref().y,dimensions.x,dimensions.y,
                                 angle,center->x,center->y,radius)) return true;
        }
    } else if (flags.fields.kind==hit_shape::circle) {
        if (size) {
            if (rectangle_circle(center->x,center->y,size->x,size->y,direction,
                                 motion.position_ref().x,motion.position_ref().y,radius_a)) return true;
        } else {
            if ((radius_a+radius)*(radius_a+radius)>=squared_distance_xy(motion.position_ref(),*center)) return true;
        }
    } else if (flags.fields.kind==hit_shape::ellipse) {
        if (size) {
            if (rectangle_ellipse(center->x,center->y,size->x,size->y,direction,
                                  motion.position_ref().x,motion.position_ref().y,dimensions.x,dimensions.y,angle)) return true;
        } else {
            if (circle_ellipse(center->x,center->y,radius,motion.position_ref().x,motion.position_ref().y,
                               dimensions.x,dimensions.y,angle)) return true;
        }
    } else if (flags.fields.kind==hit_shape::regular_polygon) {
        if (size) {
            if (rectangle_regular_polygon(center->x,center->y,size->x,size->y,direction,
                 motion.position_ref().x,motion.position_ref().y,radius_a,angle,sides)) return true;
        } else {
            if (circle_regular_polygon(center->x,center->y,radius,motion.position_ref().x,motion.position_ref().y,
                                       radius_a,angle,sides)) return true;
        }
    } else if (flags.fields.kind==hit_shape::star) {
        if (size) {
            if (rectangle_star(center->x,center->y,size->x,size->y,direction,
                 motion.position_ref().x,motion.position_ref().y,radius_a,radius_b,angle,sides)) return true;
        } else {
            if (circle_star(center->x,center->y,radius,motion.position_ref().x,motion.position_ref().y,
                           radius_a,radius_b,angle,sides)) return true;
        }
    }
    return false;
}
FVector& HitInf::position() { return motion.position_ref(); }
Context* HitInf::context_value() { return context; }
bool HitInf::is_heap() { return (identifier.get()&0x01000000u)?true:false; }
void HitInf::set_position(const FVector& input) {
    Motion& state=motion;
    state.set_position(input);
}
std::uint32_t HitInf::configure_rectangle(const FVector& center,float width,float height,float direction,
                                               std::int32_t duration,std::int32_t input_damage) {
    flags.fields.active=1;
    flags.fields.kind=hit_shape::rectangle;
    flags.fields.bomb_damage=0;
    flags.fields.marks_enemy=0;
    motion.clear();
    set_position(center);
    dimensions.x=width;
    dimensions.y=height;
    angle=direction;
    angular_velocity=0;
    timer=duration;
    damage=input_damage;
    accumulated_damage=0;
    damage_limit=9999999;
    hit_interval=1;
    callback_index=0;
    target=0u;
    cooldown=0;
    group=0;
    return identifier.get();
}
std::uint32_t HitInf::configure_circle(const FVector& center,float radius,float value,
                                            std::int32_t duration,std::int32_t input_damage) {
    flags.fields.active=1;
    flags.fields.kind=hit_shape::circle;
    flags.fields.bomb_damage=0;
    flags.fields.marks_enemy=0;
    motion.clear();
    set_position(center);
    radius_a=radius;
    radius_growth=value;
    timer=duration;
    damage=input_damage;
    accumulated_damage=0;
    damage_limit=9999999;
    hit_interval=1;
    callback_index=0;
    target=0u;
    cooldown=0;
    group=0;
    return identifier.get();
}
}

namespace th20 {
void HitInf::update() {
    motion.update();
    radius_a += radius_growth;
    angle += angular_velocity;
    target = 0u;
    Timer& lifetime = timer;
    lifetime--;
    cooldown = static_cast<std::int32_t>(static_cast<std::uint32_t>(cooldown) - 1u);
    const Timer& remaining = timer;
    if (remaining.at_most(0)) retire();
}
} // namespace th20

#pragma once

#include "Angle.hpp"
#include "Animation.hpp"
#include "LaserParameters.hpp"

namespace th20 {

// Native CurveEquationInf: a 60-byte doubly linked path node.
// LaserCurveInf embeds the first node at +0x1330; the following word belongs to the enclosing Laser.
struct LaserCurvePathState {
    LaserCurvePathState* next;
    LaserCurvePathState* previous;
    float field_08, field_0c;
    std::uint32_t field_10;
    Vector3 vector_14;
    Vector3 vector_20;
    Angle angle_2c;
    float field_30, field_34, field_38;

    LaserCurvePathState() noexcept;
    void evaluate(Vector3& output, float& speed, float& direction, float time);
    void evaluate_at(Vector3& output, float& speed, float& direction,
                     const Vector3& input, float input_speed, float input_direction,
                     float time, std::int32_t step);
    void evaluate_step(Vector3& output, float& speed, float& direction,
                       const Vector3& input, float input_speed,
                       float input_direction, float time);
};
#if defined(_M_IX86)
static_assert(sizeof(LaserCurvePathState)==0x3c);
static_assert(offsetof(LaserCurvePathState,vector_14)==0x14);
static_assert(offsetof(LaserCurvePathState,vector_20)==0x20);
static_assert(offsetof(LaserCurvePathState,angle_2c)==0x2c);
#endif

// Runtime samples hold position, velocity, direction and speed in 0x20 bytes.
// The initializer seeds these records and passes their scalar outputs to the
// interval/step evaluators; cancellation consumes the leading position.
struct LaserCurvePathPoint {
    Vector3 position;
    Vector3 velocity;
    float direction, speed;
};
static_assert(sizeof(LaserCurvePathPoint)==0x20);
static_assert(offsetof(LaserCurvePathPoint,position)==0);
static_assert(offsetof(LaserCurvePathPoint,velocity)==0x0c);
static_assert(offsetof(LaserCurvePathPoint,direction)==0x18);
static_assert(offsetof(LaserCurvePathPoint,speed)==0x1c);

// Native Curve family (vtable 0x00571214). The point-data pointer is a real
// member at +0x1328, advanced in 0x20-byte records by cancel_circle().
class LaserCurveInf : public Laser {
public:
    LaserCurveInf() noexcept = default;
    void point_at_distance(float distance, Vector3& output) override;
    ~LaserCurveInf() override;
    std::int32_t slot_24() override;
    void slot_08() override;
    std::int32_t slot_18() override;
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t check_player_collision(std::int32_t mode) override;
    std::int32_t build_hit_records(LaserRuntimeState* output) override;
    std::int32_t initialize_laser(const void* input) override;
    static std::int32_t animation_script_callback(Animation* animation,
                                                   std::int32_t script);
    LaserCurvePathState* append_path_node(float time);
    std::int32_t cancel_rectangle(const Vector3& rectangle_center,
                                  const Vector3& rectangle_size,
                                  float rectangle_direction, std::int32_t mode,
                                  std::int32_t argument) override;
    std::int32_t cancel_circle(const Vector3& center, float radius,
                               std::int32_t mode, std::int32_t argument) override;
    std::int32_t erase(std::int32_t mode, std::int32_t argument) override;
    std::int32_t advance_command1() override;
    std::int32_t advance_command2() override;
    std::int32_t advance_command3() override;
    std::int32_t slot_78() override;
    std::int32_t slot_7c() override;
    std::int32_t proximity(const Vector3& point, float radius) override;
    std::int32_t cancel_polygon(const Vector3& center, float radius,
                               float direction, std::int32_t sides,
                               std::int32_t mode, std::int32_t argument) override;
    std::int32_t count_rectangle_hits(
        const Vector3& center, const Vector3& size, float direction,
        std::int32_t mode, std::int32_t argument, std::int32_t* enemy_overlap) override;
    std::int32_t cancel_segments(std::uint8_t* segment_mask,
                                 std::int32_t segment_count) override;
    std::int32_t cancel_ellipse(const Vector3& center, float axis_x, float axis_y,
                              float direction, std::int32_t mode, std::int32_t argument) override;
    std::int32_t cancel_star(const Vector3& center, float radius_a, float radius_b,
                           float direction, std::int32_t sides,
                           std::int32_t mode, std::int32_t argument) override;

    LaserType2Parameters parameters;
    Animation animation_0;
    Animation animation_1;
    float field_131c = 1.1f;
    std::uint32_t field_1320 = 0, field_1324 = 0;
    LaserCurvePathPoint* point_data = nullptr;
    SpriteTexturedVertex* field_132c = nullptr;
    LaserCurvePathState path_state;
    std::uint32_t field_136c;
};

#if defined(_M_IX86)
static_assert(sizeof(LaserCurveInf)==0x1370);
static_assert(offsetof(LaserCurveInf,parameters)==0x6f8);
static_assert(offsetof(LaserCurveInf,animation_0)==0x754);
static_assert(offsetof(LaserCurveInf,animation_1)==0xd38);
static_assert(offsetof(LaserCurveInf,field_131c)==0x131c);
static_assert(offsetof(LaserCurveInf,field_1320)==0x1320);
static_assert(offsetof(LaserCurveInf,field_1324)==0x1324);
static_assert(offsetof(LaserCurveInf,point_data)==0x1328);
static_assert(offsetof(LaserCurveInf,field_132c)==0x132c);
static_assert(offsetof(LaserCurveInf,path_state)==0x1330);
#endif

} // namespace th20

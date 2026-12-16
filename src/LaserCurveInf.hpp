#pragma once

#include "Angle.hpp"
#include "Animation.hpp"
#include "LaserParameters.hpp"

namespace th20 {

// CurveEquationInf: a 60-byte doubly linked path node.
// LaserCurveInf embeds the first node as path_state; the word after it
// (unread_after_path_word) belongs to LaserCurveInf, not to the node.
struct CurveEquationInf {
    CurveEquationInf* next;
    CurveEquationInf* previous;
    float start_time, end_time;
    std::uint32_t equation;
    FVector unit_direction;
    FVector origin;
    Angle start_angle;
    float initial_speed, speed_change, angle_operand;

    CurveEquationInf() noexcept;
    void evaluate(FVector& output, float& speed, float& direction, float time);
    void evaluate_at(FVector& output, float& speed, float& direction,
                     const FVector& input, float input_speed, float input_direction,
                     float time, std::int32_t step);
    void evaluate_step(FVector& output, float& speed, float& direction,
                       const FVector& input, float input_speed,
                       float input_direction, float time);
};
#if defined(_M_IX86)
static_assert(sizeof(CurveEquationInf)==0x3c);
static_assert(offsetof(CurveEquationInf,unit_direction)==0x14);
static_assert(offsetof(CurveEquationInf,origin)==0x20);
static_assert(offsetof(CurveEquationInf,start_angle)==0x2c);
#endif

// Runtime samples hold position, velocity, direction and speed in 0x20 bytes.
// The initializer seeds these records and passes their scalar outputs to the
// interval/step evaluators; cancellation consumes the leading position.
struct LaserCurveVtxInf {
    FVector position;
    FVector velocity;
    float direction, speed;
};
static_assert(sizeof(LaserCurveVtxInf)==0x20);
static_assert(offsetof(LaserCurveVtxInf,position)==0);
static_assert(offsetof(LaserCurveVtxInf,velocity)==0x0c);
static_assert(offsetof(LaserCurveVtxInf,direction)==0x18);
static_assert(offsetof(LaserCurveVtxInf,speed)==0x1c);

// Curve laser (vtable 0x00571214). cancel_circle() advances point_data in
// 0x20-byte records.
class LaserCurveInf : public LaserDataInf {
public:
    LaserCurveInf() noexcept = default;
    void point_at_distance(float distance, FVector& output) override;
    ~LaserCurveInf() override;
    std::int32_t release_resources() override;
    void run_commands() override;
    std::int32_t advance() override;
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t check_player_collision(std::int32_t mode) override;
    std::int32_t build_hit_records(LaserHitDataInf* output) override;
    std::int32_t initialize_laser(const void* input) override;
    static std::int32_t animation_script_callback(SprtInf* animation,
                                                   std::int32_t script);
    CurveEquationInf* append_path_node(float time);
    std::int32_t cancel_rectangle(const FVector& rectangle_center,
                                  const FVector& rectangle_size,
                                  float rectangle_direction, std::int32_t mode,
                                  std::int32_t argument) override;
    std::int32_t cancel_circle(const FVector& center, float radius,
                               std::int32_t mode, std::int32_t argument) override;
    std::int32_t erase(std::int32_t mode, std::int32_t argument) override;
    std::int32_t advance_velocity_delta() override;
    std::int32_t advance_speed_angle_delta() override;
    std::int32_t advance_repeated_speed_angle() override;
    std::int32_t advance_homing_velocity() override;
    std::int32_t advance_edge_lifetime() override;
    std::int32_t proximity(const FVector& point, float radius) override;
    std::int32_t cancel_polygon(const FVector& center, float radius,
                               float direction, std::int32_t sides,
                               std::int32_t mode, std::int32_t argument) override;
    std::int32_t count_rectangle_hits(
        const FVector& center, const FVector& size, float direction,
        std::int32_t mode, std::int32_t argument, std::int32_t* enemy_overlap) override;
    std::int32_t cancel_segments(std::uint8_t* segment_mask,
                                 std::int32_t segment_count) override;
    std::int32_t cancel_ellipse(const FVector& center, float axis_x, float axis_y,
                              float direction, std::int32_t mode, std::int32_t argument) override;
    std::int32_t cancel_star(const FVector& center, float radius_a, float radius_b,
                           float direction, std::int32_t sides,
                           std::int32_t mode, std::int32_t argument) override;

    CurveLaserParameters parameters;
    SprtInf body_animation;
    SprtInf origin_animation;
    float hit_width_scale = 1.1f;
    std::uint32_t unread_split_marker = 0, trail_mode = 0;
    LaserCurveVtxInf* point_data = nullptr;
    sprtVERTEXC* vertices = nullptr;
    CurveEquationInf path_state;
    std::uint32_t unread_after_path_word;
};

#if defined(_M_IX86)
static_assert(sizeof(LaserCurveInf)==0x1370);
static_assert(offsetof(LaserCurveInf,parameters)==0x6f8);
static_assert(offsetof(LaserCurveInf,body_animation)==0x754);
static_assert(offsetof(LaserCurveInf,origin_animation)==0xd38);
static_assert(offsetof(LaserCurveInf,hit_width_scale)==0x131c);
static_assert(offsetof(LaserCurveInf,unread_split_marker)==0x1320);
static_assert(offsetof(LaserCurveInf,trail_mode)==0x1324);
static_assert(offsetof(LaserCurveInf,point_data)==0x1328);
static_assert(offsetof(LaserCurveInf,vertices)==0x132c);
static_assert(offsetof(LaserCurveInf,path_state)==0x1330);
#endif

} // namespace th20

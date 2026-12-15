#pragma once
#include "AnimationHandle.hpp"
#include "Interpolation.hpp"
#include "Motion.hpp"
#include "Session.hpp"
#include "TaskInfo.hpp"

namespace th20 {
// Native BombBaseInf/BombInf storage and six/three virtual slots. Original
// start/update/character gameplay and ANM resource implementations remain open.
// Offset names preserve unresolved scalar roles; padding is implicit.
class BombBaseInf {
public:
    virtual ~BombBaseInf();
    virtual std::int32_t start(std::int32_t index);
    virtual std::int32_t update();
    virtual std::int32_t draw();
    virtual std::int32_t finish();
    // Query caller passes position/dimensions pointers. Native base ignores
    // both arguments; original parameter type spellings remain inferred.
    virtual std::int32_t event(const FVector* position,const Vector2* dimensions);
    std::uint32_t unread_word_after_vtable;
    Timer age,secondary_age;
    Motion motion;
    SprtID unused_animation,bomb_animation;
    std::uint32_t unread_word_after_animations,unread_word_before_interpolation;
    IntegerInterpolation interpolation;
    SprtID unread_ac;
    std::int32_t view_index;
    Context* context;
    BombBaseInf();
    void select_context(std::int32_t index);
};
class BombInf : public TaskInf {
public:
    std::uint32_t unread_word_after_task;
    BombBaseInf* active_bomb;
    std::int32_t active_state;
    Timer age;
    std::uint32_t unread_word_after_age,unread_word_before_view_index;
    std::int32_t view_index;
    Context* context;
    BombInf() noexcept;
    ~BombInf() override;
    bool active() const;
    bool can_start();
    std::int32_t start_bomb();
    std::int32_t initialize(std::int32_t index);
    void select_context(std::int32_t index);
    std::int32_t update();
    std::int32_t draw();
    std::int32_t event(const FVector* position,const Vector2* dimensions);
    std::int32_t finish();
    std::uint8_t active_for(std::int32_t duration) const;
    static std::int32_t update_callback(void* owner);
    static std::int32_t draw_callback(void* owner);
};
BombInf* bomb_controller(std::int32_t index);
BombInf* create_bomb_controller(std::int32_t index);
void destroy_bomb_controller(std::int32_t index);
#if defined(_M_IX86)
static_assert(sizeof(BombBaseInf)==0xb8);
static_assert(offsetof(BombBaseInf,motion)==0x28);
static_assert(offsetof(BombBaseInf,interpolation)==0x80);
static_assert(offsetof(BombBaseInf,context)==0xb4);
static_assert(sizeof(BombInf)==0x3c);
static_assert(offsetof(BombInf,active_bomb)==0x14);
static_assert(offsetof(BombInf,age)==0x1c);
static_assert(offsetof(BombInf,context)==0x38);
#endif
}

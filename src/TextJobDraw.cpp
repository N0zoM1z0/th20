#include "TextJob.hpp"
#include "TextLine.hpp"
#include "DiagnosticAllocator.hpp"
#include "AnimationDrawModeOwner.hpp"
#include "LockRegistry.hpp"

namespace th20 {

extern float native_texture_scale_5b8818;
extern const float native_double_56c8d0;
extern template void DiagnosticAllocator::release_referenced_object<TextJob>(TextJob* const&);

void Animation::set_anchors(std::uint32_t horizontal, std::uint32_t vertical) {
    base.flags.horizontal_anchor = horizontal;
    base.flags.vertical_anchor = vertical;
}

void AsciiInf::prepare_text_job(const Vector3& position, TextJob* job) {
    job->frames = frames == 0 ? 1 : frames;
    job->position.x = position.x * native_texture_scale_5b8818;
    job->position.y = position.y * native_texture_scale_5b8818;
    job->color = color;
    job->field_650 = field_1a1c8;
    job->shadow_color = shadow_color;
    job->layer = layer;
    job->scale_x = scale_x;
    job->scale_y = scale_y;
    job->align_x = align_x;
    job->align_y = align_y;
    job->rotation = rotation;
    job->shadow = shadow;
    job->requested_frames = frames;
    job->spacing = field_1a1e8;
    animation_10.base.flags.scale_mode = 6;
    auto& link = job->link;
    link.initialize(job);
    auto& list = jobs;
    list.append(&job->link);
}

std::int32_t AsciiInf::draw_text_jobs(std::int32_t selected_layer) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(18));
    {
        auto& list = jobs;
        auto it = list.begin();
        auto* end = list.end();
        for (; it.differs(end); it.advance()) {
            auto* link = it.get();
            if (link->node_access()->layer == selected_layer) {
                if (link->node_access()->frames <= 0) {
                    if (link->node_access()->ready) {
                        auto& job = link->node_access();
                        process_allocator->release_referenced_object(job);
                    } else {
                        link->node_access()->cancelled = true;
                    }
                } else if (link->node_access()->frames > 0) {
                    if ((link->node_access()->ready && !link->node_access()->shared_ready) ||
                        (link->node_access()->shared_ready && *link->node_access()->shared_ready)) {
                        {
                            link->node_access()->animation.set_scale(
                                link->node_access()->scale_x * native_texture_scale_5b8818 / native_double_56c8d0,
                                link->node_access()->scale_y * native_texture_scale_5b8818 / native_double_56c8d0);
                            link->node_access()->animation.set_anchors(
                                link->node_access()->align_x, link->node_access()->align_y);
                            link->node_access()->animation.set_rotation(link->node_access()->rotation);
                        }
                        if (link->node_access()->shadow) {
                            Vector3 position = link->node_access()->position;
                            position.x = native_double_56c8d0 * native_texture_scale_5b8818 + position.x;
                            position.y = native_double_56c8d0 * native_texture_scale_5b8818 + position.y;
                            {
                                link->node_access()->animation.set_position(position);
                                link->node_access()->animation.set_packed_color(0xc0000000u);
                            }
                            if (static_cast<float>(link->node_access()->rotation) == 0.0f) {
                                static_cast<AnimationDrawModeOwner*>(current_animation_pool)->draw_quad_mode0(&link->node_access()->animation);
                            } else {
                                static_cast<AnimationDrawModeOwner*>(current_animation_pool)->draw_quad_mode1(&link->node_access()->animation);
                            }
                        }
                        {
                            link->node_access()->animation.set_position(link->node_access()->position);
                            link->node_access()->animation.set_packed_color(link->node_access()->color);
                        }
                        if (static_cast<float>(link->node_access()->rotation) == 0.0f) {
                            static_cast<AnimationDrawModeOwner*>(current_animation_pool)->draw_quad_mode0(&link->node_access()->animation);
                        } else {
                            static_cast<AnimationDrawModeOwner*>(current_animation_pool)->draw_quad_mode1(&link->node_access()->animation);
                        }
                    }
                    --link->node_access()->frames;
                }
            }
        }
    }
    return 0;
}

IntPoint AsciiInf::reserve_text_atlas(std::int32_t width, std::int32_t height) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(18));
    std::int32_t x = 0, y = 0;
retry:
    {
        auto& list = jobs;
        auto it = list.begin();
        auto* end = list.end();
        for (; it.differs(end); it.advance()) {
            auto* link = it.get();
            if (rectangles_overlap(x, y, width, height,
                    link->node_access()->atlas.x, link->node_access()->atlas.y,
                    link->node_access()->atlas.width - 1, link->node_access()->atlas.height - 1)) {
                if (link->node_access()->atlas.x + link->node_access()->atlas.width + width < texture_size.x) {
                    x = link->node_access()->atlas.x + link->node_access()->atlas.width;
                } else {
                    x = 0;
                    y = link->node_access()->atlas.y + link->node_access()->atlas.height + 1;
                    if (y + height > texture_size.y)
                        return IntPoint(-1, -1);
                }
                goto retry;
            }
        }
    }
    return IntPoint(x, y);
}

} // namespace th20

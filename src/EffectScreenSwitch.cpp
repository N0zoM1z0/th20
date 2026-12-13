#include "Animation.hpp"
#include "AnimationCallback.hpp"
#include "AnimationFile.hpp"
#include "AnimationRendererStorage.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "Graphics.hpp"
#include "ItemResourceOwners.hpp"
#include "SpriteVertices.hpp"

#include <d3d9.h>

namespace th20 {
extern std::int32_t native_screen_draw_extent_x_5b87f8;
extern std::int32_t native_screen_draw_extent_y_5b87fc;
EffectInfo* __cdecl particle_effect_info_for_session_437520(std::int32_t index);
}

using namespace th20;

class EffectScreenSwitchInf : private AnimationCallback {
public:
    explicit EffectScreenSwitchInf(Animation* owner);
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t interrupt(std::int32_t event) override;
    std::int32_t initialize(const EffectParameters& parameters, std::int32_t token);

    Animation panels[4], cover;
    std::int32_t mode, elapsed, finishing;
};

#if defined(_M_IX86)
static_assert(sizeof(EffectScreenSwitchInf) == 0x1d88);
static_assert(offsetof(EffectScreenSwitchInf, cover) == 0x1798);
static_assert(offsetof(EffectScreenSwitchInf, mode) == 0x1d7c);
#endif

std::int32_t EffectScreenSwitchInf::draw() {
    if (mode == 2) {
        current_animation_pool->flush_draws();
        process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        process_graphics.get_device()->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
        process_graphics.get_device()->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO);
        process_graphics.get_device()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
        process_graphics.get_device()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        process_graphics.get_device()->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_ONE);
        process_graphics.get_device()->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ZERO);
        process_graphics.get_device()->SetRenderState(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
        SpriteColoredVertex quad[4];
        quad[0].position = Vector3(128.0f, 16.0f, 0.0f);
        quad[1].position = Vector3(512.0f, 16.0f, 0.0f);
        quad[2].position = Vector3(128.0f, 464.0f, 0.0f);
        quad[3].position = Vector3(512.0f, 464.0f, 0.0f);
        quad[3].reciprocal_w = 1.0f;
        quad[2].reciprocal_w = 1.0f;
        quad[1].reciprocal_w = 1.0f;
        quad[0].reciprocal_w = 1.0f;
        quad[0].color = 0;
        quad[1].color = 0;
        quad[2].color = 0;
        quad[3].color = 0;
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
        process_graphics.get_device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
        process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, quad, sizeof(SpriteColoredVertex));
        process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        current_animation_pool->restart_state_41db40();
        process_graphics.get_device()->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_SRCALPHA);
        process_graphics.get_device()->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ONE);
        process_graphics.get_device()->SetRenderState(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
    } else if (mode == 0 && process_graphics.presentation.BackBufferFormat == D3DFMT_A8R8G8B8) {
        current_animation_pool->flush_draws();
        process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        process_graphics.get_device()->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
        process_graphics.get_device()->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO);
        process_graphics.get_device()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
        process_graphics.get_device()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        process_graphics.get_device()->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_ONE);
        process_graphics.get_device()->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ZERO);
        process_graphics.get_device()->SetRenderState(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
        SpriteColoredVertex quad[4];
        quad[0].position = Vector3(static_cast<AnimationRendererStorage*>(current_animation_pool)->field_d0,
                                  static_cast<AnimationRendererStorage*>(current_animation_pool)->field_d4, 0.0f);
        quad[1].position = Vector3(native_screen_draw_extent_x_5b87f8 + static_cast<AnimationRendererStorage*>(current_animation_pool)->field_d0,
                                  static_cast<AnimationRendererStorage*>(current_animation_pool)->field_d4, 0.0f);
        quad[2].position = Vector3(static_cast<AnimationRendererStorage*>(current_animation_pool)->field_d0,
                                  native_screen_draw_extent_y_5b87fc + static_cast<AnimationRendererStorage*>(current_animation_pool)->field_d4, 0.0f);
        quad[3].position = Vector3(native_screen_draw_extent_x_5b87f8 + static_cast<AnimationRendererStorage*>(current_animation_pool)->field_d0,
                                  native_screen_draw_extent_y_5b87fc + static_cast<AnimationRendererStorage*>(current_animation_pool)->field_d4, 0.0f);
        quad[3].reciprocal_w = 1.0f;
        quad[2].reciprocal_w = 1.0f;
        quad[1].reciprocal_w = 1.0f;
        quad[0].reciprocal_w = 1.0f;
        quad[0].color = 0;
        quad[1].color = 0;
        quad[2].color = 0;
        quad[3].color = 0;
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
        process_graphics.get_device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
        process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, quad, sizeof(SpriteColoredVertex));
        process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        current_animation_pool->restart_state_41db40();
        process_graphics.get_device()->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_SRCALPHA);
        process_graphics.get_device()->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ONE);
        process_graphics.get_device()->SetRenderState(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
    }
    for (int i = 0; i < 4; ++i) {
        panels[i].submit_draw();
    }
    if (mode == 2 || (mode == 0 && process_graphics.presentation.BackBufferFormat == D3DFMT_A8R8G8B8)) {
        process_graphics.get_device()->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
        cover.submit_draw();
        current_animation_pool->flush_draws();
    }
    return 0;
}

std::int32_t EffectScreenSwitchInf::update() {
    int done = 0;
    for (int i = 0; i < 4; ++i) {
        if (panels[i].update() != 0) {
            ++done;
        }
    }
    if (done >= 4) return 1;
    cover.update();
    ++elapsed;
    if (finishing && elapsed >= 60) return 1;
    return 0;
}

EffectScreenSwitchInf::EffectScreenSwitchInf(Animation* owner)
    : AnimationCallback(owner), mode(0), elapsed(0), finishing(0) {}

std::int32_t EffectScreenSwitchInf::initialize(const EffectParameters&, std::int32_t) {
    panels->set_layer(0);
    {
        Vector3 origin(320.0f, 240.0f, 0.0f);
        for (int i = 0; i < 4; ++i) {
            particle_effect_info_for_session_437520(0)->animation_file(2)->bind_animation(&panels[i], i + 3, nullptr);
            panels[i].set_position(origin);
        }
    }
    mode = 0;
    panels->set_layer(52);
    {
        Vector3 position(320.0f, 240.0f, 0.0f);
        for (int i = 0; i < 4; ++i) {
            panels[i].set_position(position);
        }
    }
    particle_effect_info_for_session_437520(0)->animation_file(2)->bind_animation(&cover, 11, nullptr);
    return 0;
}

std::int32_t EffectScreenSwitchInf::interrupt(std::int32_t event) {
    switch (event) {
    case 1:
        for (int i = 0; i < 4; ++i) {
            particle_effect_info_for_session_437520(0)->animation_file(2)->bind_animation(&panels[i], i + 7, nullptr);
        }
        finishing = 1;
        elapsed = 0;
        break;
    case 7:
        mode = 0;
        panels->set_layer(35);
        {
            Vector3 position(320.0f, 240.0f, 0.0f);
            for (int i = 0; i < 4; ++i) panels[i].set_position(position);
        }
        break;
    case 8:
        mode = 1;
        panels->set_layer(23);
        {
            Vector3 position(320.0f, 240.0f, 0.0f);
            for (int i = 0; i < 4; ++i) panels[i].set_position(position);
        }
        break;
    case 9:
        mode = 0;
        panels->set_layer(45);
        {
            Vector3 position(320.0f, 240.0f, 0.0f);
            for (int i = 0; i < 4; ++i) panels[i].set_position(position);
        }
        break;
    case 10:
        mode = 3;
        panels->set_layer(35);
        {
            Vector3 position(320.0f, 240.0f, 0.0f);
            for (int i = 0; i < 4; ++i) panels[i].set_position(position);
        }
        break;
    }
    return 0;
}

namespace th20 {
std::int32_t __cdecl spawn_screen_switch_effect(
    Animation* animation, const EffectParameters* parameters, std::int32_t token) {
    auto* effect = process_allocator->allocate_object<EffectScreenSwitchInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\effscreenswitch.cpp:37 EffectScreenSwitchInf",
        animation);
    animation->set_layer(52);
    return effect->initialize(*parameters, token);
}
}

// Effect request queue: stores a request in the first free slot of the 1024
// preallocated 72-byte EffectRequest records, copying the 56-byte parameters.
#include "SystemProtocol.hpp"
#include "ItemResourceOwners.hpp"
#include "EffectScriptTable.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include <cstring>

using namespace th20;

void EffectInf::queue_effect(std::int32_t delay_frames, std::int32_t kind,
                              const EffectParameters& parameters, SprtInf* existing_animation) {
    EffectRequest* request=&requests[0];
    for (std::int32_t i=0;i<1024;++i) {
        if (request->type < 0) {
            request->type=kind;
            request->delay=delay_frames;
            request->original_parameters=&parameters;
            request->animation=existing_animation;
            std::memcpy(&request->parameters,&parameters,sizeof(EffectParameters));
            break;
        }
        ++request;
    }
}

// EffectInf frame: counts down queued requests and spawns those whose delay
// has expired.

std::int32_t EffectInf::process_queued_effects() {
    current_animation_pool->select_view(view_index);
    for (std::int32_t i = 0; i < 1024; ++i) {
        if (!handles[i].handle.resolve()) {
            handles[i].handle = 0;
        }
    }
    EffectRequest* current = &requests[0];
    for (std::int32_t i = 0; i < 1024; ++i) {
        if (current->type >= 0) {
            if (current->delay <= 0) {
                spawn_effect(current->type, current->parameters, current->animation);
                current->type = -1;
            } else {
                --current->delay;
            }
        }
        ++current;
    }
    return chain_action::continue_chain;
}

namespace th20 {
void __fastcall clear_animation_handle_value(SprtID& value);


} // namespace th20

using namespace th20;

SprtID EffectInf::spawn_effect(std::int32_t kind, const EffectParameters& parameters,
                                         SprtInf* existing_animation) {
    const EffectScriptSetup* spec = &effect_script_specs[kind].setup;
    SprtID result;
    clear_animation_handle_value(result);
    if (spec->script_index >= 0) {
        if (!existing_animation) {
            SprtGroupInf* file = files[spec->file_index];
            const std::int32_t view = view_index;
            const std::int32_t script = spec->script_index;
            result = file->spawn(nullptr,script,view,nullptr);
            existing_animation = result.resolve();
            existing_animation->enable_drawing_recursively();
        } else {
            result = 0;
        }
        if (spec->callback) {
            spec->callback(existing_animation,&parameters,view_index);
        }
    }
    return result;
}

namespace th20 {

// A separate alternate spawner uses the same 32-byte specification records
// and callback, but its flag-4 ANM creation skips the recursive SprtInf flag
// updates done above.
} // namespace th20

using namespace th20;

SprtID EffectInf::spawn_effect_variant(std::int32_t kind,const EffectParameters* parameters,
                                                 SprtInf* existing_animation) {
    const EffectScriptSetup* spec = &effect_script_specs[kind].setup;
    SprtID result;
    clear_animation_handle_value(result);
    if (spec->script_index >= 0) {
        if (!existing_animation) {
            SprtGroupInf* file = files[spec->file_index];
            const std::int32_t script = spec->script_index;
            result = file->spawn_secondary(nullptr,script,nullptr);
            existing_animation = result.resolve();
        } else {
            result = 0;
        }
        if (spec->callback)
            spec->callback(existing_animation,parameters,view_index);
    }
    return result;
}

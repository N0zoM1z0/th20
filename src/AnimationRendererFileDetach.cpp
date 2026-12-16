#include "AnimationProtocol.hpp"
#include "IntrusiveListAnimation.hpp"
// Renderer file detachment. Iterates the main and secondary SprtInf lists of
// each RendererGroup in renderers and marks affected SprtInf records through
// retirement_state. The null-file case is an explicit empty branch.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "IntrusiveLink.hpp"
#include <cstdint>
namespace th20 {
void SprtCtrlInf::detach_file(SprtGroupInf* file,char flag) {
    if(file == nullptr) { } else {
        for(std::int32_t view=0;view<1;++view) {
            auto* renderer = &this->renderers[view];
            {
                IntrusiveIterator<SprtInf> iterator=reinterpret_cast<IntrusiveList<SprtInf>*>(renderer)->begin();
                IntrusiveIterator<SprtInf>* end=renderer->main.end();
                for(;iterator.differs(end);iterator.advance()) {
                    IntrusiveLink<SprtInf>* link=iterator.get();
                    if (link->node_access()->base.script_file_id==file->id &&
                        (static_cast<std::uint8_t>(flag)==0 || link->node_access()->base.flags.lifetime_bits.keep_on_file_detach == 0)) {
                        link->node_access()->retirement_state=anm_retirement_state::marked;
                    } else if(link->node_access()->base.sprite_file_id==file->id &&
                        (static_cast<std::uint8_t>(flag)==0 || link->node_access()->base.flags.lifetime_bits.keep_on_file_detach == 0)) {
                        link->node_access()->retirement_state=anm_retirement_state::marked;
                    }
                }
            }
            {
                auto* secondary = &this->renderers[view].secondary;
                IntrusiveIterator<SprtInf> iterator=secondary->begin();
                IntrusiveIterator<SprtInf>* end=secondary->end();
                for(;iterator.differs(end);iterator.advance()) {
                    IntrusiveLink<SprtInf>* link=iterator.get();
                    if (link->node_access()->base.script_file_id==file->id &&
                        (static_cast<std::uint8_t>(flag)==0 || link->node_access()->base.flags.lifetime_bits.keep_on_file_detach == 0)) {
                        link->node_access()->retirement_state=anm_retirement_state::marked;
                    } else if(link->node_access()->base.sprite_file_id==file->id &&
                        (static_cast<std::uint8_t>(flag)==0 || link->node_access()->base.flags.lifetime_bits.keep_on_file_detach == 0)) {
                        link->node_access()->retirement_state=anm_retirement_state::marked;
                    }
                }
            }
        }
    }
}
}

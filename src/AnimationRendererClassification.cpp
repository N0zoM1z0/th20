#include "AnimationProtocol.hpp"
#include "IntrusiveListAnimation.hpp"
// Renderer classification and queueing for the primary and secondary lists.
// The nested staging_link.initialize(node_access()) call keeps the receiver
// and argument evaluation order.
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "IntrusiveLink.hpp"
#include <cstdint>
namespace th20 {
int RendererGroup::classify_primary(int identifier) {
    int found=0;
    staging.reset(nullptr);
    {
        IntrusiveList<SprtInf>* active=&main;
        IntrusiveIterator<SprtInf> iterator=active->begin();
        IntrusiveIterator<SprtInf>* end=active->end();
        for(;iterator.differs(end);iterator.advance()) {
            IntrusiveLink<SprtInf>* link=iterator.get();
            if(link->node_access()->retirement_state==anm_retirement_state::alive) {
                int index=link->node_access()->base.layer;
                if(index>=46 && index<=53) index -= 17;
                else if(index==45) index=26;
                if(index==identifier) {
                    link->node_access()->staging_link.initialize(link->node_access());
                    staging.append(&link->node_access()->staging_link);
                    ++found;
                }
            }
        }
    }
    return found;
}
int RendererGroup::classify_secondary(int identifier) {
    int found=0;
    staging.reset(nullptr);
    {
        IntrusiveList<SprtInf>* active=&secondary;
        IntrusiveIterator<SprtInf> iterator=active->begin();
        IntrusiveIterator<SprtInf>* end=active->end();
        for(;iterator.differs(end);iterator.advance()) {
            IntrusiveLink<SprtInf>* link=iterator.get();
            if(link->node_access()->retirement_state==anm_retirement_state::alive) {
                int index=link->node_access()->base.layer;
                if(index>=29 && index<=36) index += 17;
                else if(index==26) index=45;
                else index=47;
                if(index==identifier) {
                    link->node_access()->staging_link.initialize(link->node_access());
                    staging.append(&link->node_access()->staging_link);
                    ++found;
                }
            }
        }
    }
    return found;
}
}

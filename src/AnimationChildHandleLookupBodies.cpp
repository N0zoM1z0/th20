// Child SprtID lookups by identifier and ordinal. Both return a zero handle
// when no child matches.
#include "Animation.hpp"
#include "AnimationHandle.hpp"
namespace th20 {
SprtID SprtInf::find_child_handle(int identifier,int ordinal) {
    SprtInf* const child=find_child(identifier,ordinal);
    if(child) return child->handle;
    SprtID empty;
    empty = 0u;
    return empty;
}
SprtID SprtID::resolve_child_handle(int identifier,int ordinal) {
    SprtID empty;
    SprtInf* child=resolve();
    empty=0u;
    return child ? child->find_child_handle(identifier,ordinal) : empty;
}
}

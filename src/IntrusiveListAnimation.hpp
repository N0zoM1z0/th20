#pragma once
#include "IntrusiveLink.hpp"
namespace th20 {
class SprtInf;
// Consistent original SprtInf-specific class-key template specialization.
// Generic IntrusiveList<T> stays a struct for unrelated T; the original
// MSVC /sdl SprtInf list users need this 24B class to emit native preclear.
// Every actual IntrusiveList<SprtInf> owner must include this header first.
template<> class IntrusiveList<SprtInf> {
public:
    IntrusiveLink<SprtInf> head;
    IntrusiveLink<SprtInf>* tail;
    IntrusiveList();
    SprtInf* node_value();
    void remove(IntrusiveLink<SprtInf>* link);
    void append(IntrusiveLink<SprtInf>* link);
    void prepend(IntrusiveLink<SprtInf>* link);
    void reset(SprtInf* input);
    IntrusiveLink<SprtInf>* find(SprtInf* input);
    IntrusiveLink<SprtInf>* front();
    IntrusiveIterator<SprtInf> begin();
    IntrusiveIterator<SprtInf>* end();
};
inline IntrusiveList<SprtInf>::IntrusiveList() : head(),tail(&head) { tail=&head; }
inline SprtInf* IntrusiveList<SprtInf>::node_value(){return head.node_value();}
inline void IntrusiveList<SprtInf>::remove(IntrusiveLink<SprtInf>* link){
    if (tail == link) {
        tail = link->previous_value();
    }
    link->detach_inner();
}
inline void IntrusiveList<SprtInf>::append(IntrusiveLink<SprtInf>* link){
    IntrusiveLink<SprtInf>* end=tail;end->insert_after(link);link->set_owner(this);tail=link;
}
inline void IntrusiveList<SprtInf>::prepend(IntrusiveLink<SprtInf>* link){
    IntrusiveLink<SprtInf>& sentinel=head;sentinel.insert_after(link);link->set_owner(this);
    if(tail==&head)tail=link;
}
inline void IntrusiveList<SprtInf>::reset(SprtInf* input){
    IntrusiveLink<SprtInf>& sentinel=head;sentinel.initialize(input);tail=&head;
}
inline IntrusiveLink<SprtInf>* IntrusiveList<SprtInf>::find(SprtInf* input){
    IntrusiveLink<SprtInf>& sentinel=head;return sentinel.find(input);
}
inline IntrusiveLink<SprtInf>* IntrusiveList<SprtInf>::front(){return head.next;}
inline IntrusiveIterator<SprtInf> IntrusiveList<SprtInf>::begin(){return IntrusiveIterator<SprtInf>(head.next_value(),nullptr);}
inline IntrusiveIterator<SprtInf>* IntrusiveList<SprtInf>::end(){return nullptr;}
static_assert(sizeof(void*) != 4 || sizeof(IntrusiveList<SprtInf>)==24);
}

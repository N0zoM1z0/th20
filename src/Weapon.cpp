#include "Weapon.hpp"
using namespace th20;
StoneBaseInf::StoneBaseInf():stone_id(0),unread_word(0),role(0),unread_reset_flag(1),active(0),passive(0) {}
// The original destructor is nonvirtual and only restores the base vptr.
// Both actual Timer subobjects are trivial to destroy.
StoneBaseInf::~StoneBaseInf() {}
void StoneBaseInf::set_passive(std::uint8_t value){passive=value;}

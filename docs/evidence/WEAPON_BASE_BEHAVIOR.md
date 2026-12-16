# Shared stone weapon behavior

The original StoneBaseInf vtable's gameplay members now have maintained
implementations on the existing Weapon owner. Reset clears both timers
and active/passive bytes; the phase exit clears active, and passive update
clears passive. The script selector uses the role and available option count.
The shooting predicates use the same suppression, shot-frame and focus
checks as the native members. Both native activity accessors return bytes,
not normalized C++ bools. The existing four WeaponStoneInfo predicate
forwarders remain exact with that ABI.

The duration calculation at 0x00534260 uses the clamped charge percentage
and a second clamped percentage at PlayerRecord+0xA8, in the native
integer arithmetic order. The two functions are shared by all phase
variants. The suppression accessor at 0x00530520 forwards the existing
beam suppression byte.

Eleven authored bodies match the locked compiler, including independent
relocations. All default no-op and zero-return vtable members were compared
against their existing folded native heads; no duplicate credit is assigned.
The maintained Weapon spelling still aliases the native semantic base,
not its complete original C++ RTTI identity.

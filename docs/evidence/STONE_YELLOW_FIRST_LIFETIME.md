# Yellow first-variant stone lifetime and phase

The native StoneYellowReimuInf and StoneYellowMarisaInf use distinct
0x48-byte objects with a third Timer at +0x38. Their 43-byte constructors,
135-byte allocation instances and 21-byte factories match. Both complete
30-slot derived vtables, RTTI regions, the 49-byte allocation unwind and
44-byte metadata, and the original diagnostic labels were compared.

The 127-byte resets clear the timers and the separate option animation,
damage and phase handles. Each 153-byte activation clears the option
effects; its three virtual slots fold to one physical head per character.
The 98-byte focus shot routines forward to the already exact 659-byte
option updates. Reimu's two option callback installers use a real no-op
member, while Marisa inherits the base no-op initializer.

Each 180-byte phase start spawns the player's effect and installs a
callback. The 141-byte shared callback scales the effect from the
remaining phase timer and follows the player. The 165-byte updates
publish the remaining charge and advance the timer. The 220-byte exit
routines cancel nearby hazards and subtract 200 from the timer when the
weapon controller is in phase two; otherwise they retire the effect and
clear the base phase state. The native early return followed by the
ordinary retirement sequence resolves the extra jump of an else branch.

The float Timer subtraction overload and its forwarding operator match
40 and 33 bytes respectively. Shared physical heads (including the
array fill and range iteration helpers, 20-byte lambda bridge, and
existing shot routines) receive no duplicate authored credit.

The shared option-offset switches remain source-present without exact
credit; the original StoneBaseInf base RTTI identity remains open.
Evidence: .analysis/gptweb-yellow-first/bind-first.py.

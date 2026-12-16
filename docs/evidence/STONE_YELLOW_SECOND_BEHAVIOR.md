# Yellow second-variant weapon behavior

The remaining phase and option activation methods for both Yellow second
variants now match. The Reimu reset at 0x00535FF0 is 140 bytes, while the
149-byte Marisa reset at 0x00537490 additionally clears cancel_delay.
The distinct 153-byte activation routines retire the option animations
and damage handles; the 199-byte activation variants preserve animation
handles when the main stone is 5 and the weapon controller is in phase one.
The focused/unfocused firing methods select their native shot groups and
call the already matched option update. Passive initialization resets
the shot timer; phase start sets the duration and active byte. The two
119-byte phase exit routines start the 60-frame cancellation timer,
spawn character-specific animation scripts (pl00:31, pl01:27), and clear
the base phase state.

The four option animation/damage arrays and the two phase exit handles
are now defined in maintained C++. Their addresses are established by
the earlier frame/option comparisons and independent reset/exit callers.
Both implementations reuse the established option position source,
whose two switch bodies remain nonexact.

Fourteen new physical functions match the locked precise-floating-point
MSVC profile, including every relocation. The folded copies of the
shared firing, activation, and phase functions are checked separately.
The original concrete class RTTI and allocation entries remain the
next lifecycle checkpoint. Evidence:
.analysis/gptweb-yellow-second/bind-behavior.py.

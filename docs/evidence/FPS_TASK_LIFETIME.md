# FPSInf lifetime and display

The original global FPSInf task has a 0x108-byte layout containing
the frame counters, accumulation values, two arrays of eight steady-clock
timestamps, a current timestamp and time breakdown. The native
260-byte constructor initializes the observed members, publishes
the process pointer and resets time slot zero. The 112-byte destructor
unregisters the draw node and clears the pointer. The 73-byte allocator,
88-byte scene factory and priority-96 draw registration match.

The 333-byte display routine suppresses the display in scenes 15 and 4
when the native player-table predicate returns false. Otherwise it
chooses the original color thresholds, formats the measured FPS plus
0.05 to one decimal place with the suffix "fps", and restores text style.
The 135-byte float text enqueue member preserves the native to_chars,
suffix copy and terminating byte. The two 29-byte clock accumulator
setters preserve their input return values.

The eleven new authored heads match, including the constructor and
destructor tails. The compiler-produced steady-clock default
constructor, duration zero construction, deleting wrapper and
float to_chars bridge match their independently established heads.
The derived RTTI, vtable, and both common cleanup contributions
are verified separately. Twelve existing providers and 48 earlier
exact units retain their full comparisons with the native FPSInf
identity. Graphics startup and shutdown now use the actual factory
and the same typed process pointer as the frame-clock callers.

Evidence: .analysis/gptweb-fps-task/bind.py and migrate1..2.log.

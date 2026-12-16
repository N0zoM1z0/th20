# Green first-variant stone lifetime and phase

The native StoneGreenReimuInf and StoneGreenMarisaInf have identical
0x5C-byte layouts and distinct global class identities. Both 65-byte
constructors, both 135-byte defaulted value-initializing allocations
and both 21-byte factories match. The two complete 30-slot vtables,
derived RTTI and shared allocation unwind (49 text and 44 metadata
bytes) match independently.

The shared reset, primary shot, passive bonus and focused-option
callback installer match. The 80-byte option motion member updates the
fixed position from the player's +0x630 point and the second stored
offset. It is an actual PlayerOption member pointer, as required by
the observed option-frame caller.

Phase start creates effect 8, publishes the weapon owner and registers
the animation callback. The callback follows the player and scales the
effect according to the fractional remaining timer. The 297-byte update
refreshes the player charge while active; on expiration it spawns the
native item at (0,64,0) and retires the animation. The two classes share
these physical heads in the target. Both emitted copies and the
20-byte lambda bridges match, without duplicate authored credit.

The strict-floating-point profile is material: it preserves the
runtime division of -pi by two in the item spawn. The precise profile
folds the constant and cannot match the complete update. Named
external scalar variants instead introduce earlier evaluation spills.
Using the native arithmetic expression under /fp:strict resolves
the difference without changing runtime semantics or adding inert code.

The shared option-offset switches retain the source-present status
described in STONE_GREEN_SECOND_LIFETIME.md. The base's original RTTI
name remains outside this checkpoint. The common first/second variant
behavior and SHT option-position view are reused, not duplicated in
the maintained source.

The factory diagnostic labels use named arrays; their complete 76-byte and 79-byte payloads (including terminators) were independently compared, excluding inter-object alignment bytes.
